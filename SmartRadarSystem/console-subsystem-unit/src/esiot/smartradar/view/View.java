package esiot.smartradar.view;

import esiot.smartradar.model.RsuState;

public interface View {

    void showState(RsuState state);
    void prepareSectors(int numberOfSectors);
    void updateSector(int sectorNumber, float distance);
    void resetSectors();

}
