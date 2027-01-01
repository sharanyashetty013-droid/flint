// Risk gate: an order passes only if every rule holds.
module risk_gate(
    input  wire              kill,
    input  wire              buy,
    input  wire        [7:0] qty,
    input  wire signed [7:0] pos,
    output wire              approve
);
    wire signed [9:0] q     = $signed({2'b00, qty});
    wire signed [9:0] p     = pos;
    wire signed [9:0] after = buy ? p + q : p - q;
    assign approve = !kill && qty != 0 && qty <= 8'd100
                     && after <= 10'sd10 && after >= -10'sd10;
`ifdef FORMAL
    always @* begin
        if (kill)         assert (!approve);
        if (qty > 8'd100) assert (!approve);
        if (qty == 0)     assert (!approve);
        if (approve)      assert (after <= 10'sd10 && after >= -10'sd10);
    end
`endif
endmodule
