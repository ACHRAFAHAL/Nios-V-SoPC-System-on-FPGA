# Nios V SoPC — Digital Spirit Level (ADXL345 + I²C)

An Intel/Altera Nios V (RISC-V, 50 MHz) softcore System-on-Chip built with Platform Designer (Qsys) and Quartus Prime on DE-SoC, reading the onboard **ADXL345** 3-axis accelerometer over **I²C** to implement a digital spirit level displayed on 10 LEDs.

## System Architecture

- **Nios V Processor (50 MHz)**: Executes the C firmware and drives the Avalon-MM bus.
- **On-Chip Memory (RAM)**: Integrated FPGA SRAM for program and data storage.
- **I²C Master Controller (`I2C_0`)**: Communicates with the ADXL345 accelerometer (`0x53`) via SCL/SDA.
- **Parallel I/O (`PIO_0`)**: Drives the 10 onboard LEDs (`LEDs[9:0]`) to indicate tilt angle.
- **JTAG UART**: Serial debug console over USB-Blaster (`juart-terminal`).

<!-- Save exported figures from the lab report into docs/ and uncomment below:
### System Block Diagram
![System Architecture](docs/system_architecture.png)

### I²C Verification (JTAG UART)
![ADXL345 Device ID](docs/jtag_uart_devid.png)
-->

## How It Works

1. **I²C Initialization**: Opens `I2C_0`, targets the ADXL345 at `0x53`, and reads `REG_DEVID` (`0xE5` confirmed via JTAG UART).
2. **Measurement Loop**: Enables measurement mode (`0x08` in `POWER_CTL`), reads `DATAX0`/`DATAX1` (16-bit X-axis acceleration, −256 to +256), and maps the tilt threshold to a 10-bit LED pattern via `IOWR_ALTERA_AVALON_PIO_DATA`.

## Repository Structure

- `rtl/` — Top-level VHDL wrapper (`tp_nios_v.vhd`)
- `sopc/` — Platform Designer system definition (`nios.qsys`)
- `synt/` — Quartus Prime project files (`tp_nios_v.qpf`, `tp_nios_v.qsf`)
- `sim/` — Simulation files
- `soft/app/` — Embedded C application (`main.c`, `CMakeLists.txt`)

## Build & Run

1. Open `sopc/nios.qsys` in Platform Designer and generate HDL.
2. Open `synt/tp_nios_v.qpf` in Quartus Prime and compile to generate the `.sof` bitstream.
3. Program the FPGA via Quartus Programmer.
4. Build and download `soft/app/` using the Nios V / Ashling RiscFree IDE (`niosv-app` / `cmake`), then monitor output with `juart-terminal`.
