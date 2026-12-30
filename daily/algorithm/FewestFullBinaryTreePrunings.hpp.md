---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_19.cpp
    title: tests/sequence_transport/batch2_19.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_19.cpp
    title: tests/sequence_transport/official2_19.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FewestFullBinaryTreePrunings.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FewestFullBinaryTreePrunings.hpp
  bundledCode: "#line 2 \"daily/algorithm/FewestFullBinaryTreePrunings.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FewestFullBinaryTreePrunings.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/FewestFullBinaryTreePrunings.hpp\"\
    \n#include <array>\n#include <utility>\n\nnamespace eez::daily {\nstruct FullBinaryPruningPlan{int\
    \ removed,root;std::vector<int> kept;};\ninline FullBinaryPruningPlan fewest_full_binary_tree_prunings(const\
    \ std::vector<int>& p){\n    using namespace transport_detail;Tree t(p);using\
    \ P=std::pair<int,int>;\n    std::vector<std::array<P,3>> best(t.n);std::vector<int>\
    \ down(t.n,1),up(t.n,1);\n    auto push=[](auto& top,P x){for(auto& y:top)if(x.first>y.first)std::swap(x,y);};\n\
    \    auto choice=[](const auto& a,int avoid){std::array<P,2> pair{};int j=0;for(auto\
    \ entry:a)if(entry.first && entry.second!=avoid && j<2)pair[j++]=entry;return\
    \ pair;};\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;for(int\
    \ u:t.child[v])push(best[v],{down[u],u});\n        if(best[v][1].first)down[v]+=best[v][0].first+best[v][1].first;}\n\
    \    int root=t.root,num=0;\n    for(int v:t.order){if(v!=t.root)push(best[v],{up[v],p[v]});auto\
    \ opt=choice(best[v],-1);int save=1+(opt[1].first?opt[0].first+opt[1].first:0);\n\
    \        if(save>num){num=save;root=v;}\n        for(int u:t.child[v]){auto c=choice(best[v],u);if(c[1].first)up[u]+=c[0].first+c[1].first;}}\n\
    \    FullBinaryPruningPlan out{t.n-num,root,{}};std::vector<P> q{{root,-1}};\n\
    \    for(std::size_t i=0;i<q.size();++i){auto[v,prev]=q[i];out.kept.push_back(v);auto\
    \ c=choice(best[v],prev);\n        if(c[1].first){q.emplace_back(c[0].second,v);q.emplace_back(c[1].second,v);}}\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FewestFullBinaryTreePrunings.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FewestFullBinaryTreePrunings.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <array>\n#include <utility>\n\n\
    namespace eez::daily {\nstruct FullBinaryPruningPlan{int removed,root;std::vector<int>\
    \ kept;};\ninline FullBinaryPruningPlan fewest_full_binary_tree_prunings(const\
    \ std::vector<int>& p){\n    using namespace transport_detail;Tree t(p);using\
    \ P=std::pair<int,int>;\n    std::vector<std::array<P,3>> best(t.n);std::vector<int>\
    \ down(t.n,1),up(t.n,1);\n    auto push=[](auto& top,P x){for(auto& y:top)if(x.first>y.first)std::swap(x,y);};\n\
    \    auto choice=[](const auto& a,int avoid){std::array<P,2> pair{};int j=0;for(auto\
    \ entry:a)if(entry.first && entry.second!=avoid && j<2)pair[j++]=entry;return\
    \ pair;};\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;for(int\
    \ u:t.child[v])push(best[v],{down[u],u});\n        if(best[v][1].first)down[v]+=best[v][0].first+best[v][1].first;}\n\
    \    int root=t.root,num=0;\n    for(int v:t.order){if(v!=t.root)push(best[v],{up[v],p[v]});auto\
    \ opt=choice(best[v],-1);int save=1+(opt[1].first?opt[0].first+opt[1].first:0);\n\
    \        if(save>num){num=save;root=v;}\n        for(int u:t.child[v]){auto c=choice(best[v],u);if(c[1].first)up[u]+=c[0].first+c[1].first;}}\n\
    \    FullBinaryPruningPlan out{t.n-num,root,{}};std::vector<P> q{{root,-1}};\n\
    \    for(std::size_t i=0;i<q.size();++i){auto[v,prev]=q[i];out.kept.push_back(v);auto\
    \ c=choice(best[v],prev);\n        if(c[1].first){q.emplace_back(c[0].second,v);q.emplace_back(c[1].second,v);}}\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/FewestFullBinaryTreePrunings.hpp
  requiredBy:
  - tests/sequence_transport/batch2_19.cpp
  - tests/sequence_transport/official2_19.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FewestFullBinaryTreePrunings.hpp
layout: document
title: "\u6839\u3092\u9078\u3073\u5404\u9802\u70B9\u306E\u5B50\u306E\u500B\u6570\u3092\
  0\u304B2\u306B\u3059\u308B\u6728\u306E\u6700\u5C11\u9802\u70B9\u524A\u9664"
---

## 問題

無向木から頂点を取り除き、残る木の根を選び直す。全ての頂点の子が 0 または 2 個となるための最少削除と残す頂点を求める。

## API

`fewest_full_binary_tree_prunings(parent)` は `{removed, root, kept}`。入力の根は表現のためだけに使い、計画の根は全頂点から選ぶ。「全ての段が埋まる」制約ではなく、各頂点の子が 0 または 2。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

ある隣接方向を親に固定した頂点は、葉として 1 個だけ残すか、他の方向から最良の二枝を取るか。全方位 DP で各有向辺の最大保存数を計算する。上位 3 本を持てば、一つ除外した二枝も定数時間で選べる。全ての根を比較して同じ選択を復元する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FewestFullBinaryTreePrunings.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=fewest_full_binary_tree_prunings({-1,0,0,0});
    assert(p.removed==1 && p.kept.size()==3);
}
~~~
{% endraw %}
