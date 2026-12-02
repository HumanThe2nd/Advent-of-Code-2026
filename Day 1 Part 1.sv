/*
Advent of Code: Day 1 - Part 1
Author: Dan Shan
Created: Dec 2, 2026

- Frequency array of each number
- Queue of numbers for each frequency
- Queue elements in descending frequency 
*/
module day1_part1;
    localparam int N = 1963;
    initial begin
        int fd, ai;
        int q[N][$], res[$];
        int f[1000] = '{default:0};
        fd = $fopen("input.txt", "r");
        for (int i = 0; i < N; i++) begin
            void'($fscanf(fd, "%d", ai));
            ++f[ai];
        end
        for(int i = 0; i < 1000; i++)
            if(f[i] != 0) 
                q[f[i]].push_back(i);
        for(int i = N - 1; i >= 0; --i) begin
            for(int j = 0; j < q[i].size(); ++j) 
                res.push_back(q[i][j]);
        end
        $fclose(fd);
        $display("res: %0d", res[0] * res[1] * res[2]);
        $finish;
    end
endmodule
