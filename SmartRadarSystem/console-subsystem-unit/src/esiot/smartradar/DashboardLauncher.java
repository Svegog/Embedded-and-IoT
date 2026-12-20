package esiot.smartradar;

import esiot.smartradar.controller.DashboardControllerImpl;
import esiot.smartradar.controller.DashboardController;
import esiot.smartradar.view.DashboardView;
import esiot.smartradar.view.DashboardViewImpl;
import esiot.smartradar.view.LogView;

/**
 *
 * An example of Dashboard for the Sweeping Case Study
 *
 * Partially implemented.
 *
 */
class DashboardLauncher   {

	static DashboardView view = null;
	static LogView log = null;

	public static void main(String[] args) throws Exception {
		/*
		if (args.length != 1){
			System.err.println("Args: <serial port>");
			System.exit(1);
		}*/

	    view = new DashboardViewImpl();
		log = new LogView();

		String portName = "/dev/ttyACM0";
		DashboardController contr = new DashboardControllerImpl(portName,view,log);
		view.registerController(contr);

		view.display();
		log.display();
		contr.config(6, 0.2f, 0.5f);
	}
}