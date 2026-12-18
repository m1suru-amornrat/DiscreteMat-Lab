/*
 * Lab2-2.cpp -- FUNCTIONS, SEQUENCES, SUMS AND MATRICES
 * ----------------------------------------------------------------------------
 * Reference: Rosen, Discrete Mathematics and Its Applications (8th ed.),
 *            Sections 2.3 (Functions), 2.4 (Sequences and Summations),
 *            2.6 (Matrices).
 *
 * Purpose
 *   Demonstrate the defining properties of functions, sequences, summations
 *   and matrices. Every property is printed with its NAME and an example of
 *   its use, and is backed by a computed PASS/FAIL check. The program returns
 *   a non-zero exit status if any check fails.
 *
 * Conventions
 *   - Functions: std::map<int,int> models f: A -> B; a map cannot hold two
 *     images for one key, so "exactly one output per input" is automatic.
 *   - Sequences use zero-based C++ indexing: term n is a_n.
 *   - Sums compare loop accumulation with closed forms using exact integers.
 *   - Matrices use vector<vector<int>> with zero-based (i,j) indexing, which
 *     is one less than the textbook's (i,j) numbering.
 *
 * IMPORTANT
 *   Passing these finite examples is NOT a general mathematical proof; the
 *   properties are guaranteed by their definitions/theorems, not by testing.
 *
 * Build: g++ -std=c++17 -Wall -Wextra -pedantic Lab2-2.cpp -o Lab2-2
 * Run:   ./Lab2-2
 * ----------------------------------------------------------------------------
 */

#include <algorithm>   // std::set_union not needed; kept for std::equal-free checks
#include <cmath>       // std::floor, std::ceil
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

/* -------------------------------------------------------------------------- */
/* Shared formatting and reporting helpers                                    */
/* -------------------------------------------------------------------------- */

using IntSet = std::set<int>;
using Mapping = std::map<int, int>;
using Matrix = std::vector<std::vector<int>>;

std::string toString(const IntSet& s) {
    std::ostringstream out;
    out << "{";
    bool first = true;
    for (int x : s) {
        if (!first) out << ",";
        out << x;
        first = false;
    }
    out << "}";
    return out.str();
}

std::string toString(const Mapping& f) {
    std::ostringstream out;
    out << "{";
    bool first = true;
    for (const auto& p : f) {
        if (!first) out << ",";
        out << p.first << "->" << p.second;
        first = false;
    }
    out << "}";
    return out.str();
}

std::string toString(const std::vector<int>& v) {
    std::ostringstream out;
    out << "{";
    for (std::size_t i = 0; i < v.size(); ++i) {
        if (i) out << ",";
        out << v[i];
    }
    out << "}";
    return out.str();
}

std::string toString(const Matrix& m) {
    std::ostringstream out;
    out << "[";
    for (std::size_t i = 0; i < m.size(); ++i) {
        if (i) out << ",";
        out << "[";
        for (std::size_t j = 0; j < m[i].size(); ++j) {
            if (j) out << ",";
            out << m[i][j];
        }
        out << "]";
    }
    out << "]";
    return out.str();
}

struct Reporter {
    int passed = 0;
    int failed = 0;

    // A property illustration with no true/false assertion.
    void info(const std::string& name, const std::string& detail) {
        std::cout << "  " << name << ": " << detail << "\n";
    }

    // A property plus an example and a computed PASS/FAIL assertion.
    bool verify(const std::string& name, const std::string& detail,
                bool condition) {
        std::cout << "  [" << (condition ? "PASS" : "FAIL") << "] " << name
                  << ": " << detail << "\n";
        if (condition) {
            ++passed;
        } else {
            ++failed;
        }
        return condition;
    }
};

/* ========================================================================== */
/* ACTIVITY 1 -- FUNCTIONS (Section 2.3)                                      */
/* ========================================================================== */

