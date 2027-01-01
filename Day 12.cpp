/*
Advent of Code: Day 12 - Part 1
Author: Dan Shan
Created: Dec 12, 2026

Observation:
- Only location and distance between each pair of doors matter
- rooms are always odd width -> assume only one path per pairwise side in expanded 

Approach:
- For each grid:
-   Dijkstra's to compute pairwise distance between pair of doors
-   Store the grid as a struct with door location and pairwise distances
- Repeat recursively, until depth 8 for room T is reached
*/
#include <bits/stdc++.h>
typedef long long ll;
using namespace std;
const int N = 36, W = 19; // # of rooms, width of rooms
const ll MM = 2e18;
int dr[4] = {0, -1, 0, 1}, dc[4] = {-1, 0, 1, 0}; // left, up, right, down
pair<int, int> doorPos(int d, int n) {
    int h = n / 2, r[4] = {h, 0, h, n - 1}, c[4] = {0, h, n - 1, h};
    return {r[d], c[d]};
}
struct grid{ // 0: left, 1: up, 2: right, 3: down
    ll d[10][4][4]; // depth, start door, end door
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<int> codes(N);
    vector<grid> room(255);
    vector<vector<string>> rec(255, vector<string>(W)), mun(255, vector<string>(W));
    for(int i = 0; i < N; ++i) {
        string ci;
        cin >> ci >> ci;
        codes[i] = ci[1];
        fill(&room[codes[i]].d[0][0][0], &room[codes[i]].d[0][0][0] + 160, MM);
        for(auto &x: rec[codes[i]]) cin >> x;
        for(auto &x: mun[codes[i]]) cin >> x;
    }

    auto node = [&](int r, int c, int d) { // encode row, col, door#
        return (r * W + c) * 4 + d; 
    };
    auto par = [&](int d) { // parent's door
        auto [r, c] = doorPos(d, W); 
        return node(r, c, d); 
    };
    auto dijkstra = [&](const vector<string>& g, int lvl, const vector<int>& src) {
        vector<ll> dist(W * W * 4, MM);
        priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<>> pq;
        for (int s : src) { dist[s] = 0; pq.push({0, s}); }
        while (!pq.empty()) {
            auto top = pq.top(); pq.pop();
            ll du = top.first; int u = top.second;
            int k = u % 4, c = u / 4 % W, r = u / 4 / W;
            if (du > dist[u] || (lvl < 0 && g[r][c] == '#')) continue;
            auto relax = [&](int v, ll w) { if (du + w < dist[v]) pq.push({dist[v] = du + w, v}); };
            for (int b = 0; b < 4; ++b) {                      // inside the child
                ll w = lvl < 0 ? 0 : room[g[r][c]].d[lvl][k][b];
                if (w < MM) relax(node(r, c, b), w);
            }
            int nr = r + dr[k], nc = c + dc[k];                // cross to neighbor
            if (nr >= 0 && nc >= 0 && nr < W && nc < W) relax(node(nr, nc, (k + 2) % 4), 1);
        }
        return dist;
    };

    for(int k = 0; k < 9; ++k) // each level
        for(int code : codes) // each room
            for(int a = 0; a < 4; ++a) {
                auto dist = dijkstra(k ? rec[code] : mun[code], k - 1, {par(a)});
                for (int b = 0; b < 4; ++b) room[code].d[k][a][b] = dist[par(b)];
            }

    vector<int> src;
    for (int r = 0; r < W; ++r) src.push_back(node(r, 0, 0));
    auto dist = dijkstra(rec['T'], 8, src);
    ll res = MM;
    for (int r = 0; r < W; ++r) res = min(res, dist[node(r, W - 1, 2)]);
    cout << res << "\n";
}
