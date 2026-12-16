"""Link exact native functions into one GPU-selected material evaluator.

Inputs are translated native libraries, not replacement material models. Keep
game-derived inputs and outputs in ignored build directories. This initial
offline path is a correctness/performance gate before runtime integration.
"""
import argparse
import ctypes as C
from pathlib import Path
import struct
import subprocess
from link_rt_material import instructions, text, import_kernel


def unpack(data):
    return list(struct.unpack('<%dI' % (len(data)//4), data))


def pack(words):
    return struct.pack('<%dI' % len(words), *words)


def instruction(op, *args):
    return [((len(args)+1)<<16)|op, *args]


def decoration(identifier, name, imported=False):
    data=name.encode()+b'\0'
    data+=b'\0'*(-len(data)%4)
    return instruction(71, identifier, 41, *unpack(data), int(imported))


def namespace_library(data, index, canonical, vertex=False):
    """Only functions are unique; peer scratch and selectors resolve once."""
    words=unpack(data); result=words[:5]; exports=set(); modes=set()
    function='rt_evaluate_vertex' if vertex else 'rt_evaluate'
    shared={'rt_group','rt_local','rt_inputs','rt_outputs','rt_resource_index',
            'rt_vertex_inputs','rt_vertex_outputs'}
    for op in instructions(words):
        code=op[0]&65535
        if code==16 and len(op)==4 and 4459<=op[2]<=4463:
            modes.add(tuple(op[2:])); continue
        if code==71 and len(op)>=5 and op[2]==41:
            name=text(op[3:-1]); imported=op[-1]!=0
            if name==function and not imported:
                result+=decoration(op[1],function+'_'+str(index)); exports.add(name); continue
            if name in shared and not imported:
                result+=decoration(op[1],name,name in canonical)
                canonical.add(name); exports.add(name); continue
            if not imported:
                raise ValueError('Unexpected native export '+name)
        result+=op
    if function not in exports: raise ValueError('Missing native function '+function)
    return pack(result),modes


def dispatcher(count, vertex=False):
    """Build a small SPIR-V linkage library; no compiler needed at runtime.

    rt_program is private per invocation and quad-uniform at native calls. All
    native workgroup barriers are in the caller, outside this divergent switch.
    The default path does not execute an unrelated material.
    """
    if count<1 or count>32760: raise ValueError('Invalid SPIR-V switch size')
    # void=1, uint=2, ptr=3, function type=4, selector=5, entry=6;
    # imported functions, blocks and call results occupy distinct IDs.
    funcs=list(range(7,7+count)); start=7+count; value=start+1; end=start+2
    labels=list(range(start+3,start+3+count)); calls=list(range(start+3+count,start+3+2*count))
    result=[0x07230203,0x00010600,0,start+3+2*count,0]
    for cap in (1,5,5347):result+=instruction(17,cap)
    result+=instruction(14,5348,1)
    name='rt_evaluate_vertex' if vertex else 'rt_evaluate'
    result+=decoration(5,'rt_program',vertex)+decoration(6,name)
    for i,fn in enumerate(funcs):result+=decoration(fn,name+'_'+str(i),True)
    result+=instruction(19,1)+instruction(21,2,32,0)+instruction(32,3,6,2)+instruction(33,4,1)
    result+=instruction(59,3,5,6)
    for fn in funcs:result+=instruction(54,1,fn,0,4)+instruction(56)
    result+=instruction(54,1,6,0,4)+instruction(248,start)+instruction(61,2,value,5)
    result+=instruction(247,end,0)+instruction(251,value,end,*[x for pair in enumerate(labels) for x in pair])
    for label,call,fn in zip(labels,calls,funcs):
        result+=instruction(248,label)+instruction(57,1,call,fn)+instruction(249,end)
    result+=instruction(248,end)+instruction(253)+instruction(56)
    return pack(result)


def prepare(kernel, fragments, vertices=None):
    if not fragments or (vertices is not None and len(vertices)!=len(fragments)):
        raise ValueError('Every program requires a fragment and matching vertex library')
    kernel=import_kernel(kernel,vertices is not None,True,True)
    canonical=set(); modules=[]; controls=None
    for vertex,libraries in ((False,fragments),(True,vertices or [])):
        for index,data in enumerate(libraries):
            data,modes=namespace_library(data,index,canonical,vertex)
            if controls is None:controls=modes
            if modes!=controls:raise ValueError('Native floating-point controls differ; separate compatible banks required')
            modules.append(data)
    kw=unpack(kernel); entry=next(op[2] for op in instructions(kw) if op[0]&65535==15)
    compute=kw[:5]; inserted=False
    for op in instructions(kw):
        if not inserted and op[0]&65535 not in (17,10,11,14,15,16,331):
            for mode,width in sorted(controls):compute+=instruction(16,entry,mode,width)
            inserted=True
        compute+=op
    modules=[pack(compute),dispatcher(len(fragments)),*modules]
    if vertices is not None:modules.append(dispatcher(len(vertices),True))
    return modules


def link(kernel, fragments, out, vertices=None, optimize=True):
    out=Path(out);out.parent.mkdir(parents=True,exist_ok=True)
    paths=[]
    for i,data in enumerate(prepare(kernel,fragments,vertices)):
        path=out.with_name(out.stem+'.module'+str(i)+'.spv');path.write_bytes(data);paths.append(path)
    binary='C:/msys64/ucrt64/bin/'
    subprocess.run([binary+'spirv-link.exe','--target-env','vulkan1.3','--use-highest-version',*map(str,paths),'-o',str(out)],check=True,timeout=120)
    subprocess.run([binary+'spirv-val.exe','--target-env','vulkan1.3',str(out)],check=True,timeout=30)
    if optimize:
        subprocess.run([binary+'spirv-opt.exe','--target-env=vulkan1.3','-O',str(out),'-o',str(out)],check=True,timeout=120)
        subprocess.run([binary+'spirv-val.exe','--target-env','vulkan1.3',str(out)],check=True,timeout=30)
    return out


def link_native(kernel,fragments,masks,dll,vertices=None):
    """Exercise the production DLL's in-process specialization and bank linker."""
    if len(masks)!=len(fragments) or (vertices is not None and len(vertices)!=len(fragments)):
        raise ValueError('Mismatched native bank arrays')
    library=C.CDLL(str(dll))
    function=library.xcx_rt_link_bank
    function.restype=C.c_void_p
    function.argtypes=[C.c_void_p,C.c_size_t,C.c_void_p,C.c_void_p,C.c_void_p,C.c_void_p,C.c_void_p,C.c_uint32,C.c_void_p,C.c_void_p,C.c_size_t]
    library.xcx_rt_link_free.argtypes=[C.c_void_p]
    buffers=[C.create_string_buffer(data) for data in fragments]
    pointers=(C.c_void_p*len(buffers))(*[C.addressof(b) for b in buffers])
    lengths=(C.c_size_t*len(buffers))(*[len(data)//4 for data in fragments])
    vb=[C.create_string_buffer(data) if data is not None else None for data in vertices] if vertices is not None else []
    vp=(C.c_void_p*len(vb))(*[C.addressof(b) if b is not None else None for b in vb]) if vb else None
    vl=(C.c_size_t*len(vb))(*[len(data)//4 if data is not None else 0 for data in vertices]) if vb else None
    mask=(C.c_uint32*len(masks))(*masks);count=C.c_size_t();error=C.create_string_buffer(2048)
    kernel=import_kernel(kernel,vertices is not None,True,True)
    ptr=function(C.create_string_buffer(kernel),len(kernel)//4,pointers,lengths,vp,vl,mask,len(masks),C.byref(count),error,len(error))
    if not ptr:raise RuntimeError(error.value.decode(errors='replace'))
    try:return C.string_at(ptr,count.value*4)
    finally:library.xcx_rt_link_free(ptr)


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--kernel',type=Path,required=True)
    parser.add_argument('--fragment',type=Path,action='append',required=True)
    parser.add_argument('--vertex',type=Path,action='append')
    parser.add_argument('--out',type=Path,required=True)
    args=parser.parse_args()
    link(args.kernel.read_bytes(),[p.read_bytes() for p in args.fragment],args.out,
         [p.read_bytes() for p in args.vertex] if args.vertex else None)
