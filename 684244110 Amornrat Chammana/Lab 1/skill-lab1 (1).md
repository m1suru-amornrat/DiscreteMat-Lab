---
name: discrete-mathematics-lab1
description: Generate C++ laboratory exercises, truth tables, and solutions for propositional logic and propositional equivalences based on Rosen, Discrete Mathematics and Its Applications, 8th edition, Chapter 1.
---

# Lab 1 — Propositional Logic with C++

## Reference and scope
Kenneth H. Rosen. (2019). *Discrete Mathematics and Its Applications* (8th ed.). McGraw-Hill Education. Chapter 1, The Foundations: Logic and Proofs, especially Sections 1.1 and 1.3. Use original examples aligned with these topics; do not reproduce textbook exercises verbatim. Predicate logic and quantifiers are outside this lab's scope. The textbook itself has not been supplied for page-level verification.

## When to use
Generate a lab handout, demonstration, assignment, answer key, or C++ truth-table program for propositional logic.

## Inputs and defaults
- Audience: undergraduate computing students with introductory C++ knowledge.
- Duration: 120 minutes; language: English unless otherwise requested.
- Compiler: standard C++17 (G++, Visual Studio, or VS Code with a configured compiler).
- Output: Markdown handout, complete compilable C++ examples, expected output, exercises, separate instructor solutions, and rubric.
- Ask only for missing details that materially affect the requested output; otherwise use defaults.

## Learning outcomes
1. Distinguish propositions from non-propositions and identify truth values.
2. Translate mathematical connectives into C++ Boolean expressions.
3. Generate all 2^n assignments using loops.
4. Evaluate compound propositions and distinguish tautologies, contradictions, and contingencies.
5. Verify logical equivalences using exhaustive truth tables.

## Logical operators
| Operation | Notation | C++ |
|---|---|---|
| Negation | ¬p | `!p` |
| Conjunction | p ∧ q | `p && q` |
| Inclusive disjunction | p ∨ q | `p \|\| q` |
| Exclusive disjunction | p ⊕ q | `p != q` |
| Conditional | p → q | `!p \|\| q` |
| Biconditional | p ↔ q | `p == q` |
| NAND (extension) | ¬(p ∧ q) | `!(p && q)` |
| NOR (extension) | ¬(p ∨ q) | `!(p \|\| q)` |

Use parentheses explicitly. Explain that `^` is bitwise XOR in C++; `!=` expresses Boolean XOR clearly. Do not use `->` for implication. Explain short-circuit evaluation and distinguish `=` from `==`.

## Lab activity 1 — Fundamental connectives (30 minutes)
Explain each operator, give its mathematical definition, and show its C++ implementation. Generate the following table with loops, using T and F.

| p | q | ¬p | ¬q | AND | OR | XOR | p→q | p↔q | NAND | NOR |
|---|---|---|---|---|---|---|---|---|---|---|
| T | T | F | F | T | T | F | T | T | F | F |
| T | F | F | T | F | T | T | F | F | T | F |
| F | T | T | F | F | T | T | T | F | T | F |
| F | F | T | T | F | F | F | T | T | T | T |

```cpp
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
```

## Lab activity 2 — Conditional variants (15 minutes)
Generate columns for conditional `!p || q`, converse `!q || p`, inverse `p || !q`, and contrapositive `q || !p`. Verify that conditional and contrapositive agree, and converse and inverse agree. Explain why the conditional is false only when p is true and q is false.

## Lab activity 3 — Compound propositions (25 minutes)
Use three variables and eight assignments. Include intermediate columns for `(p && q) || !r`, `!(p || q)`, and `(p && q) -> r` (mathematical implication, implemented using `implies`). Classify the first and third expressions as contingencies.

```cpp
#include <iostream>
#include <initializer_list>
using namespace std;
char tf(bool x) { return x ? 'T' : 'F'; }
int main() {
    cout << "p q r | p AND q | NOT r | (p AND q) OR NOT r | (p AND q)->r\n";
    for (bool p : {true, false})
        for (bool q : {true, false})
            for (bool r : {true, false})
                cout << tf(p) << ' ' << tf(q) << ' ' << tf(r) << " | "
                     << tf(p && q) << " | " << tf(!r) << " | "
                     << tf((p && q) || !r) << " | "
                     << tf(!(p && q) || r) << '\n';
}
```

