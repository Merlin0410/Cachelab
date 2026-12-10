#include "solver.h"
/* Test simultaneous residency; a missing block proves overflow. */
static int fits(int n, uint32_t stride)
{
    cache_flush();
    for(int i=0;i<n;i++) cache_load((uint32_t)i*stride);
    for(int i=0;i<n;i++) if(!cache_load((uint32_t)i*stride)) return 0;
    return 1;
}
void solve(void)
{
    int b=0,s=1,E=1,wa,policy=POLICY_LRU;
    cache_flush();cache_load(0);
    while(cache_load(1u<<b)) b++;
    while(E<16 && fits(E+1,1u<<(b+9))) E++;
    while(s<9 && fits(E+1,1u<<(b+s))) s++;
    cache_flush();cache_store(0);wa=cache_load(0);
    if(E>1) {
        int lru=1,fifo=1;
        uint32_t stride=1u<<(b+s);
        for(int trial=0;trial<64;trial++) {
            cache_flush();
            for(int i=0;i<E;i++) cache_load((uint32_t)i*stride);
            cache_load(0);cache_load((uint32_t)E*stride);
            /* Probe each possible victim in a fresh experiment. */
            if(!cache_load(0)) lru=0; else fifo=0;
            cache_flush();
            for(int i=0;i<E;i++) cache_load((uint32_t)i*stride);
            cache_load(0);cache_load((uint32_t)E*stride);
            if(cache_load(stride)) lru=0; else fifo=0;
        }
        policy=lru?POLICY_LRU:(fifo?POLICY_FIFO:POLICY_RANDOM);
    }
    report(b,s,E,policy,wa);
}
