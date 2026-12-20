package esiot.smartradar.controller;

import esiot.smartradar.comm.SerialCommChannel;
import esiot.smartradar.model.RadarModel;
import esiot.smartradar.model.RadarModelImpl;
import esiot.smartradar.model.RsuState;
import esiot.smartradar.model.SectorInfo;
import esiot.smartradar.view.DashboardView;
import esiot.smartradar.view.LogView;

public class DashboardControllerImpl implements DashboardController {

	private SerialCommChannel channel;
	private DashboardView view;
	private LogView logger;
	private RadarModel model;

	public DashboardControllerImpl(String port, DashboardView view, LogView logger) throws Exception {
		this.view = view;
		this.logger = logger;

		channel = new SerialCommChannel(port,115200);
		new MonitoringAgent(channel,this).start();

		System.out.println("Waiting Arduino for rebooting...");
		Thread.sleep(4000);
		System.out.println("Ready.");
	}

	@Override
	public void config(int numberOfSectors, float d1, float d2) {
		this.model = new RadarModelImpl(d1, d2, numberOfSectors);
		this.view.prepareSectors(numberOfSectors);
	}

	@Override
	public void changeState(RsuState newState) {
		// this.model.setState(newState);
		this.view.showState(newState);
		if (newState == RsuState.IDLE) {
			this.view.resetSectors();
		}
	}

	@Override
	public void updateSector(SectorInfo newSectorInfo) {
		this.model.setSectorDist(newSectorInfo);
		this.view.updateSector(newSectorInfo);
	}

	@Override
	public void log(String msg) {
		this.logger.log(msg);
	}

	@Override
	public void takeControl() {
		// TODO Auto-generated method stub
		throw new UnsupportedOperationException("Unimplemented method 'takeControl'");
	}

	@Override
	public void releaseControl() {
		// TODO Auto-generated method stub
		throw new UnsupportedOperationException("Unimplemented method 'releaseControl'");
	}

	@Override
	public void stop() {
		// TODO Auto-generated method stub
		throw new UnsupportedOperationException("Unimplemented method 'stop'");
	}

	@Override
	public void reset() {
		// TODO Auto-generated method stub
		throw new UnsupportedOperationException("Unimplemented method 'reset'");
	}

	@Override
	public void setRadarPos(int angle) {
		// TODO Auto-generated method stub
		throw new UnsupportedOperationException("Unimplemented method 'setRadarPos'");
	}

}
