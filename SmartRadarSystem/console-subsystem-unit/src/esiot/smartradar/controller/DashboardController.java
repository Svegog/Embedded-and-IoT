package esiot.smartradar.controller;

import esiot.smartradar.model.RsuState;
import esiot.smartradar.model.SectorInfo;

public interface DashboardController {
    void config(int numberOfSectors, float d1, float d2);
    void changeState(RsuState newState);
    void updateSector(SectorInfo newSectorInfo);
    void log(String msg);

    void takeControl();
    void releaseControl();
    void stop();
    void reset();
    void setRadarPos(int angle);
}
