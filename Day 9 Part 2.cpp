/*
Advent of Code: Day 9 - Part 2
Author: Dan Shan
Created: Dec 9, 2026

- Rebuild the board
    - part 1:
    - push all missing elements into a queue
    - bfs for solvable elements 
    - part 2 (Hamiltonion path):
    - try another bfs from each open wire to another
- Calculate cost of each piece
*/
#include <bits/stdc++.h>
typedef long long ll;
using namespace std;
const int N = 140;
const int dx[4] = {-1, 0, 1, 0}, dy[4] = {0, -1, 0, 1};
const char *s[4] = {"|LJ", "-7J", "|7F", "-FL"};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<string> g(N);
    for(int i = 0; i < N; ++i) {
        cin >> g[i];
    }
    ll res = 0;
    queue<int> qx, qy;
    for(int i = 0; i < N; ++i) { // push missing cells
        for(int j = 0; j < N; ++j) {
            if(g[i][j] != '.') continue; // already known
            qx.emplace(i);
            qy.emplace(j);
        }
    }
    while(qx.size()) {
        int x = qx.front(), y = qy.front();
        qx.pop(); qy.pop();
        if(g[x][y] != '.') continue; // already solved
        int blocked = 0, connected = 0;
        int up = 0, lf = 0, dn = 0, rt = 0; // 1 = connected, -1 = blocked
        if(x) { // above
            if(g[x - 1][y] == '-' || g[x - 1][y] == 'L' || g[x - 1][y] == 'J' || g[x - 1][y] == '#') ++blocked, up = -1;
            else if(g[x - 1][y] != '.') ++connected, up = 1;
        }
        else ++blocked, up = -1;
        if(y) { // left
            if(g[x][y - 1] == '|' || g[x][y - 1] == '7' || g[x][y - 1] == 'J' || g[x][y - 1] == '#') ++blocked, lf = -1;
            else if(g[x][y - 1] != '.') ++connected, lf = 1;
        }
        else ++blocked, lf = -1;
        if(x < N - 1) { // below
            if(g[x + 1][y] == '-' || g[x + 1][y] == '7' || g[x + 1][y] == 'F' || g[x + 1][y] == '#') ++blocked, dn = -1;
            else if(g[x + 1][y] != '.') ++connected, dn = 1;
        }
        else ++blocked, dn = -1;
        if(y < N - 1) { // right
            if(g[x][y + 1] == '|' || g[x][y + 1] == 'L' || g[x][y + 1] == 'F' || g[x][y + 1] == '#') ++blocked, rt = -1;
            else if(g[x][y + 1] != '.') ++connected, rt = 1;
        }
        else ++blocked, rt = -1;
        if(blocked < 2 && connected < 2) continue; // not solvable yet

        auto in = [&](int s) { // does this cell use side s?
            if(connected > 1) { // find neighbors
                return s == 1;
            }
            else { // find unblocked
                return s != -1;
            }
        };
        if(in(lf) && in(up)) g[x][y] = 'J'; // left up
        else if(in(lf) && in(rt)) g[x][y] = '-'; // left right
        else if(in(lf) && in(dn)) g[x][y] = '7'; // left down
        else if(in(up) && in(rt)) g[x][y] = 'L'; // up right
        else if(in(up) && in(dn)) g[x][y] = '|'; // up down
        else g[x][y] = 'F'; // down right

        // solvable neighbors
        if(x && g[x - 1][y] == '.') qx.emplace(x - 1), qy.emplace(y);
        if(y && g[x][y - 1] == '.') qx.emplace(x), qy.emplace(y - 1);
        if(x < N - 1 && g[x + 1][y] == '.') qx.emplace(x + 1), qy.emplace(y);
        if(y < N - 1 && g[x][y + 1] == '.') qx.emplace(x), qy.emplace(y + 1);
    }
    auto opens = [](char c, int d) { // s[d] contains c
        return strchr(s[d], c) != nullptr;
    };
    int t = 0; // loop length
    for(int i = 0; i < N; ++i)
        for(int j = 0; j < N; ++j)
            if(g[i][j] != '#') ++t;

    // follow the wire from (x,y) going d: first '.' reached, or (x,y) if it loops back
    auto walk = [&](int x, int y, int d, int &len) {
        int sx = x, sy = y;
        len = 0;
        while(true) {
            x += dx[d], y += dy[d], ++len;
            if((x == sx && y == sy) || g[x][y] == '.') return make_pair(x, y);
            int back = d ^ 2;
            for(int k = 0; k < 4; ++k) if(k != back && opens(g[x][y], k)) { d = k; break; }
        }
    };

    auto bfs = [&]() { // BFS
        queue<int> qx, qy;
        for(int i = 0; i < N; ++i) // push missing cells
            for(int j = 0; j < N; ++j)
                if(g[i][j] == '.') qx.emplace(i), qy.emplace(j);
        while(qx.size()) {
            int x = qx.front(), y = qy.front();
            qx.pop(); qy.pop();
            if(g[x][y] != '.') continue; // already solved
            int blocked = 0, connected = 0;
            int up = 0, lf = 0, dn = 0, rt = 0; // 1 = connected, -1 = blocked
            if(x) { // above
            if(g[x - 1][y] == '-' || g[x - 1][y] == 'L' || g[x - 1][y] == 'J' || g[x - 1][y] == '#') ++blocked, up = -1;
            else if(g[x - 1][y] != '.') ++connected, up = 1;
            }
            else ++blocked, up = -1;
            if(y) { // left
                if(g[x][y - 1] == '|' || g[x][y - 1] == '7' || g[x][y - 1] == 'J' || g[x][y - 1] == '#') ++blocked, lf = -1;
                else if(g[x][y - 1] != '.') ++connected, lf = 1;
            }
            else ++blocked, lf = -1;
            if(x < N - 1) { // below
                if(g[x + 1][y] == '-' || g[x + 1][y] == '7' || g[x + 1][y] == 'F' || g[x + 1][y] == '#') ++blocked, dn = -1;
                else if(g[x + 1][y] != '.') ++connected, dn = 1;
            }
            else ++blocked, dn = -1;
            if(y < N - 1) { // right
                if(g[x][y + 1] == '|' || g[x][y + 1] == 'L' || g[x][y + 1] == 'F' || g[x][y + 1] == '#') ++blocked, rt = -1;
                else if(g[x][y + 1] != '.') ++connected, rt = 1;
            }
            else ++blocked, rt = -1;

            if(connected) {
                int *st[4] = {&up, &lf, &dn, &rt};
                int d = 0, len;
                while(*st[d] != 1) ++d;
                auto [ex, ey] = walk(x, y, d, len);
                if(ex == x && ey == y) { // both connected sides are one path
                    if(len != t) return false;
                }
                else if(connected == 1 && len + 1 != t) { // linking to its own far end
                    for(int k = 0; k < 4; ++k)
                        if(*st[k] == 0 && x + dx[k] == ex && y + dy[k] == ey) *st[k] = -1, ++blocked;
                }
            }
            if(blocked > 2 || connected > 2) return false; // new: impossible cell
            if(blocked < 2 && connected < 2) continue; // not solvable yet

            auto in = [&](int s) { // does this cell use side s?
                if(connected > 1) return s == 1;
                else return s != -1;
            };
            if(in(lf) && in(up)) g[x][y] = 'J'; // left up
            else if(in(lf) && in(rt)) g[x][y] = '-'; // left right
            else if(in(lf) && in(dn)) g[x][y] = '7'; // left down
            else if(in(up) && in(rt)) g[x][y] = 'L'; // up right
            else if(in(up) && in(dn)) g[x][y] = '|'; // up down
            else g[x][y] = 'F'; // down right

            if(x && g[x - 1][y] == '.') qx.emplace(x - 1), qy.emplace(y);
            if(y && g[x][y - 1] == '.') qx.emplace(x), qy.emplace(y - 1);
            if(x < N - 1 && g[x + 1][y] == '.') qx.emplace(x + 1), qy.emplace(y);
            if(y < N - 1 && g[x][y + 1] == '.') qx.emplace(x), qy.emplace(y + 1);

            for(int k = 0; k < 4; ++k) {
                if(!opens(g[x][y], k)) continue;
                int len;
                auto [ex, ey] = walk(x, y, k, len);
                if(g[ex][ey] == '.') qx.emplace(ex), qy.emplace(ey);
            }
        }
        return true;
    };

    function<bool()> solve = [&]() {
        if(!bfs()) return false;
        int x = -1, y = -1;
        for(int i = 0; i < N && x < 0; ++i)
            for(int j = 0; j < N; ++j)
                if(g[i][j] == '.') { x = i, y = j; break; }
        if(x < 0) return true; // fully solved
        auto save = g;
        for(char c : string("|-F7LJ")) {
            bool ok = true;
            for(int d = 0; d < 4; ++d) {
                int nx = x + dx[d], ny = y + dy[d];
                bool wall = nx < 0 || ny < 0 || nx >= N || ny >= N || g[nx][ny] == '#';
                bool back = !wall && opens(g[nx][ny], d ^ 2); // neighbor points at us
                if(opens(c, d) ? wall || (g[nx][ny] != '.' && !back) : back) ok = false;
            }
            if(!ok) continue;
            g[x][y] = c;
            if(solve()) return true;
            g = save; // revert
        }
        return false;
    };
    solve();
    for(int i = 0; i < N; ++i) { // Compute cost
        for(int j = 0; j < N; ++j) {
            ll base = 1 + i + 1000 * j;
            if(g[i][j] == '|') res += base << 1LL;
            else if(g[i][j] == '-') res += base * 3LL;
            else if(g[i][j] == 'F') res += base * 5LL;
            else if(g[i][j] == '7') res += base * 7LL;
            else if(g[i][j] == 'L') res += base * 11LL;
            else if(g[i][j] == 'J') res += base * 13LL;
        }
        cout << g[i] << "\n";
    }
    cout << res;
}
