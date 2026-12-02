module tb_blinking_comb;

reg [3:0] sw;
wire [3:0] led;

blinking_comb uut(
    .sw(sw),
    .led(led)
);

initial
begin
    sw = 4'b0000;
    #10;

    sw = 4'b0001;
    #10;

    sw = 4'b0011;
    #10;

    sw = 4'b0111;
    #10;

    sw = 4'b1111;
    #10;

    $finish;
end

endmodule
