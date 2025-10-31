#include <bits/stdc++.h>
using namespace std;

/*
Program: FIRST and FOLLOW Set Generator
Course: Compiler Design Lab (CSE 3rd Year)

```
Input Format:
    Each production rule is on a new line, e.g.
        E->TP
        P->@
        P->+TP
        T->FQ
        Q->@
        Q->*FQ
        F->i
        F->(E)

'@' represents epsilon (ε)

Output:
    - Grammar rules
    - FIRST sets
    - FOLLOW sets
```

*/

// Data structures
map<char, vector<string>> grammar;   // grammar[A] = list of right-hand sides for A
map<char, set<char>> first;          // FIRST sets
map<char, set<char>> follow;         // FOLLOW sets
vector<char> order;                  // order of nonterminals (as they appear in input)

// ---------------------------- MAIN PROGRAM ----------------------------
int main() {

// ---------------- Step 1: Input Grammar ----------------
freopen("13.input.txt", "r", stdin);
string production;

while (getline(cin, production)) {
    // Example: "E->TP"
    // production[0] = 'E'
    // production.substr(3) = "TP"

    char lhs = production[0];
    string rhs = production.substr(3);

    grammar[lhs].push_back(rhs);

    // Store unique order of nonterminals (for printing in same order)
    if (find(order.begin(), order.end(), lhs) == order.end())
        order.push_back(lhs);
}

// ---------------- Print Grammar ----------------
cout << "===== Grammar =====\n";
for (char c : order) {
    cout << c << " -> ";
    for (auto &x : grammar[c]) cout << x << " | ";
    cout << "\n";
}
cout << "\n";

// ---------------- Step 2: Compute FIRST Sets ----------------
// (Reverse iteration ensures dependencies are resolved gradually)
for (int i = order.size() - 1; i >= 0; i--) {
    char lhs = order[i];
    for (auto rhs : grammar[lhs]) {       // For each production A -> α
        for (int j = 0; j < rhs.size(); j++) {
            char symbol = rhs[j];

            // CASE 1: symbol is terminal or epsilon
            if (symbol < 'A' || symbol > 'Z') {
                first[lhs].insert(symbol); // Add terminal directly
                break;                     // Stop, terminal ends the chain
            }
            // CASE 2: symbol is a nonterminal
            else {
                // Add FIRST(symbol) (except epsilon) to FIRST(lhs)
                for (auto f : first[symbol])
                    first[lhs].insert(f);

                // If epsilon not found, stop — cannot go further
                if (first[symbol].find('@') == first[symbol].end())
                    break;
            }
        }
    }
}

// ---------------- Print FIRST Sets ----------------
cout << "===== FIRST Sets =====\n";
for (char c : order) {
    cout << "FIRST(" << c << ") = { ";
    for (char x : first[c]) cout << x << " ";
    cout << "}\n";
}
cout << "\n";


// ---------------- Step 3: Compute FOLLOW Sets ----------------
// Rule 1: Start symbol gets '$'
follow[order[0]].insert('$');

// Repeat process for all nonterminals (nested loops)
for (char target : order) {           // Calculate FOLLOW(target)
    for (char lhs : order) {          // For each production lhs -> rhs
        for (auto rhs : grammar[lhs]) {
            bool stop = false;        // Controls when to stop scanning RHS
            int j = 0;

            for (int i = 0; i < rhs.size(); i++) {
                if (rhs[i] == target) {     // Found our target symbol

                    // Look at the symbol immediately to the right
                    for (j = i + 1; j < rhs.size(); j++) {
                        char next = rhs[j];

                        // CASE 1: next is a terminal
                        if (next < 'A' || next > 'Z') {
                            follow[target].insert(next);
                            stop = true;
                            break;
                        }

                        // CASE 2: next is a nonterminal
                        else {
                            // Add FIRST(next) except epsilon
                            for (char f : first[next]) {
                                if (f != '@')
                                    follow[target].insert(f);
                            }

                            // If next cannot produce epsilon, stop
                            if (first[next].find('@') == first[next].end()) {
                                stop = true;
                                break;
                            }
                        }
                    }

                    // CASE 3: target is at the end of RHS
                    if (j == rhs.size()) {
                        // Add FOLLOW(lhs) to FOLLOW(target)
                        for (char f : follow[lhs])
                            follow[target].insert(f);
                    }
                }

                if (stop) break; // move to next production
            }
        }
    }
}

// ---------------- Print FOLLOW Sets ----------------
cout << "===== FOLLOW Sets =====\n";
for (char c : order) {
    cout << "FOLLOW(" << c << ") = { ";
    for (char x : follow[c]) cout << x << " ";
    cout << "}\n";
    }
}
