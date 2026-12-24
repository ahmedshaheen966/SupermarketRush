Supermarket Rush - GUI (Team 16)

Library: Windows GDI+ (ships with Windows and Visual Studio; nothing to install).
Used for windowing and drawing only. Simulation data stays in the team's own
templated structures, and the same engine and Simulator::step() drive the screen.

Build and run
  1. Open SupermarketRushGUI.slnx in Visual Studio (C++ desktop workload).
  2. Press Ctrl+F5, then pick inputs\gui_input1.txt or inputs\gui_input2.txt.

Controls: Play, Pause, Step, speed slider; mouse wheel scrolls inventory/history.
The output file is written to outputs\ when the run ends (closing the window early
finishes the run first). The console version is still SupermarketRush.slnx.

Bonus 2 - Smart lane switching
  Answer Yes (GUI) or y (console) to run in Switch mode, or use arguments:
    console: input output switch [threshold]      GUI: input switch [threshold]
  Input needs the N x N distance table after the events (gui_input1, gui_input2, switch_input1).
  Rule and justification:
    - A Regular customer is eligible after waiting more than the threshold
      (default AutoE / 2, so a switch is tried before auto-escalation).
    - Longest waiting chooses first (fairness).
    - Free counters only; Standard before Express (same preference as joining a line), then nearest.
    - The counter is reserved while the customer walks; service starts on arrival, so WT includes walking.
    - A walking customer can still leave or go urgent; the reservation is then cancelled.
  Data structure: DistanceTable<int>, an N x N matrix in one DynamicArray (O(1) lookup, O(N^2) space).
  Nearest-counter search: O(N). Choosing the customer: O(W), W = waiting Regular customers.