namespace fn {

// f: domain -> codomain is well-defined when every domain element appears
// exactly once (std::map guarantees uniqueness of keys) and each image lies
// in the declared codomain.
bool hasExactlyOneImage(const Mapping& f, const IntSet& domain,
                        const IntSet& codomain) {
    if (f.size() != domain.size()) return false;
    for (int x : domain) {
        auto it = f.find(x);
        if (it == f.end()) return false;          // missing image
        if (codomain.count(it->second) == 0) return false;  // image outside B
    }
    return true;
}

// range(f) = { f(x) : x in domain(f) }  (subset of the codomain).
IntSet rangeOf(const Mapping& f) {
    IntSet r;
    for (const auto& p : f) r.insert(p.second);
    return r;
}

// Image of a subset S of the domain: f(S) = { f(x) : x in S }.
IntSet imageOf(const Mapping& f, const IntSet& S) {
    IntSet r;
    for (int x : S) {
        auto it = f.find(x);
        if (it != f.end()) r.insert(it->second);
    }
    return r;
}

// Injective: f(x) = f(y) implies x = y (distinct images).
bool isInjective(const Mapping& f) {
    IntSet seen;
    for (const auto& p : f) {
        if (!seen.insert(p.second).second) return false;  // duplicate image
    }
    return true;
}

// Surjective onto codomain B: every element of B is an image.
bool isSurjective(const Mapping& f, const IntSet& codomain) {
    return rangeOf(f) == codomain;
}

Mapping inverseOnRange(const Mapping& f) {
    Mapping inv;
    for (const auto& p : f) inv[p.second] = p.first;  // valid when injective
    return inv;
}

// (g o f)(x) = g(f(x)); only terms with f(x) in dom(g) survive.
Mapping compose(const Mapping& g, const Mapping& f) {
    Mapping h;
    for (const auto& p : f) {
        auto it = g.find(p.second);
        if (it != g.end()) h[p.first] = it->second;
    }
    return h;
}

Mapping identityFunction(const IntSet& s) {
    Mapping id;
    for (int x : s) id[x] = x;
    return id;
}

void run(Reporter& rep) {
    std::cout << "\n=== ACTIVITY 1: FUNCTIONS (Section 2.3) ===\n";
    const IntSet domain = {1, 2, 3};
    const IntSet codomain = {2, 4, 6};
    const Mapping f = {{1, 2}, {2, 4}, {3, 6}};   // bijection by hand
    const Mapping g = {{2, 10}, {4, 20}, {6, 30}}; // dom(g) = codomain(f)
    const Mapping h = {{1, 2}, {2, 2}, {3, 4}};   // counterexample mapping
    const IntSet subset = {1, 3};

    std::cout << "  domain = " << toString(domain)
              << ", codomain = " << toString(codomain) << "\n"
              << "  f = " << toString(f) << "\n"
              << "  g = " << toString(g) << "\n\n";

    rep.verify("Function (well-defined)",
               "f: " + toString(domain) + " -> " + toString(codomain) +
                   " = " + toString(f) + " gives each input exactly one image",
               hasExactlyOneImage(f, domain, codomain));

    const IntSet range = rangeOf(f);
    rep.verify("Range",
               "range(f) = " + toString(range) + " is a subset of " +
                   toString(codomain),
               std::includes(codomain.begin(), codomain.end(), range.begin(),
                             range.end()));

    rep.verify("Injective (one-to-one)",
               "f(1)=2, f(2)=4, f(3)=6 are distinct, so f(x)=f(y) => x=y",
               isInjective(f));

    rep.verify("Surjective (onto)",
               "every element of " + toString(codomain) + " is hit by f",
               isSurjective(f, codomain));

    rep.verify("Bijective",
               "f is injective AND surjective onto the declared codomain",
               isInjective(f) && isSurjective(f, codomain));

    const Mapping inv = inverseOnRange(f);
    rep.verify("Inverse",
               "f^-1 = " + toString(inv) +
                   "; f^-1 o f = identity on domain and f o f^-1 = "
                   "identity on codomain",
               compose(inv, f) == identityFunction(domain) &&
                   compose(f, inv) == identityFunction(codomain));

    const Mapping gf = compose(g, f);
    rep.verify("Composition",
               "(g o f)(x) = g(f(x)) = " + toString(gf) +
                   "; e.g. (g o f)(1) = g(2) = 10",
               gf.at(1) == 10 && gf.at(2) == 20 && gf.at(3) == 30);

    rep.verify("Floor and ceiling",
               "floor(-2.3) = -3 and ceil(-2.3) = -2",
               std::floor(-2.3) == -3.0 && std::ceil(-2.3) == -2.0);

    rep.verify("Identity function",
               "id(x) = x on " + toString(domain) + "; f o id = f",
               compose(f, identityFunction(domain)) == f);

    rep.verify("Image of a subset",
               "f(" + toString(subset) + ") = " +
                   toString(imageOf(f, subset)) + " subset of range(f)",
               imageOf(f, subset) == IntSet({2, 6}));

    rep.verify("Counterexample (not injective / not surjective)",
               "h = " + toString(h) + ": h(1)=h(2)=2 so not injective; 6 "
               "has no preimage so not surjective",
               !isInjective(h) && !isSurjective(h, codomain));

    rep.info("Map limitation",
             "std::map cannot store two outputs for one key; a general "
             "relation must use e.g. vector<pair<int,int>>.");
}

}  // namespace fn

