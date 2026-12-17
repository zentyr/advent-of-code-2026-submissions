#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <queue>
#include <map>
#include <set>

using namespace std;

int max_distance(const map<int, vector<int>>& adj, int src) {
    int max_dist = 0;
    set<int> vis;
    queue<pair<int, int>> q;
    q.push(make_pair(src, 0));
    vis.insert(src);
    while(!q.empty()) {
        int x, d;
        tie(x, d) = q.front();
        q.pop();
        max_dist = max(max_dist, d);
        for(int y : adj.at(x)) {
            if(!vis.count(y)) {
                q.push(make_pair(y, d + 1));
                vis.insert(y);
            }
        }
    }
    return max_dist;
}

int main() {
    map<int, vector<int>> adj;
    string line;
    while(cin >> line) {
        size_t split = line.find('-');
        int src = stoi(line.substr(0, split));
        stringstream ss (line.substr(split + 1));
        string token;
        while(getline(ss, token, ',')) {
            int dst = stoi(token);
            adj[src].push_back(dst);
            adj[dst].push_back(src);
        }
    }
    int center = adj.begin()->first;
    int min_span = INT_MAX;
    for(const auto& pair : adj) {
        int span = max_distance(adj, pair.first);
        if(span < min_span) {
            center = pair.first;
            min_span = span;
        }
    }
    cout << center << endl;
}
