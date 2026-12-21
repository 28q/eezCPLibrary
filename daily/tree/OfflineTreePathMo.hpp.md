---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/tree/TreePathLift.hpp
    title: "\u9759\u7684\u306A\u68EE\u306E\u7956\u5148\u30FB\u7D4C\u8DEF\u96C6\u7D04\
      \u30C0\u30D6\u30EA\u30F3\u30B0"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_games_and_forests.cpp
    title: tests/daily_graph_games_and_forests.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-tree/yosupo-static-range-distinct-tree-mo.test.cpp
    title: verify/verify-yosupo-tree/yosupo-static-range-distinct-tree-mo.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/OfflineTreePathMo.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/OfflineTreePathMo.hpp
  bundledCode: "#line 2 \"daily/tree/OfflineTreePathMo.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/OfflineTreePathMo.hpp.html\n\
    #line 2 \"daily/tree/TreePathLift.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreePathLift.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Binary lifting with an independently labelled value\
    \ in each edge direction.\ntemplate<class T,class Op>\nclass TreePathLift {\n\
    public:\n    struct Edge { int a,b; T a_to_b,b_to_a; };\n\nprivate:\n    T one_;\n\
    \    Op op_;\n    std::vector<int> component_,depth_;\n    std::vector<std::vector<int>>\
    \ up_;\n    std::vector<std::vector<T>> asc_,desc_;\n\n    void check(int v) const\
    \ {\n        if (v<0 || std::size_t(v)>=depth_.size()) throw std::out_of_range(\"\
    tree lifting vertex\");\n    }\n\npublic:\n    TreePathLift(int n,std::span<const\
    \ Edge> edges,T one,Op op,std::span<const int> preferred_roots={})\n        :one_(std::move(one)),op_(std::move(op))\
    \ {\n        using Id=std::size_t;\n        if (n<0) throw std::invalid_argument(\"\
    negative forest size\");\n        const auto levels=std::max(1,int(std::bit_width(static_cast<unsigned>(n))));\n\
    \        component_.assign(n,-1); depth_.assign(n,0);\n        up_.assign(levels,std::vector<int>(n));\n\
    \        asc_.assign(levels,std::vector<T>(n,one_));\n        desc_.assign(levels,std::vector<T>(n,one_));\n\
    \        std::vector<std::vector<Id>> adj(n);\n        for (Id i=0;i<edges.size();++i)\
    \ {\n            int a=edges[i].a,b=edges[i].b;\n            check(a); check(b);\n\
    \            adj[a].push_back(i); adj[b].push_back(i);\n        }\n        std::vector<Id>\
    \ incoming(n,edges.size());\n        std::vector<int> queue;\n        const auto\
    \ visit=[&](int root) {\n            if (component_[root]!=-1) return;\n     \
    \       queue.clear(); queue.push_back(root);\n            component_[root]=up_[0][root]=root;\n\
    \            for (Id i=0;i<queue.size();++i) {\n                int u=queue[i];\n\
    \                for (Id j:adj[u]) {\n                    if (j==incoming[u])\
    \ continue;\n                    const auto& e=edges[j];\n                   \
    \ bool forward=e.a==u;\n                    int v=forward ? e.b:e.a;\n       \
    \             if (component_[v]!=-1) throw std::invalid_argument(\"tree lifting\
    \ input is not a forest\");\n                    component_[v]=root; up_[0][v]=u;\
    \ depth_[v]=depth_[u]+1;\n                    asc_[0][v]=forward ? e.b_to_a:e.a_to_b;\n\
    \                    desc_[0][v]=forward ? e.a_to_b:e.b_to_a;\n              \
    \      incoming[v]=j;\n                    queue.push_back(v);\n             \
    \   }\n            }\n        };\n        for (int root:preferred_roots) { check(root);\
    \ visit(root); }\n        for (int root=0;root<n;++root) visit(root);\n      \
    \  for (int k=1;k<levels;++k) for (int v=0;v<n;++v) {\n            int middle=up_[k-1][v];\n\
    \            up_[k][v]=up_[k-1][middle];\n            asc_[k][v]=op_(asc_[k-1][v],asc_[k-1][middle]);\n\
    \            desc_[k][v]=op_(desc_[k-1][middle],desc_[k-1][v]);\n        }\n \
    \   }\n\n    int depth(int v) const { check(v); return depth_[v]; }\n    int root(int\
    \ v) const { check(v); return component_[v]; }\n    int ancestor(int v,int k)\
    \ const {\n        check(v);\n        if (k<0) throw std::invalid_argument(\"\
    negative tree ancestor distance\");\n        if (k>depth_[v]) return -1;\n   \
    \     for (int i=0;k;++i,k>>=1) if (k&1) v=up_[i][v];\n        return v;\n   \
    \ }\n    int lca(int a,int b) const {\n        check(a); check(b);\n        if\
    \ (component_[a]!=component_[b]) return -1;\n        if (depth_[a]<depth_[b])\
    \ std::swap(a,b);\n        a=ancestor(a,depth_[a]-depth_[b]);\n        if (a==b)\
    \ return a;\n        for (int k=int(up_.size());k-->0;) if (up_[k][a]!=up_[k][b])\
    \ {\n            a=up_[k][a]; b=up_[k][b];\n        }\n        return up_[0][a];\n\
    \    }\n    int kth_on_path(int a,int b,int k) const {\n        if (k<0) throw\
    \ std::invalid_argument(\"negative path position\");\n        int w=lca(a,b);\n\
    \        if (w<0) return -1;\n        int x=depth_[a]-depth_[w],y=depth_[b]-depth_[w];\n\
    \        if (k>x+y) return -1;\n        return k<=x ? ancestor(a,k):ancestor(b,x+y-k);\n\
    \    }\n    std::optional<T> fold_up(int v,int k) const {\n        check(v);\n\
    \        if (k<0) throw std::invalid_argument(\"negative tree ancestor distance\"\
    );\n        if (k>depth_[v]) return std::nullopt;\n        T acc=one_;\n     \
    \   for (int i=0;k;++i,k>>=1) if (k&1) { acc=op_(acc,asc_[i][v]); v=up_[i][v];\
    \ }\n        return acc;\n    }\n    std::optional<T> fold(int a,int b) const\
    \ {\n        int w=lca(a,b);\n        if (w<0) return std::nullopt;\n        T\
    \ left=*fold_up(a,depth_[a]-depth_[w]),right=one_;\n        for (int i=0,k=depth_[b]-depth_[w];k;++i,k>>=1)\
    \ if (k&1) {\n            right=op_(desc_[i][b],right); b=up_[i][b];\n       \
    \ }\n        return op_(left,right);\n    }\n};\n\n} // namespace eez::daily\n\
    #line 5 \"daily/tree/OfflineTreePathMo.hpp\"\n#include <cmath>\n#line 10 \"daily/tree/OfflineTreePathMo.hpp\"\
    \n\nnamespace eez::daily {\n\n// answer(id,connected) sees exactly the vertex\
    \ set of the path, or the empty set.\n// add(v) and remove(v) act on an initially\
    \ empty set; the final set is empty.\ntemplate<class Add,class Remove,class Answer>\n\
    void run_offline_tree_path_mo(int n,std::span<const std::pair<int,int>> edges,\n\
    \                              std::span<const std::pair<int,int>> query,\n  \
    \                            Add add,Remove remove,Answer answer) {\n    using\
    \ Id=std::size_t;\n    auto one=[](char,char) { return char(0); };\n    using\
    \ Lift=TreePathLift<char,decltype(one)>;\n    std::vector<typename Lift::Edge>\
    \ lift;\n    lift.reserve(edges.size());\n    for (auto [u,v]:edges) lift.push_back({u,v,0,0});\n\
    \    const Lift tree(n,lift,0,one);\n    std::vector<std::vector<int>> g(n);\n\
    \    for (auto [u,v]:edges) { g[u].push_back(v); g[v].push_back(u); }\n    std::vector<Id>\
    \ enter(n),exit(n);\n    std::vector<int> euler;\n    struct Frame { int u,p;\
    \ Id i; };\n    std::vector<Frame> stack;\n    const auto push=[&](int u,int p)\
    \ {\n        enter[u]=euler.size(); euler.push_back(u); stack.push_back({u,p,0});\n\
    \    };\n    for (int s=0;s<n;++s) if (tree.root(s)==s) {\n        push(s,-1);\n\
    \        while (!stack.empty()) {\n            auto& frame=stack.back();\n   \
    \         const int u=frame.u;\n            if (frame.i==g[u].size()) { exit[u]=euler.size();\
    \ euler.push_back(u); stack.pop_back(); }\n            else {\n              \
    \  const int v=g[u][frame.i++];\n                if (v!=frame.p) push(v,u);\n\
    \            }\n        }\n    }\n    struct Interval { Id l,r,id; int extra;\
    \ };\n    std::vector<Interval> qs;\n    std::vector<Id> disconnected;\n    for\
    \ (Id i=0;i<query.size();++i) {\n        auto [u,v]=query[i];\n        const int\
    \ w=tree.lca(u,v);\n        if (w<0) { disconnected.push_back(i); continue; }\n\
    \        if (enter[u]>enter[v]) std::swap(u,v);\n        if (u==w) qs.push_back({enter[u],enter[v]+1,i,-1});\n\
    \        else qs.push_back({exit[u],enter[v]+1,i,w});\n    }\n    for (Id id:disconnected)\
    \ answer(id,false);\n    const Id block=std::max<Id>(1,static_cast<Id>(std::sqrt(static_cast<double>(euler.size()))));\n\
    \    std::sort(qs.begin(),qs.end(),[&](const auto& a,const auto& b){\n       \
    \ const Id x=a.l/block,y=b.l/block;\n        if (x!=y) return x<y;\n        return\
    \ x%2 ? a.r>b.r : a.r<b.r;\n    });\n    std::vector<bool> active(n);\n    auto\
    \ flip=[&](int v) {\n        if (active[v]) remove(v); else add(v);\n        active[v]=!active[v];\n\
    \    };\n    Id l=0,r=0;\n    for (auto [a,b,id,extra]:qs) {\n        while (l>a)\
    \ flip(euler[--l]);\n        while (r<b) flip(euler[r++]);\n        while (l<a)\
    \ flip(euler[l++]);\n        while (r>b) flip(euler[--r]);\n        if (extra!=-1)\
    \ flip(extra);\n        answer(id,true);\n        if (extra!=-1) flip(extra);\n\
    \    }\n    while (l<r) flip(euler[l++]);\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/OfflineTreePathMo.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/OfflineTreePathMo.hpp.html\n\
    #include \"TreePathLift.hpp\"\n#include <algorithm>\n#include <cmath>\n#include\
    \ <cstddef>\n#include <span>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\n// answer(id,connected) sees exactly the vertex set of the path,\
    \ or the empty set.\n// add(v) and remove(v) act on an initially empty set; the\
    \ final set is empty.\ntemplate<class Add,class Remove,class Answer>\nvoid run_offline_tree_path_mo(int\
    \ n,std::span<const std::pair<int,int>> edges,\n                             \
    \ std::span<const std::pair<int,int>> query,\n                              Add\
    \ add,Remove remove,Answer answer) {\n    using Id=std::size_t;\n    auto one=[](char,char)\
    \ { return char(0); };\n    using Lift=TreePathLift<char,decltype(one)>;\n   \
    \ std::vector<typename Lift::Edge> lift;\n    lift.reserve(edges.size());\n  \
    \  for (auto [u,v]:edges) lift.push_back({u,v,0,0});\n    const Lift tree(n,lift,0,one);\n\
    \    std::vector<std::vector<int>> g(n);\n    for (auto [u,v]:edges) { g[u].push_back(v);\
    \ g[v].push_back(u); }\n    std::vector<Id> enter(n),exit(n);\n    std::vector<int>\
    \ euler;\n    struct Frame { int u,p; Id i; };\n    std::vector<Frame> stack;\n\
    \    const auto push=[&](int u,int p) {\n        enter[u]=euler.size(); euler.push_back(u);\
    \ stack.push_back({u,p,0});\n    };\n    for (int s=0;s<n;++s) if (tree.root(s)==s)\
    \ {\n        push(s,-1);\n        while (!stack.empty()) {\n            auto&\
    \ frame=stack.back();\n            const int u=frame.u;\n            if (frame.i==g[u].size())\
    \ { exit[u]=euler.size(); euler.push_back(u); stack.pop_back(); }\n          \
    \  else {\n                const int v=g[u][frame.i++];\n                if (v!=frame.p)\
    \ push(v,u);\n            }\n        }\n    }\n    struct Interval { Id l,r,id;\
    \ int extra; };\n    std::vector<Interval> qs;\n    std::vector<Id> disconnected;\n\
    \    for (Id i=0;i<query.size();++i) {\n        auto [u,v]=query[i];\n       \
    \ const int w=tree.lca(u,v);\n        if (w<0) { disconnected.push_back(i); continue;\
    \ }\n        if (enter[u]>enter[v]) std::swap(u,v);\n        if (u==w) qs.push_back({enter[u],enter[v]+1,i,-1});\n\
    \        else qs.push_back({exit[u],enter[v]+1,i,w});\n    }\n    for (Id id:disconnected)\
    \ answer(id,false);\n    const Id block=std::max<Id>(1,static_cast<Id>(std::sqrt(static_cast<double>(euler.size()))));\n\
    \    std::sort(qs.begin(),qs.end(),[&](const auto& a,const auto& b){\n       \
    \ const Id x=a.l/block,y=b.l/block;\n        if (x!=y) return x<y;\n        return\
    \ x%2 ? a.r>b.r : a.r<b.r;\n    });\n    std::vector<bool> active(n);\n    auto\
    \ flip=[&](int v) {\n        if (active[v]) remove(v); else add(v);\n        active[v]=!active[v];\n\
    \    };\n    Id l=0,r=0;\n    for (auto [a,b,id,extra]:qs) {\n        while (l>a)\
    \ flip(euler[--l]);\n        while (r<b) flip(euler[r++]);\n        while (l<a)\
    \ flip(euler[l++]);\n        while (r>b) flip(euler[--r]);\n        if (extra!=-1)\
    \ flip(extra);\n        answer(id,true);\n        if (extra!=-1) flip(extra);\n\
    \    }\n    while (l<r) flip(euler[l++]);\n}\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/tree/TreePathLift.hpp
  isVerificationFile: false
  path: daily/tree/OfflineTreePathMo.hpp
  requiredBy:
  - tests/daily_graph_games_and_forests.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-tree/yosupo-static-range-distinct-tree-mo.test.cpp
