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

template<typename T>
struct GE {

    int r, c;
    vector<vector<T>> mat;
    vector<T> x;

    GE(vector<vector<T>> mat, vector<T> x) {
        this->mat = mat;
        this->x = x;
        r = mat.size();
        c = mat[0].size();
    }

    //does row operation row /= div
    void divideRow(int row, T div) {
        for(int i = 0; i < c; i++) {
            mat[row][i] /= div;
        }
        x[row] /= div;
    }

    //does row operation r2 = r2 + r1 * s
    void addRow(int r1, T s, int r2) {
        for(int i = 0; i < c; i++) {
            mat[r2][i] = mat[r2][i] + mat[r1][i] * s;
        }
        x[r2] = x[r2] + x[r1] * s;
    }

    void eliminate(bool print) {
        printMat(print);
        //first step of GE
        vector<int> visited_rows(r,-1);
        for(int col = 0; col < c; ++col) {
            for(int row = 0; row < r; ++row) {
                if(mat[row][col] != 0 && visited_rows[row] == -1) {
                    visited_rows[row] = col;
                    if(mat[row][col] != 1) {
                        divideRow(row, mat[row][col]);
                        printMat(print);
                    }
                    bool shouldprint = 0;
                    for(int row2 = 0; row2 < r; row2++) {
                        if(mat[row2][col] != 0 && row2 != row) {
                            shouldprint = 1;
                            addRow(row, -mat[row2][col], row2);
                        }
                    }
                    if(shouldprint) {
                        printMat(print);
                    }
                    break;
                }
            }
        }
        //second step of GE
        for(int col = c - 1; col >= 0; col--) {
            for(int row = 0; row < r; row++) {
                if(visited_rows[row] == col) {
                    bool shouldprint = 0;
                    for(int row2 = 0; row2 < r; row2++) {
                        if(mat[row2][col] != 0 && row2 != row) {
                            shouldprint = 1;
                            addRow(row, -mat[row2][col], row2);
                        }
                    }
                    if(shouldprint) {
                        printMat(print);
                    }
                }
            }
        }
        // cout << "resulting matrix\n";
        // printMat(1);
    }

    void printMat(bool print) {
        if(print) {
            // cout << "print called" << endl;
            for(int i = 0; i < r; i++) {
                cout << '[';
                for(int j = 0; j < c; j++) {
                    cout << (abs(mat[i][j]) < 0.00001 ? 0 : mat[i][j]) << ",|"[j == c - 1];
                }
                cout << x[i] << "]\n";
            }
            cout << '\n';
        }
    }

    T get(int col) {
        for(int i = 0; i < r; i++) {
            if(abs(mat[i][col]) > 0.000001) {
                return x[i];
            }
        }
        assert(0);
    }
};

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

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

    map<string,int> ids;
    map<int, string> rids;
    vector<string> clues;

    int ptr = 0;

    auto add_id = [&](string name) -> void {
        if(ids.count(name)) return;
        ids[name] = ptr;
        rids[ptr] = name;
        ptr++;
    };

    while(1) {
        string s;
        getline(cin, s);
        clues.push_back(s);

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
            add_id(tokens[0]);
        } else if(tokens[3] == "from") {
            add_id(tokens[0]);
            add_id(tokens[4]);
        } else {
            assert(tokens[4] == "and");
            add_id(tokens[0]);
            add_id(tokens[3]);
            add_id(tokens[5]);
        }

        if(cin.eof()) break;
    }  

    vector<vector<ld>> xmat, ymat;
    vector<ld> xvec, yvec;

    // cout << "mih 2" << endl;

    for(string s : clues) {
        vector<string> tokens;
        int p = 0;
        for(int i = 0; i < sz(s); i++) {
            if(s[i] == ' ') {
                tokens.push_back(s.substr(p, i - p));
                p = i + 1;
            }
        }
        tokens.push_back(s.substr(p));

        xmat.push_back(vector<ld>(ptr));
        ymat.push_back(vector<ld>(ptr));
        xvec.push_back(0);
        yvec.push_back(0);

        if(tokens[2] == "at") {
            auto [x, y] = parsetwo(tokens[3], 0);
            int id = ids[tokens[0]];
            xmat.back()[id] = 1;
            ymat.back()[id] = 1;
            xvec.back() = x;
            yvec.back() = y;
        } else if(tokens[3] == "from") {
            int orig_id = ids[tokens[4]];
            int dest_id = ids[tokens[0]];
            auto [x, y] = parsetwo(tokens[2], 1);
            xmat.back()[orig_id] = 1;
            xmat.back()[dest_id] = -1;
            xvec.back() = -x;
            ymat.back()[orig_id] = 1;
            ymat.back()[dest_id] = -1;
            yvec.back() = -y;
        } else {
            assert(tokens[4] == "and");
            int left_id = ids[tokens[3]];
            int right_id = ids[tokens[5]];
            int center_id = ids[tokens[0]];
            xmat.back()[left_id] = .5;
            xmat.back()[right_id] = .5;
            xmat.back()[center_id] = -1;
            ymat.back()[left_id] = .5;
            ymat.back()[right_id] = .5;
            ymat.back()[center_id] = -1;
        }
    }   

    // for(auto [k, v] : ids) cout << "k : " << k << " v : " << v << endl;

    // cout << "mih 3" << endl;

    // cout << "xmat" << endl;
    // for(auto x : xmat) cout << x << endl;

    GE xge(xmat, xvec);
    GE yge(ymat, yvec);

    // cout << "mih 4" << endl;

    // xge.printMat(1);

    // cout << "mih 4.1" << endl;

    xge.eliminate(0);
    yge.eliminate(0);

    // cout << "mih 5" << endl;

    // xge.printMat(1);

    // int id = ids["SHOVEL"];
    int id = ids["X"];

    cout << xge.get(id) << "," << yge.get(id) << endl;

    // while(!q.empty()) {
    //     auto [who, coord] = q.front();
    //     q.pop();
    //     if(m.count(who)) continue;
    //     cout << "who : " << who << " is at coord : " << coord << endl;
    //     m[who] = coord;
    //     rm[coord] = who;
    //     for(int s : subs[who]) {
    //         deps[s]--;
    //         if(deps[s] == 0) {
    //             if(sz(instructions[s]) == 2) {
    //                 array<int,2> c = coord;
    //                 for(int i = 0; i < 2; i++) c[i] += directions[s][i];
    //                 q.push({instructions[s][1], c});
    //             } else {
    //                 assert(sz(instructions[s]) == 3);
    //                 array<int,2> c = {};
    //                 string x = instructions[s][0], y = instructions[s][1];
    //                 for(int i = 0; i < 2; i++) c[i] = (m[x][i] + m[y][i]) / 2;
    //                 q.push({instructions[s][2], c});
    //             }
    //         }
    //     }
    // }

    // for(int i = 0; i < id; i++) {
    //     if(deps[i]) cout << "i : " << i << endl;
    // }

    // // cout << m["SHOVEL"] << endl;
    // cout << m["X"] << endl;

    // map<string, int> sizes;
    // map<string, string> par;

    // for(auto [obj, coord] : m) {
    //     sizes[obj] = 1;
    //     par[obj] = obj;
    // }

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
