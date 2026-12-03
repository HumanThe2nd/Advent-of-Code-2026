/*
Advent of Code: Day 3 - Part 2
Author: Dan Shan
Created: Dec 3, 2026

brute force each valid square using 4 nested loops
TC: O(N^4), N = 141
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
            for(int j = 0; j < N; ++j) begin// y
                for(int k = 1; k < N; ++k) begin // width
                    for(int d = 0; d < k; ++d) begin
                        if(i + k >= N || j + k >= N) continue;
                        if(line[i][j + d] == "#" && line[i + d][j + k] == "#" && 
                        line[i + k - d][j] == "#" && line[i + k][j + k - d] == "#") ++res;
                    end
                end
            end
        end

        $display("res: %0d", res);
        $finish;
    end
endmodule
