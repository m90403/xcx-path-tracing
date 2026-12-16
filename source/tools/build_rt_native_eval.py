"""Generate private, memory-isolated versions of original material bind routines.

Input is the existing installation's generated source. No game instructions or
data are stored in this tool. Output must remain in the private generated tree.
"""
import argparse
import json
import re
from pathlib import Path
from check_content import GENERATED_MARKER

DEFINITION = re.compile(r'^void f_([0-9a-f]+)\(Cpu \*c\) \{', re.M)
CALL = re.compile(r'f_([0-9a-f]+)\(c\)')
BASE = 0x7000000000

# Audit every remaining helper, not just names that resemble memory accesses.
# SIMD structure helpers are redirected in rt_native_eval.c; arithmetic below
# touches only the private Cpu or local values. A newly generated helper must
# be reviewed before it can enter this evaluator.
PRIVATE_CALLS = set('''
FN_ENTER FP_SETS FP_SETD LD8 LD16 LD32 LD64 LD128 ST8 ST16 ST32 ST64 ST128
ROR32 ROR64 SV_FOP_S SV_FOP_D VREG VS32 VS64 VSF32 VSF64 VW SHUF
VQ vcmp_s vneg_s vrsqrte_s vsplat_s
cmp_s cmp_d fadd32 fadd64 fc_add32 fc_add64 fc_logic32 fc_logic64 fc_nz
fc_sub32 fc_sub64 flogic32 flogic64 fnz_add32 fnz_logic32 fnz_nz fnz_sub32
fnz_sub64 fp_fma_s fp_fma_d fp_op_s fp_op_d fromint_s fromint_d fsub32 fsub64
if switch sizeof lda8 lda16 lda32 lda64 nz_sub32 nz_sub64
ldx32 stx32
rt_native_eval_dispatch rt_native_eval_observe rt_udf rt_brk
sl_sts sl_lds sl_ldr sl_ldm sl_stm stl8 stl16 stl32 stl64
toint_s toint_d udiv32 udiv64 sdiv32 sdiv64
'''.split())

def generate(directory):
    directory = Path(directory)
    index = {}
    for path in sorted((directory / 'main').glob('main_[0-9]*.c')):
        text = path.read_text()
        starts = list(DEFINITION.finditer(text))
        for i, match in enumerate(starts):
            index[int(match[1], 16)] = (path, match.start(), starts[i+1].start() if i+1<len(starts) else len(text))
    # Original material, vertex/index and shader-dispatch regions. Seeding the
    # callback region includes targets reached through the original tables.
    seeds = {BASE+0x98f1c0, BASE+0x960b80, BASE+0x9623ec, BASE+0x9624b4,
             BASE+0x9bd230, BASE+0xa015f0, BASE+0x99f810, BASE+0x98e854, BASE+0x9910b0,
             BASE+0x9f481c, BASE+0x9f483c, BASE+0x98e778, BASE+0x98e880, BASE+0x98e9ec,
             BASE+0x991500}
    seeds.update(a for a in index if BASE+0x9bd7a0<=a<BASE+0x9bfc00 or BASE+0xa0dd80<=a<BASE+0xa10000)
    pending = list(seeds)
    files, bodies, rejected, external = {}, {}, {}, set()
    while pending:
        address = pending.pop()
        if address in bodies or address in rejected:
            continue
        if address not in index:
            external.add(address)
            continue
        path, first, end = index[address]
        if path not in files:
            files[path] = path.read_text()
        body = files[path][first:end]
        # These helpers access host memory internally instead of through LD/ST.
        # The evaluator must not accidentally let an original write escape.
        unsafe = re.findall(r'\b(?:ldxp?\d+|stxp?\d+|cas\w*|swp\w*|(?:__)?atomic\w*|simd_ld\w*|simd_st\w*|sl_(?!(?:sts|lds|ldr|ldm|stm)\b)\w+|memcpy|memset|memmove|rt_svc|rt_spin_gate)\s*\(', body)
        # Only the reviewed allocator mutex's uncontended path is admitted.
        # Its 32-bit exclusive helpers use private pages, and dispatch rejects
        # a captured held lock before the original can enter a wait loop.
        if address == BASE + 0x94e360:
            unsafe = [name for name in unsafe if name.strip() not in ('ldx32(', 'stx32(')]
        if unsafe:
            rejected[address] = sorted(set(x.strip() for x in unsafe))
            continue
        links = {int(x, 16) for x in CALL.findall(body)}
        for target in links:
            if BASE+0x940000<=target<BASE+0xa12000 or BASE+0x1732000<=target<BASE+0x1734000:
                pending.append(target)
            else:
                external.add(target)
        body = DEFINITION.sub(lambda m: f'static void isolated_{m[1]}(Cpu *c) {{', body, count=1)
        body = CALL.sub(lambda m: f'rt_native_eval_dispatch(c,0x{m[1]}ull)', body)
        body = body.replace('rt_dispatch(c)', 'rt_native_eval_dispatch(c,c->pc)')
        body = body.replace('__attribute__((musttail)) ', '')
        # These are our live-registry observers, not original instructions.
        # Private evaluation may never publish into a live native registry.
        body = re.sub(r'rt_native_buffer_begin\(c,\s*([12])\);', r'rt_native_eval_observe(c,\1);', body)
        body = re.sub(r'rt_native_buffer_end\(\);', 'rt_native_eval_observe(c,0);', body)
        body = re.sub(r'rt_native_buffer_invalidate\([^;]*\);', '(void)0;', body)
        body = re.sub(r'rt_native_draw_(?:object|end)\([^;]*\);', '(void)0;', body)
        # Strip comments so descriptive prose cannot become a spurious call.
        code = re.sub(r'/\*.*?\*/|//[^\n]*', '', body, flags=re.S)
        helpers = set(re.findall(r'\b([A-Za-z_]\w*)\s*\(', code))
        helpers.discard(f'isolated_{address:x}')
        unknown = helpers - PRIVATE_CALLS
        if unknown:
            rejected[address] = sorted('unreviewed helper: ' + name for name in unknown)
            continue
        bodies[address] = body
    lines = [f'// {GENERATED_MARKER}: isolated native material binding routines. Do not commit.', '#pragma once']
    lines.extend(bodies[a] for a in sorted(bodies))
    lines.append('static const struct { uint64_t address;GuestFn function; } isolated_functions[] = {')
    lines.extend(f'    {{0x{a:x}ull,isolated_{a:x}}},' for a in sorted(bodies))
    lines.append('};')
    output=directory/'rt_native_eval_generated.h'
    content='\n'.join(lines)+'\n'
    if not output.exists() or output.read_text()!=content:
        output.write_text(content)
    report={'functions':len(bodies),'bytes':len(content),'rejected':{hex(a):v for a,v in sorted(rejected.items())},'external':[hex(a) for a in sorted(external)]}
    (directory/'rt_native_eval_report.json').write_text(json.dumps(report,indent=2)+'\n')
    print(f'isolated native bindings: {len(bodies)} functions, {len(rejected)} unsafe helpers excluded, {len(external)} external boundaries')
    return report

if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--gen',type=Path,required=True)
    generate(parser.parse_args().gen)
