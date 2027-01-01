set -e
F="-std=c++17 -O2"
g++ $F src/main.cpp -o flint
g++ $F tests/test.cpp -o test
g++ $F tests/bench.cpp -o bench
./test
./flint data/orders.txt
./bench
