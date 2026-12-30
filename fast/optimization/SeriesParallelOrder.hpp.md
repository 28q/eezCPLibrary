---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/series_parallel_order.cpp
    title: tests/series_parallel_order.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-tree/yosupo-rooted-tree-topological-order-with-minimum-inversions.test.cpp
    title: verify/verify-yosupo-tree/yosupo-rooted-tree-topological-order-with-minimum-inversions.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/optimization/SeriesParallelOrder.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/SeriesParallelOrder.hpp
  bundledCode: "#line 2 \"fast/optimization/SeriesParallelOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/optimization/SeriesParallelOrder.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstdint>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast::series_order\
    \ {\n\n// ID n+i for the i-th join. Series requires every left job before every\
    \ right job.\nstruct Join {\n    int left, right;\n    bool series;\n};\n\ntemplate<class\
    \ B>\nstruct Plan {\n    std::vector<int> order, cuts;\n    std::optional<B> total;\n\
    };\n\n// Minimize sum_{i before j} d[i] * c[j]. Initial costs 0, d >= 0.\n// Require\
    \ sum abs(c), sum d <= LLONG_MAX; signed c and zero durations are OK.\nstruct\
    \ Inversion {\n    long long c, d;\n    __int128_t cost = 0;\n};\nstruct InversionRule\
    \ {\n    bool before(const Inversion& a, const Inversion& b) const {\n       \
    \ // Treat a neutral (0,0) as ratio zero to keep equivalence transitive.\n   \
    \     if (!a.d && !b.d) {\n            auto sign = [](long long x) { return (x\
    \ > 0) - (x < 0); };\n            return sign(a.c) > sign(b.c);\n        }\n \
    \       auto den = [](const Inversion& t) { return !t.c && !t.d ? 1LL : t.d; };\n\
    \        return __int128_t(a.c)*den(b) > __int128_t(b.c)*den(a);\n    }\n    Inversion\
    \ concat(const Inversion& a, const Inversion& b) const {\n        return {a.c+b.c,\
    \ a.d+b.d, a.cost+b.cost+__int128_t(a.d)*b.c};\n    }\n};\n\nnamespace detail\
    \ {\n\ninline int count(std::size_t n) {\n    if (n > INT_MAX/2) throw std::length_error(\"\
    series_order size\");\n    return int(n);\n}\n\n// Each live job ID is the first\
    \ job of an indivisible block. An AVL tree stores\n// its blocks in their execution\
    \ order, weakly sorted by Rule::before.\ntemplate<class B, class Rule>\nclass\
    \ Scheduler {\n    struct Node {\n        int child[2] = {-1,-1};\n        int\
    \ height = 1, next = -1, tail = -1;\n    };\n    std::vector<B> jobs_;\n    std::vector<Node>\
    \ tree_;\n    Rule rule_;\n\n    int height(int x) const { return x < 0 ? 0 :\
    \ tree_[x].height; }\n    void pull(int x) {\n        auto& t = tree_[x];\n  \
    \      t.height = 1 + std::max(height(t.child[0]), height(t.child[1]));\n    }\n\
    \    int rotate(int x, int d) {\n        int y = tree_[x].child[d];\n        tree_[x].child[d]\
    \ = tree_[y].child[1-d];\n        tree_[y].child[1-d] = x;\n        pull(x);\n\
    \        pull(y);\n        return y;\n    }\n    int balance(int x) {\n      \
    \  for (int d : {0,1}) {\n            int& y = tree_[x].child[d];\n          \
    \  if (height(y) <= height(tree_[x].child[1-d])+1) continue;\n            if (height(tree_[y].child[1-d])\
    \ > height(tree_[y].child[d]))\n                y = rotate(y,1-d);\n         \
    \   return rotate(x,d);\n        }\n        pull(x);\n        return x;\n    }\n\
    \    int join(int a, int x, int b) {\n        if (height(a) > height(b)+1) {\n\
    \            tree_[a].child[1] = join(tree_[a].child[1],x,b);\n            return\
    \ balance(a);\n        }\n        if (height(b) > height(a)+1) {\n           \
    \ tree_[b].child[0] = join(a,x,tree_[b].child[0]);\n            return balance(b);\n\
    \        }\n        tree_[x].child[0] = a;\n        tree_[x].child[1] = b;\n \
    \       pull(x);\n        return x;\n    }\n    bool before(int x, int y) const\
    \ { return rule_.before(jobs_[x],jobs_[y]); }\n    std::pair<int,int> split(int\
    \ x, int pivot) {\n        if (x < 0) return {-1,-1};\n        int a = tree_[x].child[0],\
    \ b = tree_[x].child[1];\n        if (before(x,pivot)) {\n            auto [u,v]\
    \ = split(b,pivot);\n            return {join(a,x,u),v};\n        }\n        auto\
    \ [u,v] = split(a,pivot);\n        return {u,join(v,x,b)};\n    }\n    // Stable\
    \ union: ties from a precede all ties from b.\n    int parallel(int a, int b)\
    \ {\n        if (a < 0 || b < 0) return a < 0 ? b : a;\n        auto [u,v] = split(b,a);\n\
    \        int l = parallel(tree_[a].child[0],u);\n        int r = parallel(tree_[a].child[1],v);\n\
    \        return join(l,a,r);\n    }\n    int extreme(int x, int d) const {\n \
    \       while (tree_[x].child[d] >= 0) x = tree_[x].child[d];\n        return\
    \ x;\n    }\n    int pop(int x, int d) {\n        int& y = tree_[x].child[d];\n\
    \        if (y < 0) return tree_[x].child[1-d];\n        y = pop(y,d);\n     \
    \   return balance(x);\n    }\n    int fuse(int x, int y) {\n        jobs_[x]\
    \ = rule_.concat(jobs_[x],jobs_[y]);\n        tree_[tree_[x].tail].next = y;\n\
    \        tree_[x].tail = tree_[y].tail;\n        return x;\n    }\n    int series(int\
    \ a, int b) {\n        int x = extreme(a,1);\n        a = pop(a,1);\n        //\
    \ Only a boundary inversion may remain. Resolve by making it atomic.\n       \
    \ for (;;) {\n            if (a >= 0) {\n                int y = extreme(a,1);\n\
    \                if (before(x,y)) {\n                    a = pop(a,1);\n     \
    \               x = fuse(y,x);\n                    continue;\n              \
    \  }\n            }\n            if (b >= 0) {\n                int y = extreme(b,0);\n\
    \                if (before(y,x)) {\n                    b = pop(b,0);\n     \
    \               x = fuse(x,y);\n                    continue;\n              \
    \  }\n            }\n            return join(a,x,b);\n        }\n    }\n    void\
    \ emit(int x, Plan<B>& p) {\n        if (x < 0) return;\n        emit(tree_[x].child[0],p);\n\
    \        for (int y=x; y>=0; y=tree_[y].next) p.order.push_back(y);\n        p.cuts.push_back(int(p.order.size()));\n\
    \        if (p.total) p.total = rule_.concat(*p.total,jobs_[x]);\n        else\
    \ p.total.emplace(std::move(jobs_[x]));\n        emit(tree_[x].child[1],p);\n\
    \    }\n\npublic:\n    Scheduler(std::vector<B> jobs, Rule op)\n        : jobs_(std::move(jobs)),\
    \ tree_(jobs_.size()), rule_(std::move(op)) {}\n    Plan<B> run(const std::vector<Join>&\
    \ joins) {\n        int n = int(jobs_.size());\n        Plan<B> result;\n    \
    \    result.cuts.push_back(0);\n        if (!n) return result;\n        std::vector<int>\
    \ root(2*n-1,-1);\n        for (int i=0; i<n; ++i) tree_[i].tail = root[i] = i;\n\
    \        for (int i=n; i<2*n-1; ++i) {\n            auto [u,v,s] = joins[i-n];\n\
    \            if (u < 0 || v < 0 || u >= i || v >= i || u == v || root[u] < 0 ||\
    \ root[v] < 0)\n                throw std::invalid_argument(\"series_order join\"\
    );\n            root[i] = s ? series(root[u],root[v]) : parallel(root[u],root[v]);\n\
    \            root[u] = root[v] = -1;\n        }\n        result.order.reserve(n);\n\
    \        emit(root.back(),result);\n        return result;\n    }\n};\n\n} //\
    \ namespace detail\n\n// concat summarizes concatenation. before is a strict weak\
    \ order on blocks.\n// If !before(y,x), replacing y x by x y never worsens the\
    \ objective in ANY context.\ntemplate<class B, class Rule>\nPlan<B> schedule(std::vector<B>\
    \ jobs, const std::vector<Join>& joins, Rule op) {\n    int n = detail::count(jobs.size());\n\
    \    if (joins.size() != std::size_t(n ? n-1 : 0))\n        throw std::invalid_argument(\"\
    series_order join count\");\n    return detail::Scheduler<B,Rule>(std::move(jobs),std::move(op)).run(joins);\n\
    }\n\n// Each parent (-1 for roots) must precede its children, with arbitrary labeling.\n\
    template<class B, class Rule>\nPlan<B> schedule_forest(std::vector<B> jobs, const\
    \ std::vector<int>& parent, Rule op) {\n    int n = detail::count(jobs.size());\n\
    \    if (parent.size() != jobs.size()) throw std::invalid_argument(\"series_order\
    \ size\");\n    std::vector<int> degree(n), pending(n+1,-1), ready;\n    for (int\
    \ p : parent) {\n        if (p < -1 || p >= n) throw std::invalid_argument(\"\
    series_order parent\");\n        if (p >= 0) ++degree[p];\n    }\n    for (int\
    \ i=0; i<n; ++i) if (!degree[i]) ready.push_back(i);\n    std::vector<Join> joins;\n\
    \    joins.reserve(n);\n    auto combine = [&](int x,int y,bool s) {\n       \
    \ if (x < 0 || y < 0) return x < 0 ? y : x;\n        joins.push_back({x,y,s});\n\
    \        return n+int(joins.size())-1;\n    };\n    for (int i=0; i<int(ready.size());\
    \ ++i) {\n        int x = ready[i], p = parent[x], to = p < 0 ? n : p;\n     \
    \   int subtree = combine(x,pending[x],true);\n        pending[to] = combine(pending[to],subtree,false);\n\
    \        if (p >= 0 && !--degree[p]) ready.push_back(p);\n    }\n    if (int(ready.size())\
    \ != n) throw std::invalid_argument(\"series_order cycle\");\n    return schedule(std::move(jobs),joins,std::move(op));\n\
    }\n\n} // namespace eez::fast::series_order\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/SeriesParallelOrder.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/optimization/SeriesParallelOrder.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstdint>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast::series_order\
    \ {\n\n// ID n+i for the i-th join. Series requires every left job before every\
    \ right job.\nstruct Join {\n    int left, right;\n    bool series;\n};\n\ntemplate<class\
    \ B>\nstruct Plan {\n    std::vector<int> order, cuts;\n    std::optional<B> total;\n\
    };\n\n// Minimize sum_{i before j} d[i] * c[j]. Initial costs 0, d >= 0.\n// Require\
    \ sum abs(c), sum d <= LLONG_MAX; signed c and zero durations are OK.\nstruct\
    \ Inversion {\n    long long c, d;\n    __int128_t cost = 0;\n};\nstruct InversionRule\
    \ {\n    bool before(const Inversion& a, const Inversion& b) const {\n       \
    \ // Treat a neutral (0,0) as ratio zero to keep equivalence transitive.\n   \
    \     if (!a.d && !b.d) {\n            auto sign = [](long long x) { return (x\
    \ > 0) - (x < 0); };\n            return sign(a.c) > sign(b.c);\n        }\n \
    \       auto den = [](const Inversion& t) { return !t.c && !t.d ? 1LL : t.d; };\n\
    \        return __int128_t(a.c)*den(b) > __int128_t(b.c)*den(a);\n    }\n    Inversion\
    \ concat(const Inversion& a, const Inversion& b) const {\n        return {a.c+b.c,\
    \ a.d+b.d, a.cost+b.cost+__int128_t(a.d)*b.c};\n    }\n};\n\nnamespace detail\
    \ {\n\ninline int count(std::size_t n) {\n    if (n > INT_MAX/2) throw std::length_error(\"\
    series_order size\");\n    return int(n);\n}\n\n// Each live job ID is the first\
    \ job of an indivisible block. An AVL tree stores\n// its blocks in their execution\
    \ order, weakly sorted by Rule::before.\ntemplate<class B, class Rule>\nclass\
    \ Scheduler {\n    struct Node {\n        int child[2] = {-1,-1};\n        int\
    \ height = 1, next = -1, tail = -1;\n    };\n    std::vector<B> jobs_;\n    std::vector<Node>\
    \ tree_;\n    Rule rule_;\n\n    int height(int x) const { return x < 0 ? 0 :\
    \ tree_[x].height; }\n    void pull(int x) {\n        auto& t = tree_[x];\n  \
    \      t.height = 1 + std::max(height(t.child[0]), height(t.child[1]));\n    }\n\
    \    int rotate(int x, int d) {\n        int y = tree_[x].child[d];\n        tree_[x].child[d]\
    \ = tree_[y].child[1-d];\n        tree_[y].child[1-d] = x;\n        pull(x);\n\
    \        pull(y);\n        return y;\n    }\n    int balance(int x) {\n      \
    \  for (int d : {0,1}) {\n            int& y = tree_[x].child[d];\n          \
    \  if (height(y) <= height(tree_[x].child[1-d])+1) continue;\n            if (height(tree_[y].child[1-d])\
    \ > height(tree_[y].child[d]))\n                y = rotate(y,1-d);\n         \
    \   return rotate(x,d);\n        }\n        pull(x);\n        return x;\n    }\n\
    \    int join(int a, int x, int b) {\n        if (height(a) > height(b)+1) {\n\
    \            tree_[a].child[1] = join(tree_[a].child[1],x,b);\n            return\
    \ balance(a);\n        }\n        if (height(b) > height(a)+1) {\n           \
    \ tree_[b].child[0] = join(a,x,tree_[b].child[0]);\n            return balance(b);\n\
    \        }\n        tree_[x].child[0] = a;\n        tree_[x].child[1] = b;\n \
    \       pull(x);\n        return x;\n    }\n    bool before(int x, int y) const\
    \ { return rule_.before(jobs_[x],jobs_[y]); }\n    std::pair<int,int> split(int\
    \ x, int pivot) {\n        if (x < 0) return {-1,-1};\n        int a = tree_[x].child[0],\
    \ b = tree_[x].child[1];\n        if (before(x,pivot)) {\n            auto [u,v]\
    \ = split(b,pivot);\n            return {join(a,x,u),v};\n        }\n        auto\
    \ [u,v] = split(a,pivot);\n        return {u,join(v,x,b)};\n    }\n    // Stable\
    \ union: ties from a precede all ties from b.\n    int parallel(int a, int b)\
    \ {\n        if (a < 0 || b < 0) return a < 0 ? b : a;\n        auto [u,v] = split(b,a);\n\
    \        int l = parallel(tree_[a].child[0],u);\n        int r = parallel(tree_[a].child[1],v);\n\
    \        return join(l,a,r);\n    }\n    int extreme(int x, int d) const {\n \
    \       while (tree_[x].child[d] >= 0) x = tree_[x].child[d];\n        return\
    \ x;\n    }\n    int pop(int x, int d) {\n        int& y = tree_[x].child[d];\n\
    \        if (y < 0) return tree_[x].child[1-d];\n        y = pop(y,d);\n     \
    \   return balance(x);\n    }\n    int fuse(int x, int y) {\n        jobs_[x]\
    \ = rule_.concat(jobs_[x],jobs_[y]);\n        tree_[tree_[x].tail].next = y;\n\
    \        tree_[x].tail = tree_[y].tail;\n        return x;\n    }\n    int series(int\
    \ a, int b) {\n        int x = extreme(a,1);\n        a = pop(a,1);\n        //\
    \ Only a boundary inversion may remain. Resolve by making it atomic.\n       \
    \ for (;;) {\n            if (a >= 0) {\n                int y = extreme(a,1);\n\
    \                if (before(x,y)) {\n                    a = pop(a,1);\n     \
    \               x = fuse(y,x);\n                    continue;\n              \
    \  }\n            }\n            if (b >= 0) {\n                int y = extreme(b,0);\n\
    \                if (before(y,x)) {\n                    b = pop(b,0);\n     \
    \               x = fuse(x,y);\n                    continue;\n              \
    \  }\n            }\n            return join(a,x,b);\n        }\n    }\n    void\
    \ emit(int x, Plan<B>& p) {\n        if (x < 0) return;\n        emit(tree_[x].child[0],p);\n\
    \        for (int y=x; y>=0; y=tree_[y].next) p.order.push_back(y);\n        p.cuts.push_back(int(p.order.size()));\n\
    \        if (p.total) p.total = rule_.concat(*p.total,jobs_[x]);\n        else\
    \ p.total.emplace(std::move(jobs_[x]));\n        emit(tree_[x].child[1],p);\n\
    \    }\n\npublic:\n    Scheduler(std::vector<B> jobs, Rule op)\n        : jobs_(std::move(jobs)),\
    \ tree_(jobs_.size()), rule_(std::move(op)) {}\n    Plan<B> run(const std::vector<Join>&\
    \ joins) {\n        int n = int(jobs_.size());\n        Plan<B> result;\n    \
    \    result.cuts.push_back(0);\n        if (!n) return result;\n        std::vector<int>\
    \ root(2*n-1,-1);\n        for (int i=0; i<n; ++i) tree_[i].tail = root[i] = i;\n\
    \        for (int i=n; i<2*n-1; ++i) {\n            auto [u,v,s] = joins[i-n];\n\
    \            if (u < 0 || v < 0 || u >= i || v >= i || u == v || root[u] < 0 ||\
    \ root[v] < 0)\n                throw std::invalid_argument(\"series_order join\"\
    );\n            root[i] = s ? series(root[u],root[v]) : parallel(root[u],root[v]);\n\
    \            root[u] = root[v] = -1;\n        }\n        result.order.reserve(n);\n\
    \        emit(root.back(),result);\n        return result;\n    }\n};\n\n} //\
    \ namespace detail\n\n// concat summarizes concatenation. before is a strict weak\
    \ order on blocks.\n// If !before(y,x), replacing y x by x y never worsens the\
    \ objective in ANY context.\ntemplate<class B, class Rule>\nPlan<B> schedule(std::vector<B>\
    \ jobs, const std::vector<Join>& joins, Rule op) {\n    int n = detail::count(jobs.size());\n\
    \    if (joins.size() != std::size_t(n ? n-1 : 0))\n        throw std::invalid_argument(\"\
    series_order join count\");\n    return detail::Scheduler<B,Rule>(std::move(jobs),std::move(op)).run(joins);\n\
    }\n\n// Each parent (-1 for roots) must precede its children, with arbitrary labeling.\n\
    template<class B, class Rule>\nPlan<B> schedule_forest(std::vector<B> jobs, const\
    \ std::vector<int>& parent, Rule op) {\n    int n = detail::count(jobs.size());\n\
    \    if (parent.size() != jobs.size()) throw std::invalid_argument(\"series_order\
    \ size\");\n    std::vector<int> degree(n), pending(n+1,-1), ready;\n    for (int\
    \ p : parent) {\n        if (p < -1 || p >= n) throw std::invalid_argument(\"\
    series_order parent\");\n        if (p >= 0) ++degree[p];\n    }\n    for (int\
    \ i=0; i<n; ++i) if (!degree[i]) ready.push_back(i);\n    std::vector<Join> joins;\n\
    \    joins.reserve(n);\n    auto combine = [&](int x,int y,bool s) {\n       \
    \ if (x < 0 || y < 0) return x < 0 ? y : x;\n        joins.push_back({x,y,s});\n\
    \        return n+int(joins.size())-1;\n    };\n    for (int i=0; i<int(ready.size());\
    \ ++i) {\n        int x = ready[i], p = parent[x], to = p < 0 ? n : p;\n     \
    \   int subtree = combine(x,pending[x],true);\n        pending[to] = combine(pending[to],subtree,false);\n\
    \        if (p >= 0 && !--degree[p]) ready.push_back(p);\n    }\n    if (int(ready.size())\
    \ != n) throw std::invalid_argument(\"series_order cycle\");\n    return schedule(std::move(jobs),joins,std::move(op));\n\
    }\n\n} // namespace eez::fast::series_order\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/optimization/SeriesParallelOrder.hpp
  requiredBy:
  - tests/series_parallel_order.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-tree/yosupo-rooted-tree-topological-order-with-minimum-inversions.test.cpp
