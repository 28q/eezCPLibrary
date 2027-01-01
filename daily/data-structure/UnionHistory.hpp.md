---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/FirstRoadPrefixForStationBand.hpp
    title: "\u8FBA\u306E\u9806\u6B21\u8FFD\u52A0\u3067\u756A\u53F7\u533A\u9593\u306E\
      \u5168\u9802\u70B9\u304C\u9023\u7D50\u3059\u308B\u6700\u65E9\u6642\u523B"
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_27.cpp
    title: tests/sequence_transport/batch2_27.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_27.cpp
    title: tests/sequence_transport/official2_27.cpp
  - icon: ':warning:'
    path: tests/union_history.cpp
    title: tests/union_history.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/UnionHistory.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/UnionHistory.hpp
  bundledCode: "#line 2 \"daily/data-structure/UnionHistory.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionHistory.hpp.html\n\
    \n#include <bit>\n#include <limits>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \n// Prefix 0 has no edges. Every attempted union consumes a prefix step.\nclass\
    \ UnionHistory {\n    int n_, attempts_;\n    std::vector<std::vector<int>> up;\n\
    \    std::vector<int> time, sizes, depth, root;\n\n    void check_vertex(int v)\
    \ const {\n        if (v < 0 || v >= n_) throw std::out_of_range(\"invalid vertex\"\
    );\n    }\n\npublic:\n    UnionHistory(int n, std::span<const std::pair<int,int>>\
    \ attempts)\n        : n_(n), attempts_(0) {\n        if (n < 0) throw std::invalid_argument(\"\
    negative vertex count\");\n        if (n > std::numeric_limits<int>::max()/2 ||\n\
    \            attempts.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"union history too large\");\n        attempts_\
    \ = int(attempts.size());\n        std::vector<int> parent(n,-1), node(n);\n \
    \       up.emplace_back(n,-1);\n        time.assign(n,0);\n        sizes.assign(n,1);\n\
    \        for (int v=0; v<n; ++v) node[v]=v;\n        auto leader = [&](int v)\
    \ {\n            int r=v;\n            while (parent[r]>=0) r=parent[r];\n   \
    \         while (v!=r) {\n                int p=parent[v]; parent[v]=r; v=p;\n\
    \            }\n            return r;\n        };\n        for (int i=0; i<attempts_;\
    \ ++i) {\n            auto [u,v]=attempts[i];\n            check_vertex(u); check_vertex(v);\n\
    \            int a=leader(u), b=leader(v);\n            if (a==b) continue;\n\
    \            if (parent[a]>parent[b]) std::swap(a,b);\n            const int created=int(time.size());\n\
    \            up[0][node[a]]=up[0][node[b]]=created;\n            up[0].push_back(-1);\n\
    \            time.push_back(i+1);\n            parent[a]+=parent[b];\n       \
    \     parent[b]=a;\n            node[a]=created;\n            sizes.push_back(-parent[a]);\n\
    \        }\n        const int nodes=int(time.size());\n        depth.resize(nodes);\n\
    \        root.resize(nodes);\n        for (int v=nodes; v-- > 0;) {\n        \
    \    int p=up[0][v];\n            root[v]=p<0 ? v : root[p];\n            depth[v]=p<0\
    \ ? 0 : depth[p]+1;\n        }\n        const int levels=std::bit_width(unsigned(nodes));\n\
    \        for (int k=1; k<levels; ++k) {\n            up.emplace_back(nodes,-1);\n\
    \            for (int v=0; v<nodes; ++v) {\n                int p=up[k-1][v];\n\
    \                if (p>=0) up[k][v]=up[k-1][p];\n            }\n        }\n  \
    \  }\n\n    // Opaque ID: two vertices are connected at the same prefix iff equal.\n\
    \    int component(int v, int prefix) const {\n        check_vertex(v);\n    \
    \    if (prefix<0 || prefix>attempts_) throw std::out_of_range(\"invalid prefix\"\
    );\n        for (int k=int(up.size()); k-- > 0;) {\n            int p=up[k][v];\n\
    \            if (p>=0 && time[p]<=prefix) v=p;\n        }\n        return v;\n\
    \    }\n    int component_size(int v, int prefix) const {\n        return sizes[component(v,prefix)];\n\
    \    }\n    std::optional<int> first_connected(int u, int v) const {\n       \
    \ check_vertex(u); check_vertex(v);\n        if (root[u]!=root[v]) return std::nullopt;\n\
    \        if (depth[u]<depth[v]) std::swap(u,v);\n        const unsigned delta=depth[u]-depth[v];\n\
    \        for (int k=int(up.size()); k-- > 0;)\n            if ((delta>>k)&1u)\
    \ u=up[k][u];\n        if (u==v) return time[u];\n        for (int k=int(up.size());\
    \ k-- > 0;)\n            if (up[k][u]!=up[k][v]) {\n                u=up[k][u];\n\
    \                v=up[k][v];\n            }\n        return time[up[0][u]];\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/UnionHistory.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/UnionHistory.hpp.html\n\
    \n#include <bit>\n#include <limits>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \n// Prefix 0 has no edges. Every attempted union consumes a prefix step.\nclass\
    \ UnionHistory {\n    int n_, attempts_;\n    std::vector<std::vector<int>> up;\n\
    \    std::vector<int> time, sizes, depth, root;\n\n    void check_vertex(int v)\
    \ const {\n        if (v < 0 || v >= n_) throw std::out_of_range(\"invalid vertex\"\
    );\n    }\n\npublic:\n    UnionHistory(int n, std::span<const std::pair<int,int>>\
    \ attempts)\n        : n_(n), attempts_(0) {\n        if (n < 0) throw std::invalid_argument(\"\
    negative vertex count\");\n        if (n > std::numeric_limits<int>::max()/2 ||\n\
    \            attempts.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"union history too large\");\n        attempts_\
    \ = int(attempts.size());\n        std::vector<int> parent(n,-1), node(n);\n \
    \       up.emplace_back(n,-1);\n        time.assign(n,0);\n        sizes.assign(n,1);\n\
    \        for (int v=0; v<n; ++v) node[v]=v;\n        auto leader = [&](int v)\
    \ {\n            int r=v;\n            while (parent[r]>=0) r=parent[r];\n   \
    \         while (v!=r) {\n                int p=parent[v]; parent[v]=r; v=p;\n\
    \            }\n            return r;\n        };\n        for (int i=0; i<attempts_;\
    \ ++i) {\n            auto [u,v]=attempts[i];\n            check_vertex(u); check_vertex(v);\n\
    \            int a=leader(u), b=leader(v);\n            if (a==b) continue;\n\
    \            if (parent[a]>parent[b]) std::swap(a,b);\n            const int created=int(time.size());\n\
    \            up[0][node[a]]=up[0][node[b]]=created;\n            up[0].push_back(-1);\n\
    \            time.push_back(i+1);\n            parent[a]+=parent[b];\n       \
    \     parent[b]=a;\n            node[a]=created;\n            sizes.push_back(-parent[a]);\n\
    \        }\n        const int nodes=int(time.size());\n        depth.resize(nodes);\n\
    \        root.resize(nodes);\n        for (int v=nodes; v-- > 0;) {\n        \
    \    int p=up[0][v];\n            root[v]=p<0 ? v : root[p];\n            depth[v]=p<0\
    \ ? 0 : depth[p]+1;\n        }\n        const int levels=std::bit_width(unsigned(nodes));\n\
    \        for (int k=1; k<levels; ++k) {\n            up.emplace_back(nodes,-1);\n\
    \            for (int v=0; v<nodes; ++v) {\n                int p=up[k-1][v];\n\
    \                if (p>=0) up[k][v]=up[k-1][p];\n            }\n        }\n  \
    \  }\n\n    // Opaque ID: two vertices are connected at the same prefix iff equal.\n\
    \    int component(int v, int prefix) const {\n        check_vertex(v);\n    \
    \    if (prefix<0 || prefix>attempts_) throw std::out_of_range(\"invalid prefix\"\
    );\n        for (int k=int(up.size()); k-- > 0;) {\n            int p=up[k][v];\n\
    \            if (p>=0 && time[p]<=prefix) v=p;\n        }\n        return v;\n\
    \    }\n    int component_size(int v, int prefix) const {\n        return sizes[component(v,prefix)];\n\
    \    }\n    std::optional<int> first_connected(int u, int v) const {\n       \
    \ check_vertex(u); check_vertex(v);\n        if (root[u]!=root[v]) return std::nullopt;\n\
    \        if (depth[u]<depth[v]) std::swap(u,v);\n        const unsigned delta=depth[u]-depth[v];\n\
    \        for (int k=int(up.size()); k-- > 0;)\n            if ((delta>>k)&1u)\
    \ u=up[k][u];\n        if (u==v) return time[u];\n        for (int k=int(up.size());\
    \ k-- > 0;)\n            if (up[k][u]!=up[k][v]) {\n                u=up[k][u];\n\
    \                v=up[k][v];\n            }\n        return time[up[0][u]];\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/UnionHistory.hpp
  requiredBy:
  - tests/union_history.cpp
  - tests/sequence_transport/batch2_27.cpp
  - tests/sequence_transport/official2_27.cpp
  - daily/algorithm/FirstRoadPrefixForStationBand.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/UnionHistory.hpp
