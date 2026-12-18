/*
 * Lab2-1.cpp -- SET IDENTITIES
 * ----------------------------------------------------------------------------
 * Reference: Rosen, Discrete Mathematics and Its Applications (8th ed.),
 *            Section 2.2 "Set Operations".
 *
 * Purpose
 *   "Prove the truth using a program": for each standard set identity we build
 *   the left-hand side and the right-hand side INDEPENDENTLY from the concrete
 *   finite sets below, print both computed sets, and compare them. The program
 *   reports the conventional property name together with a PASS/FAIL result
 *   and returns a non-zero exit status if any check fails.
 *
 * Assumptions / notation (ASCII so the source stays portable)
 *   UNIV = {1,2,3,4,5,6}; every complement is relative to UNIV.
 *   A = {1,2,3},  B = {3,4,5},  C = {2,4,6},  empty = {}.
 *   In the printed identities:  U = union, ^ = intersection, - = difference,
 *   ~ = complement (relative to UNIV), symdiff = symmetric difference.
 *
 * IMPORTANT
 *   A finite example check is NOT a general mathematical proof. It confirms
 *   an identity only for these particular sets. A real proof shows
 *   x in LHS  <=>  x in RHS  for an ARBITRARY element x (element chasing).
 *   See the "why finite is not proof" note at the end of the run.
 *
 * Build: g++ -std=c++17 -Wall -Wextra -pedantic Lab2-1.cpp -o Lab2-1
 * Run:   ./Lab2-1
 * ----------------------------------------------------------------------------
 */

#include <algorithm>   // std::set_union, set_intersection, set_difference
#include <iostream>
#include <iterator>    // std::inserter
#include <set>
#include <sstream>
#include <string>

using Set = std::set<int>;  // std::set keeps elements sorted and unique

/* -------------------------------------------------------------------------- */
/* Representation helpers                                                     */
/* -------------------------------------------------------------------------- */

