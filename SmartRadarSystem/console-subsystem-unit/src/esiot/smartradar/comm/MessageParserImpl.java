package esiot.smartradar.comm;

import esiot.smartradar.view.LogView;

public class MessageParserImpl implements MessageParser {

    private static final String APP_PREFIX 	=  "sw:";
	private static final String LOG_PREFIX 	=  "lo:";
    private LogView logger;

    public MessageParserImpl(LogView log) {
        this.logger = log;
    }

    @Override
    public void parse(String msg) {
        if (msg.startsWith(APP_PREFIX)){
            String cmd = msg.substring(APP_PREFIX.length());
            logger.log("new command: "+cmd);

        } else if (msg.startsWith(LOG_PREFIX)){
            this.logger.log(msg.substring(LOG_PREFIX.length()));
        }
    }

}
