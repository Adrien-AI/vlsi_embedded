
module lcd_display(
    input clk,
    output reg rs,
    output reg rw,
    output reg en,
    output reg [7:0] data
);

reg [3:0] state;
reg [4:0] count;
reg [19:0] delay;

always @(posedge clk)
begin
    if(delay < 100000)
        delay <= delay + 1;
    else
    begin
        delay <= 0;

        case(state)

        // LCD Initialization
        0: begin
            rs <= 0;
            rw <= 0;
            data <= 8'h38;
            en <= 1;
            state <= 1;
        end

        1: begin
            rs <= 0;
            data <= 8'h0C;
            en <= 1;
            state <= 2;
        end

        2: begin
            rs <= 0;
            data <= 8'h06;
            en <= 1;
            state <= 3;
        end

        3: begin
            rs <= 0;
            data <= 8'h01;
            en <= 1;
            state <= 4;
        end

        // First row position
        4: begin
            rs <= 0;
            data <= 8'h80;
            en <= 1;
            state <= 5;
            count <= 0;
        end

        // Display HELLO
        5: begin
            rs <= 1;
            rw <= 0;
            en <= 1;

            case(count)
                0: data <= "H";
                1: data <= "E";
                2: data <= "L";
                3: data <= "L";
                4: data <= "O";
                default: data <= " ";
            endcase

            if(count == 4)
                state <= 6;
            else
                count <= count + 1;
        end

        // Second row position
        6: begin
            rs <= 0;
            data <= 8'hC0;
            en <= 1;
            state <= 7;
            count <= 0;
        end

        // Display FPGA
        7: begin
            rs <= 1;
            rw <= 0;
            en <= 1;

            case(count)
                0: data <= "F";
                1: data <= "P";
                2: data <= "G";
                3: data <= "A";
                default: data <= " ";
            endcase

            if(count == 3)
                state <= 8;
            else
                count <= count + 1;
        end

        8: begin
            en <= 0;
        end

        endcase
    end
end

endmodule
