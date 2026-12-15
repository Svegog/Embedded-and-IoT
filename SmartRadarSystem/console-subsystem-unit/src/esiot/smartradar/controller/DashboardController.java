package esiot.smartradar.controller;

import esiot.smartradar.comm.SerialCommChannel;
import esiot.smartradar.view.DashboardView;
import esiot.smartradar.view.LogView;

public class DashboardController  {

	SerialCommChannel channel;
	DashboardView view;
	LogView logger;

	public DashboardController(String port, DashboardView view, LogView logger) throws Exception {
		this.view = view;
		this.logger = logger;

		channel = new SerialCommChannel(port,115200);
		new MonitoringAgent(channel,view,logger).start();

		System.out.println("Waiting Arduino for rebooting...");
		Thread.sleep(4000);
		System.out.println("Ready.");
	}

}