layout: document
title: "\u8FBA\u3092\u8FFD\u52A0\u3057\u305F\u5C65\u6B74\u306E\u9023\u7D50\u6210\u5206\
  \u3092\u8ABF\u3079\u308B (UnionHistory)"
---

無向辺を追加する順序が分かっているときに、
各時点の連結成分や成分サイズ、2 頂点が初めてつながった時点を調べます。
問い合わせは任意の順序で出せます。例えば、時系列の辺の一覧から
指定日に頂点が属していた成分の大きさを求められます。

```cpp
#include "daily/data-structure/UnionHistory.hpp"

int main() {
    std::vector<std::pair<int, int>> edges;
    edges.emplace_back(0, 1);
    edges.emplace_back(0, 1); // 重複でも時点を 1 つ進める
    edges.emplace_back(1, 2);
    eez::daily::UnionHistory d(4, edges);
    if (d.component_size(0, 2) != 2 || d.first_connected(0, 2) != 3) return 1;
    return d.first_connected(0, 3).has_value();
}
```

## API

型名は `eez::daily::UnionHistory` です。頂点 ID は 0 始まりです。

- `UnionHistory(int n, std::span<const std::pair<int, int>> attempts)`:
  n 頂点と、入力順に辺を追加した履歴を渡します。自己ループや多重辺を許します。
