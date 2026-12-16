"""Makes the two files of the path tracing renderer that come from the player's own game, on the player's PC:

  scenery   the world's scenery geometry, which keeps buildings and terrain outside the view in the traced scene
  programs  which inputs each original material shader uses (material, fog, light), read by the renderer's build

Nothing here contains game data, and neither output may be published. Only romfs is read and nothing in it is written.

  rt_game_tables.py --romfs <game>/romfs --scenery <out.bin> --programs <out.pkl>

File layouts follow ScanMountGoat/xc3_lib (MIT, Copyright (c) 2023 SMG; tools/patches/xc3-lib-LICENSE.txt).
"""
import argparse
import concurrent.futures
import hashlib
import json
import os
from pathlib import Path
import pickle
import struct
import sys
import zlib
from compression import zstd

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))
MAP = b'DMSM'
MASK64 = (1 << 64) - 1


def unwrap(data, at=0):
    """One xbc1 stream."""
    if data[at:at + 4] != b'xbc1':
        raise ValueError('expected a compressed stream')
    codec, size, packed = struct.unpack_from('<III', data, at + 4)
    body = data[at + 48:at + 48 + packed]
    if len(body) != packed:
        raise ValueError('compressed stream bounds')
    out = {0: lambda x: x, 1: zlib.decompress, 3: zstd.decompress}[codec](body)
    if len(out) != size:
        raise ValueError('decompressed length')
    return out


def pair(data, at):
    return struct.unpack_from('<II', data, at)


def u32(data, at):
    return struct.unpack_from('<I', data, at)[0]


def text(data, at):
    return data[at:data.index(b'\0', at)].decode('utf-8')


def fnv(data):
    value = 0xcbf29ce484222325
    for x in data:
        value = ((value ^ x) * 0x100000001b3) & MASK64
    return value


class Archive:
    """The game's archive inside romfs.bin. Entries are found by their content: no file name list is needed."""

    def __init__(self, romfs):
        files = {x['path']: x for x in json.loads((romfs / 'index.json').read_text(encoding='utf-8'))['files']}
        self.path = romfs / 'romfs.bin'
        self.file = self.path.open('rb')
        self.base, total = files['sts.ard']['offset'], files['sts.ard']['size']
        self.file.seek(files['sts.arh']['offset'])
        header = self.file.read(files['sts.arh']['size'])
        self.entries, at = [], 0
        for _, size, _ in struct.iter_unpack('<QII', header[16:]):
            self.entries.append((at, size))
            at = (at + size + 15) & ~15
        if at != total:
            raise ValueError('the game archive has an unexpected size')

    def read(self, entry, offset=0, length=None):
        at, size = entry
        length = size - offset if length is None else length
        if offset < 0 or length < 0 or offset + length > size:
            raise ValueError('archive entry bounds')
        self.file.seek(self.base + at + offset)
        data = self.file.read(length)
        if len(data) != length:
            raise ValueError('short read')
        return data


# ---- scenery

def legacy_materials(data, base):
    """(name, alpha_test, blend_mode, technique types) of each material."""
    offset, count = pair(data, base)
    test_table = u32(data, base + 60)
    rows = []
    for i in range(count):
        at = base + offset + i * 136
        flags = u32(data, at + 4)
        toff, tcount = pair(data, at + 104)
        types = [struct.unpack_from('<H', data, base + toff + k * 12 + 4)[0] for k in range(tcount)]
        rows.append((text(data, base + u32(data, at)), bool(flags & 4) and bool(test_table), data[at + 69], types))
    return rows


def legacy_meshes(data, base, model):
    """(vertex buffer, index buffer, material) of each mesh of one model."""
    offset, count = pair(data, base + 24)
    if model >= count:
        raise ValueError('model index')
    moff, mcount = pair(data, base + offset + model * 68)
    rows = []
    for k in range(mcount):
        at = base + moff + k * 64
        vertex, index = pair(data, at + 8)
        rows.append((vertex, index, u32(data, at + 20)))
    return rows


class Geometry:
    """Positions and indices of one vertex data stream, taken over once each."""

    def __init__(self, data):
        self.data = data

    def positions(self, number):
        at = u32(self.data, 0) + number * 24
        offset, count, stride, attributes, n = struct.unpack_from('<5I', self.data, at)
        relative, found = 0, None
        for k in range(n):
            kind, size = struct.unpack_from('<HH', self.data, attributes + k * 4)
            if kind == 0:
                found = relative
            relative += size
        if found is None:
            raise ValueError('a scenery mesh has no positions')
        rows = np.ndarray((count, 3), dtype='<f4', buffer=self.data, offset=offset + found, strides=(stride, 4))
        out = np.ones((count, 4), dtype='<f4')
        out[:, :3] = rows
        if not np.isfinite(out).all():
            raise ValueError('scenery positions')
        return out

    def indices(self, number):
        offset, count = pair(self.data, u32(self.data, 8) + number * 12)
        return np.frombuffer(self.data, '<u2', count, offset).astype('<u4')


