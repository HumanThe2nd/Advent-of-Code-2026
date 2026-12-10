/*
Advent of Code: Day 10 - Part 2
Author: Dan Shan
Created: Dec 10, 2026

- Create a hash function for each set of robot coordinates
- Maintain unordered map of minimal distance to each hash
- Run A* to find the cheapest to each grid
- A* Priority = t + (max robot dist to nearest shelter)

Stole a hash function: https://codeforces.com/blog/entry/62393
*/
#include <bits/stdc++.h>
#pragma GCC optimize("O2")
typedef long long ll;
using namespace std;
typedef tuple<ll, ll, vector<int>, vector<int>> T;
const int N = 5; // number of grids
const int dx[4] = {-1, 0, 1, 0}, dy[4] = {0, -1, 0, 1};
struct custom_hash { // stolen hash method
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }
    size_t operator()(uint64_t x) const {
        static const uint64_t FIXED_RANDOM = chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }
};
uint64_t coord_hash(const vector<int>& x, const vector<int>& y) { // use method on coords
    uint64_t h = 0;
    for(int i = 0; i < x.size(); ++i) //
        h = custom_hash::splitmix64(h ^ ((uint64_t)x[i] << 16 | (uint32_t)y[i]));
    return h;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll res = 1;
    for(int _ = 0; _ < N; ++_) {
        ll mn = 2e18;
        int n = 0, m;
        vector<string> s;
        vector<int> vx, vy, vt;
        do { // input grid
            string si;
            cin >> si;
            m = si.size();
            s.emplace_back(si);
            for(int i = 0; i < m; ++i) {
                if(si[i] == '@') {
                    vx.emplace_back(n);
                    vy.emplace_back(i);
                }
            }
            ++n;
        } while(n == 1 || s.back() != string(m, '#'));
        vector<vector<int>> d(n, vector<int>(m, 1e9));
        queue<pair<int,int>> dq;
        for(int r = 0; r < n; ++r) for(int c = 0; c < m; ++c)
            if(s[r][c] == 'S') { d[r][c] = 0; dq.push({r, c}); }
        while(dq.size()) {
            auto [r, c] = dq.front(); dq.pop();
            for(int k = 0; k < 4; ++k) {
                int r2 = r + dx[k], c2 = c + dy[k];
                if(s[r2][c2] != '#' && d[r2][c2] > d[r][c] + 1) { d[r2][c2] = d[r][c] + 1; dq.push({r2, c2}); }
            }
        }
        auto h = [&](const vector<int>& x, const vector<int>& y) {
            ll r = 0; for(int j = 0; j < x.size(); ++j) r = max(r, (ll)d[x[j]][y[j]]); return r;
        };
        priority_queue<T, vector<T>, greater<T>> pq;
        unordered_map<uint64_t, ll, custom_hash> v;
        pq.emplace(h(vx, vy), 0, vx, vy);
        while(pq.size()) {
            auto [f, ti, xi, yi] = pq.top(); pq.pop();
            uint64_t key = coord_hash(xi, yi);
            if(v.find(key) != v.end()) continue; // already visited
            v[key] = ti;
            int success = 1;
            for(int i = 0; i < xi.size(); ++i) { // success if all make it
                if(s[xi[i]][yi[i]] != 'S') success = 0;
            }
            if(success) { // minimal path found
                mn = ti;
                break;
            }
            for(int i = 0; i < 4; ++i) { // each dir
                vector<int> xf = xi, yf = yi;
                for(int j = 0; j < xi.size(); ++j) { // update each element
                    int xfj = xi[j] + dx[i], yfj = yi[j] + dy[i];
                    if(!xfj || !yfj || xfj >= n - 1 || yfj >= m - 1
                    || s[xfj][yfj] == '#') continue; // invalid move
                    xf[j] = xfj;
                    yf[j] = yfj;
                }
                uint64_t key2 = coord_hash(xf, yf);
                if(v.find(key2) != v.end()) continue; // already visited
                pq.emplace(ti + 1 + h(xf, yf), ti + 1, xf, yf);
            }
        }
        res *= mn;
    }
    cout << res;
}
