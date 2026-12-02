
module tb_lcd_display;

reg clk;
wire rs, rw, en;
wire [7:0] data;

lcd_display uut(
    .clk(clk),
    .rs(rs),
    .rw(rw),
    .en(en),
    .data(data)
);

initial
    clk = 0;

always #5 clk = ~clk;

initial
begin
    #1000000;
    $finish;
end

endmodule
