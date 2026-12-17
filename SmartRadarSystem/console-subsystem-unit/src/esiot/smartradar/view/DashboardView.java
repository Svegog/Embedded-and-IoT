package esiot.smartradar.view;

import esiot.smartradar.controller.DashboardController;
import esiot.smartradar.model.RsuState;
import esiot.smartradar.model.SectorInfo;

public interface DashboardView {

    void display();
    void registerController(DashboardController contr);

    void showState(RsuState state);
    void prepareSectors(int numberOfSectors);
    void updateSector(SectorInfo newInfo);
    void resetSectors();

}
