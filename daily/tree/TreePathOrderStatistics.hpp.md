---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/tree/TreePathLift.hpp
    title: "\u9759\u7684\u306A\u68EE\u306E\u7956\u5148\u30FB\u7D4C\u8DEF\u96C6\u7D04\
      \u30C0\u30D6\u30EA\u30F3\u30B0"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_cuts_paths_cycles.cpp
    title: tests/daily_graph_cuts_paths_cycles.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-tree/yosupo-range-kth-smallest-tree-path.test.cpp
    title: verify/verify-yosupo-tree/yosupo-range-kth-smallest-tree-path.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/TreePathOrderStatistics.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreePathOrderStatistics.hpp
  bundledCode: "#line 2 \"daily/tree/TreePathOrderStatistics.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreePathOrderStatistics.hpp.html\n\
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
    #line 6 \"daily/tree/TreePathOrderStatistics.hpp\"\n#include <functional>\n#include\
    \ <limits>\n#line 13 \"daily/tree/TreePathOrderStatistics.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Key,class Less=std::less<Key>>\nclass TreePathOrderStatistics\
    \ {\n    using Size=std::size_t;\n    struct Unit { char operator()(char,char)\
    \ const { return 0; } };\n    using Lift=TreePathLift<char,Unit>;\n    struct\
    \ Node { Size left=0,right=0; int count=0; };\n    std::vector<Key> keys_;\n \
    \   [[no_unique_address]] Less less_;\n    Lift tree_;\n    std::vector<Node>\
    \ nodes_{{}};\n    std::vector<Size> version_;\n\n    Size rank(const Key& value)\
    \ const {\n        return static_cast<Size>(std::lower_bound(keys_.begin(),keys_.end(),value,less_)-keys_.begin());\n\
    \    }\n    static int checked(Size n) {\n        if (n>static_cast<Size>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"order-statistic forest size\");\n        return static_cast<int>(n);\n\
    \    }\n    static std::vector<typename Lift::Edge> lift_edges(std::span<const\
    \ std::pair<int,int>> edges) {\n        std::vector<typename Lift::Edge> out;\n\
    \        out.reserve(edges.size());\n        for (auto [u,v]:edges) out.push_back({u,v,0,0});\n\
    \        return out;\n    }\n    Size insert(Size root,Size l,Size r,Size at)\
    \ {\n        Node value=nodes_[root];\n        ++value.count;\n        if (r-l>1)\
    \ {\n            const Size mid=l+(r-l)/2;\n            if (at<mid) value.left=insert(value.left,l,mid,at);\n\
    \            else value.right=insert(value.right,mid,r,at);\n        }\n     \
    \   nodes_.push_back(value);\n        return nodes_.size()-1;\n    }\n    struct\
    \ Four { Size a,b,c,d; };\n    std::optional<Four> roots(int u,int v) const {\n\
    \        const int c=tree_.lca(u,v);\n        if (c<0) return std::nullopt;\n\
    \        const int p=tree_.ancestor(c,1);\n        return Four{version_[u],version_[v],version_[c],p<0\
    \ ? 0 : version_[p]};\n    }\n    int count(Four f) const {\n        return static_cast<int>((static_cast<long\
    \ long>(nodes_[f.a].count)-nodes_[f.c].count)+\n                             \
    \   (static_cast<long long>(nodes_[f.b].count)-nodes_[f.d].count));\n    }\n \
    \   Four child(Four f,bool right) const {\n        auto to=[&](Size p){ return\
    \ right ? nodes_[p].right : nodes_[p].left; };\n        return {to(f.a),to(f.b),to(f.c),to(f.d)};\n\
    \    }\n    int prefix(Four f,Size end) const {\n        Size l=0,r=keys_.size();\n\
    \        int ans=0;\n        while (l<end && end<r) {\n            const Size\
    \ mid=l+(r-l)/2;\n            if (end<=mid) { f=child(f,false); r=mid; }\n   \
    \         else { ans+=count(child(f,false)); f=child(f,true); l=mid; }\n     \
    \   }\n        return ans+(l<end ? count(f) : 0);\n    }\npublic:\n    TreePathOrderStatistics(const\
    \ std::vector<Key>& values,\n                            std::span<const std::pair<int,int>>\
    \ edges,Less less={})\n        :keys_(values),less_(std::move(less)),tree_(checked(values.size()),lift_edges(edges),0,Unit{}),\n\
    \         version_(values.size()) {\n        std::stable_sort(keys_.begin(),keys_.end(),less_);\n\
    \        keys_.erase(std::unique(keys_.begin(),keys_.end(),[&](const Key& a,const\
    \ Key& b){\n            return !less_(a,b) && !less_(b,a);\n        }),keys_.end());\n\
    \        std::vector<std::vector<int>> g(values.size());\n        for (auto [u,v]:edges)\
    \ { g[u].push_back(v); g[v].push_back(u); }\n        struct Job { int v,p; };\n\
    \        std::vector<Job> todo;\n        for (int v=0;v<static_cast<int>(values.size());++v)\
    \ if (tree_.root(v)==v) todo.push_back({v,-1});\n        for (Size i=0;i<todo.size();++i)\
    \ {\n            const auto [v,p]=todo[i];\n            version_[v]=insert(p<0\
    \ ? 0 : version_[p],0,keys_.size(),rank(values[v]));\n            for (int w:g[v])\
    \ if (w!=p) todo.push_back({w,v});\n        }\n    }\n    int count_less(int u,int\
    \ v,const Key& bound) const {\n        const auto f=roots(u,v);\n        return\
    \ f ? prefix(*f,rank(bound)) : 0;\n    }\n    int count_between(int u,int v,const\
    \ Key& low,const Key& high) const {\n        if (less_(high,low)) throw std::invalid_argument(\"\
    reversed key interval\");\n        const auto f=roots(u,v);\n        return f\
    \ ? prefix(*f,rank(high))-prefix(*f,rank(low)) : 0;\n    }\n    std::optional<Key>\
    \ kth(int u,int v,int k) const {\n        auto f=roots(u,v);\n        if (!f ||\
    \ k<0 || k>=count(*f)) return std::nullopt;\n        Size l=0,r=keys_.size();\n\
    \        while (r-l>1) {\n            const Size mid=l+(r-l)/2;\n            const\
    \ Four a=child(*f,false);\n            const int c=count(a);\n            if (k<c)\
    \ { *f=a; r=mid; }\n            else { k-=c; *f=child(*f,true); l=mid; }\n   \
    \     }\n        return keys_[l];\n    }\n};\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreePathOrderStatistics.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/TreePathOrderStatistics.hpp.html\n\
    #include \"TreePathLift.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <functional>\n#include <limits>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \ntemplate<class Key,class Less=std::less<Key>>\nclass TreePathOrderStatistics\
    \ {\n    using Size=std::size_t;\n    struct Unit { char operator()(char,char)\
    \ const { return 0; } };\n    using Lift=TreePathLift<char,Unit>;\n    struct\
    \ Node { Size left=0,right=0; int count=0; };\n    std::vector<Key> keys_;\n \
    \   [[no_unique_address]] Less less_;\n    Lift tree_;\n    std::vector<Node>\
    \ nodes_{{}};\n    std::vector<Size> version_;\n\n    Size rank(const Key& value)\
    \ const {\n        return static_cast<Size>(std::lower_bound(keys_.begin(),keys_.end(),value,less_)-keys_.begin());\n\
    \    }\n    static int checked(Size n) {\n        if (n>static_cast<Size>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"order-statistic forest size\");\n        return static_cast<int>(n);\n\
    \    }\n    static std::vector<typename Lift::Edge> lift_edges(std::span<const\
    \ std::pair<int,int>> edges) {\n        std::vector<typename Lift::Edge> out;\n\
    \        out.reserve(edges.size());\n        for (auto [u,v]:edges) out.push_back({u,v,0,0});\n\
    \        return out;\n    }\n    Size insert(Size root,Size l,Size r,Size at)\
    \ {\n        Node value=nodes_[root];\n        ++value.count;\n        if (r-l>1)\
    \ {\n            const Size mid=l+(r-l)/2;\n            if (at<mid) value.left=insert(value.left,l,mid,at);\n\
    \            else value.right=insert(value.right,mid,r,at);\n        }\n     \
    \   nodes_.push_back(value);\n        return nodes_.size()-1;\n    }\n    struct\
    \ Four { Size a,b,c,d; };\n    std::optional<Four> roots(int u,int v) const {\n\
    \        const int c=tree_.lca(u,v);\n        if (c<0) return std::nullopt;\n\
    \        const int p=tree_.ancestor(c,1);\n        return Four{version_[u],version_[v],version_[c],p<0\
    \ ? 0 : version_[p]};\n    }\n    int count(Four f) const {\n        return static_cast<int>((static_cast<long\
    \ long>(nodes_[f.a].count)-nodes_[f.c].count)+\n                             \
    \   (static_cast<long long>(nodes_[f.b].count)-nodes_[f.d].count));\n    }\n \
    \   Four child(Four f,bool right) const {\n        auto to=[&](Size p){ return\
    \ right ? nodes_[p].right : nodes_[p].left; };\n        return {to(f.a),to(f.b),to(f.c),to(f.d)};\n\
    \    }\n    int prefix(Four f,Size end) const {\n        Size l=0,r=keys_.size();\n\
    \        int ans=0;\n        while (l<end && end<r) {\n            const Size\
    \ mid=l+(r-l)/2;\n            if (end<=mid) { f=child(f,false); r=mid; }\n   \
    \         else { ans+=count(child(f,false)); f=child(f,true); l=mid; }\n     \
    \   }\n        return ans+(l<end ? count(f) : 0);\n    }\npublic:\n    TreePathOrderStatistics(const\
    \ std::vector<Key>& values,\n                            std::span<const std::pair<int,int>>\
    \ edges,Less less={})\n        :keys_(values),less_(std::move(less)),tree_(checked(values.size()),lift_edges(edges),0,Unit{}),\n\
    \         version_(values.size()) {\n        std::stable_sort(keys_.begin(),keys_.end(),less_);\n\
    \        keys_.erase(std::unique(keys_.begin(),keys_.end(),[&](const Key& a,const\
    \ Key& b){\n            return !less_(a,b) && !less_(b,a);\n        }),keys_.end());\n\
    \        std::vector<std::vector<int>> g(values.size());\n        for (auto [u,v]:edges)\
    \ { g[u].push_back(v); g[v].push_back(u); }\n        struct Job { int v,p; };\n\
    \        std::vector<Job> todo;\n        for (int v=0;v<static_cast<int>(values.size());++v)\
    \ if (tree_.root(v)==v) todo.push_back({v,-1});\n        for (Size i=0;i<todo.size();++i)\
    \ {\n            const auto [v,p]=todo[i];\n            version_[v]=insert(p<0\
    \ ? 0 : version_[p],0,keys_.size(),rank(values[v]));\n            for (int w:g[v])\
    \ if (w!=p) todo.push_back({w,v});\n        }\n    }\n    int count_less(int u,int\
    \ v,const Key& bound) const {\n        const auto f=roots(u,v);\n        return\
    \ f ? prefix(*f,rank(bound)) : 0;\n    }\n    int count_between(int u,int v,const\
    \ Key& low,const Key& high) const {\n        if (less_(high,low)) throw std::invalid_argument(\"\
    reversed key interval\");\n        const auto f=roots(u,v);\n        return f\
    \ ? prefix(*f,rank(high))-prefix(*f,rank(low)) : 0;\n    }\n    std::optional<Key>\
    \ kth(int u,int v,int k) const {\n        auto f=roots(u,v);\n        if (!f ||\
    \ k<0 || k>=count(*f)) return std::nullopt;\n        Size l=0,r=keys_.size();\n\
    \        while (r-l>1) {\n            const Size mid=l+(r-l)/2;\n            const\
    \ Four a=child(*f,false);\n            const int c=count(a);\n            if (k<c)\
    \ { *f=a; r=mid; }\n            else { k-=c; *f=child(*f,true); l=mid; }\n   \
    \     }\n        return keys_[l];\n    }\n};\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/tree/TreePathLift.hpp
  isVerificationFile: false
  path: daily/tree/TreePathOrderStatistics.hpp
  requiredBy:
  - tests/daily_graph_cuts_paths_cycles.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-tree/yosupo-range-kth-smallest-tree-path.test.cpp
documentation_of: daily/tree/TreePathOrderStatistics.hpp
layout: document
title: "\u6728\u30D1\u30B9\u4E0A\u306E\u5024\u306E\u9806\u4F4D\u3068\u9078\u629E"
---

頂点に値を持つ森と二頂点が与えられる。その間のパス上の値について、指定範囲の個数や小さい方から指定順位の値を求める。

頂点番号・順位は 0 始まり。重複する値は出現数分だけ数える。比較上同値の値を選んだときは、その同値類の代表値を返します。代表は元の値列全体で最初に現れたものなので、照会パスにその表現があるとは限りません。
両端を含めて数え、別の木の間では個数 $0$、選択結果なし。

## 問題例

家ごとに標高が付いた木状の道路網がある。二地点を結ぶ道に沿った標高の中央値と、しきい値未満の家の数を求める。

## API

`TreePathOrderStatistics(values, edges, less)` に頂点の値と無向森の辺を渡します。
  比較は const 呼び出し可能な狭義弱順序。頂点数は `INT_MAX` 以下。範囲外の頂点番号は `std::out_of_range`、自己ループ・平行辺・閉路のあるグラフは `std::invalid_argument`。
- `count_less(u,v,bound)`: 比較順で `bound` より前の値の個数。
- `count_between(u,v,low,high)`：比較順で半開区間 $[low,high)$ に入る個数。
  境界値は未登録でもよい。比較順の逆転は `std::invalid_argument`（頂点の連結判定より先に確認）。
- `kth(u,v,k)`：比較順で $0$ 始まりの $k$ 番目。$k<0$ やパスの頂点数以上なら `nullopt`。

## 計算量

有効な非空の森に対して構築時間・領域 $O(N\log N)$、各照会時間 $O(\log N)$。値のコピー・比較を定数時間とする。空の森を構築できるが、有効な頂点照会はない。根から各頂点までの頻度表を永続セグメント木に置き、四つの版の差でパスだけの頻度を得る。

頂点数 $1$ 以下では、構築と有効な各操作の時間・領域は定数。

```cpp
#include "daily/tree/TreePathOrderStatistics.hpp"
int main() {
    std::vector<int> a={4,1,2};
    std::vector<std::pair<int,int>> e={ {0,1},{0,2} };
    eez::daily::TreePathOrderStatistics t(a,e);
    return !(t.kth(1,2,1)==2 && t.count_between(1,2,2,5)==2);
}
```
