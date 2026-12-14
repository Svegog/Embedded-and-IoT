package esiot.smartradar;
import java.awt.Color;

public enum RsuState {
    IDLE("Idle", Color.GRAY),
    WORKING("Working", Color.GREEN),
    PRE_ALARM("Pre-alarm", Color.ORANGE),
    ALARM("Alarm", Color.RED);

    private final String label;
    private final Color color;

    RsuState(final String label, final Color color) {
        this.label = label;
        this.color = color;
    }

    public Color getColor() {
        return this.color;
    }

    public String getLabel() {
        return this.label;
    }
}
