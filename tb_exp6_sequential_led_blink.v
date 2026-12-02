
module tb_switch_sequential;

reg clk;
reg [3:0] sw;
wire [3:0] led;

switch_sequential uut(
    .clk(clk),
    .sw(sw),
    .led(led)
);

// Clock generation
initial
    clk = 0;

always #5 clk = ~clk;

initial
begin
    sw = 4'b0000;
    #20;

    sw = 4'b0001;
    #20;

    sw = 4'b0011;
    #20;

    sw = 4'b0111;
    #20;

    sw = 4'b1111;
    #20;

    $finish;
end

endmodule
