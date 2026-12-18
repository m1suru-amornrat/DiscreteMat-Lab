---
name: discrete-mathematics-lab2
description: Generate self-study C++17 laboratory programs and explanations for sets, set operations, functions, sequences, summations, cardinality, and matrices based on Rosen, Discrete Mathematics and Its Applications, 8th edition, Chapter 2.
---

# Lab 2 — Basic Structures with C++

## Reference and scope
Kenneth H. Rosen. (2019). *Discrete Mathematics and Its Applications* (8th ed.). McGraw-Hill Education. Chapter 2: Basic Structures: Sets, Functions, Sequences, Sums, and Matrices (Sections 2.1–2.6). Use original examples. The textbook has not been supplied for page-level verification; do not invent quotations or page numbers.

## When to use
Generate a self-study lab, demonstrations, exercises, or standalone C++ programs for Chapter 2.

## Inputs and defaults
- Audience: undergraduate computing students with introductory C++ knowledge.
- Duration: two 120-minute sessions; English; standard C++17.
- Outputs: `Lab2-1.cpp`, `Lab2-2.cpp`, expected console output for both, and this Markdown guide. Provide separate instructor solutions if requested.
- Ask only for missing details that materially affect the output.

## Learning outcomes
1. Represent finite sets and verify set identities.
2. Distinguish domain, codomain, range, injectivity, surjectivity, and bijectivity.
3. Generate explicit and recursively defined sequences and evaluate finite sums.
4. Explain finite cardinality and distinguish finite examples from infinite-set arguments.
5. Implement ordinary and Boolean matrix operations and examine algebraic properties.

## Lab 2-1 — Sets (120 minutes)
### Activity 1: Sets and representations (25 minutes; Section 2.1)
Explain roster and set-builder notation, membership, equality, empty set, universal set, subset and proper subset. Use `std::set<int>`; explain sorted unique elements and `count`, `includes`, and `size`. Demonstrate power sets and Cartesian products using `vector<Set>` and `vector<pair<int,int>>`.

### Activity 2: Set operations and identities (55 minutes; Section 2.2)
Let U={1,2,3,4,5,6}, A={1,2,3}, B={3,4,5}, C={2,4,6}. All complements are relative to U. Use named helper functions for union, intersection, difference and complement. Print operands, results and PASS/FAIL checks.

| Property | Mathematical identity |
|---|---|
| Identity | A ∪ ∅ = A; A ∩ U = A |
| Domination | A ∪ U = U; A ∩ ∅ = ∅ |
| Idempotent | A ∪ A = A; A ∩ A = A |
| Double complement | (Aᶜ)ᶜ = A |
| Commutative | A ∪ B = B ∪ A; A ∩ B = B ∩ A |
| Associative | (A ∪ B) ∪ C = A ∪ (B ∪ C); dual for intersection |
| Distributive | A ∩ (B ∪ C) = (A ∩ B) ∪ (A ∩ C); dual for union |
| De Morgan | (A ∪ B)ᶜ = Aᶜ ∩ Bᶜ; (A ∩ B)ᶜ = Aᶜ ∪ Bᶜ |
| Absorption | A ∪ (A ∩ B) = A; A ∩ (A ∪ B) = A |
| Complement | A ∪ Aᶜ = U; A ∩ Aᶜ = ∅ |
| Difference | A − B = A ∩ Bᶜ |
| Symmetric difference | A △ B = (A − B) ∪ (B − A) |

Expected: union {1,2,3,4,5}; intersection {3}; difference {1,2}; complement {4,5,6}; symmetric difference {1,2,4,5}.

### Activity 3: Cardinality (25 minutes; Section 2.5)
Demonstrate |P(A)| = 2^|A|, |A × B| = |A||B| and |A ∪ B| = |A| + |B| − |A ∩ B|. Expected values: 8, 9, and 5. Explain equal cardinality via a bijection. Discuss countably infinite sets (e.g. natural numbers and even natural numbers via n ↦ 2n) and uncountability of real numbers conceptually; finite enumeration cannot establish infinite cardinality. Limit generated power sets to small inputs (at most 16 elements).

### Self-study exercises (15 minutes)
- Predict the results before running the program. Change A and B to disjoint sets; repeat with A empty.
- Implement generalized union and intersection for a collection of sets (define the universe for empty intersection).
- Verify both De Morgan laws for every pair of subsets of {1,2,3}; explain why this is still only a finite test.
- Construct a bijection between two five-element sets.

## Lab 2-2 — Functions, Sequences, Summations and Matrices (120 minutes)
### Activity 1: Functions (30 minutes; Section 2.3)
Represent finite mappings with `std::map<int,int>` and validate that each domain element has exactly one image in the codomain. A map cannot represent multiple outputs for the same key; discuss this limitation.

