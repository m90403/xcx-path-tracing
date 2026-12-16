"""Build xcx_rt_link.dll, the SPIR-V linker the path tracer loads, with the setup's clang and ninja.

deps/spirv-tools holds the needed files of SPIRV-Tools and SPIRV-Headers (versions in deps/spirv-tools/README.md)."""
import argparse
import os
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from build_game import cmd_arg, cmd_path, ninja_path  # noqa: E402


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--out', type=Path, required=True)
    ap.add_argument('--toolchain', type=Path, required=True)
    ap.add_argument('--ninja', type=Path, required=True)
    ap.add_argument('--cpu', default='x86-64-v2')
    args = ap.parse_args()
    out, deps = args.out.resolve(), ROOT / 'deps/spirv-tools'
    tools = deps / 'SPIRV-Tools'
    include = ' '.join(f'-I {cmd_path(p)}' for p in (tools, tools / 'include', deps / 'generated',
                                                     deps / 'SPIRV-Headers/include'))
    flags = f'-O3 -DNDEBUG -march={args.cpu} {include} -w'
    clang = cmd_arg((args.toolchain.resolve() / 'bin/clang++.exe').as_posix())
    lines = ['ninja_required_version = 1.10', f'builddir = {ninja_path(out)}', '', 'rule cxx',
             f'  command = {clang} {flags} $extra -MD -MF $out.d -c $in -o $out', '  deps = gcc', '  depfile = $out.d',
             '  description = CXX $in', '', 'rule link',
             f'  command = {clang} -O3 -shared -s -static @$out.rsp -o $out', '  rspfile = $out.rsp',
             '  rspfile_content = $in_newline', '  description = LINK $out', '']
    objects = []
    # rt-linker/ has its own version of that pass (INDEXED-LINKER.md)
    sources = [p for p in sorted((tools / 'source').rglob('*.cpp')) if p.name != 'remove_duplicates_pass.cpp']
    for src in sources + sorted((ROOT / 'tools/rt-linker').glob('*.cpp')):
        library = src.is_relative_to(tools)
        obj = out / 'obj' / (src.relative_to(tools) if library else Path(src.name)).with_suffix('.o')
        extra = '-std=c++17 -DSPIRV_COLOR_TERMINAL -DSPIRV_WINDOWS -fno-exceptions -ftemplate-depth=1024' if library else '-std=gnu++17'
        lines += [f'build {ninja_path(obj)}: cxx {ninja_path(src)}', f'  extra = {extra}']
        objects.append(ninja_path(obj))
    target = out / 'xcx_rt_link.dll'
    lines += ['', f'build {ninja_path(target)}: link ' + ' '.join(objects), f'default {ninja_path(target)}', '']
    out.mkdir(parents=True, exist_ok=True)
    (out / 'build.ninja').write_text('\n'.join(lines), encoding='utf-8', newline='\n')
    env = dict(os.environ, PATH=str(args.toolchain.resolve() / 'bin') + os.pathsep + os.environ.get('PATH', ''))
    sys.exit(subprocess.run([str(args.ninja.resolve()), '-f', str(out / 'build.ninja')], cwd=ROOT, env=env).returncode)


if __name__ == '__main__':
    main()
