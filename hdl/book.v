// Full-depth price-level book: a quantity at every price 1..255 per side.
// One price level is matched per clock. No order ids in hardware.
module book #(parameter PW = 8) (
    input wire clk, input wire rst, input wire valid,
    input wire cancel, input wire buy, input wire ioc,  // ioc: never rests
    input wire [PW-1:0] price, input wire [7:0] qty,
    output wire ready, output reg done, output reg [15:0] traded,
    output reg [PW-1:0] best_bid, output reg [PW-1:0] best_ask,  // 0 = empty
    output reg [7:0] left
);
    localparam LV = 1 << PW;
    reg [15:0] bids [0:LV-1], asks [0:LV-1];
    reg busy, b, c, k;
    reg [PW-1:0] p;
    integer i;
    assign ready = !busy;
    always @* begin
        best_bid = 0; best_ask = 0;
        for (i = 1; i < LV; i = i + 1) if (bids[i] != 0) best_bid = i;
        for (i = LV-1; i >= 1; i = i - 1) if (asks[i] != 0) best_ask = i;
    end
    wire [PW-1:0] opp   = b ? best_ask : best_bid;
    wire        cross = opp != 0 && (b ? opp <= p : opp >= p);
    wire [15:0] avail = b ? asks[opp] : bids[opp];
    wire [15:0] take  = avail < left ? avail : left;
    wire [15:0] own   = b ? bids[p] : asks[p];
    always @(posedge clk) begin
        done <= 0;
        if (rst) begin
            busy <= 0; traded <= 0;
            for (i = 0; i < LV; i = i + 1) begin bids[i] <= 0; asks[i] <= 0; end
        end else if (!busy) begin
            if (valid) begin
                busy <= 1; c <= cancel; b <= buy; p <= price; left <= qty; k <= ioc; traded <= 0;
            end
        end else if (c) begin
            if (b) bids[p] <= own > left ? own - left : 16'd0;
            else   asks[p] <= own > left ? own - left : 16'd0;
            busy <= 0; done <= 1;
        end else if (left != 0 && cross) begin
            if (b) asks[opp] <= avail - take; else bids[opp] <= avail - take;
            left <= left - take; traded <= traded + take;
        end else begin
            if (!k && left != 0 && p != 0) begin
                if (b) bids[p] <= own + left; else asks[p] <= own + left;
            end
            busy <= 0; done <= 1;
        end
    end
endmodule
