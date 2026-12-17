#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <map>

using namespace std;

const int dx[4] = {-1, 1, 0, 0};
const int dy[4] = {0, 0, -1, 1};

int bfs(const vector<string>& region, int sx, int sy) {
    map<pair<int, int>, int> dist;
    queue<pair<int, int>> q;
    dist[make_pair(sx, sy)] = 0;
    q.push(make_pair(sx, sy));
    while(!q.empty()) {
        const auto& [x, y] = q.front();
        q.pop();
        int d = dist.at(make_pair(x, y));
        for(int i = 0; i < 4; ++i) {
            int nx = x + dx[i], ny = y + dy[i];
            bool in_bounds = 0 <= nx && nx < region.size() && 0 <= ny && ny < region[nx].size();
            if(in_bounds && region[nx][ny] != '#' && !dist.count(make_pair(nx, ny))) {
                dist[make_pair(nx, ny)] = d + 1;
                q.push(make_pair(nx, ny));
                if(region[nx][ny] == 'S') {
                    return d + 1;
                }
            }
        }
    }
    return -1;
}

int main() {
    vector<string> input;
    string line;
    while(getline(cin, line)) {
        input.emplace_back(line);
    }

    vector<vector<string>> regions;
    for(int i = 0; i < input.size();) {
        regions.emplace_back(0);
        while(i < input.size() && !input[i].empty()) {
            regions.back().emplace_back(input[i]);
            i++;
        }
        i++;
    }

    long long ans = 1;
    for(const auto& region : regions) {
        int steps = 0;
        for(int i = 0; i < region.size(); ++i) {
            for(int j = 0; j < region[i].size(); ++j) {
                if(region[i][j] == '@') {
                    steps += bfs(region, i, j);
                }
            }
        }
        ans *= steps;
    }
    cout << ans << endl;
}
