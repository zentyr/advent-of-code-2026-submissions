#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

template <typename T, std::size_t N>
std::ostream& operator<<(std::ostream& os, const std::array<T, N>& arr) {
    os << "[";
    for (std::size_t i = 0; i < N; ++i) {
        os << arr[i];
        if (i < N - 1) {
            os << ", ";
        }
    }
    os << "]";
    return os;
}

template<typename T>
ostream& operator<<(ostream& os, const vector<T> v) {
    for(auto x : v) os << x << " ";
    return os;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    map<string, array<int,2>> m;
    map<array<int,2>, string> rm;

    queue<pair<string, array<int,2>>> q;

    int id = 0;
    vector<vector<string>> instructions;
    vector<array<int,2>> directions;
    map<string, vector<int>> subs;
    vector<int> deps;

    auto parsetwo = [&](string t, int os) -> array<int,2> {
        vector<string> vals;
        for(int i = 0; i < sz(t); i++) {
            if(t[i] == ',') {
                vals = {t.substr(0, i), t.substr(i + 1)};
            }
        }

        int x = stoi(vals[0].substr(os));
        int y = stoi(vals[1].substr(os));
        if(vals[0][0] == '-') x *= -1;
        if(vals[1][0] == '-') y *= -1;
        return {x, y};
    };

    while(1) {
        string s;
        getline(cin, s);
        vector<string> tokens;
        int p = 0;
        for(int i = 0; i < sz(s); i++) {
            if(s[i] == ' ') {
                tokens.push_back(s.substr(p, i - p));
                p = i + 1;
            }
        }
        tokens.push_back(s.substr(p));

        if(tokens[2] == "at") {
            q.push({tokens[0], parsetwo(tokens[3], 0)});
        } else if(tokens[3] == "from") {
            instructions.push_back({tokens[4], tokens[0]});
            directions.push_back(parsetwo(tokens[2], 1));
            subs[tokens[4]].push_back(id);
            deps.push_back(1);
            id++;
        } else {
            assert(tokens[4] == "and");
            instructions.push_back({tokens[3], tokens[5], tokens[0]});
            directions.push_back({INT_MAX, INT_MAX});
            subs[tokens[3]].push_back(id);
            subs[tokens[5]].push_back(id);
            deps.push_back(2);
            id++;
        }

        if(cin.eof()) break;
    }    

    while(!q.empty()) {
        auto [who, coord] = q.front();
        q.pop();
        if(m.count(who)) continue;
        cout << "who : " << who << " is at coord : " << coord << endl;
        m[who] = coord;
        rm[coord] = who;
        for(int s : subs[who]) {
            deps[s]--;
            if(deps[s] == 0) {
                if(sz(instructions[s]) == 2) {
                    array<int,2> c = coord;
                    for(int i = 0; i < 2; i++) c[i] += directions[s][i];
                    q.push({instructions[s][1], c});
                } else {
                    assert(sz(instructions[s]) == 3);
                    array<int,2> c = {};
                    string x = instructions[s][0], y = instructions[s][1];
                    for(int i = 0; i < 2; i++) c[i] = (m[x][i] + m[y][i]) / 2;
                    q.push({instructions[s][2], c});
                }
            }
        }
    }

    for(int i = 0; i < id; i++) {
        if(deps[i]) cout << "i : " << i << endl;
    }

    // cout << m["SHOVEL"] << endl;
    cout << m["X"] << endl;

    map<string, int> sizes;
    map<string, string> par;

    for(auto [obj, coord] : m) {
        sizes[obj] = 1;
        par[obj] = obj;
    }

    // auto find = [&](auto self, string x) -> string {
    //     if(par[x] != x) {
    //         par[x] = self(self, par[x]);
    //     }
    //     return par[x];
    // };

    // auto merge = [&](string x, string y) -> void {
    //     x = find(find, x), y = find(find, y);
    //     if(x != y) {
    //         par[y] = x;
    //         sizes[x] += sizes[y];
    //     }
    // };

    // for(auto [obj, coord] : m) {
    //     for(int dx = -100; dx <= 100; dx++) {
    //         for(int dy = -100; dy <= 100; dy++) {
    //             array<int,2> test = {coord[0] + dx, coord[1] + dy};
    //             if(rm.count(test)) {
    //                 merge(obj, rm[test]);
    //             }
    //         }
    //     }
    // }

    // map<string, vector<string>> atcomp;
    // for(auto [obj, coord] : m) {
    //     string x = find(find, obj);
    //     atcomp[x].push_back(obj);
    //     int cnt = 0;
    //     for(auto [obj, c2] : m) {
    //         if(coord[0] == c2[0]) cnt++;
    //     }
    //     // cout << cnt << endl;
    // }

    // for(auto [root, objs] : atcomp) {
    //     vector<array<int,2>> coords;
    //     for(string obj : objs) {
    //         coords.push_back(m[obj]);
    //     }
    //     sort(coords.begin(), coords.end());
    //     // cout << coords << endl;
    // }

    // for(auto [obj, coord] : m) {
    //     int one = 0, two = 0, three = 0, four = 0;
    //     for(auto [obj, c1] : m) {
    //         array<int,2> dif = {c1[0] - coord[0], c1[1] - coord[1]};
    //         if(dif[0] >= 0 && dif[1] >= 0 && abs(dif[0] - dif[1]) <= 50) one++;
    //         if(dif[0] <= 0 && dif[1] >= 0 && abs(dif[0] - dif[1]) <= 50) two++;
    //         if(dif[0] >= 0 && dif[1] <= 0 && abs(dif[0] - dif[1]) <= 50) three++;
    //         if(dif[0] <= 0 && dif[1] <= 0 && abs(dif[0] - dif[1]) <= 50) four++;
    //     }
    //     if(one >= 2 && two >= 2 && three >= 2&& four >= 2) {
    //         cout << "coord : " << coord << " one : " << one << " two : " << two << " three : " << three << " four : " << four << endl;
    //     }
        
    // }

    // int mx = INT_MAX, my = INT_MAX;
    // for(auto [obj, coord] : m) {
    //     mx = min(mx, coord[0]);
    //     my = min(my, coord[1]);
    // }

    // vector<vector<int>> grid(1000, vector<int>(1000));
    // for(auto [obj, coord] : m) {
    //     auto [x, y] = coord;
    //     x -= mx, y - my;
    //     // if(!(0 <= x && x < 10000 && 0 <= y && y < 10000)) {
    //     //     cout << "x : " << x << " y : " << y << endl;
    //     // }
    //     // assert(0 <= x && x < 10000 && 0 <= y && y < 10000);
    //     grid[x/20][y/20] = 1;
    // }

    // for(auto x : grid) {
    //     for(int y : x) cout << (y ? '#' : ' ');
    //     cout << endl;
    // }

    // cout << "mx : " << mx << " my : " << my << endl;

    return 0;
}
