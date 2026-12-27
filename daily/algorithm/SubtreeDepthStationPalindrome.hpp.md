---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportPreorder.hpp
    title: daily/algorithm/detail/TransportPreorder.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_34.cpp
    title: tests/sequence_transport/batch2_34.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_34.cpp
    title: tests/sequence_transport/official2_34.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SubtreeDepthStationPalindrome.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubtreeDepthStationPalindrome.hpp
  bundledCode: "#line 2 \"daily/algorithm/SubtreeDepthStationPalindrome.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/SubtreeDepthStationPalindrome.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportPreorder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportPreorder.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/detail/TransportPreorder.hpp\"\
    \n#include <utility>\nnamespace eez::daily::transport_detail {\nstruct Preorder{\n\
    \    std::vector<int> first,past,at;\n    explicit Preorder(const Tree& t):first(t.n),past(t.n){\n\
    \        std::vector<std::pair<int,bool>> stack{{t.root,false}};while(!stack.empty()){auto[v,exit]=stack.back();stack.pop_back();\n\
    \            if(exit){past[v]=static_cast<int>(at.size());continue;}first[v]=static_cast<int>(at.size());at.push_back(v);stack.emplace_back(v,true);\n\
    \            for(auto it=t.child[v].rbegin();it!=t.child[v].rend();++it)stack.emplace_back(*it,false);}\n\
    \    }\n    bool contains(int a,int b) const{return first[a]<=first[b] && first[b]<past[a];}\n\
    };\n}\n#line 4 \"daily/algorithm/SubtreeDepthStationPalindrome.hpp\"\n#include\
    \ <bit>\n\nnamespace eez::daily {\nclass SubtreeDepthStationPalindrome {\n   \
    \ struct Level{std::vector<int> entry;std::vector<std::uint64_t> parity{0};};\n\
    \    std::vector<int> in_,out_;std::vector<Level> levels_;\npublic:\n    SubtreeDepthStationPalindrome(std::span<const\
    \ int> p,std::span<const int> label){\n        using namespace transport_detail;Tree\
    \ t(p);check(label.size()==p.size());Preorder po(t);in_=std::move(po.first);out_=std::move(po.past);\n\
    \        for(int v:po.at){check(0<=label[v]&&label[v]<64);auto d=std::size_t(t.depth[v]);if(d==levels_.size())levels_.emplace_back();auto&l=levels_[d];\n\
    \            l.entry.push_back(in_[v]);l.parity.push_back(l.parity.back()^(std::uint64_t(1)<<label[v]));}}\n\
    \    bool can(int u,int h)const{\n        transport_detail::check(0<=u&&std::size_t(u)<in_.size()&&h>=0);if(std::size_t(h)>=levels_.size())return\
    \ true;const auto&l=levels_[h];\n        auto at=[&](int x){return std::size_t(std::lower_bound(l.entry.begin(),l.entry.end(),x)-l.entry.begin());};\n\
    \        return std::popcount(l.parity[at(out_[u])]^l.parity[at(in_[u])])<=1;\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubtreeDepthStationPalindrome.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SubtreeDepthStationPalindrome.hpp.html\n\
    #include \"detail/TransportPreorder.hpp\"\n#include <bit>\n\nnamespace eez::daily\
    \ {\nclass SubtreeDepthStationPalindrome {\n    struct Level{std::vector<int>\
    \ entry;std::vector<std::uint64_t> parity{0};};\n    std::vector<int> in_,out_;std::vector<Level>\
    \ levels_;\npublic:\n    SubtreeDepthStationPalindrome(std::span<const int> p,std::span<const\
    \ int> label){\n        using namespace transport_detail;Tree t(p);check(label.size()==p.size());Preorder\
    \ po(t);in_=std::move(po.first);out_=std::move(po.past);\n        for(int v:po.at){check(0<=label[v]&&label[v]<64);auto\
    \ d=std::size_t(t.depth[v]);if(d==levels_.size())levels_.emplace_back();auto&l=levels_[d];\n\
    \            l.entry.push_back(in_[v]);l.parity.push_back(l.parity.back()^(std::uint64_t(1)<<label[v]));}}\n\
    \    bool can(int u,int h)const{\n        transport_detail::check(0<=u&&std::size_t(u)<in_.size()&&h>=0);if(std::size_t(h)>=levels_.size())return\
    \ true;const auto&l=levels_[h];\n        auto at=[&](int x){return std::size_t(std::lower_bound(l.entry.begin(),l.entry.end(),x)-l.entry.begin());};\n\
    \        return std::popcount(l.parity[at(out_[u])]^l.parity[at(in_[u])])<=1;\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportPreorder.hpp
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SubtreeDepthStationPalindrome.hpp
  requiredBy:
  - tests/sequence_transport/official2_34.cpp
  - tests/sequence_transport/batch2_34.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SubtreeDepthStationPalindrome.hpp
layout: document
title: "\u90E8\u5206\u6728\u306E\u6307\u5B9A\u6DF1\u5EA6\u306B\u3042\u308B\u99C5\u30E9\
  \u30D9\u30EB\u3092\u56DE\u6587\u306B\u4E26\u3079\u3089\u308C\u308B\u304B"
---

## 問題

根付き木の各駅に記号がある。問い合わせる部分木と絶対深度にちょうど一致する全駅の記号を取り出し、回文に並べられるか判定する。

## API

`SubtreeDepthStationPalindrome(parent,label)` は一駅一記号（0–63）で索引を作る。`can(u,h)` の深さ $h$ は根を 0 とする。対象が空なら `true`。

## 計算量

構築時間・空間 $O(N)$、各照会 $O(\log N)$。

## なぜ正しいか

同深度の駅を DFS の入時刻順に並べると、指定部分木に属す駅は連続範囲になる。範囲の二端は二分探索できる。各ラベルを一ビットに符号化し、累積 XOR の差から奇数回現れる記号を得る。奇数の記号が高々一種類なら、かつそのときに限り回文を作れる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SubtreeDepthStationPalindrome.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,0},c{0,1,2};SubtreeDepthStationPalindrome h(p,c);
    assert(!h.can(0,1) && h.can(1,1));
}
~~~
{% endraw %}
