/*
Advent of Code: Day 3 - Part 2
Author: Dan Shan
Created: Dec 3, 2026

brute force each valid square using 4 nested loops
TC: O(N^4), N = 141
*/
#include <bits/stdc++.h>
typedef unsigned long long ll;
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n = 141, res = 0;
    vector<string> s(n + 1); 
    for(int i = 0; i < n; ++i) cin >> s[i];
    for(int i = 0; i < n; ++i) { // x
        for(int j = 0; j < n; ++j){ // y
            for(int k = 1; k < n; ++k) { // width
            for(int d = 0; d < k; ++d){
                if(i + k >= n || j + k >= n) continue;
                if(s[i][j + d] == '#' && s[i + d][j + k] == '#' && s[i + k - d][j] == '#' && s[i + k][j + k - d] == '#') ++res;
            }
            }
            }
    }
    cout << res;
}
