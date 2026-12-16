"""Index original named material inputs without embedding game data in source.

The generated header belongs only in the installation's ignored generated tree.
Program identities include stage, code and embedded constants, but not a Vulkan
translator version or the device-specific translation answers.
"""
import argparse
import hashlib
import json
import os
import pickle
import re
from pathlib import Path
import struct
from check_content import GENERATED_MARKER


def identity(stage, code, constants):
    return hashlib.sha256(struct.pack('<III', stage, len(code), len(constants)) + code + constants).hexdigest()


def unique_bindings(records):
    slots = {}
    for record in records:
        # XCX's uniform visibility byte is not the xc3_lib stage enum: U_FOG
        # marked Fragment is read by native vertex c5. Keep only an unambiguous
        # name/layout for a handle; actual stage use comes from SPIR-V reflection.
        signature = {k: v for k, v in record.items() if k != 'visibility'}
        slots.setdefault(record['handle'], {})[json.dumps(signature, sort_keys=True)] = record
    return [next(iter(values.values())) for values in slots.values() if len(values) == 1]


def fog_ranges(variant, stage):
    result = []
    for buffer in unique_bindings(variant.get('uniform_buffers', [])):
        uniforms = sorted(buffer['uniforms'], key=lambda u: u['offset'])
        size = buffer['bytes']
        for i, uniform in enumerate(uniforms):
            start = uniform['offset']
            end = uniforms[i+1]['offset'] if i+1 < len(uniforms) else size
            if not 0 <= start < end <= size:
                raise ValueError('invalid original uniform range')
            if buffer['name'] != 'U_FOG' and not uniform['name'].startswith('gFog'):
                continue
            # Native NVSD handles index material bindings after reserved banks
            # c0/c1/c2. Do not reuse a translated descriptor binding number.
            result.append((buffer['handle'] + 3, start, end))
    return tuple(sorted(set(result)))


def unlit_resources(variant, stage):
    # c1 is the program's embedded constant data, never camera/light state.
    result = [(0, 1, 0, 0xffffffff)]
    for buffer in unique_bindings(variant.get('uniform_buffers', [])):
        if buffer['name'] == 'U_Mate':
            result.append((0, buffer['handle'] + 3, 0, buffer['bytes']))
            for uniform in buffer.get('uniforms', []):
                if uniform['name'] == 'gMatSpec' and uniform['offset'] + 16 <= buffer['bytes']:
                    result.append((5, buffer['handle'] + 3, uniform['offset'] + 12, uniform['offset'] + 16))
        elif buffer['name'] == 'U_Static':
            for uniform in buffer.get('uniforms', []):
                if uniform['name'] == 'gCDep' and uniform['offset'] + 16 <= buffer['bytes']:
                    # Native forward shaders use only this component as the
                    # colour exponent. The adjacent depth/camera values are
                    # deliberately not material-only resources.
                    result.append((0, buffer['handle'] + 3, uniform['offset'] + 12, uniform['offset'] + 16))
                elif uniform['name'] == 'gLgtPreDir[0]' and uniform['offset'] + 32 <= buffer['bytes']:
                    result.append((4, buffer['handle'] + 3, uniform['offset'], uniform['offset'] + 32))
                elif uniform['name'] == 'gmProj' and uniform['offset'] + 64 <= buffer['bytes']:
                    result.append((6, buffer['handle'] + 3, uniform['offset'], uniform['offset'] + 64))
    for sampler in unique_bindings(variant.get('samplers', [])):
        if re.fullmatch(r's[0-9]+', sampler['name']):
            result.append((1, sampler['handle'], 0, 0))
        elif sampler['name'] == 'texShadow':
            result.append((2, sampler['handle'], 0, 0))
        elif sampler['name'] == 'texLgt':
            result.append((3, sampler['handle'], 0, 0))
    return tuple(sorted(set(result)))


def common_resources(values):
    common = None
    for resources in values:
        if common is None:
            common = resources
            continue
        overlap = set()
        for kind, slot, start, end in common:
            for other_kind, other_slot, other_start, other_end in resources:
                if (kind, slot) != (other_kind, other_slot):
                    continue
                if kind >= 4 and (start, end) != (other_start, other_end):
                    continue
                begin, finish = max(start, other_start), min(end, other_end)
                if kind or begin < finish:
                    overlap.add((kind, slot, begin, finish))
        common = tuple(sorted(overlap))
    return common or ()


