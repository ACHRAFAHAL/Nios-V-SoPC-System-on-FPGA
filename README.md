# Nios V SoPC System on FPGA

An Intel/Altera Nios V (RISC-V) softcore processor system built with Platform Designer (Qsys) and Quartus Prime, demonstrating hardware/software co-design on FPGA.

## Repository Structure

- `rtl/` — Top-level VHDL wrapper (`tp_nios_v.vhd`)
- `sopc/` — Platform Designer system definition (`.qsys`)
- `synt/` — Quartus Prime project files (`.qpf`, `.qsf`, `.sdc`)
- `sim/` — Simulation files
- `soft/app/` — Embedded C application running on Nios V

## Build & Run

1. Open `sopc/nios.qsys` in Platform Designer and generate HDL.
2. Open the Quartus project in `synt/` and compile to generate the `.sof` bitstream.
3. Program the FPGA via Quartus Programmer.
4. Build and download the firmware in `soft/app/` using the Nios V / Ashling RiscFree IDE or `niosv-app` / `cmake`.
