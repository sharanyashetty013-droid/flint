module tb;
    reg clk = 0, rst = 1, valid = 0, cancel = 0, buy = 0;
    reg [7:0] price = 0, qty = 0;
    wire ready, done; wire [15:0] traded; wire [7:0] bb, ba;
    integer in, out, n, c, s, p, q;
    reg ioc = 0; wire [7:0] lf; integer o;
    book dut(clk, rst, valid, cancel, buy, ioc, price, qty, ready, done, traded, bb, ba, lf);
    always #5 clk = !clk;
    initial begin
        in = $fopen("book_in.txt", "r"); out = $fopen("book_rtl.txt", "w");
        repeat (3) @(negedge clk);
        rst = 0;
        n = $fscanf(in, "%d %d %d %d %d\n", c, s, p, q, o);
        while (n == 5) begin
            valid = 1; cancel = c; buy = s; price = p; qty = q; ioc = o;
            @(negedge clk);
            valid = 0;
            while (!done) @(negedge clk);
            $fwrite(out, "%0d %0d %0d\n", traded, bb, ba);
            n = $fscanf(in, "%d %d %d %d %d\n", c, s, p, q, o);
        end
        $finish;
    end
endmodule