/* ========================================================================== */
/* ACTIVITY 2 -- SEQUENCES (Section 2.4)                                      */
/* ========================================================================== */

namespace seq {

int arithmetic(int n) { return 2 + 3 * n; }        // explicit: a_n = 2+3n

// Exact integer power for non-negative exponent (no floating-point pow).
int integerPower(int base, int exp) {
    int r = 1;
    for (int i = 0; i < exp; ++i) r *= base;
    return r;
}
int geometric(int n) { return integerPower(2, n); } // explicit: a_n = 2^n

// Recursive definition computed iteratively: F_0=0, F_1=1, F_n=F_{n-1}+F_{n-2}.
int fibonacci(int n) {
    if (n == 0) return 0;
    if (n == 1) return 1;
    int a = 0, b = 1;
    for (int i = 2; i <= n; ++i) {
        int c = a + b;
        a = b;
        b = c;
    }
    return b;
}

template <typename F>
std::vector<int> firstTerms(int count, F term) {
    std::vector<int> v;
    for (int n = 0; n < count; ++n) v.push_back(term(n));
    return v;
}

void run(Reporter& rep) {
    std::cout << "\n=== ACTIVITY 2: SEQUENCES (Section 2.4) ===\n";
    const int N = 6;  // first six terms, zero-based n = 0..5

    std::cout << "  n :  0  1  2  3  4  5\n";
    std::cout << "  arithmetic a_n = 2+3n   : ";
    for (int n = 0; n < N; ++n) std::cout << arithmetic(n) << " ";
    std::cout << "\n  geometric  a_n = 2^n    : ";
    for (int n = 0; n < N; ++n) std::cout << geometric(n) << " ";
    std::cout << "\n  Fibonacci  F_n (recursive): ";
    for (int n = 0; n < N; ++n) std::cout << fibonacci(n) << " ";
    std::cout << "\n\n";

    rep.verify("Explicit sequence (arithmetic)",
               "a_n = 2+3n gives " + toString(firstTerms(N, arithmetic)),
               firstTerms(N, arithmetic) ==
                   std::vector<int>({2, 5, 8, 11, 14, 17}));

    rep.verify("Explicit sequence (geometric)",
               "a_n = 2^n gives " + toString(firstTerms(N, geometric)),
               firstTerms(N, geometric) ==
                   std::vector<int>({1, 2, 4, 8, 16, 32}));

    rep.verify("Recursive sequence (Fibonacci)",
               "F_0=0, F_1=1, F_n=F_(n-1)+F_(n-2) gives " +
                   toString(firstTerms(N, fibonacci)),
               firstTerms(N, fibonacci) ==
                   std::vector<int>({0, 1, 1, 2, 3, 5}));

    rep.info("Explicit vs recursive / overflow",
             "Closed forms give a_n directly; recursion builds from previous "
             "terms. Integer sequences overflow a fixed-width type "
             "(e.g. 2^31 exceeds int).");
}

}  // namespace seq

