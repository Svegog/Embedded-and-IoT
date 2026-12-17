package esiot.smartradar.model;

import java.util.ArrayList;
import java.util.List;

public class RadarModelImpl implements RadarModel {

    private RsuState state;
    private final float d1;
    private final float d2;
    private final int numberOfSectors;
    private final List<Sector> sectorList;

    public RadarModelImpl(final float d1, final float d2, final int numberOfSectors) {
        this.d1 = d1;
        this.d2 = d2;
        this.numberOfSectors = numberOfSectors;
        this.state = RsuState.IDLE;
        this.sectorList = new ArrayList<>();
        for (int i = 0; i < numberOfSectors; i++) {
            sectorList.add(new SectorImpl());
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
