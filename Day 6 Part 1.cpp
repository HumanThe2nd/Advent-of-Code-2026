/*
Advent of Code: Day 6 - Part 1
Author: Dan Shan
Created: Dec 6, 2026

- Build adjacency matrix
- Find 4 corners (only 2 adjacent lights)
- BFS from corners, storing the last node
- The middle light will be the last light visited
- TC: O(N + SZ), N: input lines, SZ: number of nodes (upper bounded)
*/
#include <bits/stdc++.h>
typedef unsigned long long ll;
using namespace std;
const int N = 1557, SZ = 10000;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<vector<int>> adj(SZ);
    for(int i = 0; i < N; ++i) { // build graph
        string s;
        cin >> s;
        int start = 0, len = 0;
        for(int j = 0; j < s.size(); ++j) { // dash
            if(s[j] == '-') {
                len = j; break;
            }
        }
        int ai = stoi(s.substr(start, len));
        start = len + 1;
        for(int j = start; j < s.size(); ++j) {
            if(s[j] == ',') {
                int bi = stoi(s.substr(start, j - start));
                adj[ai].emplace_back(bi);
                adj[bi].emplace_back(ai);
                start = j + 1;
            }
        }
        int bi = stoi(s.substr(start));
        adj[ai].emplace_back(bi);
        adj[bi].emplace_back(ai);
    }
    vector<int> d(SZ, -1);
    queue<int> q;
    for(int i = 0; i < SZ; ++i) { // find corners
        if(adj[i].size() == 2) {
            d[i] = 0;
            q.push(i);
        }
    }
    int last = -1;
    while(!q.empty()) { // bfs
        int u = q.front(); q.pop();
        last = u;
        for(int v : adj[u]) {
            if(d[v] == -1) {
                d[v] = d[u] + 1;
                q.push(v);
            }
        }
    }
    cout << last << '\n';
}
