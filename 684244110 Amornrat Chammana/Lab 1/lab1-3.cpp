#include <iostream>
#include <initializer_list>
using namespace std;
int main() {
    bool equivalent = true;
    cout << "p q | LHS RHS Equal\n" << boolalpha;
    for (bool p : {true, false})
        for (bool q : {true, false}) {
            bool lhs = !(p && q);
            bool rhs = !p || !q;
            cout << p << ' ' << q << " | " << lhs << ' ' << rhs
                 << ' ' << (lhs == rhs) << '\n';
            equivalent = equivalent && (lhs == rhs);
        }
    cout << "Equivalent: " << equivalent << '\n';
}
