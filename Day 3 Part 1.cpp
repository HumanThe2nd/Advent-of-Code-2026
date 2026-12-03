/*
Advent of Code: Day 3 - Part 1
Author: Dan Shan
Created: Dec 3, 2026

brute force each valid square with 4 '#' using 3 nested loops
TC: O(N^3), N = 141
*/
#include <bits/stdc++.h>
typedef unsigned long long ll;
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n = 5, res = 0;
    vector<string> s(n + 1); 
    for(int i = 0; i < n; ++i) cin >> s[i];
    for(int i = 0; i < n; ++i) { // x
        for(int j = 0; j < n; ++j){ // y
            for(int k = 1; k < n; ++k) { // width
                if(i + k >= n || j + k >= n) continue;
                if(s[i][j] == '#' && s[i][j + k] == '#' && s[i + k][j] == '#' && s[i + k][j + k] == '#') ++res;
            }
            }
    }
    cout << res;
}
