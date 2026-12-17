#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <set>

using namespace std;

const int dx[4] = {-1, 1, 0, 0};
const int dy[4] = {0, 0, -1, 1};

int dist(const vector<pair<int, int>>& state, const vector<pair<int, int>>& end) {
    int dist = 0;
    for(int i = 0; i < state.size(); ++i) {
        int d = abs(state[i].first - end[i].first)
            + abs(state[i].second - end[i].second);
        dist = max(dist, d);
    }
    return dist;
}

int astar_region(const vector<string>& region, const vector<pair<int, int>>& start, const vector<pair<int, int>>& end) {
    set<vector<pair<int, int>>> vis;
    typedef tuple<int, vector<pair<int, int>>, int> State;
    priority_queue<State, vector<State>, greater<State>> pq;
    pq.push(make_tuple(dist(start, end), start, 0));
    while(!pq.empty()) {
        const auto [_, curr, steps] = pq.top();
        pq.pop();
        if(vis.count(curr)) {
            continue;
        }
        vis.insert(curr);
        if(curr == end) {
            return steps;
        }
        for(int i = 0; i < 4; ++i) {
            auto next = curr;
            for(int j = 0; j < curr.size(); ++j) {
                int nx = next[j].first + dx[i];
                int ny = next[j].second + dy[i];
                bool in_bounds = 0 <= nx && nx < region.size() &&
                    0 <= ny && ny < region[nx].size();
                if(in_bounds && region[nx][ny] != '#') {
                    next[j] = make_pair(nx, ny);
                }
            }
            if(!vis.count(next)) {
                pq.push(make_tuple(dist(next, end) + steps + 1, next, steps + 1));

            }
        }
    }
    return -1;
}

int main() {
    vector<string> input;
    string line;
    while(getline(cin, line)) {input.emplace_back(line);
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
        vector<pair<int, int>> robots, shelters;
        for(int i = 0; i < region.size(); ++i) {
            for(int j = 0; j < region[i].size(); ++j) {
                if(region[i][j] == '@') {
                    robots.emplace_back(i, j);
                } else if(region[i][j] == 'S') {
                    shelters.emplace_back(i, j);
                }
            }
        }
        int steps = astar_region(region, robots, shelters);
        cout << steps << endl;
        ans *= steps;
    }
    cout << ans << endl;
}
