/*
Advent of Code: Day 5 - Part 1
Author: Dan Shan
Created: Dec 5, 2026

Brute force buttons
*/
#include <bits/stdc++.h>
#include <string>
typedef unsigned long long ll;
using namespace std;
const int N = 9;
int oct(int n){
    // Handle the special case of 0
    if (n == 0){
        return 0;
    }

    int octal[sizeof(n) * 8];
    int i = 0;

    // Store octal digits as remainders
    while (n > 0){
        octal[i] = n % 8;
        n /= 8;
        i++;
    }
    string res = "";
    // Print octal digits in reverse order
    for (int j = i - 1; j >= 0; j--) {
        res.push_back(octal[j] + '0');
    }
    return stoi(res);
}
int flip(int ai, char old, char nw) {
    string res = to_string(ai);
    for(int i = 0; i < res.size(); ++i) {
        if(res[i] == old) res[i] = nw;
    }
    return stoi(res);
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<string> s(N);
    for(int i = 0; i < N; ++i) {
        cin >> s[i];
        s[i] = s[i].substr(1, s[i].size() - 2); // remove brackets
    }
    set<int> v;
    for(int i = 0; i < N; ++i) {
        int ai = 0;
        if(s[i][0] == 'o') ai = oct(ai);
        else if(s[i][0] == '*') ai *= stoi(s[i].substr(1));
        else if(s[i][0] == '/') ai /= stoi(s[i].substr(1));
        else if(s[i][0] == 'b') ai /= 10;
        else if(s[i].size() > 2) ai = flip(ai, s[i][0], s[i][3]);
        else ai = ai * 10 + (s[i][0] - '0');
        for(int j = 0; j < N; ++j) {
            int bi = ai;
            if(s[j][0] == 'o') bi = oct(bi);
            else if(s[j][0] == '*') bi *= stoi(s[j].substr(1));
            else if(s[j][0] == '/') bi /= stoi(s[j].substr(1));
            else if(s[j][0] == 'b') bi /= 10;
            else if(s[j].size() > 2) bi = flip(bi, s[j][0], s[j][3]);
            else bi = bi * 10 + (s[j][0] - '0');
            for(int k = 0; k < N; ++k) {
                int ci = bi;
                if(s[k][0] == 'o') ci = oct(ci);
                else if(s[k][0] == '*') ci *= stoi(s[k].substr(1));
                else if(s[k][0] == '/') ci /= stoi(s[k].substr(1));
                else if(s[k][0] == 'b') ci /= 10;
                else if(s[k].size() > 2) ci = flip(ci, s[k][0], s[k][3]);
                else ci = ci * 10 + (s[k][0] - '0');
                v.insert(ci);
            }
        }
    }
    int res = 0;
    for(auto x: v) res += x;
    cout << res;
}
