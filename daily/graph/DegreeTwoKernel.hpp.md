---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_degree_two_kernel.cpp
    title: tests/daily_degree_two_kernel.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/DegreeTwoKernel.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DegreeTwoKernel.hpp
  bundledCode: "#line 2 \"daily/graph/DegreeTwoKernel.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DegreeTwoKernel.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct KernelChainLocation\
    \ { std::size_t chain,offset; };\nstruct DegreeTwoChain {\n    int from,to; //\
    \ kernel vertex IDs\n    std::vector<int> vertices; // original vertices in traversal\
    \ order\n    std::vector<std::size_t> edges; // original edge IDs in the same\
    \ order\n};\nstruct DegreeTwoKernel {\n    std::vector<int> kernel_to_original,original_to_kernel;\n\
    \    std::vector<DegreeTwoChain> chains;\n    std::vector<std::optional<KernelChainLocation>>\
    \ suppressed_vertex;\n    std::vector<KernelChainLocation> edge_location;\n};\n\
    \n// Suppress every nonprotected degree-two vertex; loops contribute two to degree.\n\
    inline DegreeTwoKernel degree_two_kernel(int n,std::span<const std::pair<int,int>>\
    \ edges,\n                                         std::span<const int> protected_vertices\
    \ = {}) {\n    using Id = std::size_t;\n    if (n < 0) throw std::invalid_argument(\"\
    negative degree-two kernel size\");\n    auto check = [&](int v) {\n        if\
    \ (v < 0 || v >= n) throw std::out_of_range(\"degree-two kernel vertex\");\n \
    \   };\n    std::vector<std::vector<Id>> graph(n);\n    for (Id e = 0; e < edges.size();\
    \ ++e) {\n        const auto [u,v] = edges[e];\n        check(u); check(v);\n\
    \        graph[u].push_back(e); graph[v].push_back(e);\n    }\n    std::vector<bool>\
    \ protect(n),used(edges.size());\n    for (int v : protected_vertices) { check(v);\
    \ protect[v] = true; }\n    DegreeTwoKernel result;\n    result.original_to_kernel.assign(n,-1);\n\
    \    result.suppressed_vertex.resize(n);\n    result.edge_location.resize(edges.size());\n\
    \    auto keep = [&](int v) {\n        result.original_to_kernel[v] = static_cast<int>(result.kernel_to_original.size());\n\
    \        result.kernel_to_original.push_back(v);\n    };\n    for (int v = 0;\
    \ v < n; ++v)\n        if (graph[v].size() != 2 || protect[v]) keep(v);\n    auto\
    \ walk = [&](int start,Id e) {\n        const Id id = result.chains.size();\n\
    \        DegreeTwoChain chain{result.original_to_kernel[start],-1,{start},{}};\n\
    \        int v = start;\n        for (;;) {\n            used[e] = true;\n   \
    \         result.edge_location[e] = {id,chain.edges.size()};\n            chain.edges.push_back(e);\n\
    \            const auto [a,b] = edges[e];\n            v = v == a ? b : a;\n \
    \           chain.vertices.push_back(v);\n            if (result.original_to_kernel[v]\
    \ >= 0) {\n                chain.to = result.original_to_kernel[v];\n        \
    \        break;\n            }\n            result.suppressed_vertex[v] = KernelChainLocation{id,chain.vertices.size()-1};\n\
    \            e = graph[v][graph[v][0] == e];\n        }\n        result.chains.push_back(std::move(chain));\n\
    \    };\n    for (int u : result.kernel_to_original)\n        for (Id e : graph[u])\
    \ if (!used[e]) walk(u,e);\n    // A component made exclusively of unprotected\
    \ degree-two vertices is\n    // a cycle. Keep its smallest original vertex and\
    \ emit one closed chain.\n    for (int v = 0; v < n; ++v) if (result.original_to_kernel[v]\
    \ < 0 && !used[graph[v][0]]) {\n        keep(v);\n        walk(v,graph[v][0]);\n\
    \    }\n    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DegreeTwoKernel.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/DegreeTwoKernel.hpp.html\n#include\
    \ <cstddef>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct KernelChainLocation\
    \ { std::size_t chain,offset; };\nstruct DegreeTwoChain {\n    int from,to; //\
    \ kernel vertex IDs\n    std::vector<int> vertices; // original vertices in traversal\
    \ order\n    std::vector<std::size_t> edges; // original edge IDs in the same\
    \ order\n};\nstruct DegreeTwoKernel {\n    std::vector<int> kernel_to_original,original_to_kernel;\n\
    \    std::vector<DegreeTwoChain> chains;\n    std::vector<std::optional<KernelChainLocation>>\
    \ suppressed_vertex;\n    std::vector<KernelChainLocation> edge_location;\n};\n\
    \n// Suppress every nonprotected degree-two vertex; loops contribute two to degree.\n\
    inline DegreeTwoKernel degree_two_kernel(int n,std::span<const std::pair<int,int>>\
    \ edges,\n                                         std::span<const int> protected_vertices\
    \ = {}) {\n    using Id = std::size_t;\n    if (n < 0) throw std::invalid_argument(\"\
    negative degree-two kernel size\");\n    auto check = [&](int v) {\n        if\
    \ (v < 0 || v >= n) throw std::out_of_range(\"degree-two kernel vertex\");\n \
    \   };\n    std::vector<std::vector<Id>> graph(n);\n    for (Id e = 0; e < edges.size();\
    \ ++e) {\n        const auto [u,v] = edges[e];\n        check(u); check(v);\n\
    \        graph[u].push_back(e); graph[v].push_back(e);\n    }\n    std::vector<bool>\
    \ protect(n),used(edges.size());\n    for (int v : protected_vertices) { check(v);\
    \ protect[v] = true; }\n    DegreeTwoKernel result;\n    result.original_to_kernel.assign(n,-1);\n\
    \    result.suppressed_vertex.resize(n);\n    result.edge_location.resize(edges.size());\n\
    \    auto keep = [&](int v) {\n        result.original_to_kernel[v] = static_cast<int>(result.kernel_to_original.size());\n\
    \        result.kernel_to_original.push_back(v);\n    };\n    for (int v = 0;\
    \ v < n; ++v)\n        if (graph[v].size() != 2 || protect[v]) keep(v);\n    auto\
    \ walk = [&](int start,Id e) {\n        const Id id = result.chains.size();\n\
    \        DegreeTwoChain chain{result.original_to_kernel[start],-1,{start},{}};\n\
    \        int v = start;\n        for (;;) {\n            used[e] = true;\n   \
    \         result.edge_location[e] = {id,chain.edges.size()};\n            chain.edges.push_back(e);\n\
    \            const auto [a,b] = edges[e];\n            v = v == a ? b : a;\n \
    \           chain.vertices.push_back(v);\n            if (result.original_to_kernel[v]\
    \ >= 0) {\n                chain.to = result.original_to_kernel[v];\n        \
    \        break;\n            }\n            result.suppressed_vertex[v] = KernelChainLocation{id,chain.vertices.size()-1};\n\
    \            e = graph[v][graph[v][0] == e];\n        }\n        result.chains.push_back(std::move(chain));\n\
    \    };\n    for (int u : result.kernel_to_original)\n        for (Id e : graph[u])\
    \ if (!used[e]) walk(u,e);\n    // A component made exclusively of unprotected\
    \ degree-two vertices is\n    // a cycle. Keep its smallest original vertex and\
    \ emit one closed chain.\n    for (int v = 0; v < n; ++v) if (result.original_to_kernel[v]\
    \ < 0 && !used[graph[v][0]]) {\n        keep(v);\n        walk(v,graph[v][0]);\n\
    \    }\n    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/DegreeTwoKernel.hpp
  requiredBy:
  - tests/daily_degree_two_kernel.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/DegreeTwoKernel.hpp
