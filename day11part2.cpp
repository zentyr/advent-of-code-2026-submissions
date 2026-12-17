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
void eraseduplicates(vector<T> &a) {
    sort(a.begin(), a.end());
    a.erase(unique(a.begin(), a.end()), a.end());
}

const ll inf = 1e16;

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    vector<string> instructions;
    while(1) {
        string s;
        getline(cin, s);
        instructions.push_back(s);
        if(cin.eof()) break;
    }

    // cout << "mih" << endl;

    // reverse(instructions.begin(), instructions.end());
    // vector<ll> pos;
    // pos.push_back(2026);
    // for(string s : instructions) {

    //     vector<string> tokens;
    //     int p = 0;
    //     for(int i = 0; i < sz(s); i++) {
    //         if(s[i] == ' ') {
    //             tokens.push_back(s.substr(p, i - p));
    //             p = i + 1;
    //         }
    //     }
    //     tokens.push_back(s.substr(p));
    //     cout << "tokens : " << tokens << endl;
    //     string left = tokens[2], sign = tokens[3], right = tokens[4];
        
    //     vector<ll> nxpos;
    //     for(ll acc : pos) {
    //         ll lhs = (left == "acc" ? -acc : stoll(left));
    //         ll rhs = (right == "acc" ? -acc : stoll(right));
    //         ll mul = -1;
    //         if(sign == "-" && right == "acc") {
    //             mul = 1;
    //         }
    //         ll nx = mul * (lhs + rhs);
    //         if(sz(tokens) == 9) {
    //             string cond = tokens[7], _val = tokens[8];
    //             int ok, ok1;
    //             ll val = stoll(_val);
    //             if(cond == ">") {
    //                 ok = nx > val;
    //                 ok1 = acc <= val;
    //             } else {
    //                 ok = nx < val;
    //                 ok1 = acc >= val;
    //             }
    //             if(ok) {
    //                 nxpos.push_back(nx);
    //             }
    //             if(ok1) {
    //                 nxpos.push_back(acc);
    //             }
    //         } else {
    //             nxpos.push_back(nx);
    //         }
    //     }
    //     swap(pos, nxpos);
    //     eraseduplicates(pos);
    // }

    // cout << sz(pos) << endl;

    vector<array<ll,3>> f;
    f.push_back({-inf, inf, 1});
    cout << "start f : " << f << endl;

    for(string s : instructions) {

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
        string left = tokens[2], sign = tokens[3], right = tokens[4];
        
        vector<array<ll,3>> nf;
        for(auto [l, r, w] : f) {
            auto append = [&](ll l, ll r, ll w, int doop) -> void {
                if(doop) {
                    auto op = [&](ll x) -> ll {
                        ll lhs = (left == "acc" ? x : stoll(left));
                        ll rhs = (right == "acc" ? x : stoll(right));
                        if(sign == "-") rhs *= -1;
                        return lhs + rhs;
                    };
                    l = op(l), r = op(r);
                    if(l > r) {
                        std::swap(l, r);
                        l++;
                        r++;
                    }
                }
                nf.push_back({l, r, w});
            };
            if(sz(tokens) == 9) {
                string cond = tokens[7], _val = tokens[8];
                ll val = stoll(_val);
                if(cond == ">") {
                    ll m = val + 1;
                    ll lo = l, hi = min(m, r);
                    if(lo < hi) append(lo, hi, w, 0);
                    lo = max(l, m), hi = r;
                    if(lo < hi) append(lo, hi, w, 1);
                } else {
                    assert(cond == "<");
                    ll m = val;
                    ll lo = l, hi = min(m, r);
                    if(lo < hi) append(lo, hi, w, 1);
                    lo = max(l, m), hi = r;
                    if(lo < hi) append(lo, hi, w, 0);
                }
            } else {
                append(l, r, w, 1);
            }
        }

        map<ll,ll> m;
        for(auto [l, r, w] : nf) {
            m[l] += w;
            m[r] -= w;
        }
        f.clear();
        ll cnt = 0, pl = -inf;
        for(auto [k, v] : m) {
            if(cnt) f.push_back({pl, k, cnt});
            cnt += v;
            pl = k;
        }
        cout << "f : " << f << endl;
    }

    ll res = 0;
    for(auto [l, r, w] : f) {
        if(l <= 2026 && 2026 < r) res += w;
    }

    cout << res << '\n';

    return 0;
}
