package esiot.smartradar.comm;


import esiot.smartradar.controller.DashboardController;
import esiot.smartradar.model.RsuState;
import esiot.smartradar.model.SectorInfo;

public class MessageParserImpl implements MessageParser {

    private static final String APP_PREFIX 	=  "sw:";
	private static final String LOG_PREFIX 	=  "lo:";
    private static final String CONF_PREFIX = "cfg:";
    private static final String SECTOR_PREFIX = "se:";
    private static final String STATE_PREFIX = "st:";
    private static final String PARAMS_SEPARATOR = ":";

    private DashboardController controller;

    public MessageParserImpl(DashboardController controller) {
        this.controller = controller;
    }

    @Override
    public void parse(String msg) {
        if (msg.startsWith(APP_PREFIX)){
            String cmd = msg.substring(APP_PREFIX.length());
            controller.log("new command: "+cmd);

            if (cmd.startsWith(CONF_PREFIX)) {
                String[] params = getParams(cmd.substring(CONF_PREFIX.length()));
                int numberOfSectors = Integer.parseInt(params[0]);
                float d1 = Float.parseFloat(params[1]);
                float d2 = Float.parseFloat(params[2]);
                this.controller.config(numberOfSectors, d1, d2);
                System.out.println(params);

            } else if (cmd.startsWith(STATE_PREFIX)) {
                String param = cmd.substring(STATE_PREFIX.length());
                RsuState newState = RsuState.valueOf(param);
                this.controller.changeState(newState);

            } else if (cmd.startsWith(SECTOR_PREFIX)) {
                String[] params = getParams(cmd.substring(SECTOR_PREFIX.length()));
                int sectorNumber = Integer.parseInt(params[0]);
                float distance = Float.parseFloat(params[1]);
                this.controller.updateSector(new SectorInfo(sectorNumber, distance));
            }

        } else if (msg.startsWith(LOG_PREFIX)){
            controller.log(msg.substring(LOG_PREFIX.length()));
        }
    }

    private String[] getParams(String paramString) {
        String[] params = paramString.split(PARAMS_SEPARATOR);
        return params;
    }

}
