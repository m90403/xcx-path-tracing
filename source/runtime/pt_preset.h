#pragma once
#include "pt_options.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A valid v1 record always loads the old hybrid look, even if the current
// selection is a replacement diagnostic. Commas in the UTF-8 name are legal.
static inline int pt_decode_preset(const char *s,PtOptions *out,const char **name) {
    int legacy=!strncmp(s,"v1,",3);
    int v3=!strncmp(s,"v3,",3);
    int v4=!strncmp(s,"v4,",3);
    if (!legacy && !v3 && !v4 && strncmp(s,"v2,",3)) return 0;
    s+=3;
    PtOptions options;
#define PT_DECODE(key,lo,hi,p,b,q) { char *end; long n=strtol(s,&end,10); \
    if (end==s || *end!=',' || n<lo || n>hi) return 0; \
    options.key=(int)n;s=end+1; }
    PT_FIELDS_V1(PT_DECODE)
    if (legacy) {
#define PT_INIT(key,lo,hi,p,b,q) options.key=p;
        PT_FIELDS_V2(PT_INIT)
        options.MODE=0; // v1 predates Full replacement.
#undef PT_INIT
    } else {
        PT_FIELDS_V2(PT_DECODE)
    }
    if (v3 || v4) { PT_FIELDS_V3(PT_DECODE) } else options.WATER=0;
    if (v4) { PT_FIELDS_V4(PT_DECODE) } else options.ROLLOFF=0;
#undef PT_DECODE
    if (!*s) return 0;
    *out=options;
    *name=s;
    return 1;
}

static inline int pt_encode_preset(char *dst,size_t capacity,const PtOptions *options,const char *name,int slot) {
    if (capacity<4) return 0;
    memcpy(dst,"v4,",3);
    size_t pos=3;
#define PT_ENCODE(key,lo,hi,p,b,q) { int n=snprintf(dst+pos,capacity-pos,"%d,",options->key); \
    if (n<0 || (size_t)n>=capacity-pos) return 0; \
    pos+=(size_t)n; }
    PT_FIELDS(PT_ENCODE)
#undef PT_ENCODE
    int n=snprintf(dst+pos,capacity-pos,"%.96s",name);
    if (n<0 || (size_t)n>=capacity-pos) return 0;
    for (char *t=dst+pos;*t;t++) if (*t=='\r'||*t=='\n'||*t=='#'||*t==';') *t=' ';
    if (strspn(dst+pos," \t")==strlen(dst+pos))
        n=snprintf(dst+pos,capacity-pos,"Slot %d",slot+1);
    return n>0 && (size_t)n<capacity-pos;
}
