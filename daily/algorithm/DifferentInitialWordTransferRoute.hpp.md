---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_39.cpp
    title: tests/sequence_transport/batch2_39.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_39.cpp
    title: tests/sequence_transport/official2_39.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DifferentInitialWordTransferRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DifferentInitialWordTransferRoute.hpp
  bundledCode: "#line 2 \"daily/algorithm/DifferentInitialWordTransferRoute.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DifferentInitialWordTransferRoute.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/DifferentInitialWordTransferRoute.hpp\"\
    \n#include <optional>\n#include <queue>\n#include <tuple>\n#include <functional>\n\
    #include <string>\n\nnamespace eez::daily {\nstruct DifferentInitialWordTransferRoute\
    \ {\n    struct Word{int u,v;std::string text;};\n    static std::optional<std::uint64_t>\
    \ minimum(int n,const std::vector<Word>& words,int s,int t) {\n        using namespace\
    \ transport_detail;check(n>0&&s>=0&&s<n&&t>=0&&t<n);struct Link{int to,tag,length;};std::vector<std::vector<Link>>g(n);\n\
    \        for(const auto& w:words){check(0<=w.u&&w.u<n&&0<=w.v&&w.v<n&&!w.text.empty());for(char\
    \ c:w.text)check(c>='a'&&c<='z');\n            int a=w.text.front()-'a',l=size(w.text.size());g[w.u].push_back({w.v,a,l});g[w.v].push_back({w.u,a,l});}\n\
    \        using S=std::tuple<U,int,int>;std::priority_queue<S,std::vector<S>,std::greater<S>>q;q.emplace(0,s,26);std::vector<int>first(n,-1);std::vector<bool>done(n);\n\
    \        while(!q.empty()){auto [d,v,tag]=q.top();q.pop();if(done[v]||first[v]==tag)continue;if(v==t)return\
    \ d;\n            bool initial=first[v]<0;if(initial)first[v]=tag;else done[v]=true;\n\
    \            for(auto arc:g[v])if(initial?arc.tag!=tag:arc.tag==first[v])q.emplace(d+unsigned(arc.length),arc.to,arc.tag);}\n\
    \        return std::nullopt;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DifferentInitialWordTransferRoute.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DifferentInitialWordTransferRoute.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <queue>\n\
    #include <tuple>\n#include <functional>\n#include <string>\n\nnamespace eez::daily\
    \ {\nstruct DifferentInitialWordTransferRoute {\n    struct Word{int u,v;std::string\
    \ text;};\n    static std::optional<std::uint64_t> minimum(int n,const std::vector<Word>&\
    \ words,int s,int t) {\n        using namespace transport_detail;check(n>0&&s>=0&&s<n&&t>=0&&t<n);struct\
    \ Link{int to,tag,length;};std::vector<std::vector<Link>>g(n);\n        for(const\
    \ auto& w:words){check(0<=w.u&&w.u<n&&0<=w.v&&w.v<n&&!w.text.empty());for(char\
    \ c:w.text)check(c>='a'&&c<='z');\n            int a=w.text.front()-'a',l=size(w.text.size());g[w.u].push_back({w.v,a,l});g[w.v].push_back({w.u,a,l});}\n\
    \        using S=std::tuple<U,int,int>;std::priority_queue<S,std::vector<S>,std::greater<S>>q;q.emplace(0,s,26);std::vector<int>first(n,-1);std::vector<bool>done(n);\n\
    \        while(!q.empty()){auto [d,v,tag]=q.top();q.pop();if(done[v]||first[v]==tag)continue;if(v==t)return\
    \ d;\n            bool initial=first[v]<0;if(initial)first[v]=tag;else done[v]=true;\n\
    \            for(auto arc:g[v])if(initial?arc.tag!=tag:arc.tag==first[v])q.emplace(d+unsigned(arc.length),arc.to,arc.tag);}\n\
    \        return std::nullopt;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/DifferentInitialWordTransferRoute.hpp
  requiredBy:
  - tests/sequence_transport/official2_39.cpp
  - tests/sequence_transport/batch2_39.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DifferentInitialWordTransferRoute.hpp
layout: document
title: "\u9023\u7D9A\u8FBA\u306E\u5148\u982D\u6587\u5B57\u304C\u7570\u306A\u308B\u30E9\
  \u30D9\u30EB\u4ED8\u304D\u30B0\u30E9\u30D5\u306E\u6700\u5C0F\u7DCF\u30E9\u30D9\u30EB\
  \u9577"
---

## 問題

二言語間を結ぶ単語が与えられる。連続二語の頭文字を異ならせて出発言語から目的言語に移るとき、使った単語の総文字数の最小値を求める。

## API

`DifferentInitialWordTransferRoute::minimum(n,words,s,t)`。`Word{u,v,text}` は二言語間で使える空でない小文字 ASCII 語。単語の再利用は可だが同じ先頭文字を続けてはいけない。

## 計算量

入力文字総数を $L$ として時間 $O(L+(N+M)\log(N+M))$、空間 $O(N+M)$（入力を除く）。

## なぜ正しいか

各駅で安い順に取り出した到着のうち、最後の頭文字が異なる最初の二種類だけで十分。ある出発語は一種類の頭文字しか拒まないので、それを利用できる最安到着はこの二種類のどちらかである。初回到着で使えなかった語だけを二番目の到着で展開する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DifferentInitialWordTransferRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using D=DifferentInitialWordTransferRoute;
    std::vector<D::Word> w{{0,1,"red"},{1,2,"rose"},{1,2,"blue"}};
    assert(D::minimum(3,w,0,2)==7);
}
~~~
{% endraw %}
