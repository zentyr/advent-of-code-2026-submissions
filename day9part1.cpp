#include <iostream>
#include <string>
#include <vector>
#include <queue>

using namespace std;

const int dx[4] = {-1, 1, 0, 0};
const int dy[4] = {0, 0, -1, 1};
const string wires = "|-F7LJ";
const long long base_times[6] = {2, 3, 5, 7, 11, 13};

bool compath(const string& line) {
    for(int i = 0; i < line.size() - 1; ++i) {
        if(string("FL-").find(line[i]) != string::npos
           && string("FL|#").find(line[i + 1]) != string::npos) {
            return false;
        } else if(string("7J|#").find(line[i]) != string::npos
                  && string("7J-").find(line[i + 1]) != string::npos) {
            return false;
        }
    }
    return true;
}

bool compatv(const string& line) {
    for(int i = 0; i < line.size() - 1; ++i) {
        if(string("F7|").find(line[i]) != string::npos
           && string("F7-#").find(line[i + 1]) != string::npos) {
            return false;
        } else if(string("LJ-#").find(line[i]) != string::npos
                  && string("LJ|").find(line[i + 1]) != string::npos) {
            return false;
        }
    }
    return true;
}

bool in_bounds(const vector<string>& board, int x, int y) {
    return 0 <= x && x < board.size()
        && 0 <= y && y < board[x].size();
}

char get_wire(const vector<string>& board, int x, int y) {
    return in_bounds(board, x, y) ? board[x][y] : '#';
}

bool is_possible(const vector<string>& board, int x, int y, char ch) {
    int lx = x, ly = y - 1;
    int ux = x - 1, uy = y;
    int rx = x, ry = y + 1;
    int dx = x + 1, dy = y;
    return compath(get_wire(board, lx, ly) + string(1, ch))
        && compatv(get_wire(board, ux, uy) + string(1, ch))
        && compath(string(1, ch) + get_wire(board, rx, ry))
        && compatv(string(1, ch) + get_wire(board, dx, dy));
}

long long print_time(const vector<string>& board) {
    long long total = 0;
    for(int i = 0; i < board.size(); ++i) {
        for(int j = 0; j < board[i].size(); ++j) {
            auto pos = wires.find(board[i][j]);
            long long base = pos != string::npos ? base_times[pos] : 0;
            total += base * (i + 1000 * j + 1);
        }
    }
    return total;
}

int main() {
    vector<string> input;
    string line;
    while(cin >> line) {
        input.emplace_back(line);
    }

    int n = input.size(), m = input[0].size();
    vector<vector<string>> state (n, vector<string>(m));
    queue<pair<int, int>> q;
    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < m; ++j) {
            if(input[i][j] != '.') {
                continue;
            }
            for(const auto& w : wires) {
                if(is_possible(input, i, j, w)) {
                    state[i][j].push_back(w);
                }
            }
            if(state[i][j].size() == 1) {
                input[i][j] = state[i][j].front();
                q.push(make_pair(i, j));
            }
        }
    }

    while(!q.empty()) {
        const auto [x, y] = q.front();
        q.pop();
        for(int i = 0; i < 4; ++i) {
            int nx = x + dx[i], ny = y + dy[i];
            if(in_bounds(input, nx, ny) && input[nx][ny] == '.') {
                for(auto it = state[nx][ny].begin(); it != state[nx][ny].end();) {
                    if(!is_possible(input, nx, ny, *it)) {
                        it = state[nx][ny].erase(it);
                    } else {
                        ++it;
                    }
                }
                if(state[nx][ny].size() == 1) {
                    input[nx][ny] = state[nx][ny].front();
                    q.push(make_pair(nx, ny));
                }
            }
        }
    }
    cout << print_time(input) << endl;
}