- `int component(int v, int prefix) const`:
  先頭 prefix 本の辺を追加した時点で v を含む連結成分の ID。
  ID は同じ時点での成分比較に使い、元の頂点番号や代表頂点とはみなしません。
- `int component_size(int v, int prefix) const`:
  同じ時点での成分の頂点数。
- `std::optional<int> first_connected(int u, int v) const`:
  u, v が初めて同じ成分になった prefix。最後までつながらなければ `std::nullopt`。

prefix = 0 は辺がない状態です。重複や既に頂点同士がつながっている場合も、
辺を 1 本入力するたびに prefix が 1 増えます。
同じ頂点同士の `first_connected` は 0 です。
頂点 ID の範囲は $[0,N)$、prefix は $[0,M]$。不正な値は `std::out_of_range`。
頂点数が $0$ なら空の履歴だけが有効で、頂点照会はできません。
負の頂点数は `std::invalid_argument`。頂点数が `INT_MAX / 2` を超えるか、入力の辺数が `INT_MAX` を超える場合は `std::length_error`。
構築後の辺の追加・削除や履歴の分岐には対応していません。

## 仕組みと計算量

Union-Find で異なる成分を併合するたびに、両成分を子とする親を作り、
併合した時点と成分サイズを記録します。
頂点から見て希望時点までに作られた最も高い祖先が、その時点の成分です。
最後の状態で連結な 2 頂点について、最小共通祖先の作成時点が初めてつながった prefix になる。
どちらも祖先をダブリングして探します。

頂点数を $N$、辺追加の入力回数を $M$ とする。$N\ge2$ で構築は $O(M\alpha(N)+N\log N)$、領域は $O(N\log N)$。
有効な頂点照会は $O(\log N)$。$N=1$ では各追加試行・照会、初期化・領域が定数。C++20 で動作し、AVX2 は不要です。
