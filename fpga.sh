set -e
yosys -q -p "read_verilog hdl/trader.v hdl/book.v hdl/risk_gate.v; chparam -set PW 3 trader; synth_ice40 -top trader -json trader.json"
nextpnr-ice40 --hx8k --package ct256 --json trader.json --pcf-allow-unconstrained --asc trader.asc 2>&1 | grep -E "ICESTORM_LC|Max frequency|ERROR"
