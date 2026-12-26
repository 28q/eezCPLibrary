---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_08.cpp
    title: tests/sequence_transport/batch2_08.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_08.cpp
    title: tests/sequence_transport/official2_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DirectoryBaseTypingCost.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DirectoryBaseTypingCost.hpp
  bundledCode: "#line 2 \"daily/algorithm/DirectoryBaseTypingCost.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DirectoryBaseTypingCost.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/DirectoryBaseTypingCost.hpp\"\
    \n\nnamespace eez::daily {\nstruct DirectoryTypingResult {std::uint64_t cost;int\
    \ directory;};\ninline DirectoryTypingResult directory_base_typing_cost(const\
    \ std::vector<int>& parent,\n    const std::vector<std::uint32_t>& name_length,std::uint32_t\
    \ up=3){\n    using namespace transport_detail;check(parent.size()==name_length.size());Tree\
    \ t(parent);\n    if(t.n==1)return {0,t.root};\n    std::vector<U>cnt(t.n),total(t.n);auto\
    \ mul=[](U x,U y){\n        if(y&&x>std::numeric_limits<U>::max()/y)throw std::overflow_error(\"\
    directory cost\");\n        return x*y;};\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;\n        if(t.child[v].empty())cnt[v]=1;\n        for(int w:t.child[v]){cnt[v]+=cnt[w];U\
    \ down=U(name_length[w])+!t.child[w].empty();\n            total[v]=add(total[v],add(total[w],mul(down,cnt[w])));}}\n\
    \    DirectoryTypingResult best{total[t.root],t.root};\n    for(int v:t.order)if(!t.child[v].empty()){\n\
    \        if(v!=t.root)total[v]=add(total[parent[v]]-mul(cnt[v],U(name_length[v])+1),mul(cnt[t.root]-cnt[v],up));\n\
    \        if(total[v]<best.cost||(total[v]==best.cost&&v<best.directory))best={total[v],v};}\n\
    \    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DirectoryBaseTypingCost.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DirectoryBaseTypingCost.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\nstruct DirectoryTypingResult\
    \ {std::uint64_t cost;int directory;};\ninline DirectoryTypingResult directory_base_typing_cost(const\
    \ std::vector<int>& parent,\n    const std::vector<std::uint32_t>& name_length,std::uint32_t\
    \ up=3){\n    using namespace transport_detail;check(parent.size()==name_length.size());Tree\
    \ t(parent);\n    if(t.n==1)return {0,t.root};\n    std::vector<U>cnt(t.n),total(t.n);auto\
    \ mul=[](U x,U y){\n        if(y&&x>std::numeric_limits<U>::max()/y)throw std::overflow_error(\"\
    directory cost\");\n        return x*y;};\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;\n        if(t.child[v].empty())cnt[v]=1;\n        for(int w:t.child[v]){cnt[v]+=cnt[w];U\
    \ down=U(name_length[w])+!t.child[w].empty();\n            total[v]=add(total[v],add(total[w],mul(down,cnt[w])));}}\n\
    \    DirectoryTypingResult best{total[t.root],t.root};\n    for(int v:t.order)if(!t.child[v].empty()){\n\
    \        if(v!=t.root)total[v]=add(total[parent[v]]-mul(cnt[v],U(name_length[v])+1),mul(cnt[t.root]-cnt[v],up));\n\
    \        if(total[v]<best.cost||(total[v]==best.cost&&v<best.directory))best={total[v],v};}\n\
    \    return best;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/DirectoryBaseTypingCost.hpp
  requiredBy:
  - tests/sequence_transport/batch2_08.cpp
  - tests/sequence_transport/official2_08.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DirectoryBaseTypingCost.hpp
layout: document
title: "\u5168\u30D5\u30A1\u30A4\u30EB\u3078\u306E\u76F8\u5BFE\u30D1\u30B9\u5165\u529B\
  \u304C\u6700\u3082\u77ED\u3044\u958B\u59CB\u30C7\u30A3\u30EC\u30AF\u30C8\u30EA\u3092\
  \u9078\u3076"
---

## 問題

親へ戻る入力長と各名前長が与えられたディレクトリ木で、全ファイルへの相対参照を一度ずつ書く最少総文字数。

## API

`directory_base_typing_cost(parent, name_length, up=3)`。葉はファイル、内部頂点はディレクトリ、根単独は空ディレクトリとする。`{cost, directory}` は同点なら最小頂点番号を選ぶ。中間の合計が `uint64_t` を超えれば例外。各経路に開始ディレクトリ名は含めない。

## 計算量

$N$ 頂点に対し時間・空間とも $O(N)$。

## なぜ正しいか

親から子への経路に、子がファイルなら名前長だけ、ディレクトリならスラッシュ一文字を足す。根をディレクトリの子へ移すと、その部分木内の全ファイルからこの辺の費用が消え、外の全ファイルには上り一回の費用が増える。各部分木のファイル数と内部の総費用を帰りがけで求め、行きがけで全候補を調べる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DirectoryBaseTypingCost.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto best=directory_base_typing_cost({-1,0,1,1,0},{0,5,2,3,1});
    assert(best.cost==9 && best.directory==1);
}
~~~
{% endraw %}
