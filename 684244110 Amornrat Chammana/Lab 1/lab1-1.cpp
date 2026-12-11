#include <iostream>
#include <initializer_list>
#include <iomanip>
using namespace std;
char tf(bool x) { return x ? 'T' : 'F'; }
bool implies(bool p, bool q) { return !p || q; }
int main() {
    for (const char* h : {"p", "q", "!p", "!q", "AND", "OR", "XOR", "p->q", "p<->q", "NAND", "NOR"})
        cout << setw(8) << h;
    cout << '\n';
    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            for (bool v : {p, q, !p, !q, p && q, p || q, p != q,
                           implies(p,q), p == q, !(p && q), !(p || q)})
                cout << setw(8) << tf(v);
            cout << '\n';
        }
    }
}
