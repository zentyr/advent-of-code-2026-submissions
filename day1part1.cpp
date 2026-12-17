#include <iostream>
#include <map>
#include <string>

using namespace std;

int main() {
    int num;
    map<int, int> count;
    while(cin >> num) {
        count[num]++;
    }
    vector<pair<int, int>> pairs;
    for(auto p : count) {
        pairs.push_back(make_pair(p.second, p.first));
    }
    sort(pairs.rbegin(), pairs.rend());
    int ans = pairs[0].second * pairs[1].second * pairs[2].second;
    cout << ans << endl;
}
