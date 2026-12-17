#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

template<typename T>
ostream& operator<<(ostream& os, const vector<T> v) {
    for(auto x : v) os << x << " ";
    return os;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    vector<string> ops;
    while(1) {
        string s; cin >> s;
        s = s.substr(1);
        s.pop_back();
        ops.push_back(s);
        if(cin.eof()) break;
    }

    cout << ops << endl;

    map<int,int> m;
    queue<array<int,2>> q;
    auto pushq = [&](int val, int step) -> void {
        if(val >= 10000) return;
        if(m.count(val) == 0) {
            m[val] = step;
            q.push({val, step});
        }
    };

    pushq(0, 0);
    while(!q.empty()) {
        auto [cur, step] = q.front();
        q.pop();
        // if(step == 3) continue;
        for(string op : ops) {
            if(sz(op) == 1) {
                int val = op[0] - '0';
                pushq(cur * 10 + val, step + 1);
            } else if(op[0] == '*') {
                int val = op[1] - '0';
                pushq(cur * val, step + 1);
            } else if(op[0] == '/') {
                int val = op[1] - '0';
                pushq(cur / val, step + 1);
            } else if(op.substr(1, 2) == "->") {
                string s = to_string(cur);
                for(char &c : s) {
                    if(c == op[0]) c = op[3];
                }
                pushq(stoi(s), step + 1);
            } else if(op == "oct") {
                string s = "";
                int t = cur;
                while(t) {
                    s.push_back((t % 8) + '0');
                    t /= 8;
                }
                if(s.empty()) s = "0";
                reverse(s.begin(), s.end());
                // cout << "s : " << s << endl;
                pushq(stoi(s), step + 1);
            } else if(op == "bksp") {
                pushq(cur / 10, step + 1);
            }
        }
    }

    int res = 0;
    for(auto [k, v] : m) res += k;

    cout << res << '\n';

    return 0;
}
