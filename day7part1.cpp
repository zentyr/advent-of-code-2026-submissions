#include <iostream>
#include <optional>
#include <string>
#include <string_view>
#include <ranges>
#include <vector>
#include <map>

using namespace std;

const string SHOVEL = "SHOVEL";

optional<pair<string, pair<int, int>>> find_point(const map<string, pair<int, int>>& points, const string& location) {
    vector<string> parts =
        location
        | views::split(' ')
        | ranges::to<vector<string>>();
    if(parts[2] == "at") {
        vector<string> coords =
            parts[3]
            | views::split(',')
            | ranges::to<vector<string>>();
        int x = stoi(coords[0]);
        int y = stoi(coords[1]);
        return make_pair(parts[0], make_pair(x, y));
    } else if(parts[2] == "between") {
        string p1 = parts[3], p2 = parts[5];
        if(!points.count(p1) || !points.count(p2)) {
            return nullopt;
        }
        int x1, y1, x2, y2;
        tie(x1, y1) = points.at(p1);
        tie(x2, y2) = points.at(p2);
        int x = (x1 + x2) / 2;
        int y = (y1 + y2) / 2;
        return make_pair(parts[0], make_pair(x, y));
    } else {
        string ref = parts[4];
        if(!points.count(ref)) {
            return nullopt;
        }
        int rx, ry;
        tie(rx, ry) = points.at(ref);
        vector<string> delta =
            parts[2]
            | views::split(',')
            | ranges::to<vector<string>>();
        int dx = stoi(delta[0]);
        int dy = stoi(delta[1]);
        int x = rx + dx;
        int y = ry + dy;
        return make_pair(parts[0], make_pair(x, y));
    }
}

int main() {
    string line;
    vector<string> input;
    while(getline(cin, line)) {
        input.emplace_back(line);
    }
    map<string, pair<int, int>> points;
    while(!points.count(SHOVEL)) {
        for(const auto& location : input) {
            auto point = find_point(points, location);
            if(point.has_value()) {
                auto key = point.value().first;
                auto value = point.value().second;
                points[key] = value;
            }
        }
    }
    int x, y;
    tie(x, y) = points.at(SHOVEL);
    cout << x << "," << y << endl;
}
