set -e
g++ -std=c++17 -O2 sim/model.cpp -o model
./model
iverilog -o pipe sim/tb.v hdl/pipeline.v hdl/risk_gate.v
vvp pipe
diff --strip-trailing-cr expected.txt rtl.txt && echo "C++ and Verilog match: $(wc -l < rtl.txt) orders"
g++ -std=c++17 -O2 sim/book_model.cpp -o book_model
./book_model
iverilog -o bookpipe sim/book_tb.v hdl/book.v
vvp bookpipe
diff --strip-trailing-cr book_exp.txt book_rtl.txt && echo "Full book matches: $(wc -l < book_rtl.txt) orders"
