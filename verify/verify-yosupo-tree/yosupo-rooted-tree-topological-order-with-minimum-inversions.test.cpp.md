---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/optimization/SeriesParallelOrder.hpp
    title: "\u76F4\u4E26\u5217\u30FB\u6839\u4ED8\u304D\u68EE\u306E\u5148\u884C\u5236\
      \u7D04\u4ED8\u304D\u9806\u5E8F\u6700\u9069\u5316"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/rooted_tree_topological_order_with_minimum_inversions
    links:
    - https://judge.yosupo.jp/problem/rooted_tree_topological_order_with_minimum_inversions
  bundledCode: "#line 1 \"verify/verify-yosupo-tree/yosupo-rooted-tree-topological-order-with-minimum-inversions.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/rooted_tree_topological_order_with_minimum_inversions\"\
    \n#line 2 \"fast/optimization/SeriesParallelOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/optimization/SeriesParallelOrder.hpp.html\n\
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
    }\n\n} // namespace eez::fast::series_order\n#line 3 \"verify/verify-yosupo-tree/yosupo-rooted-tree-topological-order-with-minimum-inversions.test.cpp\"\
    \n#include <iostream>\nusing namespace eez::fast::series_order;\nvoid put(__int128_t\
    \ x){if(x<0){std::cout<<'-';x=-x;}char b[48];int k=0;do{b[k++]=char('0'+x%10);x/=10;}while(x);while(k)std::cout<<b[--k];std::cout<<'\\\
    n';}\nint main(){\n std::cin.tie(nullptr)->sync_with_stdio(false);int n;if(!(std::cin>>n))return\
    \ 0;\n std::vector<int> parent(n,-1);for(int i=1;i<n;++i)std::cin>>parent[i];\n\
    \ std::vector<Inversion> z(n);for(auto& x:z)std::cin>>x.c;for(auto& x:z)std::cin>>x.d;\n\
    \ auto ans=schedule_forest(std::move(z),parent,InversionRule{});\n put(ans.total->cost);for(int\
    \ i=0;i<n;++i){if(i)std::cout<<' ';std::cout<<ans.order[i];}std::cout<<'\\n';\n\
    }\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/rooted_tree_topological_order_with_minimum_inversions\"\
    \n#include \"../../fast/optimization/SeriesParallelOrder.hpp\"\n#include <iostream>\n\
    using namespace eez::fast::series_order;\nvoid put(__int128_t x){if(x<0){std::cout<<'-';x=-x;}char\
    \ b[48];int k=0;do{b[k++]=char('0'+x%10);x/=10;}while(x);while(k)std::cout<<b[--k];std::cout<<'\\\
    n';}\nint main(){\n std::cin.tie(nullptr)->sync_with_stdio(false);int n;if(!(std::cin>>n))return\
    \ 0;\n std::vector<int> parent(n,-1);for(int i=1;i<n;++i)std::cin>>parent[i];\n\
    \ std::vector<Inversion> z(n);for(auto& x:z)std::cin>>x.c;for(auto& x:z)std::cin>>x.d;\n\
    \ auto ans=schedule_forest(std::move(z),parent,InversionRule{});\n put(ans.total->cost);for(int\
    \ i=0;i<n;++i){if(i)std::cout<<' ';std::cout<<ans.order[i];}std::cout<<'\\n';\n\
    }\n"
  dependsOn:
  - fast/optimization/SeriesParallelOrder.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-tree/yosupo-rooted-tree-topological-order-with-minimum-inversions.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-tree/yosupo-rooted-tree-topological-order-with-minimum-inversions.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-tree/yosupo-rooted-tree-topological-order-with-minimum-inversions.test.cpp
- /verify/verify/verify-yosupo-tree/yosupo-rooted-tree-topological-order-with-minimum-inversions.test.cpp.html
title: verify/verify-yosupo-tree/yosupo-rooted-tree-topological-order-with-minimum-inversions.test.cpp
---