/* ========================================================================== */
/* ACTIVITY 3 -- SUMMATIONS (Section 2.4)                                     */
/* ========================================================================== */

namespace sums {

long long loopSumK(int n) {
    long long s = 0;
    for (int k = 1; k <= n; ++k) s += k;
    return s;
}
long long closedSumK(int n) { return 1LL * n * (n + 1) / 2; }

long long loopSumK2(int n) {
    long long s = 0;
    for (int k = 1; k <= n; ++k) s += 1LL * k * k;
    return s;
}
long long closedSumK2(int n) {
    return 1LL * n * (n + 1) * (2 * n + 1) / 6;
}

long long loopSumK3(int n) {
    long long s = 0;
    for (int k = 1; k <= n; ++k) s += 1LL * k * k * k;
    return s;
}
long long closedSumK3(int n) {
    long long t = closedSumK(n);
    return t * t;
}

long long integerPowerLL(int base, int exp) {
    long long r = 1;
    for (int i = 0; i < exp; ++i) r *= base;
    return r;
}

// Sum_{k=0}^{n-1} 2^k  (empty when n = 0).
long long loopSumGeom(int n) {
    long long s = 0, p = 1;
    for (int k = 0; k < n; ++k) {
        s += p;
        p *= 2;
    }
    return s;
}
long long closedSumGeom(int n) { return integerPowerLL(2, n) - 1; }

long long loopSumLinear(int n) {
    long long s = 0;
    for (int k = 1; k <= n; ++k) s += 2 * k + 3;
    return s;
}
long long closedSumLinear(int n) { return 2 * closedSumK(n) + 3LL * n; }

void verifySum(Reporter& rep, const std::string& name,
               const std::string& formula, long long loopValue,
               long long closedValue) {
    std::ostringstream detail;
    detail << formula << " -> loop = " << loopValue
           << ", closed form = " << closedValue;
    rep.verify(name, detail.str(), loopValue == closedValue);
}

void run(Reporter& rep, int n) {
    std::cout << "\n=== ACTIVITY 3: SUMMATIONS (Section 2.4), n = " << n
              << " ===\n";
    verifySum(rep, "Sum of first n integers", "sum k, k=1..n = n(n+1)/2",
              loopSumK(n), closedSumK(n));
    verifySum(rep, "Sum of squares", "sum k^2, k=1..n = n(n+1)(2n+1)/6",
              loopSumK2(n), closedSumK2(n));
    verifySum(rep, "Sum of cubes", "sum k^3, k=1..n = [n(n+1)/2]^2",
              loopSumK3(n), closedSumK3(n));
    verifySum(rep, "Geometric sum", "sum 2^k, k=0..n-1 = 2^n - 1",
              loopSumGeom(n), closedSumGeom(n));
    verifySum(rep, "Linear-combination sum",
              "sum (2k+3), k=1..n = 2*sum k + 3n",
              loopSumLinear(n), closedSumLinear(n));

    rep.verify("Empty sum (edge case, n = 0)",
               "sums with no terms equal 0",
               loopSumK(0) == 0 && loopSumGeom(0) == 0 &&
                   loopSumLinear(0) == 0);

    rep.info("Summation rules",
             "Linearity lets you split sums; index shifts re-label terms; "
             "the general geometric sum is (r^n - 1)/(r - 1) for r != 1 and "
             "n for r = 1. Exact integer arithmetic avoids floating error.");
}

}  // namespace sums

/* ========================================================================== */
/* ACTIVITY 4 -- MATRICES (Section 2.6)                                       */
/* ========================================================================== */