// Roster notation: {1,2,3}; the empty set is printed as {}.
std::string toString(const Set& s) {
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

/* -------------------------------------------------------------------------- */
/* Named set operations (Section 2.2)                                         */
/* -------------------------------------------------------------------------- */

Set setUnion(const Set& a, const Set& b) {
    Set result;
    std::set_union(a.begin(), a.end(), b.begin(), b.end(),
                   std::inserter(result, result.end()));
    return result;
}

Set setIntersection(const Set& a, const Set& b) {
    Set result;
    std::set_intersection(a.begin(), a.end(), b.begin(), b.end(),
                          std::inserter(result, result.end()));
    return result;
}

Set setDifference(const Set& a, const Set& b) {
    Set result;
    std::set_difference(a.begin(), a.end(), b.begin(), b.end(),
                        std::inserter(result, result.end()));
    return result;
}

// Complement of a relative to the universal set U: A^c = U - A.
Set setComplement(const Set& a, const Set& univ) {
    return setDifference(univ, a);
}

// A (symdiff) B = (A - B) U (B - A).
Set symmetricDifference(const Set& a, const Set& b) {
    return setUnion(setDifference(a, b), setDifference(b, a));
}

/* -------------------------------------------------------------------------- */
/* Checker: computes both sides, prints them, records PASS/FAIL               */
/* -------------------------------------------------------------------------- */

struct Verifier {
    int passed = 0;
    int failed = 0;

    bool check(const std::string& name, const std::string& identity,
               const Set& lhs, const Set& rhs) {
        const bool ok = (lhs == rhs);  // std::set equality = same members
        std::cout << "  [" << (ok ? "PASS" : "FAIL") << "] " << name
                  << ": " << identity << "\n"
                  << "          LHS = " << toString(lhs) << "\n"
                  << "          RHS = " << toString(rhs) << "\n";
        if (ok) {
            ++passed;
        } else {
            ++failed;
        }
        return ok;
    }
};

/* -------------------------------------------------------------------------- */
/* Main                                                                       */
/* -------------------------------------------------------------------------- */

int main() {
    // Hand-picked finite universe and operands (hand-calculated examples).
    const Set UNIV = {1, 2, 3, 4, 5, 6};
    const Set A = {1, 2, 3};
    const Set B = {3, 4, 5};
    const Set C = {2, 4, 6};
    const Set empty;

    std::cout << "============================================================\n"
              << "Lab 2-1 -- Set Operations and Identities (Section 2.2)\n"
              << "============================================================\n"
              << "UNIV = " << toString(UNIV) << "\n"
              << "A    = " << toString(A) << "\n"
              << "B    = " << toString(B) << "\n"
              << "C    = " << toString(C) << "\n"
              << "Complements are taken relative to UNIV.\n\n";

    /* ---- Demonstration: the five required base results ------------------- */
    std::cout << "--- Computed set operations (hand-checkable examples) ---\n"
              << "  A U B       = " << toString(setUnion(A, B)) << "\n"
              << "  A ^ B       = " << toString(setIntersection(A, B)) << "\n"
              << "  A - B       = " << toString(setDifference(A, B)) << "\n"
              << "  ~A          = " << toString(setComplement(A, UNIV)) << "\n"
              << "  A symdiff B = "
              << toString(symmetricDifference(A, B)) << "\n\n";

    /* ---- Identity verification ------------------------------------------ */
    std::cout << "--- Verifying each identity (name + computed LHS/RHS) ---\n";
    Verifier v;

    // Identity laws
    v.check("Identity", "A U {} = A", setUnion(A, empty), A);
    v.check("Identity", "A ^ UNIV = A", setIntersection(A, UNIV), A);

    // Domination laws
    v.check("Domination", "A U UNIV = UNIV", setUnion(A, UNIV), UNIV);
    v.check("Domination", "A ^ {} = {}", setIntersection(A, empty), empty);

    // Idempotent laws
    v.check("Idempotent", "A U A = A", setUnion(A, A), A);
    v.check("Idempotent", "A ^ A = A", setIntersection(A, A), A);

    // Double complement
    v.check("Double complement", "~(~A) = A",
            setComplement(setComplement(A, UNIV), UNIV), A);

    // Commutative laws
    v.check("Commutative", "A U B = B U A",
            setUnion(A, B), setUnion(B, A));
    v.check("Commutative", "A ^ B = B ^ A",
            setIntersection(A, B), setIntersection(B, A));

    // Associative laws
    v.check("Associative", "(A U B) U C = A U (B U C)",
            setUnion(setUnion(A, B), C), setUnion(A, setUnion(B, C)));
    v.check("Associative", "(A ^ B) ^ C = A ^ (B ^ C)",
            setIntersection(setIntersection(A, B), C),
            setIntersection(A, setIntersection(B, C)));

    // Distributive laws
    v.check("Distributive", "A ^ (B U C) = (A ^ B) U (A ^ C)",
            setIntersection(A, setUnion(B, C)),
            setUnion(setIntersection(A, B), setIntersection(A, C)));
    v.check("Distributive", "A U (B ^ C) = (A U B) ^ (A U C)",
            setUnion(A, setIntersection(B, C)),
            setIntersection(setUnion(A, B), setUnion(A, C)));

    // De Morgan's laws
    v.check("De Morgan", "~(A U B) = ~A ^ ~B",
            setComplement(setUnion(A, B), UNIV),
            setIntersection(setComplement(A, UNIV), setComplement(B, UNIV)));
    v.check("De Morgan", "~(A ^ B) = ~A U ~B",
            setComplement(setIntersection(A, B), UNIV),
            setUnion(setComplement(A, UNIV), setComplement(B, UNIV)));

    // Absorption laws
    v.check("Absorption", "A U (A ^ B) = A",
            setUnion(A, setIntersection(A, B)), A);
    v.check("Absorption", "A ^ (A U B) = A",
            setIntersection(A, setUnion(A, B)), A);

    // Complement laws
    v.check("Complement", "A U ~A = UNIV",
            setUnion(A, setComplement(A, UNIV)), UNIV);
    v.check("Complement", "A ^ ~A = {}",
            setIntersection(A, setComplement(A, UNIV)), empty);

    // Difference identity
    v.check("Difference", "A - B = A ^ ~B",
            setDifference(A, B),
            setIntersection(A, setComplement(B, UNIV)));

    // Symmetric difference identity
    v.check("Symmetric difference", "A symdiff B = (A - B) U (B - A)",
            symmetricDifference(A, B),
            setUnion(setDifference(A, B), setDifference(B, A)));

    /* ---- Summary and honesty note --------------------------------------- */
    std::cout << "\n--- Summary ---\n"
              << "  Checks passed: " << v.passed << "\n"
              << "  Checks failed: " << v.failed << "\n"
              << "Note: these PASS results verify the identities ONLY for the "
                 "finite sets above.\n"
              << "      A general proof requires showing membership equivalence "
                 "for an arbitrary x:\n"
              << "        x in LHS  <=>  x in RHS   (element-chasing argument).\n"
              << "      Edge cases worth testing yourself: A empty, B disjoint "
                 "from A, A = B = UNIV.\n";

    return (v.failed == 0) ? 0 : 1;  // non-zero when any check fails
}
