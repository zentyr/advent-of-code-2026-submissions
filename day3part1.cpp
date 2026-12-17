#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n = 141;

    vector<string> a(n);
    for(auto &x : a) cin >> x;

    int m = sz(a[0]);
    int res = 0;

    cout << "n : " << n << " m : " << m << endl;

    for(int len = 1; len <= min(n, m); len++) {
        for(int i = 0; i + len < n; i++) {
            for(int j = 0; j + len < m; j++) {
                int ok = 1;
                for(int k = 0; k < 2; k++) {
                    for(int l = 0; l < 2; l++) {
                        int row = k ? i : i + len;
                        int col = l ? j : j + len;
                        if(a[row][col] != '#') ok = 0;
                    }
                }
                if(ok) {
                    res++;
                }
            }
        }
    }

    cout << res << '\n';

    return 0;
}