documentation_of: fast/optimization/SeriesParallelOrder.hpp
layout: document
title: "\u76F4\u4E26\u5217\u30FB\u6839\u4ED8\u304D\u68EE\u306E\u5148\u884C\u5236\u7D04\
  \u4ED8\u304D\u9806\u5E8F\u6700\u9069\u5316"
---

仕事を「左をすべて実行してから右」または「左右を自由に混ぜて実行」で組み合わせた制約の下で、目的値を最適化する。親が全子に先行する根付き森も扱える。一般 DAG の入力・直並列分解の発見は対象外。

## API

名前空間は `eez::fast::series_order`。

- `schedule(jobs, joins, rule)`: 初期の仕事 ID は入力順に `0..n-1`。第 `i` 要素の `Join{left,right,series}` の結果は `n+i`。すでに構築済みで、まだ他の join の子にしていない異なる二つを指定する。非空なら join は `n-1` 個。直列なら左の全仕事が右より前、並列なら順不同。最後の join が全体（仕事が一つならそれ自身）。
- `schedule_forest(jobs, parent, rule)`: 各頂点の親 ID（根は −1）を仕事と同じ順で指定。任意の番号付け・複数根に対応。自己参照や閉路は不可。
- `Plan<B>`: `order` は元 ID の最適な実行順、`cuts` は出力内で連続する内部ブロックの境界（最初は 0、最後は n）、`total` は全体の集約値。空は `order={}`、`cuts={0}`、`total=nullopt`。最適順が複数ある場合、辞書順最小を保証しない。
- 型 `B` は値型。ルールは `concat(a,b)`（順序付き連結の結合的な要約）と `before(a,b)`（ブロックの厳密弱順序）を実装する。**隣接交換条件（ASI）**：`!before(b,a)` のとき、どの前後文脈でも `b,a` を `a,b` に交換して目的値が悪化しないこと。同順位はどちらでも悪化しない。単なる局所比較や、文脈によって比較が変わる目的は対象外。中間要約を含めて演算が表現可能であること。
- 仕事が `INT_MAX/2` を超えると `std::length_error`、分解・親の指定不正は `std::invalid_argument`。

