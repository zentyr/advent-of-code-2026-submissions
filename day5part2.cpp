#include <iostream>
#include <string>
#include <vector>
#include <set>

using namespace std;

int to_octal(int x) {
    if(x == 0) return 0;
    string y;
    while(x > 0) {
        y += to_string(x % 8);
        x /= 8;
    }
    reverse(y.begin(), y.end());
    return stoi(y);
}

int run_button(const string& button, int x) {
    size_t pos = 0;
    if((pos = button.find('*')) != string::npos) {
        return x * stoi(button.substr(2));
    } else if((pos = button.find('/')) != string::npos) {
        return x / stoi(button.substr(2));
    } else if((pos = button.find("->")) != string::npos) {
        string lhs = button.substr(1, pos - 1);
        string rhs = button.substr(pos + 2, button.size() - pos - 3);
        string str = to_string(x);
        while((pos = str.find(lhs)) != string::npos) {
            str.replace(pos, lhs.size(), rhs);
        }
        return stoi(str);
    } else if(button == "[oct]") {
        return to_octal(x);
    } else if(button == "[bksp]") {
        string str = to_string(x);
        if(str.size() == 1) {
            return 0;
        } else {
            return stoi(str.substr(0, str.size() - 1));
        }
    } else {
        return stoi(to_string(x) + button.substr(1, button.size() - 2));
    }
}

int main() {
    vector<string> buttons;
    string button;
    while(cin >> button) {
        buttons.push_back(button);
    }
    set<int> values, cur, next;
    values.insert(0);
    cur.insert(0);
    while(!cur.empty()) {
        for(int x : cur) {
            for(const auto& b : buttons) {
                int y = run_button(b, x);
                if(to_string(y).size() <= 4 && !values.count(y)) {
                    values.insert(y);
                    next.insert(y);
                }
            }
        }
        cur.clear();
        cur.swap(next);
    }
    int ans = 0;
    for(int x : values) ans += x;
    cout << ans << endl;
}
