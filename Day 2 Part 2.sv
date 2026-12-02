/*
Advent of Code: Day 2 - Part 2
Author: Dan Shan
Created: Dec 2, 2026

- Order: r,o,y,g,b,v -> [0, 5]
- Count frequncy of each letter (indexed accordingly)
- Duplicate numbers -> 6, transitions -> 6 + (6 - index) -> 12 - index
*/
module day2_part2;
    initial begin
        int fd, c; // file descriptor, current character
        int res = 0;
        int li = 6, f[6] = '{default:0};
        fd = $fopen("input.txt", "r");
        c = $fgetc(fd);
        while (c != -1 && c != "\n") begin
            if(c == "r") ++f[0];
            else if(c == "o") ++f[1];
            else if(c == "y") ++f[2];
            else if(c == "g") ++f[3];
            else if(c == "b") ++f[4];
            else if(c == "v") ++f[5];
            c = $fgetc(fd);
        end
        $fclose(fd);

        res += f[0] * 6; // 6 each
        if(f[5] != 0) begin
            res += (f[5] - 1) * 6 - li + 11;
            li = 5;
        end
        if(f[4] != 0) begin
            res += (f[4] - 1) * 6 - li + 10;
            li = 4;
        end
        if(f[3] != 0) begin
            res += (f[3] - 1) * 6 - li + 9;
            li = 3;
        end
        if(f[2] != 0) begin
            res += (f[2] - 1) * 6 - li + 8;
            li = 2;
        end
        if(f[1] != 0) begin
            res += (f[1] - 1) * 6 - li + 7;
            li = 1;
        end
        $display("res: %0d", res);
        $finish;
    end
endmodule
