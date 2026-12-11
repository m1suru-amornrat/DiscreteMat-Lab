// Lab 1 - Propositional Logic with C++
// Discrete Mathematics, Rosen 8th ed., Chapter 1 (Sections 1.1 and 1.3)
//
// Build:   g++ -std=c++17 -Wall -Wextra lab1.cpp -o lab1
// Run:     ./lab1        (Linux/macOS)   or   .\lab1.exe   (Windows)
//
// This single program covers Lab activities 1-5 and the challenge
// exercises 7-8. The numbered files lab1-1.cpp, lab1-2.cpp and
// lab1-3.cpp are the smaller standalone programs given in the handout.

#include <functional>
#include <iomanip>
#include <iostream>
#include <string>
using namespace std;

// ---------- Shared helpers ----------

char tf(bool x) { return x ? 'T' : 'F'; }

// Mathematical implication p -> q is false only when p is true and q is false.
bool implies(bool p, bool q) { return !p || q; }

// Biconditional p <-> q.
bool iff(bool p, bool q) { return p == q; }

void rule(const string& title) {
    cout << "\n" << string(74, '=') << "\n" << title << "\n"
         << string(74, '=') << "\n";
}

// ---------- Activity 1: fundamental connectives ----------

void activity1() {
    rule("Activity 1 - Fundamental connectives (p and q)");

    const string headers[] = {"p", "q", "!p", "!q", "AND", "OR",
                              "XOR", "p->q", "p<->q", "NAND", "NOR"};
    for (const string& h : headers) cout << setw(8) << h;
    cout << '\n';

    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            const bool values[] = {p,
                                   q,
                                   !p,
                                   !q,
                                   p && q,
                                   p || q,
                                   p != q,          // Boolean XOR: use != , not ^
                                   implies(p, q),
                                   iff(p, q),
                                   !(p && q),       // NAND
                                   !(p || q)};      // NOR
            for (bool v : values) cout << setw(8) << tf(v);
            cout << '\n';
        }
    }

    cout << "\nNotes:\n"
         << "  - ^ is bitwise XOR in C++; p != q is the clear Boolean XOR.\n"
         << "  - Do not write -> for implication; use !p || q or implies(p, q).\n"
         << "  - && and || use short-circuit evaluation.\n"
         << "  - = assigns, == compares (p == q is the biconditional).\n";
}

// ---------- Activity 2: conditional variants ----------

void activity2() {
    rule("Activity 2 - Conditional, converse, inverse, contrapositive");

    cout << setw(6) << "p" << setw(6) << "q" << setw(10) << "p->q"
         << setw(10) << "q->p" << setw(10) << "!p->!q" << setw(10) << "!q->!p"
         << '\n';

    bool conditionalMatchesContrapositive = true;
    bool converseMatchesInverse = true;

    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            bool conditional = !p || q;    // p -> q
            bool converse = !q || p;       // q -> p
            bool inverse = p || !q;        // !p -> !q
            bool contrapositive = q || !p; // !q -> !p

            cout << setw(6) << tf(p) << setw(6) << tf(q)
                 << setw(10) << tf(conditional) << setw(10) << tf(converse)
                 << setw(10) << tf(inverse) << setw(10) << tf(contrapositive)
                 << '\n';

            conditionalMatchesContrapositive =
                conditionalMatchesContrapositive && (conditional == contrapositive);
            converseMatchesInverse =
                converseMatchesInverse && (converse == inverse);
        }
    }

    cout << "\nConditional == contrapositive: "
         << (conditionalMatchesContrapositive ? "true" : "false") << '\n'
         << "Converse == inverse: " << (converseMatchesInverse ? "true" : "false")
         << '\n'
         << "The conditional is false only on the row p = T, q = F.\n";
}

// ---------- Activity 3: compound propositions with three variables ----------

