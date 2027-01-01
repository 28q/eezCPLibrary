---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_04.cpp
    title: tests/sequence_transport/batch2_04.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_04.cpp
    title: tests/sequence_transport/official2_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StackWashableArrivalPrefix.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StackWashableArrivalPrefix.hpp
  bundledCode: "#line 2 \"daily/algorithm/StackWashableArrivalPrefix.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/StackWashableArrivalPrefix.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/StackWashableArrivalPrefix.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\ninline int stack_washable_prefix(std::span<const\
    \ std::int64_t>a){\n    using namespace transport_detail;int n=size(a.size());std::vector<std::int64_t>\
    \ sorted(a.begin(),a.end());std::sort(sorted.begin(),sorted.end());\n    check(std::adjacent_find(sorted.begin(),sorted.end())==sorted.end());std::vector<std::int64_t>bottom;\n\
    \    std::vector<std::vector<std::int64_t>> piles;std::optional<std::int64_t>\
    \ washed;\n    for(int i=0;i<n;++i){auto x=a[i];if(washed&&x<*washed)return i;\n\
    \        auto it=std::lower_bound(bottom.begin(),bottom.end(),x);std::size_t j=std::size_t(it-bottom.begin());\n\
    \        if(j==bottom.size()){bottom.push_back(x);piles.emplace_back();}\n   \
    \     auto& p=piles[j];while(!p.empty()&&p.back()<x){washed=p.back();p.pop_back();}p.push_back(x);\n\
    \    }return n;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StackWashableArrivalPrefix.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StackWashableArrivalPrefix.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n\nnamespace eez::daily\
    \ {\ninline int stack_washable_prefix(std::span<const std::int64_t>a){\n    using\
    \ namespace transport_detail;int n=size(a.size());std::vector<std::int64_t> sorted(a.begin(),a.end());std::sort(sorted.begin(),sorted.end());\n\
    \    check(std::adjacent_find(sorted.begin(),sorted.end())==sorted.end());std::vector<std::int64_t>bottom;\n\
    \    std::vector<std::vector<std::int64_t>> piles;std::optional<std::int64_t>\
    \ washed;\n    for(int i=0;i<n;++i){auto x=a[i];if(washed&&x<*washed)return i;\n\
    \        auto it=std::lower_bound(bottom.begin(),bottom.end(),x);std::size_t j=std::size_t(it-bottom.begin());\n\
    \        if(j==bottom.size()){bottom.push_back(x);piles.emplace_back();}\n   \
    \     auto& p=piles[j];while(!p.empty()&&p.back()<x){washed=p.back();p.pop_back();}p.push_back(x);\n\
    \    }return n;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/StackWashableArrivalPrefix.hpp
  requiredBy:
  - tests/sequence_transport/official2_04.cpp
  - tests/sequence_transport/batch2_04.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StackWashableArrivalPrefix.hpp
layout: document
title: "\u8907\u6570\u30B9\u30BF\u30C3\u30AF\u3078\u306E\u9010\u6B21\u633F\u5165\u3068\
  \u6607\u9806\u524A\u9664\u304C\u53EF\u80FD\u306A\u6700\u9577\u63A5\u982D\u8F9E"
---

## 問題

食器を到着順に既存の山または一番右の新しい山に積み、左端の山からだけ回収する。昇順回収できる最長接頭辞を求める。

## API

`stack_washable_prefix(labels)`。相異なる `int64_t` の食器番号を到着順に渡す。同じ番号を二度与えた場合は `invalid_argument`。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

左の山をすべて回収するまで右の山は使えないので、左の山の番号は右より小さく、各山では上ほど小さい必要がある。新着の置場は底が新着より大きい最左の山（なければ右端に新設）。その山で新着より小さい頂部を先に取り出すことは強制で、さらに左の山はそれらより小さい。強制回収済みの最大値より小さな新着が来た時点で初めて不可能になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/StackWashableArrivalPrefix.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::int64_t>a{4,5,2,3,1};assert(stack_washable_prefix(a)==4);
}
~~~
{% endraw %}
