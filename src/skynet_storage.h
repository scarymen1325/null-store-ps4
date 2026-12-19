#ifndef SKYNET_STORAGE_H
#define SKYNET_STORAGE_H
#include <stdint.h>
#include <stddef.h>
#include <string.h>

enum { SKYNET_STATFS_LEN=472, SKYNET_STATFS_PREFIX=56 };
typedef struct {
    uint32_t version,type;
    uint64_t unit,iosize,blocks,bfree;
    int64_t bavail;
    uint64_t available,total;
} skynet_storage_info;

// PS4 11.00 observed little-endian FreeBSD 9 native prefix; memcpy avoids unaligned loads.
static inline int skynet_storage_decode(const unsigned char *raw,size_t capacity,size_t extent,skynet_storage_info *out){
    if(!raw||!out||capacity<SKYNET_STATFS_LEN||extent<SKYNET_STATFS_PREFIX||extent>SKYNET_STATFS_LEN)return -1;
    skynet_storage_info v={0};
    memcpy(&v.version,raw,4);memcpy(&v.type,raw+4,4);
    memcpy(&v.unit,raw+16,8);memcpy(&v.iosize,raw+24,8);
    memcpy(&v.blocks,raw+32,8);memcpy(&v.bfree,raw+40,8);memcpy(&v.bavail,raw+48,8);
    if(v.version!=UINT32_C(0x20030518)||v.unit<512||v.unit>1048576||(v.unit&(v.unit-1))||
       !v.blocks||v.bfree>v.blocks||v.bavail<0||(uint64_t)v.bavail>v.bfree||v.blocks>UINT64_MAX/v.unit)return -1;
    v.available=(uint64_t)v.bavail*v.unit;v.total=v.blocks*v.unit;*out=v;return 0;
}
// Two successful calls must report the same stable geometry. Free space may vary.
static inline int skynet_storage_combine(const skynet_storage_info *a,const skynet_storage_info *b,size_t ea,size_t eb,uint64_t *available){
    if(!a||!b||!available||ea>SKYNET_STATFS_LEN||eb>SKYNET_STATFS_LEN||
       ea<SKYNET_STATFS_PREFIX||eb<SKYNET_STATFS_PREFIX||
       (ea!=SKYNET_STATFS_LEN&&eb!=SKYNET_STATFS_LEN)||
       a->version!=b->version||a->type!=b->type||a->unit!=b->unit||a->blocks!=b->blocks||a->iosize!=b->iosize)return -1;
    *available=a->available<b->available?a->available:b->available;return 0;
}
// Subtraction avoids overflowing needed+reserve.
static inline int skynet_storage_fits(uint64_t available,uint64_t needed,uint64_t reserve){
    return needed<=available&&reserve<=available-needed;
}
#endif