void activity3() {
    rule("Activity 3 - Compound propositions with three variables");

    cout << "p q r | p AND q | NOT r | (p AND q) OR NOT r | "
            "NOT (p OR q) | (p AND q) -> r\n";

    bool firstAlwaysTrue = true, firstAlwaysFalse = true;
    bool thirdAlwaysTrue = true, thirdAlwaysFalse = true;

    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            for (bool r : {true, false}) {
                bool first = (p && q) || !r;
                bool second = !(p || q);
                bool third = implies(p && q, r);

                cout << tf(p) << ' ' << tf(q) << ' ' << tf(r) << " | "
                     << setw(8) << tf(p && q) << " | " << setw(6) << tf(!r)
                     << " | " << setw(21) << tf(first) << " | " << setw(13)
                     << tf(second) << " | " << setw(16) << tf(third) << '\n';

                firstAlwaysTrue = firstAlwaysTrue && first;
                firstAlwaysFalse = firstAlwaysFalse && !first;
                thirdAlwaysTrue = thirdAlwaysTrue && third;
                thirdAlwaysFalse = thirdAlwaysFalse && !third;
            }
        }
    }

    auto classify = [](bool alwaysTrue, bool alwaysFalse) {
        if (alwaysTrue) return "tautology";
        if (alwaysFalse) return "contradiction";
        return "contingency";
    };

    cout << "\n(p AND q) OR NOT r : " << classify(firstAlwaysTrue, firstAlwaysFalse)
         << '\n'
         << "(p AND q) -> r    : " << classify(thirdAlwaysTrue, thirdAlwaysFalse)
         << '\n';
}

// ---------- Activity 4: logical equivalences ----------

void check1(const string& law, const string& lhsName,
            const function<bool(bool)>& lhs, const string& rhsName,
            const function<bool(bool)>& rhs) {
    cout << "\n" << law << "\n  LHS: " << lhsName << "    RHS: " << rhsName
         << "\n  p | LHS RHS Equal\n  --+-------------\n";
    bool ok = true;
    for (bool p : {true, false}) {
        bool l = lhs(p), r = rhs(p);
        cout << "  " << tf(p) << " |  " << tf(l) << "   " << tf(r) << "   "
             << (l == r ? "T" : "F") << '\n';
        ok = ok && (l == r);
    }
    cout << "  Equivalent: " << (ok ? "true" : "false") << '\n';
}

void check2(const string& law, const string& lhsName,
            const function<bool(bool, bool)>& lhs, const string& rhsName,
            const function<bool(bool, bool)>& rhs) {
    cout << "\n" << law << "\n  LHS: " << lhsName << "    RHS: " << rhsName
         << "\n  p q | LHS RHS Equal\n  ----+-------------\n";
    bool ok = true;
    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            bool l = lhs(p, q), r = rhs(p, q);
            cout << "  " << tf(p) << ' ' << tf(q) << " |  " << tf(l) << "   "
                 << tf(r) << "   " << (l == r ? "T" : "F") << '\n';
            ok = ok && (l == r);
        }
    }
    cout << "  Equivalent: " << (ok ? "true" : "false") << '\n';
}

void check3(const string& law, const string& lhsName,
            const function<bool(bool, bool, bool)>& lhs, const string& rhsName,
            const function<bool(bool, bool, bool)>& rhs) {
    cout << "\n" << law << "\n  LHS: " << lhsName << "    RHS: " << rhsName
         << "\n  p q r | LHS RHS Equal\n  ------+-------------\n";
    bool ok = true;
    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            for (bool r : {true, false}) {
                bool l = lhs(p, q, r), rv = rhs(p, q, r);
                cout << "  " << tf(p) << ' ' << tf(q) << ' ' << tf(r) << " |  "
                     << tf(l) << "   " << tf(rv) << "   " << (l == rv ? "T" : "F")
                     << '\n';
                ok = ok && (l == rv);
            }
        }
    }
    cout << "  Equivalent: " << (ok ? "true" : "false") << '\n';
}

