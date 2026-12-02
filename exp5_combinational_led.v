// Experiment 5: Combinational switch-controlled LED.
// This is ON/OFF control, not periodic blinking.
module blinking_comb(
    input [3:0] sw,
    output [3:0] led
);

assign led = sw;

endmodule