HEADER, GROUP, PROP, MESH = (struct.Struct(s) for s in ('<QII8Q', '<QIIQQ', '<QII', '<QQIIII'))


class Scenery:
    def __init__(self, archive, header, data_entry):
        self.archive, self.header, self.entry = archive, header, data_entry
        self.material_ids, self.vertex_at, self.index_at = {}, {}, {}
        self.meshes, self.vertices, self.indices = [], [], []
        self.vertex_count = self.index_count = 0
        self.streams = {}

    def stream(self, offset):
        wrapper = self.archive.read(self.entry, offset, 48)
        return unwrap(wrapper + self.archive.read(self.entry, offset + 48, struct.unpack_from('<I', wrapper, 12)[0]))

    def geometry(self, kind, number):
        if (kind, number) not in self.streams:
            table = pair(self.header, 204 if kind == 0 else 80)
            if number >= table[0]:
                raise ValueError('vertex data index')
            self.streams[kind, number] = Geometry(self.stream(u32(self.header, table[1] + number * 8)))
        return self.streams[kind, number]

    def visible(self, kind, group, model, materials, buffers):
        """The meshes the original draws itself, with their place in the model and a material number."""
        rows = []
        for ordinal, (vertex, index, material) in enumerate(model):
            name = materials[material][0]
            if name.endswith('_outline') or '_speff_' in name:
                continue
            number = self.material_ids.setdefault((kind, group, material), len(self.material_ids))
            rows.append((ordinal, vertex, index, material, number, buffers))
        return rows

    def add(self, kind, rows, materials):
        chosen = []
        for ordinal, vertex, index, material, number, buffers in rows:
            _, test, blend, types = materials[material]
            cutout = test and blend == 0
            if not cutout and (test or blend or any(types)):
                continue
            key = kind, buffers, vertex
            geometry = None
            if key not in self.vertex_at:
                geometry = self.geometry(kind, buffers)
                data = geometry.positions(vertex)
                self.vertex_at[key] = self.vertex_count, len(data)
                self.vertices.append(data.tobytes())
                self.vertex_count += len(data)
            first_vertex, vertices = self.vertex_at[key]
            key = kind, buffers, index
            if key not in self.index_at:
                data = self.geometry(kind, buffers).indices(index)
                self.index_at[key] = self.index_count, len(data), int(data.max())
                self.indices.append(data.tobytes())
                self.index_count += len(data)
            first_index, indices, largest = self.index_at[key]
            if indices % 3 or largest >= vertices:
                raise ValueError('scenery indices')
            chosen.append(len(self.meshes))
            self.meshes.append((first_vertex, first_index, vertices, indices, number,
                                (ordinal + 1) | (0x80000000 if cutout else 0)))
        return chosen

    def build(self):
        # Material numbers count terrain first, in the order in which the world lists its groups.
        terrain, props = [], []
        count, table = pair(self.header, 24)
        for group in range(count):
            data = self.stream(u32(self.header, table + group * 76 + 52))
            materials = legacy_materials(data, u32(data, 16))
            base = u32(data, 56)
            goff, groups, moff, models = struct.unpack_from('<4I', data, base)
            mapping = struct.unpack_from(f'<{models}H', data, base + moff)
            rows = [self.visible(0, group, legacy_meshes(data, u32(data, 12), m), materials,
                                 u32(data, base + goff + 36 * mapping[m] + 24)) if mapping[m] < groups else []
                    for m in range(models)]
            terrain.append((fnv(data[base:base + 32]), models, rows, materials, group | 0x80000000))
        count, table = pair(self.header, 32)
        for group in range(count):
            data = self.stream(u32(self.header, table + group * 64 + 52))
            materials = legacy_materials(data, u32(data, 16))
            lod = u32(data, 24)
            nprops, poff, _, loff, ninstances, ioff = struct.unpack_from('<6I', data, lod + 4)
            models = [u32(data, lod + loff + (u32(data, lod + poff + i * 8) & 0x0fffffff) * 36 + 32) & 0xffffff
                      for i in range(nprops)]
            placed = {models[struct.unpack_from('<H', data, lod + ioff + i * 108 + 92)[0]] for i in range(ninstances)}
            buffers = u32(data, 40)
            rows = {m: self.visible(1, group, legacy_meshes(data, u32(data, 12), m), materials, u32(data, buffers + m * 4))
                    for m in sorted(set(models))}
            props.append((fnv(data[lod + loff:lod + loff + 32]), ninstances, models, rows, placed, materials, group))
        groups = []
        for mark, instances, models, rows, placed, materials, source in props:
            chosen = {m: self.add(1, rows[m], materials) if m in placed else [] for m in rows}
            groups.append((mark, instances, [chosen[m] for m in models], source))
        for mark, instances, rows, materials, source in terrain:
            groups.append((mark, instances, [self.add(0, r, materials) for r in rows], source))
        return self.pack(groups)

    def pack(self, groups):
        out = bytearray(HEADER.size + GROUP.size * len(groups))
        for number, (mark, count, props, source) in enumerate(groups):
            out.extend(bytes(-len(out) % 8))
            at = len(out)
            out.extend(bytes(PROP.size * len(props)))
            for i, meshes in enumerate(props):
                PROP.pack_into(out, at + i * PROP.size, len(out), len(meshes), 0)
                out.extend(struct.pack(f'<{len(meshes)}I', *meshes))
            GROUP.pack_into(out, HEADER.size + number * GROUP.size, mark, len(props), count, at, source)
        out.extend(bytes(-len(out) % 8))
        meshes = len(out)
        out += b''.join(MESH.pack(*m) for m in self.meshes)
        vertices = len(out)
        out += b''.join(self.vertices)
        indices = len(out)
        out += b''.join(self.indices)
        HEADER.pack_into(out, 0, int.from_bytes(b'XRTPROP1', 'little'), 4, len(groups), len(self.meshes), self.vertex_count,
                         self.index_count, HEADER.size, meshes, vertices, indices, len(out))
        return bytes(out)


