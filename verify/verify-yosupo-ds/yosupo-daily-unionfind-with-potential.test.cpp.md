---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/PotentialUnionFind.hpp
    title: "\u91CD\u307F\u4ED8\u304D Union-Find\uFF08\u5DEE\u30FB\u76F8\u5BFE\u95A2\
      \u4FC2\u3068\u77DB\u76FE\u5224\u5B9A\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/unionfind_with_potential
    links:
    - https://judge.yosupo.jp/problem/unionfind_with_potential
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/yosupo-daily-unionfind-with-potential.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/unionfind_with_potential\"\
    \n#line 2 \"daily/data-structure/PotentialUnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/PotentialUnionFind.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// An accepted\
    \ constraint impose(u,v,x) means A_u = A_v * x.\ntemplate<class T, class Op, class\
    \ Inv, class Eq = std::equal_to<T>>\nclass PotentialUnionFind {\n    std::vector<int>\
    \ parent_;\n    std::vector<T> link_; // inverse(A_parent[v]) * A_v\n    [[no_unique_address]]\
    \ Op op_;\n    [[no_unique_address]] Inv inv_;\n    [[no_unique_address]] Eq eq_;\n\
    \    int components_;\n\n    static std::size_t checked(int n) {\n        if (n\
    \ < 0) throw std::invalid_argument(\"negative potential DSU size\");\n       \
    \ return std::size_t(n);\n    }\n\npublic:\n    PotentialUnionFind(int n, T identity,\
    \ Op op, Inv inverse, Eq equal = {})\n        : parent_(checked(n), -1), link_(parent_.size(),\
    \ identity),\n          op_(std::move(op)), inv_(std::move(inverse)), eq_(std::move(equal)),\
    \ components_(n) {}\n\n    int leader(int v) {\n        const int p = parent_.at(v);\n\
    \        if (p < 0) return v;\n        const int root = leader(p);\n        link_[v]\
    \ = op_(link_[p], link_[v]);\n        return parent_[v] = root;\n    }\n    bool\
    \ same(int u, int v) { return leader(u) == leader(v); }\n    int size(int v) {\
    \ return -parent_[leader(v)]; }\n    int component_count() const noexcept { return\
    \ components_; }\n\n    std::optional<T> relation(int u, int v) {\n        if\
    \ (!same(u, v)) return std::nullopt;\n        return op_(inv_(link_[v]), link_[u]);\n\
    \    }\n\n    // Return false and do not retain the new constraint if it contradicts\
    \ the old ones.\n    bool impose(int u, int v, const T& x) {\n        int ru =\
    \ leader(u), rv = leader(v);\n        if (ru == rv) return eq_(link_[u], op_(link_[v],\
    \ x));\n        T shift = op_(op_(link_[v], x), inv_(link_[u]));\n        if (parent_[rv]\
    \ > parent_[ru]) {\n            std::swap(ru, rv);\n            shift = inv_(shift);\n\
    \        }\n        parent_[rv] += parent_[ru];\n        parent_[ru] = rv;\n \
    \       link_[ru] = std::move(shift);\n        --components_;\n        return\
    \ true;\n    }\n};\n\n} // namespace eez::daily\n#line 3 \"verify/verify-yosupo-ds/yosupo-daily-unionfind-with-potential.test.cpp\"\
    \n#include <iostream>\nconstexpr int mod=998244353;\nint main(){\n    std::cin.tie(nullptr)->sync_with_stdio(false);\n\
    \    auto plus=[](int a,int b){int s=a+b;return s>=mod?s-mod:s;};\n    auto inv=[](int\
    \ a){return a?mod-a:0;};\n    int n,q;std::cin>>n>>q;\n    eez::daily::PotentialUnionFind\
    \ uf(n,0,plus,inv);\n    for(;q--;){\n        int t,u,v;std::cin>>t>>u>>v;\n \
    \       if(t==0){int x;std::cin>>x;std::cout<<uf.impose(u,v,x)<<'\\n';}\n    \
    \    else std::cout<<uf.relation(u,v).value_or(-1)<<'\\n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/unionfind_with_potential\"\
    \n#include \"../../daily/data-structure/PotentialUnionFind.hpp\"\n#include <iostream>\n\
    constexpr int mod=998244353;\nint main(){\n    std::cin.tie(nullptr)->sync_with_stdio(false);\n\
    \    auto plus=[](int a,int b){int s=a+b;return s>=mod?s-mod:s;};\n    auto inv=[](int\
    \ a){return a?mod-a:0;};\n    int n,q;std::cin>>n>>q;\n    eez::daily::PotentialUnionFind\
    \ uf(n,0,plus,inv);\n    for(;q--;){\n        int t,u,v;std::cin>>t>>u>>v;\n \
    \       if(t==0){int x;std::cin>>x;std::cout<<uf.impose(u,v,x)<<'\\n';}\n    \
    \    else std::cout<<uf.relation(u,v).value_or(-1)<<'\\n';\n    }\n}\n"
  dependsOn:
  - daily/data-structure/PotentialUnionFind.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-daily-unionfind-with-potential.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-daily-unionfind-with-potential.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-daily-unionfind-with-potential.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-daily-unionfind-with-potential.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-daily-unionfind-with-potential.test.cpp
---
