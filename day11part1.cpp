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

    ll acc = 2026;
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
        cout << "tokens : " << tokens << endl;
        if(sz(tokens) == 9) {
            string cond = tokens[7], val = tokens[8];
            int ok;
            if(cond == ">") {
                ok = acc > stoll(val);
            } else {
                ok = acc < stoll(val);
            }
            if(!ok) continue;
        }
        string left = tokens[2], sign = tokens[3], right = tokens[4];

        // cout << "left : " << left << " right : " << right << " sign : " << sign << endl;

        ll lhs = (left == "acc" ? acc : stoll(left));
        ll rhs = (right == "acc" ? acc : stoll(right));
        if(sign == "+") acc = lhs + rhs;
        if(sign == "-") acc = lhs - rhs;
        if(cin.eof()) break;
    }

    cout << acc << endl;

    return 0;
}
