package esiot.smartradar.model;

public class SectorImpl implements Sector {

    private float distance;

    public SectorImpl() {
    }

    @Override
    public float getDistance() {
        return this.distance;
    }

    @Override
    public void setDistance(float distance) {
        this.distance = distance;
    }

}
