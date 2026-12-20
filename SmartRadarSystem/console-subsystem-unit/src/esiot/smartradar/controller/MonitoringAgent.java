package esiot.smartradar.controller;

import esiot.smartradar.comm.MessageParser;
import esiot.smartradar.comm.MessageParserImpl;
import esiot.smartradar.comm.SerialCommChannel;

public class MonitoringAgent extends Thread {

	private SerialCommChannel channel;
	private MessageParser parser;

	public MonitoringAgent(SerialCommChannel channel, DashboardController controller) throws Exception {
		this.channel = channel;
		this.parser = new MessageParserImpl(controller);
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
