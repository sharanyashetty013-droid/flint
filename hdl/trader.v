// Book behind the risk gate. mine=1: our order, risk checked and never rests.
// mine=0: market order, goes straight to the book.
module trader #(parameter PW = 8) (
    input wire clk, input wire rst, input wire valid, input wire mine,
    input wire kill, input wire buy,
    input wire [PW-1:0] price, input wire [7:0] qty,
    output wire ready, output wire done, output reg rejected,
    output wire [15:0] traded, output reg signed [7:0] pos,
    output wire [PW-1:0] best_bid, output wire [PW-1:0] best_ask
);
    reg killed, pend, side;
    reg [7:0] q;
    wire approve;
    wire [7:0] left;
    risk_gate gate(.kill(killed | kill), .buy(buy), .qty(qty), .pos(pos), .approve(approve));
    wire idle = ready && !pend;
    wire go = valid && idle && (!mine || approve);
    book #(.PW(PW)) bk(clk, rst, go, 1'b0, buy, mine, price, qty,
                       ready, done, traded, best_bid, best_ask, left);
    always @(posedge clk) begin
        rejected <= 0;
        if (rst) begin
            killed <= 0; pend <= 0; pos <= 0; side <= 0; q <= 0;
        end else begin
            if (kill) killed <= 1;
            if (valid && idle && mine && !approve) rejected <= 1;
            if (go && mine) begin pend <= 1; side <= buy; q <= qty; end
            if (pend && done) begin
                pend <= 0;
                pos <= side ? pos + $signed(traded[7:0]) : pos - $signed(traded[7:0]);
            end
        end
    end
`ifdef FORMAL
    wire signed [9:0] worst = side ? pos + $signed({2'b0, q}) : pos - $signed({2'b0, q});
    always @* begin
        assert (pos <= 8'sd10 && pos >= -8'sd10);
        if (pend) begin
            assert (worst <= 10'sd10 && worst >= -10'sd10);
            assert (!ready || done);
            assert ({1'b0, traded} + {9'b0, left} == {9'b0, q});
        end
    end
`endif
endmodule
