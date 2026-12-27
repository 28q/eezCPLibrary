---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_29.cpp
    title: tests/sequence_transport/batch2_29.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_29.cpp
    title: tests/sequence_transport/official2_29.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalInducedForestComponentTotal.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalInducedForestComponentTotal.hpp
  bundledCode: "#line 2 \"daily/algorithm/IntervalInducedForestComponentTotal.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalInducedForestComponentTotal.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTree.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily::transport_detail\
    \ {\nusing U = std::uint64_t;\ninline U add(U a,U b) {\n    if (b>std::numeric_limits<U>::max()-a)\
    \ throw std::overflow_error(\"transport total\");\n    return a+b;\n}\ninline\
    \ int size(std::size_t n) {\n    if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"transport size\");\n    return static_cast<int>(n);\n\
    }\ninline void check(bool ok) { if (!ok) throw std::invalid_argument(\"invalid\
    \ transport input\"); }\ninline void bits(std::span<const int> a) { for(int x:a)\
    \ check(x==0 || x==1); }\nstruct Tree {\n    int root=-1,n;\n    std::vector<std::vector<int>>\
    \ child;\n    std::vector<int> order,depth;\n    explicit Tree(std::span<const\
    \ int> p):n(size(p.size())),child(n),depth(n) {\n        for(int v=0;v<n;++v)\
    \ {\n            if(p[v]==-1) {check(root==-1);root=v;}\n            else {check(0<=p[v]\
    \ && p[v]<n && v!=p[v]);child[p[v]].push_back(v);}\n        }\n        check(root>=0);\
    \ order.push_back(root);\n        for(std::size_t i=0;i<order.size();++i) for(int\
    \ u:child[order[i]]) {\n            depth[u]=depth[order[i]]+1; order.push_back(u);\n\
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/data-structure/UnionFind.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#line 7 \"daily/data-structure/UnionFind.hpp\"\n#include <utility>\n\
    #line 9 \"daily/data-structure/UnionFind.hpp\"\n\nstruct UnionFind {\n    explicit\
    \ UnionFind(std::uint32_t n) : parent_(checked(n), -1), components_(n) {}\n\n\
    \    std::int32_t leader(std::int32_t x) noexcept {\n        while (parent_[x]\
    \ >= 0) {\n            const auto p = parent_[x];\n            if (parent_[p]\
    \ >= 0) parent_[x] = parent_[p];\n            x = p;\n        }\n        return\
    \ x;\n    }\n    bool same(std::int32_t x, std::int32_t y) noexcept { return leader(x)\
    \ == leader(y); }\n    bool merge(std::int32_t x, std::int32_t y) noexcept {\n\
    \        x = leader(x); y = leader(y);\n        if (x == y) return false;\n  \
    \      if (parent_[x] > parent_[y]) std::swap(x, y);\n        parent_[x] += parent_[y];\n\
    \        parent_[y] = x;\n        --components_;\n        return true;\n    }\n\
    \    std::int32_t size(std::int32_t x) noexcept { return -parent_[leader(x)];\
    \ }\n    std::uint32_t component_count() const noexcept { return components_;\
    \ }\n\n    std::vector<std::vector<std::int32_t>> groups() {\n        std::vector<std::vector<std::int32_t>>\
    \ result;\n        result.reserve(components_);\n        std::vector<std::int32_t>\
    \ id(parent_.size(), -1);\n        for (std::int32_t v = 0; std::size_t(v) < parent_.size();\
    \ ++v) {\n            const auto r = leader(v);\n            if (id[r] < 0) {\n\
    \                id[r] = static_cast<std::int32_t>(result.size());\n         \
    \       result.emplace_back().reserve(-parent_[r]);\n            }\n         \
    \   result[id[r]].push_back(v);\n        }\n        return result;\n    }\n\n\
    private:\n    static std::size_t checked(std::uint32_t n) {\n        if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n\
    \            throw std::length_error(\"UnionFind size\");\n        return n;\n\
    \    }\n    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n\
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 6 \"daily/algorithm/IntervalInducedForestComponentTotal.hpp\"\
    \n\nnamespace eez::daily {\nstruct IntervalInducedForestComponentTotal {\n   \
    \ struct Result{std::uint64_t total=0;std::vector<std::uint64_t> by_right;};\n\
    \    static Result solve(int n,std::span<const std::pair<int,int>> e){\n     \
    \   using namespace transport_detail;check(n>=0);UnionFind d(n);std::vector<U>\
    \ loss(n);for(auto [a,b]:e){\n            check(0<=a&&a<n&&0<=b&&b<n&&d.merge(a,b));if(b<a)std::swap(a,b);loss[b]+=U(a)+1;}\n\
    \        Result r;U current=0;for(int i=0;i<n;++i){current=(current+U(i)+1)-loss[i];r.by_right.push_back(current);r.total=add(r.total,current);}return\
    \ r;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalInducedForestComponentTotal.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalInducedForestComponentTotal.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct IntervalInducedForestComponentTotal\
    \ {\n    struct Result{std::uint64_t total=0;std::vector<std::uint64_t> by_right;};\n\
    \    static Result solve(int n,std::span<const std::pair<int,int>> e){\n     \
    \   using namespace transport_detail;check(n>=0);UnionFind d(n);std::vector<U>\
    \ loss(n);for(auto [a,b]:e){\n            check(0<=a&&a<n&&0<=b&&b<n&&d.merge(a,b));if(b<a)std::swap(a,b);loss[b]+=U(a)+1;}\n\
    \        Result r;U current=0;for(int i=0;i<n;++i){current=(current+U(i)+1)-loss[i];r.by_right.push_back(current);r.total=add(r.total,current);}return\
    \ r;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/IntervalInducedForestComponentTotal.hpp
  requiredBy:
  - tests/sequence_transport/official2_29.cpp
  - tests/sequence_transport/batch2_29.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IntervalInducedForestComponentTotal.hpp
layout: document
title: "\u9023\u756A\u99C5\u304C\u8A98\u5C0E\u3059\u308B\u533A\u753B\u306E\u9023\u7D50\
  \u6210\u5206\u6570\u306E\u7DCF\u548C"
---

## 問題

駅番号順の連続区間ごとにその駅間の道路だけを残す。元の道路網が森のとき、全区間の連結成分数の総和を求める。

## API

`IntervalInducedForestComponentTotal::solve(n, roads)` は `Result{total, by_right}`。`by_right[r]` は全ての $0\le l\le r$ に対する成分数和。0 始まり、非連結な森も可。総計が `uint64_t` を超えれば例外。

## 計算量

入力が森なら時間 $O(N\alpha(N))$、空間 $O(N)$。

## なぜ正しいか

各誘導部分グラフも森なので成分数は頂点数から辺数を引けばよい。右端を $r$ に延ばすと新頂点は $r+1$ 個の区間に加わり、新辺 $(u,r)$ は左端 $0,\ldots,u$ の区間だけに加わる。この差を右端順に累積する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/IntervalInducedForestComponentTotal.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> e{{0,2},{1,2}};
    auto r=IntervalInducedForestComponentTotal::solve(3,e);
    assert(r.total==7 && r.by_right[2]==3);
}
~~~
{% endraw %}
