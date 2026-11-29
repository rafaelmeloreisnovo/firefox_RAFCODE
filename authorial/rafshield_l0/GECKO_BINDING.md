# GeckoView integration boundary - V2
Source revision: fc7acecd0fdcf2c75eaf70b2abecb80266a7f8ad.
Observed GeckoSessionSettings.java blob 1ef9617138cbb5691a2db0951bfff430cdff710a:
mobile/android/geckoview/src/main/java/org/mozilla/geckoview/GeckoSessionSettings.java
Builder.allowJavascript(boolean), Builder.useTrackingProtection(boolean), getAllowJavascript(), getUseTrackingProtection().
Runtime global javascript.enabled also exists; do not globally change it for a per-session policy.
Observed session creation owner:
mobile/android/android-components/components/browser/engine-gecko/src/main/java/mozilla/components/browser/engine/gecko/GeckoEngineSession.kt
blob ac7476d0acf83eb5ae9f9457d929eb9a5da6b187.
GeckoEngine.kt blob 5e621c92fb719253890321e21e2e4ae96c3e06d6 uses speculative session creation; account for prewarmed sessions before adoption.
GeckoSessionGate.java is a candidate factory, not wired into Fenix or Gecko build. Static and protected fail closed with page JS disabled; compatibility needs explicit user consent. No granular C-to-Gecko enforcement yet. This is not a malware classifier, origin verifier, IPC gate or script interrupt. Tracking protection request does not prove blocklists are loaded.
Do not reuse an existing open session or accept page-controlled consent; actual integration must preserve private mode, context ID and session lifecycle. The factory currently does not accept those settings: never replace the existing factory wholesale. Prefer a fresh session settings builder with all upstream fields preserved, an explicit trusted policy, and no stale grants. Test real device navigation, frames, workers/service workers, redirects, speculative sessions, restore, crash and policy change. GeckoView library compilation and runtime tests NOT_RUN. No upstream files changed. Searchfox CLI unavailable in this execution environment; exact fork blobs inspected read-only.
