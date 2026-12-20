package esiot.smartradar.controller;

import esiot.smartradar.comm.SerialCommChannel;
import esiot.smartradar.model.RadarModel;
import esiot.smartradar.model.RadarModelImpl;
import esiot.smartradar.model.RsuState;
import esiot.smartradar.model.SectorInfo;
import esiot.smartradar.view.DashboardView;
import esiot.smartradar.view.LogView;

public class DashboardControllerImpl implements DashboardController {

	private static final String TAKE_CMD = "take";
	private static final String RELEASE_CMD = "release";
	private static final String RESET_CMD = "reset";
	private static final String STOP_CMD = "stop";
	private static final String SET_POS_CMD = "pos";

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
	public void takeRsuControl() {
		this.sendCommand(TAKE_CMD);
	}

	@Override
	public void releaseRsuControl() {
		this.sendCommand(RELEASE_CMD);
	}

	@Override
	public void stopRsu() {
		this.sendCommand(STOP_CMD);
	}

	@Override
	public void resetRsu() {
		this.sendCommand(RESET_CMD);
	}

	@Override
	public void setRadarPos(int angle) {
		this.sendCommand(SET_POS_CMD + ":" + angle);
	}

	private void sendCommand(String cmd) {
		this.channel.sendMsg("cmd:" + cmd);
	}

}
