#include "policy.h"
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned int p,k,f,checks=0;
    const unsigned int extra[]={0,RAF_CROSS,RAF_GEN,RAF_WORK,RAF_WEBASM};
    for(p=0;p<4;p++) for(k=0;k<6;k++) for(f=0;f<128;f++){
        RafBudget b={4,1};
        int e=RAF_DENY_INPUT;
        if(p<3 && k<5 && f<64)
            e=(p!=0 && (f&(3u|extra[k]))==(3u|extra[k]))?RAF_ALLOW:RAF_DENY_POLICY;
        if(raf_shield_decide(p,k,f,2,&b)!=e || b.used!=(e==RAF_ALLOW?3u:1u)) return 1;
        checks++;
    }
    RafBudget b={UINT_MAX,UINT_MAX-1u};
    if(raf_shield_decide(1,0,3,2,&b)!=RAF_DENY_BUDGET || b.used!=UINT_MAX-1u) return 2;
    if(raf_shield_decide(1,0,3,1,&b)!=RAF_ALLOW || b.used!=UINT_MAX) return 3;
    if(raf_shield_decide(1,0,3,1,&b)!=RAF_DENY_BUDGET) return 4;
    if(raf_shield_decide(1,0,3,0,&b)!=RAF_DENY_INPUT) return 5;
    if(raf_shield_decide(1,0,3,1,0)!=RAF_DENY_INPUT) return 6;
    b.limit=0; b.used=1;
    if(raf_shield_decide(1,0,3,1,&b)!=RAF_DENY_INPUT || b.used!=1) return 7;
    printf("PASS_SCOPED checks=%u\n",checks+6);
    return 0;
}
