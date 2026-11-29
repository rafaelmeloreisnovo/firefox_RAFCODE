#ifndef RAF_SHIELD_POLICY_V2_H
#define RAF_SHIELD_POLICY_V2_H
#include "policy.h"
enum { RAF_V2_NONE=0, RAF_V2_SAME=1, RAF_V2_CROSS=2 };
enum { RAF_V2_VERIFIED=1u, RAF_V2_SCRIPT=2u, RAF_V2_EXTERNAL=4u, RAF_V2_CROSS_GRANT=8u, RAF_V2_DYNAMIC=16u, RAF_V2_WORKER=32u, RAF_V2_WASM=64u };
int raf_shield_decide_v2(raf_u32 profile, raf_u32 kind, raf_u32 relation, raf_u32 flags, raf_u32 cost, RafBudget *budget);
#endif
