set -e
yosys -q -p "read_verilog -formal -DFORMAL hdl/risk_gate.v; prep -top risk_gate; flatten; sat -verify -prove-asserts"
echo "Risk gate rules proved"
yosys -q -p "read_verilog -formal -DFORMAL hdl/pipeline.v hdl/risk_gate.v; prep -top pipeline; flatten; async2sync; sat -verify -prove-asserts -tempinduct -set-init-zero"
echo "Pipeline position limit proved"
yosys -q -p "read_verilog -formal -DFORMAL hdl/trader.v hdl/book.v hdl/risk_gate.v; chparam -set PW 3 trader; prep -top trader; flatten; memory -nomap; memory_map; async2sync; opt; sat -verify -prove-asserts -tempinduct -seq 2 -set-init-zero"
echo "Book plus risk gate position limit proved (8 price levels)"
