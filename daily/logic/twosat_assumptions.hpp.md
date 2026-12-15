---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/twosat_assumptions.cpp
    title: tests/twosat_assumptions.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://github.com/28q/eezCPLibrary
  bundledCode: "#line 2 \"daily/logic/twosat_assumptions.hpp\"\n// eez CP Library:\
    \ https://github.com/28q/eezCPLibrary\n#include <algorithm>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n// A fixed 2-CNF queried with independent\
    \ lists of literals required to be true.\n// Literal 2*v means !x[v], 2*v+1 means\
    \ x[v]. Negation toggles the low bit.\nclass TwoSatAssumptions {\n    std::vector<int>\
    \ component_;\n    std::vector<std::vector<int>> dag_;\n    bool consistent_ =\
    \ true;\n\n    void check(int lit) const {\n        if (lit < 0 || static_cast<std::size_t>(lit)\
    \ >= component_.size())\n            throw std::out_of_range(\"literal index\"\
    );\n    }\n\npublic:\n    static int literal(int variable, bool positive) {\n\
    \        if (variable < 0 || variable > std::numeric_limits<int>::max() / 2)\n\
    \            throw std::out_of_range(\"variable index\");\n        return 2 *\
    \ variable + positive;\n    }\n\n    // Each clause is (a OR b), with a unit clause\
    \ represented by (a, a).\n    TwoSatAssumptions(int variables, const std::vector<std::pair<int,\
    \ int>>& clauses) {\n        if (variables < 0 || variables > std::numeric_limits<int>::max()\
    \ / 2)\n            throw std::invalid_argument(\"invalid variable count\");\n\
    \        const int n = 2 * variables;\n        component_.assign(n, -1);\n   \
    \     std::vector<std::vector<int>> g(n), reverse(n);\n        auto edge = [&](int\
    \ x, int y) {\n            g[x].push_back(y);\n            reverse[y].push_back(x);\n\
    \        };\n        for (auto [a, b] : clauses) {\n            check(a);\n  \
    \          check(b);\n            edge(a ^ 1, b);\n            edge(b ^ 1, a);\n\
    \        }\n\n        // Iterative Kosaraju; SCC IDs increase along edges of the\
    \ condensation.\n        std::vector<int> order;\n        order.reserve(n);\n\
    \        std::vector<unsigned char> seen(n);\n        std::vector<std::pair<int,\
    \ std::size_t>> dfs;\n        for (int i = 0; i < n; ++i) if (!seen[i]) {\n  \
    \          seen[i] = 1;\n            dfs.emplace_back(i, 0);\n            while\
    \ (!dfs.empty()) {\n                auto& [v, next] = dfs.back();\n          \
    \      if (next == g[v].size()) {\n                    order.push_back(v);\n \
    \                   dfs.pop_back();\n                } else {\n              \
    \      const int u = g[v][next++];\n                    if (!seen[u]) {\n    \
    \                    seen[u] = 1;\n                        dfs.emplace_back(u,\
    \ 0);\n                    }\n                }\n            }\n        }\n\n\
    \        int c = 0;\n        std::vector<int> stack;\n        for (auto it = order.rbegin();\
    \ it != order.rend(); ++it) if (component_[*it] < 0) {\n            component_[*it]\
    \ = c;\n            stack.push_back(*it);\n            while (!stack.empty())\
    \ {\n                const int v = stack.back();\n                stack.pop_back();\n\
    \                for (int u : reverse[v]) if (component_[u] < 0) {\n         \
    \           component_[u] = c;\n                    stack.push_back(u);\n    \
    \            }\n            }\n            ++c;\n        }\n\n        for (int\
    \ i = 0; i < n; i += 2) if (component_[i] == component_[i+1]) {\n            consistent_\
    \ = false;\n            return;\n        }\n        dag_.resize(c);\n        for\
    \ (int v = 0; v < n; ++v) for (int u : g[v])\n            if (component_[v] !=\
    \ component_[u])\n                dag_[component_[v]].push_back(component_[u]);\n\
    \    }\n\n    bool consistent() const { return consistent_; }\n\n    std::vector<bool>\
    \ satisfiable(const std::vector<std::vector<int>>& assumptions) const {\n    \
    \    for (const auto& q : assumptions) for (int lit : q) check(lit);\n       \
    \ std::vector<bool> answer(assumptions.size(), false);\n        if (!consistent_\
    \ || assumptions.empty()) return answer;\n\n        std::vector<std::uint64_t>\
    \ mask(dag_.size());\n        for (std::size_t begin = 0; begin < assumptions.size();)\
    \ {\n            const std::size_t count = std::min<std::size_t>(64, assumptions.size()\
    \ - begin);\n            std::fill(mask.begin(), mask.end(), 0);\n           \
    \ for (std::size_t b = 0; b < count; ++b)\n                for (int lit : assumptions[begin+b])\
    \ mask[component_[lit]] |= std::uint64_t(1) << b;\n\n            for (std::size_t\
    \ c = 0; c < dag_.size(); ++c) if (mask[c])\n                for (int d : dag_[c])\
    \ mask[d] |= mask[c];\n            std::uint64_t bad = 0;\n            for (std::size_t\
    \ i = 0; i < component_.size(); i += 2)\n                bad |= mask[component_[i]]\
    \ & mask[component_[i+1]];\n            for (std::size_t b = 0; b < count; ++b)\
    \ answer[begin+b] = !((bad >> b) & 1);\n            begin += count;\n        }\n\
    \        return answer;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once\n// eez CP Library: https://github.com/28q/eezCPLibrary\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    // A fixed 2-CNF queried with independent lists of literals required to be true.\n\
    // Literal 2*v means !x[v], 2*v+1 means x[v]. Negation toggles the low bit.\n\
    class TwoSatAssumptions {\n    std::vector<int> component_;\n    std::vector<std::vector<int>>\
    \ dag_;\n    bool consistent_ = true;\n\n    void check(int lit) const {\n   \
    \     if (lit < 0 || static_cast<std::size_t>(lit) >= component_.size())\n   \
    \         throw std::out_of_range(\"literal index\");\n    }\n\npublic:\n    static\
    \ int literal(int variable, bool positive) {\n        if (variable < 0 || variable\
    \ > std::numeric_limits<int>::max() / 2)\n            throw std::out_of_range(\"\
    variable index\");\n        return 2 * variable + positive;\n    }\n\n    // Each\
    \ clause is (a OR b), with a unit clause represented by (a, a).\n    TwoSatAssumptions(int\
    \ variables, const std::vector<std::pair<int, int>>& clauses) {\n        if (variables\
    \ < 0 || variables > std::numeric_limits<int>::max() / 2)\n            throw std::invalid_argument(\"\
    invalid variable count\");\n        const int n = 2 * variables;\n        component_.assign(n,\
    \ -1);\n        std::vector<std::vector<int>> g(n), reverse(n);\n        auto\
    \ edge = [&](int x, int y) {\n            g[x].push_back(y);\n            reverse[y].push_back(x);\n\
    \        };\n        for (auto [a, b] : clauses) {\n            check(a);\n  \
    \          check(b);\n            edge(a ^ 1, b);\n            edge(b ^ 1, a);\n\
    \        }\n\n        // Iterative Kosaraju; SCC IDs increase along edges of the\
    \ condensation.\n        std::vector<int> order;\n        order.reserve(n);\n\
    \        std::vector<unsigned char> seen(n);\n        std::vector<std::pair<int,\
    \ std::size_t>> dfs;\n        for (int i = 0; i < n; ++i) if (!seen[i]) {\n  \
    \          seen[i] = 1;\n            dfs.emplace_back(i, 0);\n            while\
    \ (!dfs.empty()) {\n                auto& [v, next] = dfs.back();\n          \
    \      if (next == g[v].size()) {\n                    order.push_back(v);\n \
    \                   dfs.pop_back();\n                } else {\n              \
    \      const int u = g[v][next++];\n                    if (!seen[u]) {\n    \
    \                    seen[u] = 1;\n                        dfs.emplace_back(u,\
    \ 0);\n                    }\n                }\n            }\n        }\n\n\
    \        int c = 0;\n        std::vector<int> stack;\n        for (auto it = order.rbegin();\
    \ it != order.rend(); ++it) if (component_[*it] < 0) {\n            component_[*it]\
    \ = c;\n            stack.push_back(*it);\n            while (!stack.empty())\
    \ {\n                const int v = stack.back();\n                stack.pop_back();\n\
    \                for (int u : reverse[v]) if (component_[u] < 0) {\n         \
    \           component_[u] = c;\n                    stack.push_back(u);\n    \
    \            }\n            }\n            ++c;\n        }\n\n        for (int\
    \ i = 0; i < n; i += 2) if (component_[i] == component_[i+1]) {\n            consistent_\
    \ = false;\n            return;\n        }\n        dag_.resize(c);\n        for\
    \ (int v = 0; v < n; ++v) for (int u : g[v])\n            if (component_[v] !=\
    \ component_[u])\n                dag_[component_[v]].push_back(component_[u]);\n\
    \    }\n\n    bool consistent() const { return consistent_; }\n\n    std::vector<bool>\
    \ satisfiable(const std::vector<std::vector<int>>& assumptions) const {\n    \
    \    for (const auto& q : assumptions) for (int lit : q) check(lit);\n       \
    \ std::vector<bool> answer(assumptions.size(), false);\n        if (!consistent_\
    \ || assumptions.empty()) return answer;\n\n        std::vector<std::uint64_t>\
    \ mask(dag_.size());\n        for (std::size_t begin = 0; begin < assumptions.size();)\
    \ {\n            const std::size_t count = std::min<std::size_t>(64, assumptions.size()\
    \ - begin);\n            std::fill(mask.begin(), mask.end(), 0);\n           \
    \ for (std::size_t b = 0; b < count; ++b)\n                for (int lit : assumptions[begin+b])\
    \ mask[component_[lit]] |= std::uint64_t(1) << b;\n\n            for (std::size_t\
    \ c = 0; c < dag_.size(); ++c) if (mask[c])\n                for (int d : dag_[c])\
    \ mask[d] |= mask[c];\n            std::uint64_t bad = 0;\n            for (std::size_t\
    \ i = 0; i < component_.size(); i += 2)\n                bad |= mask[component_[i]]\
    \ & mask[component_[i+1]];\n            for (std::size_t b = 0; b < count; ++b)\
    \ answer[begin+b] = !((bad >> b) & 1);\n            begin += count;\n        }\n\
    \        return answer;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/logic/twosat_assumptions.hpp
  requiredBy:
  - tests/twosat_assumptions.cpp
  timestamp: '2026-12-15 22:47:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/logic/twosat_assumptions.hpp
