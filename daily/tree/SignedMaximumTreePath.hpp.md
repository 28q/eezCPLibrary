---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/detail/WideGraphSum.hpp
    title: "\u30B0\u30E9\u30D5\u91CD\u307F\u306E\u62E1\u5F35\u548C\u306E\u5185\u90E8\
      \u88DC\u52A9"
  - icon: ':heavy_check_mark:'
    path: daily/tree/TreeDiameter.hpp
    title: "\u6728\u306E\u76F4\u5F84\u30FB\u5404\u9802\u70B9\u306E\u6700\u9060\u8DDD\
      \u96E2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_constrained_spanning.cpp
    title: tests/daily_graph_constrained_spanning.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/SignedMaximumTreePath.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/SignedMaximumTreePath.hpp
  bundledCode: "#line 2 \"daily/tree/SignedMaximumTreePath.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/SignedMaximumTreePath.hpp.html\n\
    #line 2 \"daily/tree/TreeDiameter.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreeDiameter.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct TreeLengthEdge { int u, v; std::int64_t length = 1; };\nstruct TreeDiameter\
    \ {\n    std::int64_t length = 0, radius = 0;\n    std::vector<int> path, centers;\n\
    \    std::vector<std::int64_t> eccentricity;\n};\n\n// Nonnegative lengths. A\
    \ zero-edge path is allowed; centers are vertices.\ninline TreeDiameter tree_diameter(int\
    \ n, std::span<const TreeLengthEdge> edges) {\n    if (n < 0 || edges.size() !=\
    \ (n ? std::size_t(n - 1) : 0))\n        throw std::invalid_argument(\"expected\
    \ a tree\");\n    if (!n) return {};\n    std::vector<std::vector<std::pair<int,\
    \ std::int64_t>>> adj(n);\n    for (auto [u, v, w] : edges) {\n        if (u <\
    \ 0 || u >= n || v < 0 || v >= n) throw std::out_of_range(\"tree endpoint\");\n\
    \        if (w < 0) throw std::invalid_argument(\"negative tree length\");\n \
    \       adj[u].push_back({v, w}); adj[v].push_back({u, w});\n    }\n    std::vector<int>\
    \ parent(n), order;\n    auto sweep = [&](int s, std::vector<std::int64_t>& d)\
    \ {\n        std::fill(parent.begin(), parent.end(), -2);\n        parent[s] =\
    \ -1; d[s] = 0; order.assign(1, s);\n        int far = s;\n        for (std::size_t\
    \ i = 0; i < order.size(); ++i) {\n            int u = order[i];\n           \
    \ if (d[u] > d[far]) far = u;\n            for (auto [v, w] : adj[u]) if (parent[v]\
    \ == -2) {\n                if (d[u] > std::numeric_limits<std::int64_t>::max()\
    \ - w)\n                    throw std::overflow_error(\"tree distance exceeds\
    \ int64\");\n                parent[v] = u; d[v] = d[u] + w; order.push_back(v);\n\
    \            }\n        }\n        if (int(order.size()) != n) throw std::invalid_argument(\"\
    tree disconnected\");\n        return far;\n    };\n    TreeDiameter ans;\n  \
    \  auto& da = ans.eccentricity;\n    da.resize(n);\n    int a = sweep(0, da),\
    \ b = sweep(a, da);\n    ans.length = da[b];\n    for (int u = b; u != -1; u =\
    \ parent[u]) ans.path.push_back(u);\n    std::reverse(ans.path.begin(), ans.path.end());\n\
    \    std::vector<std::int64_t> db(n);\n    sweep(b, db);\n    for (int u = 0;\
    \ u < n; ++u) da[u] = std::max(da[u], db[u]);\n    ans.radius = *std::min_element(da.begin(),\
    \ da.end());\n    for (int u = 0; u < n; ++u) if (da[u] == ans.radius) ans.centers.push_back(u);\n\
    \    return ans;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/graph/detail/WideGraphSum.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/detail/WideGraphSum.hpp.html\n\
    #include <bit>\n#include <compare>\n#line 8 \"daily/graph/detail/WideGraphSum.hpp\"\
    \n\nnamespace eez::daily::wide_graph_detail {\n// Enough for sums of at most int-sized\
    \ many int64 integers.\nstruct WideSum {\n    std::int64_t hi;\n    std::uint64_t\
    \ lo;\n    explicit WideSum(std::int64_t value=0):hi(value<0 ? -1 : 0),lo(static_cast<std::uint64_t>(value))\
    \ {}\n    friend WideSum operator+(WideSum a,WideSum b) {\n        const auto\
    \ sum=a.lo+b.lo;\n        a.hi+=b.hi+static_cast<std::int64_t>(sum<a.lo);\n  \
    \      a.lo=sum;\n        return a;\n    }\n    friend auto operator<=>(WideSum,WideSum)=default;\n\
    \    std::int64_t narrow() const {\n        constexpr auto sign=std::uint64_t{1}<<63;\n\
    \        if ((hi==0 && lo<sign) || (hi==-1 && lo>=sign)) return std::bit_cast<std::int64_t>(lo);\n\
    \        throw std::overflow_error(\"graph sum outside signed64\");\n    }\n};\n\
    }  // namespace eez::daily::wide_graph_detail\n#line 6 \"daily/tree/SignedMaximumTreePath.hpp\"\
    \n#include <cstddef>\n#line 9 \"daily/tree/SignedMaximumTreePath.hpp\"\n#include\
    \ <optional>\n#line 13 \"daily/tree/SignedMaximumTreePath.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct SignedTreePath { std::int64_t weight; std::vector<int> vertices; std::vector<std::size_t>\
    \ edges; };\n\ninline std::optional<SignedTreePath> maximum_signed_tree_path(std::span<const\
    \ std::int64_t> vertex_weight,\n                                             \
    \                std::span<const TreeLengthEdge> edges) {\n    using Id=std::size_t;\n\
    \    using wide_graph_detail::WideSum;\n    if (vertex_weight.size()>static_cast<Id>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"signed tree path vertices\");\n    const int\
    \ n=static_cast<int>(vertex_weight.size());\n    std::vector<std::vector<Id>>\
    \ adj(n);\n    for (Id i=0;i<edges.size();++i) {\n        const auto [u,v,w]=edges[i];\
    \ (void)w;\n        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"\
    signed tree endpoint\");\n        adj[u].push_back(i); adj[v].push_back(i);\n\
    \    }\n    if (!n) return std::nullopt;\n    const Id nil=edges.size();\n   \
    \ std::vector<Id> incoming(n,nil);\n    std::vector<int> parent(n,-2),order;\n\
    \    auto other=[&](Id e,int u) { return edges[e].u==u ? edges[e].v : edges[e].u;\
    \ };\n    for (int r=0;r<n;++r) if (parent[r]==-2) {\n        Id start=order.size();\
    \ parent[r]=-1; order.push_back(r);\n        for (Id i=start;i<order.size();++i)\
    \ {\n            const int u=order[i];\n            for (Id e:adj[u]) if (e!=incoming[u])\
    \ {\n                int v=other(e,u);\n                if (parent[v]!=-2) throw\
    \ std::invalid_argument(\"maximum path requires forest\");\n                parent[v]=u;\
    \ incoming[v]=e; order.push_back(v);\n            }\n        }\n    }\n    std::vector<WideSum>\
    \ downward(n);\n    std::vector<Id> first(n,nil);\n    WideSum best;\n    int\
    \ middle=-1; Id left=nil,right=nil;\n    for (Id i=order.size();i-->0;) {\n  \
    \      const int u=order[i];\n        Id a=nil,b=nil;\n        WideSum wa,wb;\n\
    \        for (Id e:adj[u]) if (e!=incoming[u]) {\n            const int v=other(e,u);\n\
    \            const auto value=WideSum(edges[e].length)+downward[v];\n        \
    \    if (value>wa) { wb=wa;b=a;wa=value;a=e; }\n            else if (value>wb)\
    \ { wb=value;b=e; }\n        }\n        downward[u]=WideSum(vertex_weight[u])+wa;\n\
    \        first[u]=a;\n        const auto candidate=downward[u]+wb;\n        if\
    \ (middle==-1 || candidate>best) { best=candidate;middle=u;left=a;right=b; }\n\
    \    }\n    auto append=[&](SignedTreePath& result,Id edge) {\n        for (int\
    \ v=middle;edge!=nil;edge=first[v]) {\n            result.edges.push_back(edge);\
    \ v=other(edge,v); result.vertices.push_back(v);\n        }\n    };\n    SignedTreePath\
    \ out{best.narrow(),{},{}};\n    append(out,left);\n    std::reverse(out.vertices.begin(),out.vertices.end());\
    \ std::reverse(out.edges.begin(),out.edges.end());\n    out.vertices.push_back(middle);\
    \ append(out,right);\n    return out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/SignedMaximumTreePath.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/SignedMaximumTreePath.hpp.html\n\
    #include \"TreeDiameter.hpp\"\n#include \"../graph/detail/WideGraphSum.hpp\"\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct SignedTreePath { std::int64_t weight; std::vector<int>\
    \ vertices; std::vector<std::size_t> edges; };\n\ninline std::optional<SignedTreePath>\
    \ maximum_signed_tree_path(std::span<const std::int64_t> vertex_weight,\n    \
    \                                                         std::span<const TreeLengthEdge>\
    \ edges) {\n    using Id=std::size_t;\n    using wide_graph_detail::WideSum;\n\
    \    if (vertex_weight.size()>static_cast<Id>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"signed tree path vertices\");\n    const int\
    \ n=static_cast<int>(vertex_weight.size());\n    std::vector<std::vector<Id>>\
    \ adj(n);\n    for (Id i=0;i<edges.size();++i) {\n        const auto [u,v,w]=edges[i];\
    \ (void)w;\n        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"\
    signed tree endpoint\");\n        adj[u].push_back(i); adj[v].push_back(i);\n\
    \    }\n    if (!n) return std::nullopt;\n    const Id nil=edges.size();\n   \
    \ std::vector<Id> incoming(n,nil);\n    std::vector<int> parent(n,-2),order;\n\
    \    auto other=[&](Id e,int u) { return edges[e].u==u ? edges[e].v : edges[e].u;\
    \ };\n    for (int r=0;r<n;++r) if (parent[r]==-2) {\n        Id start=order.size();\
    \ parent[r]=-1; order.push_back(r);\n        for (Id i=start;i<order.size();++i)\
    \ {\n            const int u=order[i];\n            for (Id e:adj[u]) if (e!=incoming[u])\
    \ {\n                int v=other(e,u);\n                if (parent[v]!=-2) throw\
    \ std::invalid_argument(\"maximum path requires forest\");\n                parent[v]=u;\
    \ incoming[v]=e; order.push_back(v);\n            }\n        }\n    }\n    std::vector<WideSum>\
    \ downward(n);\n    std::vector<Id> first(n,nil);\n    WideSum best;\n    int\
    \ middle=-1; Id left=nil,right=nil;\n    for (Id i=order.size();i-->0;) {\n  \
    \      const int u=order[i];\n        Id a=nil,b=nil;\n        WideSum wa,wb;\n\
    \        for (Id e:adj[u]) if (e!=incoming[u]) {\n            const int v=other(e,u);\n\
    \            const auto value=WideSum(edges[e].length)+downward[v];\n        \
    \    if (value>wa) { wb=wa;b=a;wa=value;a=e; }\n            else if (value>wb)\
    \ { wb=value;b=e; }\n        }\n        downward[u]=WideSum(vertex_weight[u])+wa;\n\
    \        first[u]=a;\n        const auto candidate=downward[u]+wb;\n        if\
    \ (middle==-1 || candidate>best) { best=candidate;middle=u;left=a;right=b; }\n\
    \    }\n    auto append=[&](SignedTreePath& result,Id edge) {\n        for (int\
    \ v=middle;edge!=nil;edge=first[v]) {\n            result.edges.push_back(edge);\
    \ v=other(edge,v); result.vertices.push_back(v);\n        }\n    };\n    SignedTreePath\
    \ out{best.narrow(),{},{}};\n    append(out,left);\n    std::reverse(out.vertices.begin(),out.vertices.end());\
    \ std::reverse(out.edges.begin(),out.edges.end());\n    out.vertices.push_back(middle);\
    \ append(out,right);\n    return out;\n}\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/tree/TreeDiameter.hpp
  - daily/graph/detail/WideGraphSum.hpp
  isVerificationFile: false
  path: daily/tree/SignedMaximumTreePath.hpp
  requiredBy:
  - tests/daily_graph_constrained_spanning.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/SignedMaximumTreePath.hpp
