/*
Advent of Code: Day 2 - Part 1
Author: Dan Shan
Created: Dec 2, 2026

- Order: r,o,y,g,b,v -> [0, 5]
- Add distance from each waypoint to the next using modulus
*/
module day2_part1;
    initial begin
        int fd, c; // file descriptor, current character
        int res = 0, l = 0;
        fd = $fopen("input.txt", "r");
        c = $fgetc(fd);
        while (c != -1 && c != "\n") begin
            int ai, di;
            ai = 0;
            if(c == "o") ai = 1;
            else if(c == "y") ai = 2;
            else if(c == "g") ai = 3;
            else if(c == "b") ai = 4;
            else if(c == "v") ai = 5;
            di = (ai - l + 6) % 6;
            if(!di) di = 6;
            l = ai;
            res += di;
            c = $fgetc(fd);
        end

        $fclose(fd);
        $display("res: %0d", res);
        $finish;
    end
endmodule