# ---- shader programs

def nvsd_variant(data):
    """The named inputs of one compiled variant, as build_rt_material_semantics.py reads them."""
    at = 24
    soff, scount = pair(data, at)
    stages = []
    for i in range(scount):
        _, vertex, fragment, vertex_control, fragment_control = struct.unpack_from('<5I', data, soff + i * 20)
        stages.append(dict(vertex_bytes=vertex, fragment_bytes=fragment, vertex_control_bytes=vertex_control,
                           fragment_control_bytes=fragment_control))
    buffers, _, boff, _ = struct.unpack_from('<HHII', data, 32)
    samplers, _, smoff, _ = struct.unpack_from('<HHII', data, 56)
    uniforms, uoff = struct.unpack_from('<II', data, 88)
    names = [dict(name=text(data, u32(data, uoff + i * 8)), offset=u32(data, uoff + i * 8 + 4)) for i in range(uniforms)]
    uniform_buffers = []
    for i in range(buffers if boff else 0):
        name, n, first, _, handle, visibility, size = struct.unpack_from('<IHHIBBH', data, boff + i * 16)
        if first + n > uniforms:
            raise ValueError('uniform metadata bounds')
        uniform_buffers.append(dict(name=text(data, name), handle=handle, visibility=visibility, bytes=size,
                                    uniforms=names[first:first + n]))
    found = []
    for i in range(samplers if smoff else 0):
        name, _, handle, visibility, _ = struct.unpack_from('<IIBBH', data, smoff + i * 12)
        found.append(dict(name=text(data, name), handle=handle, visibility=visibility))
    return dict(uniform_buffers=uniform_buffers, samplers=found, stages=stages)


def shader_programs(data):
    """Every program of one shader container: (code, control, variants)."""
    if data[:4] == b'OCPS':
        count, offset = pair(data, 8)
        starts = [u32(data, offset + i * 24 + 4) for i in range(count)]
    elif data[:4] == b'HCPS':
        starts = [0]
    else:
        raise ValueError('unknown shader container')
    for start in starts:
        if data[start:start + 4] != b'HCPS':
            raise ValueError('shader container entry')
        table, count, _, _, slct, slct_size, code, code_size, control, control_size = struct.unpack_from('<10I', data, start + 8)
        for i in range(count):
            at = start + slct + u32(data, start + table + i * 8)
            if data[at:at + 4] != b'SLCT':
                raise ValueError('shader selection entry')
            section = data[at:start + slct + slct_size]
            programs, poff = pair(section, 16)
            item, item_size, first, size = struct.unpack_from('<4I', section, 40)
            if first + size > code_size or item + item_size > control_size:
                raise ValueError('shader program bounds')
            variants = []
            for v in range(programs):
                off, length = pair(section, poff + v * 8)
                variants.append(nvsd_variant(section[off:off + length]))
            yield data[start + code + first:start + code + first + size], data[start + control + item:start + control + item + item_size], variants