| Concept | Definition / example |
|---|---|
| Function | f: A → B assigns exactly one output to each input |
| Range | {f(x): x ∈ A} ⊆ B |
| Injective | f(x)=f(y) implies x=y |
| Surjective | Every element of B is an image |
| Bijective | Injective and surjective |
| Inverse | f⁻¹ exists from B to A for bijective f |
| Composition | (g ∘ f)(x)=g(f(x)); check compatible domains |
| Floor / ceiling | ⌊−2.3⌋=−3; ⌈−2.3⌉=−2 |

Use f={1→2,2→4,3→6} with codomain {2,4,6}; contrast noninjective mappings and larger codomains. The inverse helper constructs an inverse on the range; require bijectivity for an inverse on the declared codomain. Explain identity functions, image of a subset, and composition order as extensions.

### Activity 2: Sequences (20 minutes; Section 2.4)
Use zero-based indexing and print n and a_n. Arithmetic: a_n=2+3n; geometric: a_n=2^n; Fibonacci: F_0=0, F_1=1, F_n=F_(n−1)+F_(n−2). Expected first six terms: 2,5,8,11,14,17; 1,2,4,8,16,32; 0,1,1,2,3,5. Explain explicit vs recursive definitions and integer overflow.

### Activity 3: Summations (20 minutes; Section 2.4)
Compare loop accumulation against closed forms for n=5.

| Sum | Closed form | Expected |
|---|---|---:|
| Σ(k), k=1..n | n(n+1)/2 | 15 |
| Σ(k²), k=1..n | n(n+1)(2n+1)/6 | 55 |
| Σ(k³), k=1..n | [n(n+1)/2]² | 225 |
| Σ(2^k), k=0..n−1 | 2^n−1 | 31 |
| Σ(2k+3), k=1..n | 2Σk+3n | 45 |

Explain linearity, splitting a sum, changing indices, and the general geometric sum (r^n−1)/(r−1) for r≠1, n for r=1. Use small integers; avoid floating-point `pow` for exact integer identities.

### Activity 4: Matrices (35 minutes; Section 2.6)
Use `vector<vector<int>>`, validate rectangular shape and compatible dimensions. Explain zero-based C++ indexing versus mathematical indexing.

| Property | Formula |
|---|---|
| Addition | (A+B)ij = aij+bij |
| Multiplication | (AB)ij = Σk aik bkj |
| Addition commutative / associative | A+B=B+A; (A+B)+C=A+(B+C) |
| Additive identity | A+0=A |
| Multiplicative identity | AI=IA=A (square case) |
| Multiplication associative | (AB)C=A(BC) |
| Distributive | A(B+C)=AB+AC; (A+B)C=AC+BC |
| Noncommutativity | AB need not equal BA |
| Transpose | (Aᵀ)ᵀ=A; (AB)ᵀ=BᵀAᵀ |
| Boolean product | (A ⊙ B)ij = OR over k of (aik AND bkj) |

For A=[[1,2],[3,4]], B=[[2,0],[1,2]], expect A+B=[[3,2],[4,6]], AB=[[4,4],[10,8]], BA=[[2,4],[7,10]]. Explain zero-one matrices, elementwise Boolean join/meet, Boolean powers, and matrix powers as extensions. Distinguish ordinary multiplication from Boolean multiplication.

### Self-study exercises (15 minutes)
- Construct an injective but not surjective function and a surjective but not injective function.
- Generate the first ten terms of a geometric sequence with ratio 3 and a Fibonacci sequence.
- Verify the summation formulas for n=1 through 20; test n=0 separately as an empty sum.
- Multiply a 2×3 matrix by a 3×2 matrix; manually calculate one entry.
- Implement elementwise Boolean join and meet; compare Boolean and ordinary products.

## Build and run
Linux/macOS (G++):
```sh
g++ -std=c++17 -Wall -Wextra -pedantic Lab2-1.cpp -o Lab2-1
./Lab2-1
g++ -std=c++17 -Wall -Wextra -pedantic Lab2-2.cpp -o Lab2-2
./Lab2-2
```
Windows MinGW PowerShell: use `-o Lab2-1.exe` and `-o Lab2-2.exe`, then ` .\Lab2-1.exe` and ` .\Lab2-2.exe` (without leading spaces). Visual Studio: use separate console projects, one main per project, C++17 or later.

## Execution workflow and quality gates
1. Introduce notation, assumptions, mathematical properties and hand-calculated examples before code.
2. Generate exactly two standalone source files with clear comments, descriptive identifiers, standard headers, and no external dependencies. Keep activities in labeled sections and use reusable functions.
3. Print actual computed values and PASS/FAIL checks; return nonzero on failed checks. Never hard-code computed results as output.
4. Explain why finite example checks are not general mathematical proofs. Include counterexamples and edge-case exercises.
5. Compile with C++17 and warnings enabled; run both files and save actual console output. Report any unverified execution or failed checks.
6. Provide self-study exercises and optional separate instructor solutions. Do not include a grading rubric unless requested.
7. Deliver `skill-lab2.md`, `Lab2-1.cpp`, `Lab2-2.cpp`, and both expected-output text files as downloadable artifacts.
