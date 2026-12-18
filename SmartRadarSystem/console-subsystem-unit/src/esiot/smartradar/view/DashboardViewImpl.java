package esiot.smartradar.view;

import java.awt.BorderLayout;
import java.awt.Dimension;
import java.awt.FlowLayout;
import java.awt.Graphics;
import java.awt.Graphics2D;
import java.awt.LayoutManager;
import java.awt.RenderingHints;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;
import java.awt.event.WindowAdapter;
import java.awt.event.WindowEvent;
import java.util.LinkedList;
import java.util.stream.Stream;

import javax.swing.*;
import javax.swing.table.DefaultTableModel;

import esiot.smartradar.controller.DashboardController;
import esiot.smartradar.model.RsuState;
import esiot.smartradar.model.SectorInfo;

public class DashboardViewImpl extends JFrame implements DashboardView, ActionListener  {

	private JButton start;
	private JButton stop;

	private JLabel stateLabel;

	private DefaultTableModel tableModel;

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
		this.tableModel.addRow(new Object[] {"Sector " + n, "No object Detected"});
	}

	@Override
	public void updateSector(SectorInfo newInfo) {
		SwingUtilities.invokeLater(() -> {
			this.tableModel.setValueAt(newInfo.toString(), newInfo.number(), 1);
		});
	}

	@Override
	public void resetSectors() {
		// TODO Auto-generated method stub
		throw new UnsupportedOperationException("Unimplemented method 'resetSectors'");
	}
}
