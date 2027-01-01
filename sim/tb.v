// Feeds ticks.txt into the pipeline, one per clock, and logs its orders.
module tb;
    reg clk = 0, rst = 1, valid = 0, kill = 0, is_ask = 0;
    reg [7:0] price = 0, qty = 0;
    wire out_valid, out_buy;
    wire [7:0] out_qty, out_price;
    integer in, out, n, k, a, p, q;

    pipeline dut(clk, rst, valid, kill, is_ask, price, qty,
                 out_valid, out_buy, out_qty, out_price);
    always #5 clk = !clk;
    always @(negedge clk)
        if (out_valid) $fwrite(out, "%0d %0d %0d\n", out_buy, out_qty, out_price);

    initial begin
        in = $fopen("ticks.txt", "r");
        out = $fopen("rtl.txt", "w");
        repeat (3) @(negedge clk);
        rst = 0;
        n = $fscanf(in, "%d %d %d %d\n", k, a, p, q);
        while (n == 4) begin
            valid = 1; kill = k; is_ask = a; price = p; qty = q;
            @(negedge clk);
            n = $fscanf(in, "%d %d %d %d\n", k, a, p, q);
        end
        valid = 0;
        repeat (5) @(negedge clk);
        $finish;
    end
endmodule