void activity4() {
    rule("Activity 4 - Logical equivalences (exhaustive checks)");

    check1("Identity: p AND T = p", "p AND T", [](bool p) { return p && true; },
           "p", [](bool p) { return p; });
    check1("Identity: p OR F = p", "p OR F", [](bool p) { return p || false; },
           "p", [](bool p) { return p; });

    check1("Domination: p OR T = T", "p OR T", [](bool p) { return p || true; },
           "T", [](bool) { return true; });
    check1("Domination: p AND F = F", "p AND F", [](bool p) { return p && false; },
           "F", [](bool) { return false; });

    check1("Idempotent: p AND p = p", "p AND p", [](bool p) { return p && p; },
           "p", [](bool p) { return p; });
    check1("Idempotent: p OR p = p", "p OR p", [](bool p) { return p || p; },
           "p", [](bool p) { return p; });

    check1("Double negation: NOT NOT p = p", "NOT NOT p",
           [](bool p) { return !!p; }, "p", [](bool p) { return p; });

    check2("Commutative AND: p AND q = q AND p", "p AND q",
           [](bool p, bool q) { return p && q; }, "q AND p",
           [](bool p, bool q) { return q && p; });
    check2("Commutative OR: p OR q = q OR p", "p OR q",
           [](bool p, bool q) { return p || q; }, "q OR p",
           [](bool p, bool q) { return q || p; });

    check3("Associative AND: p AND (q AND r) = (p AND q) AND r",
           "p AND (q AND r)",
           [](bool p, bool q, bool r) { return p && (q && r); },
           "(p AND q) AND r",
           [](bool p, bool q, bool r) { return (p && q) && r; });
    check3("Associative OR: p OR (q OR r) = (p OR q) OR r",
           "p OR (q OR r)",
           [](bool p, bool q, bool r) { return p || (q || r); },
           "(p OR q) OR r",
           [](bool p, bool q, bool r) { return (p || q) || r; });

    check3("Distributive: p AND (q OR r) = (p AND q) OR (p AND r)",
           "p AND (q OR r)",
           [](bool p, bool q, bool r) { return p && (q || r); },
           "(p AND q) OR (p AND r)",
           [](bool p, bool q, bool r) { return (p && q) || (p && r); });
    check3("Distributive: p OR (q AND r) = (p OR q) AND (p OR r)",
           "p OR (q AND r)",
           [](bool p, bool q, bool r) { return p || (q && r); },
           "(p OR q) AND (p OR r)",
           [](bool p, bool q, bool r) { return (p || q) && (p || r); });

    check2("De Morgan: NOT (p AND q) = NOT p OR NOT q", "NOT (p AND q)",
           [](bool p, bool q) { return !(p && q); }, "NOT p OR NOT q",
           [](bool p, bool q) { return !p || !q; });
    check2("De Morgan: NOT (p OR q) = NOT p AND NOT q", "NOT (p OR q)",
           [](bool p, bool q) { return !(p || q); }, "NOT p AND NOT q",
           [](bool p, bool q) { return !p && !q; });

    check2("Absorption: p OR (p AND q) = p", "p OR (p AND q)",
           [](bool p, bool q) { return p || (p && q); }, "p",
           [](bool p, bool) { return p; });
    check2("Absorption: p AND (p OR q) = p", "p AND (p OR q)",
           [](bool p, bool q) { return p && (p || q); }, "p",
           [](bool p, bool) { return p; });

    check1("Negation: p OR NOT p = T", "p OR NOT p",
           [](bool p) { return p || !p; }, "T", [](bool) { return true; });
    check1("Negation: p AND NOT p = F", "p AND NOT p",
           [](bool p) { return p && !p; }, "F", [](bool) { return false; });

    check2("Implication: p -> q = NOT p OR q", "p -> q",
           [](bool p, bool q) { return implies(p, q); }, "NOT p OR q",
           [](bool p, bool q) { return !p || q; });
    check2("Negated implication: NOT (p -> q) = p AND NOT q",
           "NOT (p -> q)", [](bool p, bool q) { return !implies(p, q); },
           "p AND NOT q", [](bool p, bool q) { return p && !q; });

    check2("Contraposition: p -> q = NOT q -> NOT p", "p -> q",
           [](bool p, bool q) { return implies(p, q); }, "NOT q -> NOT p",
           [](bool p, bool q) { return implies(!q, !p); });

    check2("Biconditional: p <-> q = (p -> q) AND (q -> p)", "p <-> q",
           [](bool p, bool q) { return iff(p, q); },
           "(p -> q) AND (q -> p)",
           [](bool p, bool q) { return implies(p, q) && implies(q, p); });
    check2("Biconditional: p <-> q = (p AND q) OR (NOT p AND NOT q)",
           "p <-> q", [](bool p, bool q) { return iff(p, q); },
           "(p AND q) OR (NOT p AND NOT q)",
           [](bool p, bool q) { return (p && q) || (!p && !q); });

    check2("XOR: p XOR q = (p OR q) AND NOT (p AND q)", "p XOR q",
           [](bool p, bool q) { return p != q; },
           "(p OR q) AND NOT (p AND q)",
           [](bool p, bool q) { return (p || q) && !(p && q); });
    check2("XOR: p XOR q = NOT (p <-> q)", "p XOR q",
           [](bool p, bool q) { return p != q; }, "NOT (p <-> q)",
           [](bool p, bool q) { return !iff(p, q); });
}