layout: document
title: "\u4EEE\u5B9A\u4ED8\u304D 2-SAT \u306E\u4E00\u62EC\u5224\u5B9A"
---

固定した 2-CNF に対し、問い合わせごとに「このリテラルを全て真にする」
という仮定を追加できるか調べる。各問い合わせは独立。

## API

- `TwoSatAssumptions s(n, clauses)`：変数は 0 始まり。
  各節はリテラルの組 `(a,b)` で `a OR b` を表す。
  単位節は `(a,a)`。節の型は `std::vector<std::pair<int,int>>`。
- `TwoSatAssumptions::literal(v, positive)`：正なら `2*v+1`、負なら `2*v`。
  否定は最下位ビットを反転する。リテラル番号は `[0,2*n)`。
- `s.consistent()`：仮定なしで充足可能か。
- `s.satisfiable(assumptions)`：各 `std::vector<int>` に書いた全リテラルを
  真にできるかを、問い合わせ順の `std::vector<bool>` で返す。
  仮定の空列・重複を許す。解の代入自体は返さない。

範囲外のリテラルは `std::out_of_range`。変数数が負または
`INT_MAX / 2` を超える場合は `std::invalid_argument`。

```cpp
#include "daily/logic/twosat_assumptions.hpp"

int main() {
    using S = eez::daily::TwoSatAssumptions;
    const int x = S::literal(0, true), y = S::literal(1, true);
    const std::vector<std::pair<int, int>> clauses{ {x ^ 1, y} };
    const S s(2, clauses); // x => y
    const std::vector<std::vector<int>> asks{ {x}, {x, y ^ 1}, {} };
    return s.satisfiable(asks) == std::vector<bool>{true, false, true} ? 0 : 1;
}
```

### 原理と計算量

含意グラフを強連結成分に縮約する。基礎式が充足可能なら、仮定から
到達するリテラル群が変数とその否定を同時に含むときに限り
仮定を満たせない。64 問ずつワードに載せ、縮約 DAG を伝播する。

変数数 $n$、節数 $m$、問い合わせ数 $q$、仮定の総リテラル数 $A$。
構築 $O(n+m)$ 時間・空間。バッチ判定は
$O(A+q+(n+m)\lceil q/64\rceil)$ 時間、入力以外に $O(n+m+q)$ 空間。
