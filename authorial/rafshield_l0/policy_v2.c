#include "policy_v2.h"
int raf_shield_decide_v2(raf_u32 profile, raf_u32 kind, raf_u32 relation, raf_u32 flags, raf_u32 cost, RafBudget *budget) {
    raf_u32 need = RAF_V2_VERIFIED | RAF_V2_SCRIPT;
    if (!budget || profile > RAF_COMPAT || kind > RAF_WASM || relation > RAF_V2_CROSS ||
        (flags & ~127u) || !cost || budget->used > budget->limit) return RAF_DENY_INPUT;
    if ((kind == RAF_EXTERNAL || kind == RAF_WORKER) != (relation != RAF_V2_NONE)) return RAF_DENY_INPUT;
    if (profile == RAF_STATIC) return RAF_DENY_POLICY;
    if (profile == RAF_PROTECTED && (relation == RAF_V2_CROSS || kind == RAF_DYNAMIC || kind == RAF_WASM)) return RAF_DENY_POLICY;
    if (kind == RAF_EXTERNAL) need |= RAF_V2_EXTERNAL;
    if (relation == RAF_V2_CROSS) need |= RAF_V2_CROSS_GRANT;
    if (kind == RAF_DYNAMIC) need |= RAF_V2_DYNAMIC;
    if (kind == RAF_WORKER) need |= RAF_V2_WORKER;
    if (kind == RAF_WASM) need |= RAF_V2_WASM;
    if ((flags & need) != need) return RAF_DENY_POLICY;
    if (cost > budget->limit - budget->used) return RAF_DENY_BUDGET;
    budget->used += cost;
    return RAF_ALLOW;
}
