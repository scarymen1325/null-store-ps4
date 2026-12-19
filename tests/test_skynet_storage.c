#include "../src/skynet_storage.h"
#include <assert.h>
#include <stdio.h>
static void put32(unsigned char *p,uint32_t v){memcpy(p,&v,4);}
static void put64(unsigned char *p,uint64_t v){memcpy(p,&v,8);}
static void good(unsigned char *p){
    memset(p,0,472);put32(p,0x20030518);put32(p+4,53);
    put64(p+16,4096);put64(p+24,32768);put64(p+32,228577187);
    put64(p+40,105688523);put64(p+48,87402349);
}
int main(void){
    unsigned char raw[473];skynet_storage_info a,b;uint64_t available;
    good(raw);assert(!skynet_storage_decode(raw,472,472,&a));
    assert(a.available==UINT64_C(358000021504)&&a.total==UINT64_C(936252157952));
    put64(raw+48,87402348);assert(!skynet_storage_decode(raw,472,471,&b));
    assert(!skynet_storage_combine(&a,&b,472,471,&available)&&available==a.available-4096);
    assert(skynet_storage_combine(&a,&b,471,471,&available));
    b.unit=512;assert(skynet_storage_combine(&a,&b,472,472,&available));
    good(raw);assert(skynet_storage_decode(raw,55,55,&a));assert(skynet_storage_decode(raw,472,55,&a));assert(skynet_storage_decode(raw,473,473,&a));
    memset(raw,0xa5,sizeof raw);assert(skynet_storage_decode(raw,472,472,&a));
    memset(raw,0,sizeof raw);assert(skynet_storage_decode(raw,472,472,&a));
    good(raw);put32(raw,0);assert(skynet_storage_decode(raw,472,472,&a));
    good(raw);put64(raw+16,0);assert(skynet_storage_decode(raw,472,472,&a));
    good(raw);put64(raw+16,1000);assert(skynet_storage_decode(raw,472,472,&a));
    good(raw);put64(raw+32,UINT64_MAX);assert(skynet_storage_decode(raw,472,472,&a));
    good(raw);put64(raw+32,0);assert(skynet_storage_decode(raw,472,472,&a));
    good(raw);put64(raw+40,228577188);assert(skynet_storage_decode(raw,472,472,&a));
    good(raw);put64(raw+48,UINT64_MAX);assert(skynet_storage_decode(raw,472,472,&a));
    good(raw);put64(raw+48,105688524);assert(skynet_storage_decode(raw,472,472,&a));
    good(raw);put64(raw+48,0);assert(!skynet_storage_decode(raw,472,472,&a)&&a.available==0);
    good(raw);put64(raw+16,512);assert(!skynet_storage_decode(raw,472,472,&a));
    assert(skynet_storage_fits(100,90,10));assert(!skynet_storage_fits(99,90,10));
    assert(!skynet_storage_fits(0,1,0));assert(!skynet_storage_fits(0,0,1));
    assert(!skynet_storage_fits(UINT64_MAX,UINT64_MAX,1));assert(skynet_storage_fits(UINT64_MAX,UINT64_MAX,0));
    puts("SKYNET storage ABI/bounds/overflow/reserve PASS");return 0;
}
