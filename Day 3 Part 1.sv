/*
Advent of Code: Day 3 - Part 1
Author: Dan Shan
Created: Dec 3, 2026

- brute force each valid square with 4 '#' using 3 nested loops
- TC: O(N^3), N = 141
*/
module day3_part1;
    localparam int N = 141;
    initial begin
        int fd; // file descriptor
        int res = 0;
        string line[N]; // line buffer

        fd = $fopen("input.txt", "r");
        for (int i = 0; i < N; ++i) begin
            void'($fgets(line[i], fd));
        end
        $fclose(fd);
        for(int i = 0; i < N; ++i) begin // x
            for(int j = 0; j < N; ++j) begin // y
                for(int k = 1; k < N; ++k) begin // width
                    if(i + k >= N || j + k >= N) continue;
                    if(line[i][j] == "#" && line[i][j + k] == "#" && line[i + k][j] == "#" && line[i + k][j + k] == "#") ++res;
                end
            end
        end

        $display("res: %0d", res);
        $finish;
    end
endmodule
