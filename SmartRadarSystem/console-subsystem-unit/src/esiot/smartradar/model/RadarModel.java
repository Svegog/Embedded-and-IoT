package esiot.smartradar.model;

import java.util.List;

public interface RadarModel {
    RsuState getState();
    void setState(RsuState newState);
    List<Sector> getSectorList();
    void setSectorDist(int SectorNumber, float distance);
    int getNumberOfSectors();
}