layout: document
title: "\u7121\u5411\u30B0\u30E9\u30D5\u306E\u6B21\u6570 2 \u306E\u9396\u5727\u7E2E\
  \ (DegreeTwoKernel)"
---

無向グラフと、残すことが指定された頂点が与えられる。残す指定のない次数 2 の頂点を通る最大の鎖を一本の辺に縮め、元の頂点・辺への対応を求める。

## 問題例

分岐点と一部の観測点だけを残して道路網を小さくする。圧縮辺について、元の道路をたどる順序や観測点の間にあった頂点を取り出せる。

## API

- `degree_two_kernel(n,edges,protected_vertices={})`: 無向多重グラフを圧縮する。自己ループは次数に 2 を加える。保護された頂点、次数 2 でない頂点は必ず残す。保護頂点の重複指定は可。負の頂点数は `std::invalid_argument`、辺端点・保護頂点が範囲外なら `std::out_of_range`。
- `kernel_to_original` と `original_to_kernel` は頂点番号の対応。圧縮された頂点は後者では -1、`suppressed_vertex` の `{chain,offset}` で鎖番号と `chains[chain].vertices` における $0$ 始まりの位置が得られる。残った頂点の `suppressed_vertex` は `nullopt`。
- `chains` は圧縮辺。`from,to` は圧縮後の頂点番号、`vertices,edges` は走査順の元頂点・辺 ID。`edge_location` は各元辺の鎖番号と `chains[chain].edges` 内の $0$ 始まりの位置。元辺は必ずどれかの鎖に一度だけ現れ、閉じた鎖では両端の元頂点が同じ。
- 全頂点が保護されていない次数 2 の連結成分では、最小番号の頂点を残して圧縮辺を一つの自己ループにする。重みの合成は利用側で行う。

## 計算量

時間 $O(N+M+P)$、領域 $O(N+M)$。
$N$ は頂点数、$M$ は辺数、$P$ は保護指定の個数。 C++20、AVX2 不要です。

残す頂点から未使用の辺を出発し、次の残す頂点まで次数 2 の鎖をたどる。残す頂点を含まない連結成分は閉路なので、代表頂点を一つ残す。

```cpp
#include "daily/graph/DegreeTwoKernel.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<std::pair<int,int>> edges{ {0,1}, {1,2}, {2,3} };
        const auto k = degree_two_kernel(4,edges);
        assert(k.chains.size() == 1 && k.chains[0].edges.size() == 3);
        assert(k.suppressed_vertex[2]->offset == 2);
}
```
