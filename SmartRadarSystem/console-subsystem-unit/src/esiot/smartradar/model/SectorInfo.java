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

    @Override
    public String toString() {
        return this.hasObject() ? String.valueOf(this.distance) : "No Object Detected";
    }
}
