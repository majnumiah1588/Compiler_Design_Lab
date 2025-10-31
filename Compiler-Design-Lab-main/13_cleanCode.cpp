#include <bits/stdc++.h>
using namespace std;

map<char, vector<string>> grammar;
map<char, set<char>> first;
map<char, set<char>> follow;
vector<char> order;

int main() {
freopen("13.input.txt", "r", stdin);
string production;
while (getline(cin, production)) {
grammar[production[0]].push_back(production.substr(3));
if (find(order.begin(), order.end(), production[0]) == order.end())
order.push_back(production[0]);
}

cout << "_____Grammar_____\n";
for (auto c : order) {
    cout << c << " -> ";
    for (auto x : grammar[c]) cout << x << " | ";
    cout << "\n";
}

for (int i = order.size() - 1; i >= 0; i--) {
    for (auto x : grammar[order[i]]) {
        for (int j = 0; j < x.size(); j++) {
            if (x[j] < 'A' || x[j] > 'Z') {
                first[order[i]].insert(x[j]);
                break;
            } else {
                for (auto f : first[x[j]]) first[order[i]].insert(f);
                if (first[x[j]].find('@') == first[x[j]].end()) break;
            }
        }
    }
}

cout << "_____First_____\n";
for (char c : order) {
    cout << c << " = {";
    for (auto x : first[c]) cout << x << ", ";
    cout << "}\n";
}

follow[order[0]].insert('$');
for (char target : order) {
    for (char c : order) {
        for (auto str : grammar[c]) {
            bool stop = false;
            int j = 0;
            for (int i = 0; i < str.size(); i++) {
                if (str[i] == target) {
                    for (j = i + 1; j < str.size(); j++) {
                        if (str[j] < 'A' || str[j] > 'Z') {
                            follow[target].insert(str[j]);
                            stop = true;
                            break;
                        } 
                        else {
                            for (char f : first[str[j]]) {
                                if (f != '@') follow[target].insert(f);
                            }
                            if (first[str[j]].find('@') == first[str[j]].end()) {
                                stop = true;
                                break;
                            }
                        }
                    }
                }
                if (stop) break;
            }
            if (j == str.size()) {
                for (char f : follow[c]) follow[target].insert(f);
            }
        }
    }
}

cout << "_____Follow_____\n";
for (char c : order) {
    cout << c << " = {";
    for (auto x : follow[c]) cout << x << ", ";
    cout << "}\n";
    }
}