def model_shader(archive, entry):
    """The shader container of a streamed model file, or None for another kind of file."""
    if entry[1] < 64:
        return None
    head = archive.read(entry, 0, 16)
    if head[:4] != b'DRSM' or u32(head, 4) != 10001:
        return None
    base = u32(head, 12)
    version, _, count, entries, streams, stream_offset, _, shader = struct.unpack('<8I', archive.read(entry, base, 32))
    if version != 4097 or not streams or shader >= count:
        return None
    compressed, decoded, offset = struct.unpack('<III', archive.read(entry, base + stream_offset, 12))
    start, length, _, kind = struct.unpack('<IIHH', archive.read(entry, base + entries + shader * 20, 20)[:12])
    if kind != 1 or start + length > decoded:
        raise ValueError('model shader entry')
    data = unwrap(archive.read(entry, offset, compressed))
    return data[start:start + length]


def classify(data):
    """Records of one shader container: the two classifications of build_rt_material_semantics.py."""
    import build_rt_material_semantics as semantics
    tables = {}, {}
    skipped = 0
    for code, control, variants in shader_programs(data):
        for table, rule in zip(tables, (semantics.fog_ranges, semantics.unlit_resources)):
            skipped += semantics.collect_program(table, code, control, variants, rule)
    return tables, skipped // 2


_archive = None


def _open(romfs):
    global _archive
    _archive = Archive(Path(romfs))


def _model(entry):
    data = model_shader(_archive, entry)
    return None if data is None else (hashlib.sha256(data).digest(), data)


def _classify(data):
    return classify(data)


def programs(archive, scenery, jobs):
    containers = {}
    count, table = pair(scenery.header, 32)
    for group in range(count):
        data = scenery.stream(u32(scenery.header, table + group * 64 + 52))
        shaders = data[u32(data, 68):]
        containers.setdefault(hashlib.sha256(shaders).digest(), shaders)
    models = []
    for entry in archive.entries:   # only a glance at each entry; the streams are read by the workers
        if entry[1] >= 64 and archive.read(entry, 0, 4) == b'DRSM':
            models.append(entry)
    tables, skipped = ({}, {}), 0
    with concurrent.futures.ProcessPoolExecutor(jobs, initializer=_open, initargs=(str(archive.path.parent),)) as pool:
        for found in pool.map(_model, models, chunksize=32):
            if found:
                containers.setdefault(*found)
        for partial, n in pool.map(_classify, containers.values(), chunksize=4):
            skipped += n
            for target, source in zip(tables, partial):
                for key, values in source.items():
                    target.setdefault(key, set()).update(values)
    return dict(fog=tables[0], resources=tables[1], unsupported=skipped, containers=len(containers), models=len(models))


def find_world(archive):
    """The header of the open world map: the largest map header of the archive, and the data entry it describes."""
    best = None
    for number, entry in enumerate(archive.entries):
        if entry[1] < 48:
            continue
        head = archive.read(entry, 0, min(entry[1], 64))
        if head[:4] == b'xbc1':
            if u32(head, 8) < 100000:
                continue
            try:
                data = unwrap(archive.read(entry)) if entry[1] < 4 << 20 else b''
            except (ValueError, KeyError, zlib.error, zstd.ZstdError):
                continue
        elif head[:4] == MAP:
            data = archive.read(entry)
        else:
            continue
        if data[:4] == MAP and u32(data, 4) == 10011 and (best is None or len(data) > len(best)):
            best = data
    if best is None:
        raise ValueError('the open world map was not found')
    count, table = pair(best, 32)
    offsets = [pair(best, table + i * 64 + 52) for i in range(count)]
    for entry in archive.entries:
        if entry[1] <= max(o for o, _ in offsets) + 48:
            continue
        for offset, size in offsets:
            head = archive.read(entry, offset, 12)
            if head[:4] != b'xbc1' or u32(head, 8) != size:
                break
        else:
            return best, entry
    raise ValueError('the open world data was not found')


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--romfs', type=Path, required=True)
    parser.add_argument('--scenery', type=Path)
    parser.add_argument('--programs', type=Path)
    parser.add_argument('--jobs', type=int, default=max(1, min(8, (os.cpu_count() or 2) - 2)))
    args = parser.parse_args()
    archive = Archive(args.romfs)
    scenery = Scenery(archive, *find_world(archive))
    if args.scenery:
        data = scenery.build()
        args.scenery.parent.mkdir(parents=True, exist_ok=True)
        args.scenery.write_bytes(data)
        print(f'scenery: {len(scenery.meshes)} meshes, {len(data)} bytes, SHA-256 {hashlib.sha256(data).hexdigest()}', flush=True)
    if args.programs:
        result = programs(archive, scenery, args.jobs)
        args.programs.parent.mkdir(parents=True, exist_ok=True)
        args.programs.write_bytes(pickle.dumps(result))
        print(f"shader programs: {len(result['fog'])} of {result['containers']} containers", flush=True)


if __name__ == '__main__':
    main()
