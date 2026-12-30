---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/optimization/AssignmentSensitivity.hpp
    title: "\u5272\u5F53\u554F\u984C\u306E\u8FBA\u306E\u5FC5\u9808\u30FB\u7981\u6B62\
      \u30FB\u8CBB\u7528\u5909\u66F4\u5F8C\u306E\u6700\u9069\u5024"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/optimization/AssignmentSensitivity.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/optimization/AssignmentSensitivity.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n// A rectangular assignment covers every row with distinct columns.\n// Sensitivity\
    \ queries change just one entry of the original feasible instance.\nclass AssignmentSensitivity\
    \ {\npublic:\n    using Cost = __int128_t;\n    using Entry = std::optional<long\
    \ long>;\n    using Matrix = std::vector<std::vector<Entry>>;\n    using Matching\
    \ = std::vector<int>;\n\nprivate:\n    static constexpr Cost inf = Cost(1) <<\
    \ 120;\n    int rows, n;\n    Matrix cost;\n    Matching match, owner;\n    std::optional<Cost>\
    \ total;\n    struct Plan { Cost value; int next; };\n    std::vector<Plan> alternate;\n\
    \    std::vector<std::vector<Cost>> dist;\n    std::vector<Matching> hop;\n\n\
    \    // Zero-weight dummy rows form a square problem. Use Hungarian search\n \
    \   // over allowed edges only; a failed augmentation implies infeasibility.\n\
    \    Entry at(int i, int j) const { return i < rows ? cost[i][j] : Entry{0}; }\n\
    \    bool assign() {\n        std::vector<Cost> u(n+1), v(n+1), slack(n+1);\n\
    \        Matching mate(n+1), prev(n+1);\n        std::vector<unsigned char> seen(n+1);\n\
    \        for (int i = 1; i <= n; ++i) {\n            std::fill(slack.begin(),slack.end(),inf);\n\
    \            std::fill(seen.begin(),seen.end(),0);\n            mate[0] = i;\n\
    \            int j = 0;\n            do {\n                seen[j] = 1;\n    \
    \            const int a = mate[j];\n                Cost delta = inf;\n     \
    \           int b = 0;\n                for (int y = 1; y <= n; ++y) if (!seen[y])\
    \ {\n                    if (const auto edge = at(a-1,y-1)) {\n              \
    \          const Cost gap = Cost(*edge)-u[a]-v[y];\n                        if\
    \ (gap < slack[y]) {\n                            slack[y] = gap;\n          \
    \                  prev[y] = j;\n                        }\n                 \
    \   }\n                    if (slack[y] < delta) {\n                        delta\
    \ = slack[y];\n                        b = y;\n                    }\n       \
    \         }\n                if (!b) return false;\n                for (int y\
    \ = 0; y <= n; ++y) {\n                    if (seen[y]) { u[mate[y]] += delta;\
    \ v[y] -= delta; }\n                    else if (slack[y] != inf) slack[y] -=\
    \ delta;\n                }\n                j = b;\n            } while (mate[j]);\n\
    \            do {\n                const int h = prev[j];\n                mate[j]\
    \ = mate[h];\n                j = h;\n            } while (j);\n        }\n  \
    \      match.resize(n);\n        owner.resize(n);\n        total = 0;\n      \
    \  for (int j = 0; j < n; ++j) {\n            const int i = owner[j] = mate[j+1]-1;\n\
    \            match[i] = j;\n            *total += *at(i,j);\n        }\n     \
    \   return true;\n    }\n\n    void prepare() {\n        dist.assign(n,std::vector<Cost>(n,inf));\n\
    \        hop.assign(n,Matching(n,-1));\n        std::vector<Matching> count(n,Matching(n));\n\
    \        // Arc i->j means that i takes j's original column. Its length\n    \
    \    // is the change from i's original cost.\n        for (int i = 0; i < n;\
    \ ++i) for (int j = 0; j < n; ++j) {\n            if (auto x = at(i,match[j]))\
    \ {\n                dist[i][j] = Cost(*x) - *at(i,match[i]);\n              \
    \  hop[i][j] = j;\n                count[i][j] = i != j;\n            }\n    \
    \    }\n        // No negative exchange cycle exists. Minimizing the number of\
    \ arcs\n        // second makes a shortest path simple even with zero-cost cycles.\n\
    \        for (int k = 0; k < n; ++k) for (int i = 0; i < n; ++i) {\n         \
    \   if (dist[i][k] == inf || i == k) continue;\n            for (int j = 0; j\
    \ < n; ++j) if (dist[k][j] != inf) {\n                const Cost x = dist[i][k]+dist[k][j];\n\
    \                const auto c = std::int64_t(count[i][k])+count[k][j];\n     \
    \           if (x < dist[i][j] || (x == dist[i][j] && c < count[i][j])) {\n  \
    \                  dist[i][j] = x;\n                    // An improving (cost,\
    \ arc count) path has no detour\n                    // cycle and at most n-1\
    \ arcs.\n                    count[i][j] = static_cast<int>(c);\n            \
    \        hop[i][j] = hop[i][k];\n                }\n            }\n        }\n\
    \        alternate.assign(rows,{inf,-1});\n        for (int i = 0; i < rows; ++i)\
    \ for (int j = 0; j < n; ++j) if (i != j) {\n            auto x = include(i,match[j],cost[i][match[j]]);\n\
    \            if (x.value < alternate[i].value) alternate[i] = x;\n        }\n\
    \    }\n\n    void check(int i, int j) const {\n        if (i < 0 || i >= rows\
    \ || j < 0 || j >= n)\n            throw std::out_of_range(\"invalid assignment\
    \ edge\");\n    }\n    Plan include(int i, int j, Entry w) const {\n        if\
    \ (!total || !w) return {inf,-1};\n        const int h = owner[j];\n        if\
    \ (dist[h][i] == inf) return {inf,-1};\n        return {*total+Cost(*w)-*cost[i][match[i]]+dist[h][i],\
    \ h == i ? -1 : h};\n    }\n    Plan exclude(int i, int j) const {\n        if\
    \ (!total) return {inf,-1};\n        return j == match[i] ? alternate[i] : Plan{*total,-1};\n\
    \    }\n    Plan change(int i, int j, long long w) const {\n        const auto\
    \ yes = include(i,j,w);\n        const auto no = exclude(i,j);\n        return\
    \ yes.value < no.value ? yes : no;\n    }\n    static std::optional<Cost> value(Plan\
    \ p) {\n        if (p.value == inf) return std::nullopt;\n        return p.value;\n\
    \    }\n    std::optional<Matching> reconstruct(int i, Plan p) const {\n     \
    \   if (p.value == inf) return std::nullopt;\n        Matching result(match.begin(),match.begin()+rows);\n\
    \        if (p.next < 0) return result;\n        result[i] = match[p.next];\n\
    \        for (int j = p.next; j != i; j = hop[j][i])\n            if (j < rows)\
    \ result[j] = match[hop[j][i]];\n        return result;\n    }\n\npublic:\n  \
    \  explicit AssignmentSensitivity(const Matrix& costs) {\n        const auto limit\
    \ = std::size_t(std::numeric_limits<int>::max());\n        if (costs.size() >=\
    \ limit || (!costs.empty() && costs.front().size() >= limit))\n            throw\
    \ std::length_error(\"assignment dimensions too large\");\n        rows = static_cast<int>(costs.size());\n\
    \        n = rows ? static_cast<int>(costs.front().size()) : 0;\n        if (rows\
    \ > n) throw std::invalid_argument(\"more rows than columns\");\n        for (const\
    \ auto& row : costs)\n            if (row.size() != std::size_t(n)) throw std::invalid_argument(\"\
    ragged cost matrix\");\n        cost = costs;\n        if (assign()) prepare();\n\
    \    }\n\n    std::optional<Cost> optimum() const { return total; }\n    std::optional<Matching>\
    \ assignment() const {\n        if (!total) return std::nullopt;\n        return\
    \ Matching(match.begin(),match.begin()+rows);\n    }\n    std::optional<Cost>\
    \ force(int i, int j) const {\n        check(i,j);\n        return value(include(i,j,cost[i][j]));\n\
    \    }\n    std::optional<Cost> forbid(int i, int j) const {\n        check(i,j);\n\
    \        return value(exclude(i,j));\n    }\n    std::optional<Cost> replace(int\
    \ i, int j, long long w) const {\n        check(i,j);\n        return value(change(i,j,w));\n\
    \    }\n    std::optional<Matching> force_assignment(int i, int j) const {\n \
    \       check(i,j);\n        return reconstruct(i,include(i,j,cost[i][j]));\n\
    \    }\n    std::optional<Matching> forbid_assignment(int i, int j) const {\n\
    \        check(i,j);\n        return reconstruct(i,exclude(i,j));\n    }\n   \
    \ std::optional<Matching> replace_assignment(int i, int j, long long w) const\
    \ {\n        check(i,j);\n        return reconstruct(i,change(i,j,w));\n    }\n\
    };\n} // namespace eez::fast\n#line 2 \"tests/assignment_sensitivity.cpp\"\n#include\
    \ <cassert>\n#include <numeric>\n#include <random>\n\nusing AS = eez::fast::AssignmentSensitivity;\n\
    using Cost = AS::Cost;\nusing Matrix = AS::Matrix;\nusing Entry = AS::Entry;\n\
    \nstd::optional<Cost> brute(const Matrix& a, int force_row = -1, int force_col\
    \ = -1) {\n    const int rows = a.size(), columns = rows ? a.front().size() :\
    \ 0;\n    std::vector<int> perm(columns);\n    std::iota(perm.begin(),perm.end(),0);\n\
    \    std::optional<Cost> optimum;\n    do {\n        if (force_row >= 0 && perm[force_row]\
    \ != force_col) continue;\n        bool valid = true;\n        Cost sum = 0;\n\
    \        for (int i=0;i<rows;++i) {\n            auto w=a[i][perm[i]];\n     \
    \       if (!w) { valid = false; break; }\n            sum += *w;\n        }\n\
    \        if (valid && (!optimum || sum < *optimum)) optimum = sum;\n    } while\
    \ (std::next_permutation(perm.begin(),perm.end()));\n    return optimum;\n}\n\n\
    void validate(const Matrix& a, std::optional<Cost> w, const std::optional<AS::Matching>&\
    \ match,\n              int force_row = -1, int force_column = -1) {\n    assert(w.has_value()\
    \ == match.has_value());\n    if (!match) return;\n    assert(match->size() ==\
    \ a.size());\n    if (force_row >= 0) assert((*match)[force_row] == force_column);\n\
    \    std::vector<bool> taken(a.empty()?0:a.front().size());\n    Cost sum = 0;\n\
    \    for (std::size_t i=0;i<a.size();++i) {\n        const int j = (*match)[i];\n\
    \        assert(j >= 0 && std::size_t(j)<taken.size() && !taken[j] && a[i][j]);\n\
    \        taken[j] = true;\n        sum += *a[i][j];\n    }\n    assert(sum ==\
    \ *w);\n}\n\nvoid compare(const Matrix& a, long long new_cost) {\n    const AS\
    \ s(a);\n    const auto base = brute(a);\n    assert(s.optimum() == base);\n \
    \   validate(a,base,s.assignment());\n    for (int i=0;i<static_cast<int>(a.size());++i)\
    \ for (int j=0;j<static_cast<int>(a[i].size());++j) {\n        const auto forced\
    \ = base ? brute(a,i,j) : std::nullopt;\n        assert(s.force(i,j)==forced);\n\
    \        validate(a,forced,s.force_assignment(i,j),i,j);\n\n        Matrix altered=a;\n\
    \        altered[i][j]=std::nullopt;\n        const auto forbidden = base ? brute(altered)\
    \ : std::nullopt;\n        assert(s.forbid(i,j)==forbidden);\n        validate(altered,forbidden,s.forbid_assignment(i,j));\n\
    \n        altered[i][j]=new_cost;\n        const auto replacement = base ? brute(altered)\
    \ : std::nullopt;\n        assert(s.replace(i,j,new_cost)==replacement);\n   \
    \     validate(altered,replacement,s.replace_assignment(i,j,new_cost));\n    }\n\
    \    assert(s.optimum() == base);\n}\n\nint main() {\n    constexpr auto low =\
    \ std::numeric_limits<long long>::min();\n    constexpr auto high = std::numeric_limits<long\
    \ long>::max();\n    compare({},0);\n    compare({{std::nullopt}},0); // Adding\
    \ this edge could repair the graph, but the API rejects all perturbations of infeasible\
    \ input.\n    compare({{0}},low);\n    compare({{low,high},{high,low}},high);\n\
    \    compare({{high,high},{high,high}},low);\n    compare({{4,1,std::nullopt},{2,4,3}},-5);\n\
    \    compare(Matrix(3,std::vector<Entry>(6,0)),0);\n    compare({{0,0,std::nullopt},{0,0,0},{0,std::nullopt,0}},0);\n\
    \    compare({{low,high,0},{high,low,0},{0,high,low}},low);\n\n    std::mt19937\
    \ rng(24709);\n    for (int trial=0;trial<620;++trial) {\n        const int n=1+rng()%6,\
    \ r=1+rng()%n;\n        Matrix a(r,std::vector<Entry>(n));\n        for (auto&\
    \ row:a) for (auto& w:row) if (rng()%4) {\n            if (trial%11==0) w=rng()%2?low:high;\n\
    \            else if (trial%3==0) w=0;\n            else w=int(rng()%43)-21;\n\
    \        }\n        if (trial%5==0) for (int i=0;i<r;++i) if (!a[i][i]) a[i][i]=0;\n\
    \        const long long w=trial%7==0 ? low : trial%11==0 ? high : int(rng()%63)-31;\n\
    \        compare(a,w);\n    }\n\n    const AS impossible(Matrix(2,std::vector<Entry>(3)));\n\
    \    auto bad_index=[](auto fn) {\n        try { fn(); } catch(const std::out_of_range&)\
    \ {return;}\n        assert(false);\n    };\n    bad_index([&]{impossible.force(-1,0);});\n\
    \    bad_index([&]{impossible.forbid(2,0);});\n    bad_index([&]{impossible.replace(0,3,0);});\n\
    \    bad_index([&]{impossible.replace_assignment(0,-1,0);});\n    try { AS more_rows({{2},{1}});\
    \ assert(false); }\n    catch(const std::invalid_argument&) {}\n    try { AS ragged({{0,1},{2}});\
    \ assert(false); }\n    catch(const std::invalid_argument&) {}\n}\n"
  code: "#include \"../fast/optimization/AssignmentSensitivity.hpp\"\n#include <cassert>\n\
    #include <numeric>\n#include <random>\n\nusing AS = eez::fast::AssignmentSensitivity;\n\
    using Cost = AS::Cost;\nusing Matrix = AS::Matrix;\nusing Entry = AS::Entry;\n\
    \nstd::optional<Cost> brute(const Matrix& a, int force_row = -1, int force_col\
    \ = -1) {\n    const int rows = a.size(), columns = rows ? a.front().size() :\
    \ 0;\n    std::vector<int> perm(columns);\n    std::iota(perm.begin(),perm.end(),0);\n\
    \    std::optional<Cost> optimum;\n    do {\n        if (force_row >= 0 && perm[force_row]\
    \ != force_col) continue;\n        bool valid = true;\n        Cost sum = 0;\n\
    \        for (int i=0;i<rows;++i) {\n            auto w=a[i][perm[i]];\n     \
    \       if (!w) { valid = false; break; }\n            sum += *w;\n        }\n\
    \        if (valid && (!optimum || sum < *optimum)) optimum = sum;\n    } while\
    \ (std::next_permutation(perm.begin(),perm.end()));\n    return optimum;\n}\n\n\
    void validate(const Matrix& a, std::optional<Cost> w, const std::optional<AS::Matching>&\
    \ match,\n              int force_row = -1, int force_column = -1) {\n    assert(w.has_value()\
    \ == match.has_value());\n    if (!match) return;\n    assert(match->size() ==\
    \ a.size());\n    if (force_row >= 0) assert((*match)[force_row] == force_column);\n\
    \    std::vector<bool> taken(a.empty()?0:a.front().size());\n    Cost sum = 0;\n\
    \    for (std::size_t i=0;i<a.size();++i) {\n        const int j = (*match)[i];\n\
    \        assert(j >= 0 && std::size_t(j)<taken.size() && !taken[j] && a[i][j]);\n\
    \        taken[j] = true;\n        sum += *a[i][j];\n    }\n    assert(sum ==\
    \ *w);\n}\n\nvoid compare(const Matrix& a, long long new_cost) {\n    const AS\
    \ s(a);\n    const auto base = brute(a);\n    assert(s.optimum() == base);\n \
    \   validate(a,base,s.assignment());\n    for (int i=0;i<static_cast<int>(a.size());++i)\
    \ for (int j=0;j<static_cast<int>(a[i].size());++j) {\n        const auto forced\
    \ = base ? brute(a,i,j) : std::nullopt;\n        assert(s.force(i,j)==forced);\n\
    \        validate(a,forced,s.force_assignment(i,j),i,j);\n\n        Matrix altered=a;\n\
    \        altered[i][j]=std::nullopt;\n        const auto forbidden = base ? brute(altered)\
    \ : std::nullopt;\n        assert(s.forbid(i,j)==forbidden);\n        validate(altered,forbidden,s.forbid_assignment(i,j));\n\
    \n        altered[i][j]=new_cost;\n        const auto replacement = base ? brute(altered)\
    \ : std::nullopt;\n        assert(s.replace(i,j,new_cost)==replacement);\n   \
    \     validate(altered,replacement,s.replace_assignment(i,j,new_cost));\n    }\n\
    \    assert(s.optimum() == base);\n}\n\nint main() {\n    constexpr auto low =\
    \ std::numeric_limits<long long>::min();\n    constexpr auto high = std::numeric_limits<long\
    \ long>::max();\n    compare({},0);\n    compare({{std::nullopt}},0); // Adding\
    \ this edge could repair the graph, but the API rejects all perturbations of infeasible\
    \ input.\n    compare({{0}},low);\n    compare({{low,high},{high,low}},high);\n\
    \    compare({{high,high},{high,high}},low);\n    compare({{4,1,std::nullopt},{2,4,3}},-5);\n\
    \    compare(Matrix(3,std::vector<Entry>(6,0)),0);\n    compare({{0,0,std::nullopt},{0,0,0},{0,std::nullopt,0}},0);\n\
    \    compare({{low,high,0},{high,low,0},{0,high,low}},low);\n\n    std::mt19937\
    \ rng(24709);\n    for (int trial=0;trial<620;++trial) {\n        const int n=1+rng()%6,\
    \ r=1+rng()%n;\n        Matrix a(r,std::vector<Entry>(n));\n        for (auto&\
    \ row:a) for (auto& w:row) if (rng()%4) {\n            if (trial%11==0) w=rng()%2?low:high;\n\
    \            else if (trial%3==0) w=0;\n            else w=int(rng()%43)-21;\n\
    \        }\n        if (trial%5==0) for (int i=0;i<r;++i) if (!a[i][i]) a[i][i]=0;\n\
    \        const long long w=trial%7==0 ? low : trial%11==0 ? high : int(rng()%63)-31;\n\
    \        compare(a,w);\n    }\n\n    const AS impossible(Matrix(2,std::vector<Entry>(3)));\n\
    \    auto bad_index=[](auto fn) {\n        try { fn(); } catch(const std::out_of_range&)\
    \ {return;}\n        assert(false);\n    };\n    bad_index([&]{impossible.force(-1,0);});\n\
    \    bad_index([&]{impossible.forbid(2,0);});\n    bad_index([&]{impossible.replace(0,3,0);});\n\
    \    bad_index([&]{impossible.replace_assignment(0,-1,0);});\n    try { AS more_rows({{2},{1}});\
    \ assert(false); }\n    catch(const std::invalid_argument&) {}\n    try { AS ragged({{0,1},{2}});\
    \ assert(false); }\n    catch(const std::invalid_argument&) {}\n}\n"
  dependsOn:
  - fast/optimization/AssignmentSensitivity.hpp
  isVerificationFile: false
  path: tests/assignment_sensitivity.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/assignment_sensitivity.cpp
layout: document
redirect_from:
- /library/tests/assignment_sensitivity.cpp
- /library/tests/assignment_sensitivity.cpp.html
title: tests/assignment_sensitivity.cpp
---
