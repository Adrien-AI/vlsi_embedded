module switch_sequential(
    input clk,
    input [3:0] sw,
    output reg [3:0] led
);

always @(posedge clk)
begin
    led <= sw;
end

endmodule
