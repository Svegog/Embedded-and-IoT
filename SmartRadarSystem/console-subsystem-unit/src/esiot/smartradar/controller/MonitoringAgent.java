package esiot.smartradar.controller;

import esiot.smartradar.comm.MessageParser;
import esiot.smartradar.comm.MessageParserImpl;
import esiot.smartradar.comm.SerialCommChannel;
import esiot.smartradar.view.DashboardView;
import esiot.smartradar.view.LogView;

public class MonitoringAgent extends Thread {

	SerialCommChannel channel;
	DashboardView view;
	LogView logger;
	MessageParser parser;

	public MonitoringAgent(SerialCommChannel channel, DashboardView view, LogView log) throws Exception {
		this.view = view;
		this.logger = log;
		this.channel = channel;
		this.parser = new MessageParserImpl(this.logger);
	}

	public void run(){
		while (true){
			try {
				String msg = channel.receiveMsg();
				// logger.log("new msg: "+msg);
				parser.parse(msg);
			} catch (Exception ex){
				ex.printStackTrace();
			}
		}
	}

}
