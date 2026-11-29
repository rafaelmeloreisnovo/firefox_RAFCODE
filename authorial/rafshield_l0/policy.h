#ifndef RAF_SHIELD_POLICY_H
#define RAF_SHIELD_POLICY_H
typedef unsigned int raf_u32;
enum { RAF_STATIC=0, RAF_PROTECTED=1, RAF_COMPAT=2 };
enum { RAF_INLINE=0, RAF_EXTERNAL=1, RAF_DYNAMIC=2, RAF_WORKER=3, RAF_WASM=4 };
enum { RAF_ORIGIN=1u, RAF_SCRIPT=2u, RAF_CROSS=4u, RAF_GEN=8u, RAF_WORK=16u, RAF_WEBASM=32u };
enum { RAF_ALLOW=0, RAF_DENY_POLICY=1, RAF_DENY_INPUT=2, RAF_DENY_BUDGET=3 };
typedef struct { raf_u32 limit, used; } RafBudget;
int raf_shield_decide(raf_u32 profile, raf_u32 kind, raf_u32 flags, raf_u32 cost, RafBudget *budget);
#endif
