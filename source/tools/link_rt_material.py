"""Link an original material library with our quad-uniform traversal kernel.

Inputs and outputs may contain game shaders: keep them in ignored build paths.
No game content is embedded in source headers.
"""
import argparse
import pathlib
import struct
import subprocess


def instructions(words):
    at = 5
    while at < len(words):
        length = words[at] >> 16
        if not length or at + length > len(words):
            raise ValueError('Invalid SPIR-V instruction')
        yield words[at:at+length]
        at += length


def text(words):
    return struct.pack('<'+'I'*len(words), *words).split(b'\0', 1)[0].decode()


def linkage(identifier, name):
    data = name.encode()+b'\0'
    data += b'\0'*(-len(data) % 4)
    args = [identifier, 41, *struct.unpack('<'+'I'*(len(data)//4), data), 1]
    return [((len(args)+1)<<16)|71, *args]


def import_kernel(data, native_vertex=False, resource_table=False, material_bank=False):
    words = list(struct.unpack('<'+'I'*(len(data)//4), data))
    ops = list(instructions(words))
    names = {op[1]: text(op[2:]) for op in ops if op[0]&65535 == 5}
    symbols = {}
    for identifier, name in names.items():
        if name.startswith('rt_evaluate('): symbols[identifier] = 'rt_evaluate'
        if name in ('inputs', 'outputs'): symbols[identifier] = 'rt_'+name
        if name in ('rt_group', 'rt_local'): symbols[identifier] = name
        if resource_table and name == 'rt_resource_index': symbols[identifier] = name
        if material_bank and name == 'rt_program': symbols[identifier] = name
        if native_vertex and name.startswith('rt_evaluate_vertex('): symbols[identifier] = 'rt_evaluate_vertex'
        if native_vertex and name in ('rt_vertex_inputs', 'rt_vertex_outputs'): symbols[identifier] = name
    expected = {'rt_evaluate', 'rt_inputs', 'rt_outputs', 'rt_group', 'rt_local'}
    if native_vertex: expected |= {'rt_evaluate_vertex', 'rt_vertex_inputs', 'rt_vertex_outputs'}
    if resource_table: expected.add('rt_resource_index')
    if material_bank: expected.add('rt_program')
    if set(symbols.values()) != expected:
        raise ValueError(f'Missing linkage symbols: {symbols}')
    result = words[:5]+[(2<<16)|17, 5]
    decorated = False
    skip_body = False
    for op in ops:
        code = op[0]&65535
        if not decorated and 19 <= code <= 39:
            for identifier, name in symbols.items(): result += linkage(identifier, name)
            decorated = True
        if code == 54 and op[2] in symbols and symbols[op[2]] in ('rt_evaluate', 'rt_evaluate_vertex'):
            result += op
            skip_body = True
            continue
        if skip_body:
            if code == 56:
                result += op
                skip_body = False
            continue
        result += op
    return struct.pack('<'+'I'*len(result), *result)


def transfer_float_controls(kernel, material):
    """Move original execution controls onto the traversal compute entry point."""
    def unpack(data): return list(struct.unpack('<'+'I'*(len(data)//4), data))
    def pack(words): return struct.pack('<'+'I'*len(words), *words)
    kw, mw = unpack(kernel), unpack(material)
    kop = list(instructions(kw))
    entry = next(op[2] for op in kop if op[0]&65535 == 15)
    modes, library = [], mw[:5]
    for op in instructions(mw):
        if op[0]&65535 == 16 and len(op) == 4 and 4459 <= op[2] <= 4463:
            modes += [op[0], entry, *op[2:]]
        else:
            library += op
    compute = kw[:5]
    transferred = False
    for op in kop:
        if not transferred and op[0]&65535 not in (17, 10, 11, 14, 15, 16, 331):
            compute += modes
            transferred = True
        compute += op
    return pack(compute), pack(library)


def main():
    p = argparse.ArgumentParser()
    p.add_argument('--kernel', type=pathlib.Path, required=True)
    p.add_argument('--material', type=pathlib.Path, required=True)
    p.add_argument('--out', type=pathlib.Path, required=True)
    p.add_argument('--spirv-link', required=True)
    p.add_argument('--spirv-val', required=True)
    args = p.parse_args()
    imported = args.out.with_suffix('.import.spv')
    library = args.out.with_suffix('.library.spv')
    compute, material = transfer_float_controls(import_kernel(args.kernel.read_bytes()), args.material.read_bytes())
    imported.write_bytes(compute)
    library.write_bytes(material)
    subprocess.run([args.spirv_link, '--target-env', 'vulkan1.3', '--use-highest-version', str(imported), str(library), '-o', str(args.out)], check=True)
    subprocess.run([args.spirv_val, '--target-env', 'vulkan1.3', str(args.out)], check=True)


if __name__ == '__main__': main()
