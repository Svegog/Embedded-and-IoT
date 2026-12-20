package esiot.smartradar.model;

import java.util.ArrayList;
import java.util.List;

public class RadarModelImpl implements RadarModel {

    private RsuState state;
    private float d1;
    private float d2;
    private int numberOfSectors;
    private final List<Sector> sectorList;

    public RadarModelImpl() {
        this.sectorList = new ArrayList<>();
        this.state = RsuState.IDLE;
    }

    @Override
    public void configModel(final int numberOfSectors, final float d1, final float d2) {
        if (numberOfSectors <= 0 || d1 <= 0 || d2 <= 0 || d1 >= d2) {
            throw new IllegalArgumentException();
        }
        this.d1 = d1;
        this.d2 = d2;
        this.numberOfSectors = numberOfSectors;
        this.sectorList.clear();
        for (int i = 0; i < numberOfSectors; i++) {
            this.sectorList.add(new SectorImpl());
        }
    }

    @Override
    public RsuState getState() {
        return state;
    }

    @Override
    public void setState(RsuState newState) {
        this.state = newState;
    }

    @Override
    public List<Sector> getSectorList() {
        return List.copyOf(sectorList);
    }

    @Override
    public void setSectorDist(SectorInfo newSectorInfo) {
        this.sectorList.get(newSectorInfo.number()).setDistance(newSectorInfo.distance());
    }

    @Override
    public int getNumberOfSectors() {
        return this.numberOfSectors;
    }

}