layout: document
title: "\u7B26\u53F7\u4ED8\u304D\u68EE\u306E\u6700\u5927\u91CD\u307F\u30D1\u30B9 (SignedMaximumTreePath)"
---

頂点と辺に符号付き重みを持つ無向森に対し、重みの和が最大となる空でない単純パスを求める。

## 問題例

負の報酬や通行料のあるネットワークで、途中で戻らずに獲得できる最大利益を求める。

各頂点から子へ伸びる枝の上位2本を木 DP で求め、経路を復元する。

## API

`maximum_signed_tree_path(vertex_weight, edges)`: 頂点重み列と `TreeLengthEdge{u,v,length}` を受け取ります。
重み・長さともに負数を許します。頂点一つだけのパスも候補です。
`SignedTreePath{weight, vertices, edges}` は最大重みと、パスをたどる順の頂点列・辺番号列を返します。
辺番号は入力順についた $0$ 始まりの番号で、出力は番号順ではありません。同点なら一つを返す。端点番号順や辺数でのタイブレークは保証しない。
空の森は `nullopt`（辺が渡されれば端点を検査する）。範囲外の端点は `std::out_of_range`、自己ループ・平行辺・閉路は `std::invalid_argument`。部分経路の和は拡張精度で比較するので、非最適な経路の重みが `int64_t` に収まらなくてもよい。求めた最大値が `int64_t` に収まらないと `std::overflow_error`。
頂点一つだけのパスでは辺番号列が空。全頂点が負でも、空経路の重み $0$ を候補に足さない。

## 計算量

時間・領域ともに $O(N)$。
頂点数を $N$ とします。C++20、AVX2 不要です。

```cpp
#include "daily/tree/SignedMaximumTreePath.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<std::int64_t> weights{3, -1, 5};
    const std::vector<TreeLengthEdge> edges{ {0, 1, 7}, {1, 2, -9} };
    assert(maximum_signed_tree_path(weights, edges)->weight == 9);
}
```