`Inversion{c,d}` と `InversionRule` は、前に置いた仕事の `d` と後ろの仕事の `c` の積の総和を最小化する。各仕事は `d>=0`、`sum(abs(c))` と `sum(d)` はそれぞれ `LLONG_MAX` 以下を呼び出し側で保証する。初期 `cost=0`、結果の `total->cost` は符号付き 128 bit。比較は `c/d` の降順で、`d=0` の非零 `c` は符号に応じて ±∞、両方 0 は比 0 とする。符号付きの `c` でも交換差は `d_a*c_b-d_b*c_a` なので条件を満たす。目的値の絶対値は `sum(d)*sum(abs(c))` 以下。

```cpp
#include "fast/optimization/SeriesParallelOrder.hpp"
#include <cassert>
int main() {
    using namespace eez::fast::series_order;
    std::vector<Inversion> jobs = { {-1,0}, {1,0}, {0,1} };
    std::vector<Join> joins = { {0,1,false}, {3,2,false} };
    auto plan = schedule(jobs, joins, InversionRule{});
    assert((plan.order == std::vector<int>{1,2,0}));
    assert(plan.total->cost == -1);
}
```

### 別の目的：必要初期資金の最小化

各仕事を「開始時に必要な資金 $$r$$、実行後の資金増減 $$g$$」（$$r\ge0,\;r+g\ge0$$）で表す。連結の要約は
$$(R,G)=(\max(r_a,r_b-g_a),\;g_a+g_b)$$。
優先順は、まず増減非負、次に減少する仕事。前者の内部では $$r$$ の昇順、後者では $$r+g$$ の降順とする。