def collect_program(records, code, control, variants, classify):
    """Adds the native programs of one shader selection; returns how many alternate programs were left out."""
    unsupported = off = co = 0
    for variant in variants:
        # Each SPCO section carries one layout; the final descriptor
        # describes this section (the first describes an alternate).
        layout = variant['stages'][-1]
        for name, stage, native in [('vertex', 0, 0), ('fragment', 4, 1)]:
            n, nc = layout[name + '_bytes'], layout[name + '_control_bytes']
            binary, ctl = code[off:off+n], control[co:co+nc]
            off += n; co += nc
            if len(binary) != n or len(ctl) != nc:
                raise ValueError('program section bounds')
            if not n:
                continue
            if len(ctl) < 0x718 or ctl[:4] != bytes.fromhex('34127698'):
                unsupported += 1
                continue
            constants, length = struct.unpack_from('<II', ctl, 0x700)
            if not 0x80 <= length <= n or not 0 <= constants <= length or struct.unpack_from('<I', ctl, 0x714)[0] != native:
                raise ValueError('native program layout')
            binary = binary[:length]
            records.setdefault(identity(stage, binary, binary[constants:]), set()).add(classify(variant, stage))
    if off != len(code) or co != len(control):
        raise ValueError('unaccounted program data')
    return unsupported


def collect_records(folder, classify=fog_ranges):
    if folder.suffix == '.pkl':   # made from the player's own game by rt_game_tables.py
        made = pickle.loads(folder.read_bytes())
        return made['resources' if classify is unlit_resources else 'fog'], made['unsupported']
    records = {}
    unsupported = 0
    for group in json.loads((folder / 'manifest.json').read_text()):
        for program in group['programs']:
            code = (folder / (program['key'] + '.xv4')).read_bytes()
            control = (folder / (program['key'] + '.control')).read_bytes()
            unsupported += collect_program(records, code, control, program['variants'], classify)
    return records, unsupported


def collect(folder, classify=fog_ranges):
    # Merge evidence before resolving conflicts, including across model/map
    # families. Choosing one table first would silently accept ambiguity.
    folders = folder if isinstance(folder, (list, tuple)) else [folder]
    records, unsupported = {}, 0
    for item in folders:
        partial, skipped = collect_records(Path(item), classify)
        unsupported += skipped
        for key, ranges in partial.items():
            records.setdefault(key, set()).update(ranges)
    # A binary reused with conflicting metadata cannot establish semantics.
    safe = ({key: common_resources(values) for key, values in records.items()}
            if classify is unlit_resources else
            {key: next(iter(values)) for key, values in records.items() if len(values) == 1})
    report = {'programs': len(records), 'conflicts': sum(len(v) != 1 for v in records.values()),
              'fog_programs': sum(bool(v) for v in safe.values()), 'unsupported_alternate_programs': unsupported}
    return safe, report


def generate(folder, output):
    folders = folder.split(os.pathsep) if isinstance(folder, str) else folder
    entries, report = collect(folders) if folder else ({}, {'programs': 0, 'fog_programs': 0})
    rows, ranges = [], []
    for key, spans in sorted(entries.items()):
        if not spans:
            continue
        rows.append((key, len(ranges), len(spans)))
        ranges.extend(spans)
    lines = ['// ' + GENERATED_MARKER, '// Private original-program metadata; never commit.',
             'static const RtMaterialFogRange rt_native_fog_ranges[] = {']
    lines += ['    {%d,%d,%d},' % item for item in ranges] or ['    {0,0,0},']
    lines += ['};', 'static const RtMaterialFogProgram rt_native_fog_programs[] = {']
    lines += ['    {{%s},%d,%d},' % (','.join('0x'+key[i:i+2] for i in range(0,64,2)), first, count)
              for key, first, count in rows] or ['    {{0},0,0},']
    lines += ['};', 'static const size_t rt_native_fog_program_count = %d;' % len(rows)]
    resources, resource_report = collect(folders, unlit_resources) if folder else ({}, {'conflicts': 0})
    rows, ranges = [], []
    for key, spans in sorted(resources.items()):
        rows.append((key, len(ranges), len(spans)))
        ranges.extend(spans)
    lines += ['static const RtMaterialAllowedResource rt_native_unlit_resources[] = {']
    lines += ['    {%d,%d,%d,%d},' % item for item in ranges] or ['    {0,0,0,0},']
    lines += ['};', 'static const RtMaterialFogProgram rt_native_unlit_programs[] = {']
    lines += ['    {{%s},%d,%d},' % (','.join('0x'+key[i:i+2] for i in range(0,64,2)), first, count)
              for key, first, count in rows] or ['    {{0},0,0},']
    lines += ['};', 'static const size_t rt_native_unlit_program_count = %d;' % len(rows)]
    report.update(material_resource_programs=len(rows), material_resource_conflicts=resource_report['conflicts'])
    output = Path(output); output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text('\n'.join(lines) + '\n')
    output.with_suffix('.json').write_text(json.dumps(report, indent=2) + '\n')
    return report


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--metadata', help='Metadata folders separated by the platform path separator')
    parser.add_argument('--out', required=True, type=Path)
    args = parser.parse_args()
    print(json.dumps(generate(args.metadata, args.out)))