## Lab activity 4 — Logical equivalences (25 minutes)
For each law, show the mathematical formula, equivalent C++ expressions, intermediate truth-table columns, and an exhaustive equality check. Cover both dual forms where applicable:
- Identity: p ∧ T ≡ p; p ∨ F ≡ p.
- Domination: p ∨ T ≡ T; p ∧ F ≡ F.
- Idempotent: p ∧ p ≡ p; p ∨ p ≡ p.
- Double negation: ¬¬p ≡ p.
- Commutative and associative laws for AND and OR.
- Distributive laws: p ∧ (q ∨ r) ≡ (p ∧ q) ∨ (p ∧ r); p ∨ (q ∧ r) ≡ (p ∨ q) ∧ (p ∨ r).
- De Morgan's laws: ¬(p ∧ q) ≡ ¬p ∨ ¬q; ¬(p ∨ q) ≡ ¬p ∧ ¬q.
- Absorption: p ∨ (p ∧ q) ≡ p; p ∧ (p ∨ q) ≡ p.
- Negation: p ∨ ¬p ≡ T; p ∧ ¬p ≡ F.
- Implication: p → q ≡ ¬p ∨ q; ¬(p → q) ≡ p ∧ ¬q.
- Contraposition: p → q ≡ ¬q → ¬p.
- Biconditional: p ↔ q ≡ (p → q) ∧ (q → p) ≡ (p ∧ q) ∨ (¬p ∧ ¬q).
- XOR: p ⊕ q ≡ (p ∨ q) ∧ ¬(p ∧ q) ≡ ¬(p ↔ q).

Example verification program:
```cpp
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
```

## Lab activity 5 — Classification and assessment (25 minutes)
Generate truth tables for `p || !p` (tautology), `p && !p` (contradiction), and `p && q` (contingency). Track whether any row is true and whether any row is false. Classify based on all rows, not a single assignment.

### Student exercises
1. Write a standalone negation truth-table program.
2. Generate all fundamental connectives for p and q without hard-coded results.
3. Generate conditional, converse, inverse, and contrapositive tables.
4. Evaluate `(p || q) && !r` with all eight assignments.
5. Verify both De Morgan laws and both distributive laws.
6. Classify `((p && q) -> p)` and `(p || q) && !(p || q)`.
7. Challenge: generate all assignments for n variables using bit masks (limit n to 1–16 for manageable output). For row order T-first, iterate masks from (1u << n)-1 down to 0 using a signed counter. Explain that assignment generation alone does not parse arbitrary formulas; use explicitly coded expressions unless a parser is requested.
8. Optional advanced challenge: enumerate all 16 binary Boolean functions by treating a four-bit mask as the output column for TT, TF, FT, FF. Distinguish this from the six fundamental connectives.

### Instructor answer key
1. T→F, F→T.
2. Match activity 1.
3. Conditional and contrapositive: T,F,T,T; converse and inverse: T,T,F,T (TT,TF,FT,FF).
4. F,T,F,T,F,T,F,F (TTT,TTF,TFT,TFF,FTT,FTF,FFT,FFF).
5. Every row must match for each law.
6. Tautology and contradiction, respectively.
7. Exactly 2^n unique rows.
8. Exactly 16 distinct output columns, including constant false and constant true.


## Build and run
Linux/macOS with G++: `g++ -std=c++17 -Wall -Wextra lab1.cpp -o lab1` then `./lab1`.
Windows with MinGW: `g++ -std=c++17 -Wall -Wextra lab1.cpp -o lab1.exe` then `.\lab1.exe` in PowerShell.

## Execution workflow and quality gates
1. Establish learning objectives and scope; use the reference above without claiming direct access to unavailable pages.
2. Generate a student handout with theory, notation, examples, exercises, and expected output for demonstrations.
3. Generate separate instructor solutions with complete standalone C++ programs for every assigned exercise and each required equivalence, including expected truth tables.
4. Ensure each table has exactly 2^n unique assignments, ordered T-first, and all intermediate and final columns are correct.
5. Compile and run each program if a compiler is available; compare results with independently calculated truth values. If unavailable, state that execution was not verified.
6. Provide a grading rubric and reference. Do not invent page numbers or quotations.
7. Default deliverables: lab1.md, lab1.cpp (or numbered standalone programs), and lab1-solutions.md. Provide downloadable files when requested.
