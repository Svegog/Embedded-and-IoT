package esiot.smartradar.model;

public record SectorInfo(int number, float distance) {

    public SectorInfo {
        if (number < 0) {
            throw new IllegalArgumentException();
        }
    }

    public boolean hasObject() {
        return distance >= 0;
    }
}