// ---------- Activity 5: classification ----------

const char* classify(bool anyTrue, bool anyFalse) {
    if (anyTrue && !anyFalse) return "tautology";
    if (!anyTrue) return "contradiction";
    return "contingency";
}

void classify1(const string& expression, const function<bool(bool)>& f) {
    cout << "\n" << expression << "\n  p | value\n  --+------\n";
    bool anyTrue = false, anyFalse = false;
    for (bool p : {true, false}) {
        bool v = f(p);
        cout << "  " << tf(p) << " |  " << tf(v) << '\n';
        anyTrue = anyTrue || v;
        anyFalse = anyFalse || !v;
    }
    cout << "  Has a true row: " << (anyTrue ? "yes" : "no")
         << "    Has a false row: " << (anyFalse ? "yes" : "no") << '\n'
         << "  Classification: " << classify(anyTrue, anyFalse) << '\n';
}

void classify2(const string& expression, const function<bool(bool, bool)>& f) {
    cout << "\n" << expression << "\n  p q | value\n  ----+------\n";
    bool anyTrue = false, anyFalse = false;
    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            bool v = f(p, q);
            cout << "  " << tf(p) << ' ' << tf(q) << " |  " << tf(v) << '\n';
            anyTrue = anyTrue || v;
            anyFalse = anyFalse || !v;
        }
    }
    cout << "  Has a true row: " << (anyTrue ? "yes" : "no")
         << "    Has a false row: " << (anyFalse ? "yes" : "no") << '\n'
         << "  Classification: " << classify(anyTrue, anyFalse) << '\n';
}

void activity5() {
    rule("Activity 5 - Tautology, contradiction, contingency");

    classify1("p OR NOT p", [](bool p) { return p || !p; });
    classify1("p AND NOT p", [](bool p) { return p && !p; });
    classify2("p AND q", [](bool p, bool q) { return p && q; });

    cout << "\nExercise 6:\n";
    classify2("(p AND q) -> p",
              [](bool p, bool q) { return implies(p && q, p); });
    classify2("(p OR q) AND NOT (p OR q)",
              [](bool p, bool q) { return (p || q) && !(p || q); });
}

// ---------- Exercise 7: generate all assignments with bit masks ----------

void exercise7BitMasks(int n) {
    rule("Exercise 7 - All assignments for n variables using bit masks");

    if (n < 1 || n > 16) {
        cout << "n must be between 1 and 16.\n";
        return;
    }

    int rows = 1 << n;
    cout << "n = " << n << ", unique assignments = 2^" << n << " = " << rows
         << "\nRows are printed T-first by counting masks from " << (rows - 1)
         << " down to 0:\n\n";

    for (int mask = rows - 1; mask >= 0; --mask) {
        for (int bit = n - 1; bit >= 0; --bit)
            cout << tf(((mask >> bit) & 1) != 0) << ' ';
        cout << '\n';
    }

    cout << "\nBit masks enumerate assignments only; they do not parse "
            "arbitrary formulas.\n";
}

// ---------- Exercise 8: all 16 binary Boolean functions ----------

void exercise8AllBinaryFunctions() {
    rule("Exercise 8 - All 16 binary Boolean functions");

    cout << "mask | TT TF FT FF\n"
         << "-----+------------\n";
    for (int mask = 0; mask < 16; ++mask) {
        cout << setw(4) << mask << " | ";
        for (int bit = 3; bit >= 0; --bit)
            cout << tf(((mask >> bit) & 1) != 0) << "  ";
        cout << '\n';
    }
    cout << "\nEvery 4-bit mask is one distinct output column, so there are "
            "exactly 16\nbinary Boolean functions, including constant T (15) "
            "and constant F (0).\n";
}

// ---------- Entry point ----------

int main() {
    activity1();
    activity2();
    activity3();
    activity4();
    activity5();
    exercise7BitMasks(3);
    exercise8AllBinaryFunctions();

    cout << "\nAll Lab 1 demonstrations completed.\n";
    return 0;
}
