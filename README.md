# Flint

A mini tick-to-trade engine: C++ software plus a small Verilog pipeline.

## Run
    bash run.sh      # build, test, demo, benchmark (g++, C++17)
    bash sim.sh      # compare Verilog with C++ (Icarus Verilog)
    bash prove.sh    # formal checks (Yosys)

## Files
- `src/flint.hpp`: fixed-memory order book and risk gate
- `src/main.cpp`: replays orders and runs a simple strategy
- `tests/`: tests, the older map book, and the benchmark
- `hdl/`: risk gate and two-stage pipeline
- `sim/`: C++ model and Verilog testbench

## Orders file
`N id B|S price qty` new order, `C id` cancel, `KILL` kill switch.

## Limits
Simulation only, never run on an FPGA board. The pipeline keeps only the best
price per side and assumes orders fill fully. Data is made up. Prices 1..255.
The benchmark depends on the machine. The stale price check is in the
pipeline and its C++ model only. Timings include the clock's own overhead.

## Extras
- `hdl/book.v`: full-depth price-level book
- `hdl/trader.v`: book behind the risk gate, position limit proved on a small book (8 price levels)
- `data/btcusdt_sample.csv`: 5000 real BTCUSDT trades from 2018-04-07 (public domain, github.com/Nucs/cryptocurrency-ticks-data).
  Trades only, not full order book messages. Run: `python tools/convert.py data/btcusdt_sample.csv 1 > data/real.txt`
- `fpga.sh`: builds the small book for an iCE40 chip (Yosys, nextpnr); never run on a board
- `docs/NOTES.md`: study notes
- `site/index.html`: landing page
