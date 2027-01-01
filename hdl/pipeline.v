// Tick -> stage 1: store best price -> stage 2: strategy + risk gate -> order
// Simplification: an approved order is assumed to fill fully.
module pipeline(
    input  wire       clk,
    input  wire       rst,
    input  wire       valid,
    input  wire       kill,
    input  wire       is_ask,
    input  wire [7:0] price,
    input  wire [7:0] qty,
    output reg        out_valid,
    output reg        out_buy,
    output reg  [7:0] out_qty,
    output reg  [7:0] out_price
);
    reg [7:0] bid_p, bid_q, ask_p, ask_q;
    reg       s1, killed;
    reg [3:0] bid_age, ask_age;     // ticks since each price was updated
    reg signed [7:0] pos;

    function [7:0] min5(input [7:0] x);
        min5 = x < 8'd5 ? x : 8'd5;
    endfunction

    wire want_buy  = ask_q != 0 && ask_p <= 8'd99 && ask_age <= 4'd8;
    wire want_sell = !want_buy && pos > 0 && bid_q != 0 && bid_p >= 8'd103
                     && bid_age <= 4'd8;
    wire [7:0] have = pos > 0 ? pos : 8'd0;
    wire [7:0] size = want_buy ? min5(ask_q) : min5(bid_q < have ? bid_q : have);
    wire approve;

    risk_gate gate(.kill(killed), .buy(want_buy), .qty(size), .pos(pos), .approve(approve));
    wire fire = s1 && (want_buy || want_sell) && approve;

    always @(posedge clk) begin
        if (rst) begin
            {bid_p, bid_q, ask_p, ask_q} <= 0;
            {s1, killed, out_valid, out_buy, out_qty, out_price} <= 0;
            pos <= 0;
            {bid_age, ask_age} <= 0;
        end else begin
            s1 <= valid;
            if (valid) begin
                if (kill) killed <= 1;
                if (is_ask) begin
                    ask_p <= price; ask_q <= qty; ask_age <= 0;
                    if (bid_age != 4'd15) bid_age <= bid_age + 1;
                end else begin
                    bid_p <= price; bid_q <= qty; bid_age <= 0;
                    if (ask_age != 4'd15) ask_age <= ask_age + 1;
                end
            end
            out_valid <= fire;
            if (fire) begin
                out_buy   <= want_buy;
                out_qty   <= size;
                out_price <= want_buy ? ask_p : bid_p;
                pos <= want_buy ? pos + $signed(size) : pos - $signed(size);
            end
        end
    end
`ifdef FORMAL
    always @* assert (pos <= 8'sd10 && pos >= -8'sd10);
`endif
endmodule
