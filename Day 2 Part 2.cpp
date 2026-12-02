/*
Advent of Code: Day 2 - Part 2
Author: Dan Shan
Created: Dec 2, 2026

- Order: r,o,y,g,b,v -> [0, 5]
- Count frequncy of each letter (indexed accordingly)
- Duplicate numbers -> 6, transitions -> 6 + (6 - index) -> 12 - index
*/
#include <bits/stdc++.h>
typedef unsigned long long ll;
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    vector<int> f(6, 0);
    for(int i = 0; i < s.size(); ++i) {
        if(s[i] == 'r') ++f[0];
        else if(s[i] == 'o') ++f[1];
        else if(s[i] == 'y') ++f[2];
        else if(s[i] == 'g') ++f[3];
        else if(s[i] == 'b') ++f[4];
        else ++f[5];
    }
    int li = 6, res = 0;
    res += f[0] * 6; // 6 each
    if(f[5]) { 
        res += (f[5] - 1) * 6 - li + 11;
        li = 5;
    }
    if(f[4]) { 
        res += (f[4] - 1) * 6 - li + 10;
        li = 4;
    }
    if(f[3]) { 
        res += (f[3] - 1) * 6 - li + 9;
        li = 3;
    }
    if(f[2]) { 
        res += (f[2] - 1) * 6 - li + 8;
        li = 2;
    }
    if(f[1]) { 
        res += (f[1] - 1) * 6 - li + 7;
        li = 1;
    }
    cout << res;
}
