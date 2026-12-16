/***************************************************************************
 # Copyright (c) 2015-23, NVIDIA CORPORATION. All rights reserved.
 #
 # Redistribution and use in source and binary forms, with or without
 # modification, are permitted provided that the following conditions
 # are met:
 #  * Redistributions of source code must retain the above copyright
 #    notice, this list of conditions and the following disclaimer.
 #  * Redistributions in binary form must reproduce the above copyright
 #    notice, this list of conditions and the following disclaimer in the
 #    documentation and/or other materials provided with the distribution.
 #  * Neither the name of NVIDIA CORPORATION nor the names of its
 #    contributors may be used to endorse or promote products derived
 #    from this software without specific prior written permission.
 #
 # THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS "AS IS" AND ANY
 # EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 # IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 # PURPOSE ARE DISCLAIMED.  IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 # CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 # EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 # PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
 # PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY
 # OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 # (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 # OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 **************************************************************************/
// Adapted from Falcor PrefixSum.cs.slang groupScan (Blelloch scan).
// One element per lane, 64 lanes; block-total propagation is the caller's job.
shared uint rtScanWords[64];
uint rtExclusive64(uint value,out uint total) {
    uint lane=gl_LocalInvocationIndex;
    rtScanWords[lane]=value;
    uint offset=1u;
    for(uint count=32u;count>0u;count>>=1u) {
        barrier();
        if(lane<count) {
            uint a=offset*(2u*lane+1u)-1u,b=a+offset;
            rtScanWords[b]+=rtScanWords[a];
        }
        offset*=2u;
    }
    barrier();
    total=rtScanWords[63];
    barrier();
    if(lane==0u)rtScanWords[63]=0u;
    for(uint count=1u;count<=32u;count*=2u) {
        offset>>=1u;
        barrier();
        if(lane<count) {
            uint a=offset*(2u*lane+1u)-1u,b=a+offset,temp=rtScanWords[a];
            rtScanWords[a]=rtScanWords[b];rtScanWords[b]+=temp;
        }
    }
    barrier();
    uint result=rtScanWords[lane];
    barrier();
    return result;
}