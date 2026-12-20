package esiot.smartradar.view;

import java.awt.BorderLayout;
import java.awt.FlowLayout;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;
import java.awt.event.WindowAdapter;
import java.awt.event.WindowEvent;

import javax.swing.*;
import javax.swing.table.DefaultTableModel;

import esiot.smartradar.controller.DashboardController;
import esiot.smartradar.model.RsuState;
import esiot.smartradar.model.SectorInfo;

public class DashboardViewImpl extends JFrame implements DashboardView, ActionListener  {

	private static final String NO_OBJ_STR = "No Object Detected";

	private JLabel stateLabel;

	private DefaultTableModel tableModel;

	private JButton takeButton;
	private JButton releaseButton;
	private JButton stopButton;
	private JButton resetButton;

	private DashboardController controller;

	public DashboardViewImpl(){
		super(".:: Sweeping System ::.");
		setSize(600,150);
		this.setResizable(true);

		JPanel mainPanel = new JPanel();
		mainPanel.setLayout(new BorderLayout());

		JPanel statePanel = new JPanel();
		statePanel.setLayout(new FlowLayout());

		statePanel.add(new JLabel("State:"));
		stateLabel = new JLabel("Idle");
		statePanel.add(stateLabel);

		mainPanel.add(statePanel, BorderLayout.NORTH);

		String[] columns = {"Sector", "Distance"};
		this.tableModel = new DefaultTableModel(columns, 0) {
			@Override
			public boolean isCellEditable(final int row, final int column) {
				return false;
			}
		};

		JTable sectorsTable = new JTable(this.tableModel);
		mainPanel.add(new JScrollPane(sectorsTable), BorderLayout.CENTER);

		JPanel controlPanel = new JPanel();
		controlPanel.setLayout(new FlowLayout());

		takeButton = new JButton("TAKE CONTROL");
		controlPanel.add(takeButton);

		releaseButton = new JButton("RELEASE CONTROL");
		releaseButton.setVisible(false);
		controlPanel.add(releaseButton);

		stopButton = new JButton("STOP");
		stopButton.setVisible(false);
		controlPanel.add(stopButton);

		resetButton = new JButton("RESET");
		resetButton.setVisible(false);
		controlPanel.add(resetButton);

		mainPanel.add(controlPanel, BorderLayout.SOUTH);

		setContentPane(mainPanel);

		addWindowListener(new WindowAdapter(){
			public void windowClosing(WindowEvent ev){
				System.exit(-1);
			}
		});
	}

	public void display() {
		SwingUtilities.invokeLater(() -> {
			this.setVisible(true);
		});
	}

	public void registerController(DashboardController contr){
		this.controller = contr;
	}

	public void actionPerformed(ActionEvent ev){
		  try {
			  /*
			  if (ev.getSource() == ...){
			  */
		  } catch (Exception ex){
			  ex.printStackTrace();

		  }
	}

	@Override
	public void showState(RsuState state) {
		SwingUtilities.invokeLater(() ->
			this.stateLabel.setText(state.getName())
		);
	}

	@Override
	public void prepareSectors(int numberOfSectors) {
		SwingUtilities.invokeLater(() -> {
			this.tableModel.setRowCount(0);
			for (int i = 0; i < numberOfSectors; i++) {
				this.createSector(i + 1);
			}
		});
	}

	private void createSector(int n) {
		this.tableModel.addRow(new Object[] {"Sector " + n, NO_OBJ_STR});
	}

	@Override
	public void updateSector(SectorInfo newInfo) {
		SwingUtilities.invokeLater(() -> {
			this.tableModel.setValueAt(newInfo.toString(), newInfo.number(), 1);
		});
	}

	@Override
	public void resetSectors() {
		SwingUtilities.invokeLater(() -> {
			for (int i = 0; i < this.tableModel.getRowCount(); i++) {
				this.tableModel.setValueAt(NO_OBJ_STR, i, 1);
			}
		});
	}
}
