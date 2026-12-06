/*
Advent of Code: Day 6 - Part 2
Author: Dan Shan
Created: Dec 6, 2026

- Build adjacency matrix
- Build grid using corners
- Find offset with Cramer's rule
- Compute the location of 2026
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
    int corner = -1, t = 0;
    for(int i = 0; i < SZ; ++i) { // push corner lights
        if(adj[i].size()) ++t;
        if(corner == -1 && adj[i].size() == 2) corner = i;
    }
    vector<int> v(SZ, 0);
    vector<vector<int>> g(1, {corner});
    v[corner] = 1;
    int c = 1;
    while(g[0].size() == 1 || adj[g[0].back()].size() != 2) { // top row
        int u = g[0].back();
        for(int x : adj[u]) {
            if(!v[x] && adj[x].size() < 4) {
                g[0].push_back(x); 
                v[x] = 1; 
                ++c;
                break;
            }
        }
    }
    while(c < t) { // remaining rows
        vector<int> r;
        for (int x: g.back()) {
            for (int y : adj[x]) if (!v[y]) {
                r.push_back(y);
                v[y] = 1;
                ++c;
                break;
            }
        }
        g.push_back(r);
    }
    vector<double> px(SZ), py(SZ);
    for (int i = 0; i < g.size(); ++i)
        for (int j = 0; j < g[i].size(); ++j)
            px[g[i][j]] = j, py[g[i][j]] = i;

    double ux = px[2] - px[1], uy = py[2] - py[1]; // offsets from light 1 to 2 and 3 
    double vx = px[3] - px[1], vy = py[3] - py[1];
    double wx = px[2026] - px[1], wy = py[2026] - py[1];
    double det = ux * vy - uy * vx; // Cramer's rule: a = det(Ai) / det(A) 
    double a = (wx * vy - wy * vx) / det;
    double b = (ux * wy - uy * wx) / det;
    double X = 47 + a * (29 - 47) + b * (56 - 47); // Compute coords
    double Y = 30 + a * (59 - 30) + b * (35 - 30);
    cout << X << ',' << Y << '\n';
}
