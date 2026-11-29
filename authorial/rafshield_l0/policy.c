#include "policy.h"
int raf_shield_decide(raf_u32 profile, raf_u32 kind, raf_u32 flags, raf_u32 cost, RafBudget *budget) {
    raf_u32 need = RAF_ORIGIN | RAF_SCRIPT;
    if (!budget || profile > RAF_COMPAT || kind > RAF_WASM ||
        (flags & ~63u) || !cost || budget->used > budget->limit)
        return RAF_DENY_INPUT;
    if (profile == RAF_STATIC) return RAF_DENY_POLICY;
    if (kind == RAF_EXTERNAL) need |= RAF_CROSS;
    if (kind == RAF_DYNAMIC) need |= RAF_GEN;
    if (kind == RAF_WORKER) need |= RAF_WORK;
    if (kind == RAF_WASM) need |= RAF_WEBASM;
    if ((flags & need) != need) return RAF_DENY_POLICY;
    if (cost > budget->limit - budget->used) return RAF_DENY_BUDGET;
    budget->used += cost;
    return RAF_ALLOW;
}
