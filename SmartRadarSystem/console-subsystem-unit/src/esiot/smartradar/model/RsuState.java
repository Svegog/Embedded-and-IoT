package esiot.smartradar.model;

public enum RsuState {
    IDLE("Idle"), 
    WORKING("Working"), 
    PRE_ALARM("Pre Alarm"), 
    ALARM("Alarm");

    private String name;

    private RsuState(String name) {
        this.name = name;
    }

    public String getName() {
        return name;
    }
}
