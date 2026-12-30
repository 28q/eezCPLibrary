---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_07.cpp
    title: tests/sequence_transport/batch2_07.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_07.cpp
    title: tests/sequence_transport/official2_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingSuccessorJumps.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingSuccessorJumps.hpp
  bundledCode: "#line 2 \"daily/algorithm/AlternatingSuccessorJumps.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingSuccessorJumps.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/AlternatingSuccessorJumps.hpp\"\
    \n#include <map>\n\nnamespace eez::daily {\nstruct AlternatingJumpEnds{std::vector<int>\
    \ up,down;};\ninline AlternatingJumpEnds alternating_successor_jumps(std::span<const\
    \ int>a){\n    using namespace transport_detail;int n=size(a.size());AlternatingJumpEnds\
    \ r{std::vector<int>(n),std::vector<int>(n)};if(!n)return r;\n    std::map<int,int>next;r.up.back()=r.down.back()=1;next[a.back()]=n-1;for(int\
    \ i=n-2;i>=0;--i){\n        auto hi=next.lower_bound(a[i]);if(hi!=next.end())r.up[i]=r.down[hi->second];auto\
    \ lo=next.upper_bound(a[i]);\n        if(lo!=next.begin()){--lo;r.down[i]=r.up[lo->second];}next[a[i]]=i;}\n\
    \    return r;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingSuccessorJumps.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingSuccessorJumps.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <map>\n\nnamespace eez::daily\
    \ {\nstruct AlternatingJumpEnds{std::vector<int> up,down;};\ninline AlternatingJumpEnds\
    \ alternating_successor_jumps(std::span<const int>a){\n    using namespace transport_detail;int\
    \ n=size(a.size());AlternatingJumpEnds r{std::vector<int>(n),std::vector<int>(n)};if(!n)return\
    \ r;\n    std::map<int,int>next;r.up.back()=r.down.back()=1;next[a.back()]=n-1;for(int\
    \ i=n-2;i>=0;--i){\n        auto hi=next.lower_bound(a[i]);if(hi!=next.end())r.up[i]=r.down[hi->second];auto\
    \ lo=next.upper_bound(a[i]);\n        if(lo!=next.begin()){--lo;r.down[i]=r.up[lo->second];}next[a[i]]=i;}\n\
    \    return r;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/AlternatingSuccessorJumps.hpp
  requiredBy:
  - tests/sequence_transport/batch2_07.cpp
  - tests/sequence_transport/official2_07.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AlternatingSuccessorJumps.hpp
layout: document
title: "\u53F3\u5074\u306E\u6700\u5C0F\u4EE5\u4E0A\u5024\u30FB\u6700\u5927\u4EE5\u4E0B\
  \u5024\u3078\u4EA4\u4E92\u306B\u9077\u79FB\u3059\u308B\u7D42\u70B9\u5230\u9054\u5224\
  \u5B9A"
---

## 問題

奇数手は現在値以上の最小値、偶数手は現在値以下の最大値を持つ右の位置へ跳ぶ。同値なら最左を選ぶ。全始点・手番から終点に届くか。

## API

`alternating_successor_jumps(values)` は `AlternatingJumpEnds{up,down}`。`up[i]` は最初が現在値以上を選ぶ手、`down[i]` は以下を選ぶ手の成功可否（0/1）。空列なら空列二つ。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

右側で各値の最左番号を連想配列で保持し、右から該当する最小以上・最大以下の候補を決める。全ジャンプは右へ進むので、移動先で逆手番の答えを参照すればよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AlternatingSuccessorJumps.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> a{10,13,12,14,15};auto x=alternating_successor_jumps(a);
    assert((x.up==std::vector<int>{0,0,0,1,1}));
}
~~~
{% endraw %}
