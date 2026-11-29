#include "policy_v2.h"
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned p,k,r,f,checks=0;
    const unsigned grants[]={3,7,19,35,67};
    for(p=0;p<4;p++) for(k=0;k<6;k++) for(r=0;r<4;r++) for(f=0;f<256;f++){
        RafBudget b={4,1};
        int e=RAF_DENY_INPUT;
        if(p<3 && k<5 && r<3 && f<128 && ((k==1 || k==3)?r!=0:r==0)){
            unsigned need=grants[k] | (r==2?8u:0u);
            int eligible=p==2 || (p==1 && r!=2 && k!=2 && k!=4);
            e=eligible && (f&need)==need?RAF_ALLOW:RAF_DENY_POLICY;
        }
        if(raf_shield_decide_v2(p,k,r,f,2,&b)!=e || b.used!=(e==RAF_ALLOW?3u:1u)) return 1;
        checks++;
    }
    RafBudget b={UINT_MAX,UINT_MAX-1u};
    if(raf_shield_decide_v2(1,0,0,3,2,&b)!=RAF_DENY_BUDGET || b.used!=UINT_MAX-1u) return 2;
    if(raf_shield_decide_v2(1,0,0,3,1,&b)!=RAF_ALLOW || b.used!=UINT_MAX) return 3;
    if(raf_shield_decide_v2(1,0,0,3,1,&b)!=RAF_DENY_BUDGET) return 4;
    if(raf_shield_decide_v2(1,0,0,3,0,&b)!=RAF_DENY_INPUT) return 5;
    if(raf_shield_decide_v2(1,0,0,3,1,0)!=RAF_DENY_INPUT) return 6;
    b.limit=0; b.used=1;
    if(raf_shield_decide_v2(1,0,0,3,1,&b)!=RAF_DENY_INPUT || b.used!=1) return 7;
    printf("PASS_SCOPED v2 checks=%u\n",checks+6);
    return 0;
}
