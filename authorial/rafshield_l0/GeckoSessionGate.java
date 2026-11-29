package rafcode.shield;
import org.mozilla.geckoview.GeckoSessionSettings;
public final class GeckoSessionGate {
    public static final int STATIC=0, PROTECTED=1, COMPAT=2;
    private GeckoSessionGate() {}
    public static GeckoSessionSettings newSettings(int profile, boolean explicitConsent) {
        return new GeckoSessionSettings.Builder()
            .allowJavascript(profile == COMPAT && explicitConsent)
            .useTrackingProtection(true)
            .build();
    }
}
