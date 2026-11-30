# AECTS – Arduino Based Electronic Component Testing System

A testing system designed to measure resistance, estimate capacitance, and test diode characteristics using a common pair of test terminals.

## Project Overview

AECTS (Automatic Electronic Component Testing System) is an interactive electronics testing project developed using Arduino Uno and simulated using Tinkercad Circuits.

The system allows users to test individual electronic components by manually connecting them to the designated test terminals.

The project consists of four circuit implementations:

1. **Resistance Tester** – Measures the resistance of an externally connected resistor.
2. **Capacitance Tester** – Estimates capacitance by observing the capacitor charging response.
3. **Diode Tester** – Tests a diode by measuring its forward voltage.
4. **Combined AECTS** – Integrates all three testing functionalities into a single circuit using common test terminals.

## Project Features

- Resistance measurement using a voltage-divider principle.
- Capacitance estimation using the RC charging process.
- Diode testing through forward-bias voltage measurement.
- Common test terminals in the integrated implementation.
- Serial Monitor-based operation.
- Interactive Tinkercad simulations that users can modify and experiment with.

## Combined System Operation

The integrated implementation uses the Arduino Serial Monitor to select the testing mode.

| Command | Function |
|:---:|---|
| R | Resistance measurement |
| C | Capacitance measurement |
| D | Diode testing |

After selecting a mode, the user connects the corresponding component to the common test terminals and observes the measurement through the Serial Monitor.
 
## Components and Technologies

- Arduino Uno
- Breadboards
- Resistors
- Capacitors
- Diodes
- Jumper wires
- Tinkercad Circuits
- Arduino C/C++

## How to Use the Simulations

1. Open any of the Tinkercad simulation links.
2. Create your own editable copy if required.
3. Modify or connect the electronic component to the designated test terminals.
4. Start the simulation.
5. For the combined circuit, open the Serial Monitor and enter R, C or D.
6. Observe the measurement results.

## Project Limitations

- Components must be manually connected to the test terminals.
- Measurement accuracy depends on component tolerances and the measurement method.
- The simulations are intended for educational and experimental purposes.

## Future Improvements

- PCB implementation.
- Improved measurement accuracy and calibration.
- Wider range of supported electronic components.
- Physical hardware implementation and testing.

## Author

Developed as an Electronics and Communication Engineering project.

---

**If you find this project useful, consider starring the repository!**
