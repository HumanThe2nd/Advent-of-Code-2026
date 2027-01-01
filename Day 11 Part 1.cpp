/*
Advent of Code: Day 11 - Part 1
Author: Dan Shan
Created: Dec 11, 2026

Simple (but annoying) implementation problem 
Note: 32 bit int overflow -> use long long
*/
#include <bits/stdc++.h>
#pragma GCC optimize("O3")
typedef long long ll;
const int N = 200;
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll acc = 2026;
    for(int i = 0; i < N; ++i) {
        string line, op;
        getline(cin, line);
        istringstream iss(line);
        ll accf;
        iss >> op >> op >> op; // skip "acc ="
        if(op[0] == 'a') { // acc += input
            iss >> op >> op; // skip "+"
            accf = acc + stoll(op);
        }
        else { // acc = input - acc
            accf = stoll(op) - acc;
            iss >> op >> op; // skip "- acc"
        }
        if(iss >> op) { // if statement
            string ni;
            iss >> op >> op >> ni;
            if((op[0] == '<' && acc < stoll(ni)) || (op[0] == '>' && acc > stoll(ni))) acc = accf;
        }
        else acc = accf; // always set otherwise
    }
    cout << acc;
}
