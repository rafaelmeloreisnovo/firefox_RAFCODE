package rafcode.shield;
import org.mozilla.geckoview.GeckoSessionSettings;
public final class GateTest {
    public static void main(String[] args) {
        int checks=0;
        for(int p=-1;p<=3;p++) for(int c=0;c<2;c++) {
            GeckoSessionSettings s=GeckoSessionGate.newSettings(p,c==1);
            if(s.getAllowJavascript()!=(p==2 && c==1) || !s.getUseTrackingProtection()) throw new AssertionError();
            checks++;
        }
        System.out.println("PASS_SCOPED java fixture checks="+checks);
    }
}
