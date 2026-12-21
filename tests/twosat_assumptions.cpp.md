---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/StronglyConnectedComponents.hpp
    title: "\u5F37\u9023\u7D50\u6210\u5206\u5206\u89E3\u3068\u7E2E\u7D04 DAG"
  - icon: ':warning:'
    path: daily/logic/twosat_assumptions.hpp
    title: "\u4EEE\u5B9A\u4ED8\u304D 2-SAT \u306E\u4E00\u62EC\u5224\u5B9A"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/logic/twosat_assumptions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/logic/twosat_assumptions.hpp.html\n\
    #line 2 \"daily/graph/StronglyConnectedComponents.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/StronglyConnectedComponents.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n// Vertices are 0..n-1. IDs increase along every edge\
    \ between distinct SCCs.\nstruct SCCIds { int count; std::vector<int> id; };\n\
    \ninline SCCIds scc_ids(const std::vector<std::vector<int>>& g) {\n    const int\
    \ n = static_cast<int>(g.size());\n    std::vector<std::vector<int>> rev(n);\n\
    \    for (int v = 0; v < n; ++v) for (int u : g[v]) rev.at(u).push_back(v);\n\
    \    std::vector<int> order, stack, id(n, -1);\n    std::vector<unsigned char>\
    \ seen(n);\n    std::vector<std::size_t> next(n);\n    for (int s = 0; s < n;\
    \ ++s) if (!seen[s]) {\n        seen[s] = 1; stack.push_back(s);\n        while\
    \ (!stack.empty()) {\n            int v = stack.back();\n            if (next[v]\
    \ == g[v].size()) { order.push_back(v); stack.pop_back(); }\n            else\
    \ if (int u = g[v][next[v]++]; !seen[u]) {\n                seen[u] = 1; stack.push_back(u);\n\
    \            }\n        }\n    }\n    int k = 0;\n    std::reverse(order.begin(),\
    \ order.end());\n    for (int s : order) if (id[s] < 0) {\n        id[s] = k;\
    \ stack.push_back(s);\n        while (!stack.empty()) {\n            int v = stack.back();\
    \ stack.pop_back();\n            for (int u : rev[v]) if (id[u] < 0) { id[u] =\
    \ k; stack.push_back(u); }\n        }\n        ++k;\n    }\n    return {k, std::move(id)};\n\
    }\n\nstruct SCCDecomposition {\n    std::vector<int> id;\n    std::vector<std::vector<int>>\
    \ groups, dag;\n};\n\ninline SCCDecomposition strongly_connected_components(const\
    \ std::vector<std::vector<int>>& g) {\n    auto [k, id] = scc_ids(g);\n    std::vector<std::vector<int>>\
    \ groups(k), dag(k);\n    for (int v = 0; v < static_cast<int>(g.size()); ++v)\
    \ groups[id[v]].push_back(v);\n    std::vector<int> last(k, -1);\n    for (int\
    \ i = 0; i < k; ++i) for (int v : groups[i]) for (int u : g[v]) {\n        int\
    \ j = id[u];\n        if (j != i && last[j] != i) { dag[i].push_back(j); last[j]\
    \ = i; }\n    }\n    return {std::move(id), std::move(groups), std::move(dag)};\n\
    }\n} // namespace eez::daily\n#line 6 \"daily/logic/twosat_assumptions.hpp\"\n\
    #include <cstdint>\n#include <limits>\n#include <stdexcept>\n#line 11 \"daily/logic/twosat_assumptions.hpp\"\
    \n\nnamespace eez::daily {\n// A fixed 2-CNF queried with independent lists of\
    \ literals required to be true.\n// Literal 2*v means !x[v], 2*v+1 means x[v].\
    \ Negation toggles the low bit.\nclass TwoSatAssumptions {\n    std::vector<int>\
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
    \     std::vector<std::vector<int>> g(n);\n        for (auto [a, b] : clauses)\
    \ {\n            check(a); check(b);\n            g[a ^ 1].push_back(b);\n   \
    \         g[b ^ 1].push_back(a);\n        }\n        auto [c, ids] = scc_ids(g);\n\
    \        component_ = std::move(ids);\n\n        for (int i = 0; i < n; i += 2)\
    \ if (component_[i] == component_[i+1]) {\n            consistent_ = false;\n\
    \            return;\n        }\n        dag_.resize(c);\n        for (int v =\
    \ 0; v < n; ++v) for (int u : g[v])\n            if (component_[v] != component_[u])\n\
    \                dag_[component_[v]].push_back(component_[u]);\n    }\n\n    bool\
    \ consistent() const { return consistent_; }\n\n    std::vector<bool> satisfiable(const\
    \ std::vector<std::vector<int>>& assumptions) const {\n        for (const auto&\
    \ q : assumptions) for (int lit : q) check(lit);\n        std::vector<bool> answer(assumptions.size(),\
    \ false);\n        if (!consistent_ || assumptions.empty()) return answer;\n\n\
    \        std::vector<std::uint64_t> mask(dag_.size());\n        for (std::size_t\
    \ begin = 0; begin < assumptions.size();) {\n            const std::size_t count\
    \ = std::min<std::size_t>(64, assumptions.size() - begin);\n            std::fill(mask.begin(),\
    \ mask.end(), 0);\n            for (std::size_t b = 0; b < count; ++b)\n     \
    \           for (int lit : assumptions[begin+b]) mask[component_[lit]] |= std::uint64_t(1)\
    \ << b;\n\n            for (std::size_t c = 0; c < dag_.size(); ++c) if (mask[c])\n\
    \                for (int d : dag_[c]) mask[d] |= mask[c];\n            std::uint64_t\
    \ bad = 0;\n            for (std::size_t i = 0; i < component_.size(); i += 2)\n\
    \                bad |= mask[component_[i]] & mask[component_[i+1]];\n       \
    \     for (std::size_t b = 0; b < count; ++b) answer[begin+b] = !((bad >> b) &\
    \ 1);\n            begin += count;\n        }\n        return answer;\n    }\n\
    };\n} // namespace eez::daily\n#line 2 \"tests/twosat_assumptions.cpp\"\n#include\
    \ <cassert>\n#include <random>\n\nusing eez::daily::TwoSatAssumptions;\nusing\
    \ Clauses = std::vector<std::pair<int, int>>;\nusing Queries = std::vector<std::vector<int>>;\n\
    \nvoid compare(int n, const Clauses& clauses, const Queries& queries) {\n    auto\
    \ truth = [](int lit, int mask) { return ((mask >> (lit / 2)) & 1) == (lit & 1);\
    \ };\n    std::vector<int> models;\n    for (int mask = 0; mask < (1 << n); ++mask)\
    \ {\n        bool valid = true;\n        for (auto [a, b] : clauses) valid &=\
    \ truth(a, mask) || truth(b, mask);\n        if (valid) models.push_back(mask);\n\
    \    }\n    const TwoSatAssumptions s(n, clauses);\n    assert(s.consistent()\
    \ == !models.empty());\n    auto got = s.satisfiable(queries);\n    assert(got.size()\
    \ == queries.size());\n    for (std::size_t i = 0; i < queries.size(); ++i) {\n\
    \        bool possible = false;\n        for (int m : models) {\n            bool\
    \ sat = true;\n            for (int lit : queries[i]) sat &= truth(lit, m);\n\
    \            possible |= sat;\n        }\n        assert(got[i] == possible);\n\
    \    }\n}\n\nint main() {\n    compare(0, {}, {});\n    compare(0, {}, Queries(129));\n\
    \    assert(TwoSatAssumptions::literal(2, false) == 4);\n    assert(TwoSatAssumptions::literal(2,\
    \ true) == 5);\n\n    // a and b do not contradict individually, but together\
    \ force c and !c.\n    const Clauses mixed{{0, 5}, {2, 4}};\n    const TwoSatAssumptions\
    \ s(3, mixed);\n    assert(s.satisfiable({{1}, {3}, {1, 3}, {1, 1}, {5, 4}, {}})\
    \ ==\n           std::vector<bool>({true, true, false, true, false, true}));\n\
    \    assert(s.satisfiable({{1, 3}}) == std::vector<bool>({false}));\n    assert(s.satisfiable({{1}})\
    \ == std::vector<bool>({true}));\n\n    // A unit implication can make a single\
    \ literal impossible even with no\n    // base inconsistency. Exercise the top\
    \ bit and a remainder block.\n    for (int q : {0, 1, 63, 64, 65, 127, 128, 129})\
    \ {\n        Queries batch(q);\n        for (int i = 0; i < q; ++i) batch[i] =\
    \ i % 2 ? std::vector<int>{0} : std::vector<int>{1, 1};\n        compare(1, {{1,\
    \ 1}}, batch);\n        compare(1, {{1, 1}, {0, 0}}, batch);\n    }\n\n    std::mt19937\
    \ rng(20261215);\n    for (int t = 0; t < 2600; ++t) {\n        const int n =\
    \ 1 + rng() % 8;\n        Clauses clauses;\n        for (int i = rng() % (4 *\
    \ n); i > 0; --i)\n            clauses.emplace_back(rng() % (2 * n), rng() % (2\
    \ * n));\n        Queries queries(rng() % 133);\n        for (auto& q : queries)\
    \ for (int i = rng() % (2 * n); i > 0; --i)\n            q.push_back(rng() % (2\
    \ * n));\n        compare(n, clauses, queries);\n    }\n\n    const int n = 200000;\n\
    \    Clauses chain;\n    for (int i = 0; i < n - 1; ++i) chain.emplace_back(2*i,\
    \ 2*i+3);\n    const TwoSatAssumptions large(n, chain);\n    assert(large.satisfiable({{1,\
    \ 2*n-2}, {0, 2*n-1}, {1}, {2*n-2}}) ==\n           std::vector<bool>({false,\
    \ true, true, true}));\n\n    auto rejects = [](auto f) {\n        try { f();\
    \ } catch (const std::out_of_range&) { return; }\n        assert(false);\n   \
    \ };\n    rejects([] { TwoSatAssumptions bad(0, {{0, 0}}); });\n    rejects([&]\
    \ { s.satisfiable({{-1}}); });\n    rejects([&] { s.satisfiable({{6}}); });\n\
    \    const TwoSatAssumptions inconsistent(1, {{0, 0}, {1, 1}});\n    rejects([&]\
    \ { inconsistent.satisfiable({{2}}); });\n    try { TwoSatAssumptions bad(-1,\
    \ {}); assert(false); }\n    catch (const std::invalid_argument&) {}\n}\n"
  code: "#include \"../daily/logic/twosat_assumptions.hpp\"\n#include <cassert>\n\
    #include <random>\n\nusing eez::daily::TwoSatAssumptions;\nusing Clauses = std::vector<std::pair<int,\
    \ int>>;\nusing Queries = std::vector<std::vector<int>>;\n\nvoid compare(int n,\
    \ const Clauses& clauses, const Queries& queries) {\n    auto truth = [](int lit,\
    \ int mask) { return ((mask >> (lit / 2)) & 1) == (lit & 1); };\n    std::vector<int>\
    \ models;\n    for (int mask = 0; mask < (1 << n); ++mask) {\n        bool valid\
    \ = true;\n        for (auto [a, b] : clauses) valid &= truth(a, mask) || truth(b,\
    \ mask);\n        if (valid) models.push_back(mask);\n    }\n    const TwoSatAssumptions\
    \ s(n, clauses);\n    assert(s.consistent() == !models.empty());\n    auto got\
    \ = s.satisfiable(queries);\n    assert(got.size() == queries.size());\n    for\
    \ (std::size_t i = 0; i < queries.size(); ++i) {\n        bool possible = false;\n\
    \        for (int m : models) {\n            bool sat = true;\n            for\
    \ (int lit : queries[i]) sat &= truth(lit, m);\n            possible |= sat;\n\
    \        }\n        assert(got[i] == possible);\n    }\n}\n\nint main() {\n  \
    \  compare(0, {}, {});\n    compare(0, {}, Queries(129));\n    assert(TwoSatAssumptions::literal(2,\
    \ false) == 4);\n    assert(TwoSatAssumptions::literal(2, true) == 5);\n\n   \
    \ // a and b do not contradict individually, but together force c and !c.\n  \
    \  const Clauses mixed{{0, 5}, {2, 4}};\n    const TwoSatAssumptions s(3, mixed);\n\
    \    assert(s.satisfiable({{1}, {3}, {1, 3}, {1, 1}, {5, 4}, {}}) ==\n       \
    \    std::vector<bool>({true, true, false, true, false, true}));\n    assert(s.satisfiable({{1,\
    \ 3}}) == std::vector<bool>({false}));\n    assert(s.satisfiable({{1}}) == std::vector<bool>({true}));\n\
    \n    // A unit implication can make a single literal impossible even with no\n\
    \    // base inconsistency. Exercise the top bit and a remainder block.\n    for\
    \ (int q : {0, 1, 63, 64, 65, 127, 128, 129}) {\n        Queries batch(q);\n \
    \       for (int i = 0; i < q; ++i) batch[i] = i % 2 ? std::vector<int>{0} : std::vector<int>{1,\
    \ 1};\n        compare(1, {{1, 1}}, batch);\n        compare(1, {{1, 1}, {0, 0}},\
    \ batch);\n    }\n\n    std::mt19937 rng(20261215);\n    for (int t = 0; t < 2600;\
    \ ++t) {\n        const int n = 1 + rng() % 8;\n        Clauses clauses;\n   \
    \     for (int i = rng() % (4 * n); i > 0; --i)\n            clauses.emplace_back(rng()\
    \ % (2 * n), rng() % (2 * n));\n        Queries queries(rng() % 133);\n      \
    \  for (auto& q : queries) for (int i = rng() % (2 * n); i > 0; --i)\n       \
    \     q.push_back(rng() % (2 * n));\n        compare(n, clauses, queries);\n \
    \   }\n\n    const int n = 200000;\n    Clauses chain;\n    for (int i = 0; i\
    \ < n - 1; ++i) chain.emplace_back(2*i, 2*i+3);\n    const TwoSatAssumptions large(n,\
    \ chain);\n    assert(large.satisfiable({{1, 2*n-2}, {0, 2*n-1}, {1}, {2*n-2}})\
    \ ==\n           std::vector<bool>({false, true, true, true}));\n\n    auto rejects\
    \ = [](auto f) {\n        try { f(); } catch (const std::out_of_range&) { return;\
    \ }\n        assert(false);\n    };\n    rejects([] { TwoSatAssumptions bad(0,\
    \ {{0, 0}}); });\n    rejects([&] { s.satisfiable({{-1}}); });\n    rejects([&]\
    \ { s.satisfiable({{6}}); });\n    const TwoSatAssumptions inconsistent(1, {{0,\
    \ 0}, {1, 1}});\n    rejects([&] { inconsistent.satisfiable({{2}}); });\n    try\
    \ { TwoSatAssumptions bad(-1, {}); assert(false); }\n    catch (const std::invalid_argument&)\
    \ {}\n}\n"
  dependsOn:
  - daily/logic/twosat_assumptions.hpp
  - daily/graph/StronglyConnectedComponents.hpp
  isVerificationFile: false
  path: tests/twosat_assumptions.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/twosat_assumptions.cpp
layout: document
redirect_from:
- /library/tests/twosat_assumptions.cpp
- /library/tests/twosat_assumptions.cpp.html
title: tests/twosat_assumptions.cpp
---
