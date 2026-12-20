package esiot.smartradar.model;

import java.util.List;

public interface RadarModel {
    void configModel(int numberOfSectors, float d1, float d2);
    RsuState getState();
    void setState(RsuState newState);
    List<Sector> getSectorList();
    void setSectorDist(SectorInfo newSectorInfo);
    int getNumberOfSectors();
}