documentation_of: daily/tree/OfflineTreePathMo.hpp
layout: document
title: "\u6728\u306E\u30D1\u30B9\u96C6\u5408\u306B\u5BFE\u3059\u308B\u4E00\u62EC\u7167\
  \u4F1A\uFF08Mo \u6CD5\uFF09"
---

無向の森と頂点対の質問列に対し、二頂点を結ぶパスの頂点集合を一括処理し、色の種類数などの集計を求める。

パス上の出現順を使わない集合の集計向け。各頂点は高々一度だけ入る。異なる木の間の照会は空集合として通知し、同じ頂点同士の照会ではその頂点一つを含みます。
入力順に答えを得るには照会番号に保存します。

## 問題例

木に色が付いている。二地点の道に何種類の色が現れるか、または各色の出現回数から得られる得点を一括で求める。

## API

`run_offline_tree_path_mo(n, edges, query, add, remove, answer)`。外部の集計状態を事前に空にし、`add(v)` と `remove(v)` で更新します。
`answer(id, connected)` の `id` は $0$ 始まりの入力番号。連結ならパスの頂点集合、非連結なら空集合を渡した状態で呼ぶ。非連結照会の回答は入力順で、連結照会に先立つ。連結照会の順序は入力順とは限らない。
`answer` で集計状態を変更しない。正常終了時は空集合に戻るが、コールバックから例外が出た場合の復元は保証しない。
入力は自己ループや平行辺のない無向森。範囲外の頂点・閉路は例外で、照会のすべての端点は最初のコールバックより前に検査する。

## 計算量

頂点数 $N$、照会数 $Q$、うち同じ連結成分内の照会数 $C$ とする。照会が空でも $O(N\log N)$ の前処理を行う。$N\le1$ の前処理は定数。
領域は $O(N\log N+Q)$。前処理の後は、全照会の検査 $O(Q)$、同一成分内の LCA とソート $O(C\log(N+C))$。
$C=0$ なら頂点の追加・削除はない。$C>0$ なら追加・削除の回数は $O(N\min(C,\sqrt N)+C\sqrt N)$。コールバック自体の費用は別。各頂点が入・出の二回現れる列で Mo 法を使い、必要な最小共通祖先を一時的に追加する。

```cpp
#include "daily/tree/OfflineTreePathMo.hpp"
int main() {
    std::vector<std::pair<int,int>> e={ {0,1},{0,2} },q={ {1,2},{1,1} };
    int size=0;
    std::vector<int> answers(2);
    eez::daily::run_offline_tree_path_mo(3,e,q,[&](int){++size;},[&](int){--size;},
        [&](std::size_t i,bool connected){answers[i]=connected ? size : 0;});
    return !(size==0 && answers==std::vector<int>{3,1});
}
```