namespace mat {

int rowsOf(const Matrix& m) { return static_cast<int>(m.size()); }
int colsOf(const Matrix& m) {
    return m.empty() ? 0 : static_cast<int>(m[0].size());
}

bool isRectangular(const Matrix& m) {
    if (m.empty()) return true;
    const std::size_t cols = m[0].size();
    for (const auto& row : m) {
        if (row.size() != cols) return false;
    }
    return true;
}

Matrix add(const Matrix& a, const Matrix& b) {
    if (!isRectangular(a) || !isRectangular(b) ||
        rowsOf(a) != rowsOf(b) || colsOf(a) != colsOf(b)) {
        std::cerr << "add(): incompatible or ragged matrices\n";
        return {};
    }
    Matrix r = a;
    for (int i = 0; i < rowsOf(a); ++i) {
        for (int j = 0; j < colsOf(a); ++j) r[i][j] += b[i][j];
    }
    return r;
}

// (AB)_ij = sum_k a_ik * b_kj; requires cols(a) == rows(b).
Matrix multiply(const Matrix& a, const Matrix& b) {
    if (!isRectangular(a) || !isRectangular(b) ||
        colsOf(a) != rowsOf(b)) {
        std::cerr << "multiply(): incompatible or ragged matrices\n";
        return {};
    }
    Matrix r(rowsOf(a), std::vector<int>(colsOf(b), 0));
    for (int i = 0; i < rowsOf(a); ++i) {
        for (int k = 0; k < colsOf(a); ++k) {
            for (int j = 0; j < colsOf(b); ++j) {
                r[i][j] += a[i][k] * b[k][j];
            }
        }
    }
    return r;
}

Matrix transpose(const Matrix& a) {
    Matrix r(colsOf(a), std::vector<int>(rowsOf(a), 0));
    for (int i = 0; i < rowsOf(a); ++i) {
        for (int j = 0; j < colsOf(a); ++j) r[j][i] = a[i][j];
    }
    return r;
}

Matrix zeroMatrix(int rows, int cols) {
    return Matrix(rows, std::vector<int>(cols, 0));
}

Matrix identityMatrix(int n) {
    Matrix I = zeroMatrix(n, n);
    for (int i = 0; i < n; ++i) I[i][i] = 1;
    return I;
}

// Boolean product: (A (.) B)_ij = OR over k of (a_ik AND b_kj), for 0-1 matrices.
Matrix booleanProduct(const Matrix& a, const Matrix& b) {
    Matrix r = zeroMatrix(rowsOf(a), colsOf(b));
    for (int i = 0; i < rowsOf(a); ++i) {
        for (int j = 0; j < colsOf(b); ++j) {
            bool value = false;
            for (int k = 0; k < colsOf(a); ++k) {
                value = value || (a[i][k] && b[k][j]);
            }
            r[i][j] = value ? 1 : 0;
        }
    }
    return r;
}

void run(Reporter& rep) {
    std::cout << "\n=== ACTIVITY 4: MATRICES (Section 2.6) ===\n";
    const Matrix A = {{1, 2}, {3, 4}};
    const Matrix B = {{2, 0}, {1, 2}};
    const Matrix C = {{1, 1}, {0, 1}};
    const Matrix Z = zeroMatrix(2, 2);
    const Matrix I = identityMatrix(2);
    const Matrix X = {{1, 1}, {0, 1}};  // zero-one matrices for Boolean product
    const Matrix Y = {{1, 0}, {1, 1}};

    std::cout << "  A = " << toString(A) << "   B = " << toString(B) << "\n"
              << "  C = " << toString(C) << "   I = " << toString(I) << "\n"
              << "  (indices shown are zero-based in C++, one-based in text)\n\n";

    std::cout << "  Hand-checkable examples:\n"
              << "    A+B = " << toString(add(A, B)) << "\n"
              << "    A*B = " << toString(multiply(A, B)) << "\n"
              << "    B*A = " << toString(multiply(B, A)) << "\n\n";

    rep.verify("Matrix addition",
               "(A+B)_ij = a_ij + b_ij; A+B = " + toString(add(A, B)),
               add(A, B) == Matrix({{3, 2}, {4, 6}}));

    rep.verify("Matrix multiplication",
               "(AB)_ij = sum_k a_ik b_kj; AB = " + toString(multiply(A, B)),
               multiply(A, B) == Matrix({{4, 4}, {10, 8}}));

    rep.verify("Rectangular multiplication example",
               "2x3 times 3x2: D={{1,2,3},{4,5,6}}, E={{7,8},{9,10},{11,12}}; "
               "(DE)_(0,0) = 1*7+2*9+3*11 = 58",
               multiply({{1, 2, 3}, {4, 5, 6}},
                        {{7, 8}, {9, 10}, {11, 12}})[0][0] == 58);

    rep.verify("Addition commutative", "A+B = B+A", add(A, B) == add(B, A));

    rep.verify("Addition associative", "(A+B)+C = A+(B+C)",
               add(add(A, B), C) == add(A, add(B, C)));

    rep.verify("Additive identity", "A+0 = A", add(A, Z) == A);

    rep.verify("Multiplicative identity", "AI = IA = A (square case)",
               multiply(A, I) == A && multiply(I, A) == A);

    rep.verify("Multiplication associative", "(AB)C = A(BC)",
               multiply(multiply(A, B), C) == multiply(A, multiply(B, C)));

    rep.verify("Distributive (left)", "A(B+C) = AB + AC",
               multiply(A, add(B, C)) ==
                   add(multiply(A, B), multiply(A, C)));

    rep.verify("Distributive (right)", "(A+B)C = AC + BC",
               multiply(add(A, B), C) ==
                   add(multiply(A, C), multiply(B, C)));

    rep.verify("Noncommutativity",
               "AB need not equal BA; AB = " + toString(multiply(A, B)) +
                   " but BA = " + toString(multiply(B, A)),
               multiply(A, B) != multiply(B, A));

    rep.verify("Transpose involution", "(A^T)^T = A",
               transpose(transpose(A)) == A);

    rep.verify("Transpose of a product", "(AB)^T = B^T A^T",
               transpose(multiply(A, B)) ==
                   multiply(transpose(B), transpose(A)));

    rep.verify("Boolean product",
               "X (.) Y = OR_k (x_ik AND y_kj) = " +
                   toString(booleanProduct(X, Y)) +
                   "; ordinary XY = " + toString(multiply(X, Y)) +
                   " differs, so Boolean != ordinary multiplication",
               booleanProduct(X, Y) == Matrix({{1, 1}, {1, 1}}) &&
                   multiply(X, Y) != booleanProduct(X, Y));

    rep.info("Zero-based indexing",
             "C++ entry (i,j) is the textbook's (i+1,j+1); matrices must be "
             "rectangular and multiplication needs cols(A) = rows(B).");
}

}  // namespace mat

/* ========================================================================== */
/* Main                                                                       */
/* ========================================================================== */

int main() {
    std::cout << "============================================================\n"
              << "Lab 2-2 -- Functions, Sequences, Summations, Matrices\n"
              << "============================================================\n";

    Reporter rep;
    fn::run(rep);
    seq::run(rep);
    sums::run(rep, 5);
    mat::run(rep);

    std::cout << "\n--- Summary ---\n"
              << "  Checks passed: " << rep.passed << "\n"
              << "  Checks failed: " << rep.failed << "\n"
              << "Note: finite examples illustrate the properties but do not "
                 "prove them in general;\n"
              << "      the definitions and algebraic theorems provide the "
                 "actual guarantees.\n"
              << "      Try the self-study edge cases: non-bijective maps, "
                 "n=0 sums, and ragged matrices.\n";

    return (rep.failed == 0) ? 0 : 1;
}
