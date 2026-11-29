# Roadmap - evidence gates
G0: verified instructions, routes, manifest and work ownership.
G1: standalone C policy, exhaustive small-domain tests, invalid input, budget boundaries, no heap/imports.
G2: determine exact Gecko/Fenix hook for script, worker, iframe, dynamic code and WASM; preserve origin policy and upstream sandbox. No regex-based malware classifier. Differential tests including navigation and redirects.
G3: user-selectable static/protected/compatibility profiles; permission UX and deny-by-default for new grants; no credential interception. Trusted input metadata only; unknown or malformed decisions fail closed.
G4: per-context budgets and lifecycle; interrupt and memory controls integrated with actual engine; avoid UI hangs; measure p50/p95, RSS, startup, bytes copied, CPU, battery and thermal conditions on ARMv7 and ARM64. Baseline first.
G5: fixed arenas, scalar/NEON/ASM and Rust no_std only after equivalence; no unsupported ISA. Preserve NSS/TLS, site isolation, updates, and inherited licenses. No blanket bit dropping for untrusted code.
G6: co-GPT via normal web login and explicit user actions. Received code stays inert. Never bypass provider limits.
G7: independent review, exact-head CI/device receipts and authorization before merge or release.
Current scope G0/G1 candidate; not a running browser shield.

V2 delta: G1 C successor and Java fixture validated locally; G2 session-level API/factory identified, granular enforcement and real GeckoView build remain open. See RECEIPT_G2_CANDIDATE.json and GECKO_BINDING.md. V1 retained.

Upstream source sync: upstream main 46b47ff24af5662c33b8651a14f683c6eb03b1f6; prior gap 7418 commits; revalidate all prior Gecko source references and build on the new base before integration. Main source consolidation is authorized, not release approval.

G2/G3 source delta: Fenix global JavaScript switch uses the upstream runtime setting, opt-in to preserve compatibility. Persistence unit test written, not run. Full app compilation, device behavior and granular C enforcement remain open.

Main gate: push-scoped existing CI runs C V1/V2, Java fixture, manifest and exact Fenix source receipt; not an Android build. UI callback rejects non-Boolean values and requires its preference. Actual CI and Fenix tests still require receipts.

HTTP successor: incremental framing candidate verified locally against unchanged contiguous API, CI gate expanded; do not substitute for Gecko HTTP parsing, TLS or protocol enforcement.