- 二つとも増減非負で $$r_a\le r_b$$ なら、$$a,b$$ の必要額は高々 $$r_b$$、逆順では少なくとも $$r_b$$。
- 二つとも減少し $$r_a+g_a\ge r_b+g_b$$ なら、$$r_b-g_a\le r_a-g_b$$ かつ $$r_a\le r_a-g_b$$。したがって $$a,b$$ の必要額は、逆順の下界 $$r_a-g_b$$ 以下。
- 増減非負の $$a$$ を減少する $$b$$ の前に置くと、必要額は高々 $$\max(r_a,r_b)$$。逆順では少なくともこの額。

どの順でも増減の合計は同じ。したがって必要額を下げる交換は、同じ前後の仕事を付けても悪化せず ASI を満たす。実装例 `CapitalRule` と小規模全実行順列挙による照合は [テスト](https://github.com/28q/eezCPLibrary/blob/main/tests/series_parallel_order.cpp) に含まれる。

## 仕組みと計算量

各部分式を、優先順に並んだ分割不能ブロックの列に置換する。この置換は、部分式の外にある仕事の順序を保ちながら、ある最適解に適用できる。帰納的に子の置換を適用し、すでにまとめたブロックは分割しない。

直列の境界で `B` が `A` より優先なのに制約によって `A` が先行する場合を考える。間に挟まった**外側の列全体**を一つの集約 `X` とする。`X` が `A` と同等以上なら `X` を前、そうでなければ `B` が `X` より優先なので `X` を後ろへ移しても、ASI により悪化しない。`X` の内部順を変えず `A,B` が隣接するので、両者を一つに結合してよい。新しい要約を比較し直し、両境界に逆転がなくなるまで繰り返す。

並列では、左右の列を変えずに混ぜられる。境界で逆順の二ブロックを選び、同じ手順で外側の列を動かしてから、その二ブロックを交換する。優先度同値は左を先にしても同じ目的値。こうして指定した安定マージ順に直せる。結合後のブロックの優先順位が旧二ブロックの間に入ることは仮定しない。

内部の AVL 木は結合と分割でマージする。同順位に左優先の論理順序を付けると、サイズ `a,b` のマージは `O(min(a,b)*log(1+max(a,b)/min(a,b)))`。これは子の仕事数に置き換えても上界であり、各 join の子サイズのエントロピー差を足すと全体で `O(n log n)`。直列でブロックを結合するたびにブロック総数が一つ減るので、端の除去・結合の費用も合計 `O(n log n)`。記憶量は `O(n)`（ルール演算と要約サイズを定数と仮定）。偏った分解式や深い森は反復処理し、再帰は平衡木の深さに限られる。

参考：C. L. Monma, J. B. Sidney, [Sequencing with Series-Parallel Precedence Constraints](https://doi.org/10.1287/moor.4.3.215)、G. E. Blelloch ほか、[Joinable Parallel Balanced Binary Trees](https://www.cs.cmu.edu/~blelloch/papers/3512769.pdf)。

## 実測・verify

Linux / GCC / C++20 `-O3 -mno-avx -mno-avx2`、3 試行の中央値。`c∈[-100,100]`、`d∈[0,42]`。混合制約の独立な部分集合 DP と全件一致し、14 仕事×100 件で本実装 0.227 ms、部分集合 DP 16.8 ms。4 仕事×1 万件では 2.15 ms と 1.63 ms で部分集合 DP が速い。

20 万仕事の混合制約では平衡な式 48.9 ms、偏った式 120 ms、各頂点が確率 7/8 で先行 ID を親に取る森 223 ms（森のピーク RSS 約 26 MiB）。全並列では本実装 123 ms に対し優先度の安定ソート 34.2 ms、一本道では 20.5 ms に対し順序固定の走査 0.622 ms。同一入力で目的値を確認した。既知の単純な制約には専用法が有利。

[Library Checker: Rooted Tree Topological Order with Minimum Inversions](https://judge.yosupo.jp/problem/rooted_tree_topological_order_with_minimum_inversions) の 30 公式ケースをローカル照合（非負の重みと根付き木に限る）。一般の直並列制約・符号付き入力・別の目的関数は独立テストで確認する。
