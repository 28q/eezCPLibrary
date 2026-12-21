---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_toolbox.cpp
    title: tests/daily_graph_toolbox.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/PruferCode.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/PruferCode.hpp
  bundledCode: "#line 2 \"daily/tree/PruferCode.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/PruferCode.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <limits>\n#include <queue>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Vertices are 0 .. n-1. Trees with fewer than two\
    \ vertices have no code here.\ninline std::vector<int> encode_prufer(int n,std::span<const\
    \ std::pair<int,int>> edges) {\n    if (n<2 || edges.size()!=std::size_t(n-1))\
    \ throw std::invalid_argument(\"invalid Prufer tree size\");\n    std::vector<std::vector<int>>\
    \ adj(n);\n    std::vector<int> degree(n);\n    for (auto [u,v]:edges) {\n   \
    \     if (u<0 || u>=n || v<0 || v>=n || u==v) throw std::invalid_argument(\"invalid\
    \ Prufer tree edge\");\n        adj[u].push_back(v); adj[v].push_back(u);\n  \
    \      ++degree[u]; ++degree[v];\n    }\n    std::priority_queue<int,std::vector<int>,std::greater<int>>\
    \ leaves;\n    for (int u=0;u<n;++u) if (degree[u]==1) leaves.push(u);\n    std::vector<int>\
    \ code;\n    code.reserve(n-2);\n    for (int i=0;i<n-2;++i) {\n        if (leaves.empty())\
    \ throw std::invalid_argument(\"Prufer input is not a tree\");\n        int u=leaves.top();\
    \ leaves.pop();\n        degree[u]=0;\n        for (int v:adj[u]) if (degree[v]>0)\
    \ {\n            code.push_back(v);\n            if (--degree[v]==1) leaves.push(v);\n\
    \            break;\n        }\n    }\n    if (leaves.size()!=2) throw std::invalid_argument(\"\
    Prufer input is not a tree\");\n    return code;\n}\n\ninline std::vector<std::pair<int,int>>\
    \ decode_prufer(std::span<const int> code) {\n    if (code.size()>std::size_t(std::numeric_limits<int>::max()-2))\n\
    \        throw std::length_error(\"Prufer code too large\");\n    const int n=int(code.size())+2;\n\
    \    std::vector<int> degree(n,1);\n    for (int v:code) {\n        if (v<0 ||\
    \ v>=n) throw std::out_of_range(\"invalid Prufer symbol\");\n        ++degree[v];\n\
    \    }\n    std::priority_queue<int,std::vector<int>,std::greater<int>> leaves;\n\
    \    for (int u=0;u<n;++u) if (degree[u]==1) leaves.push(u);\n    std::vector<std::pair<int,int>>\
    \ edges;\n    edges.reserve(n-1);\n    for (int v:code) {\n        int u=leaves.top();\
    \ leaves.pop();\n        edges.emplace_back(u,v);\n        if (--degree[v]==1)\
    \ leaves.push(v);\n    }\n    int u=leaves.top(); leaves.pop();\n    edges.emplace_back(u,leaves.top());\n\
    \    return edges;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/PruferCode.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/PruferCode.hpp.html\n#include\
    \ <cstddef>\n#include <functional>\n#include <limits>\n#include <queue>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\n// Vertices are 0 .. n-1. Trees with fewer than two vertices\
    \ have no code here.\ninline std::vector<int> encode_prufer(int n,std::span<const\
    \ std::pair<int,int>> edges) {\n    if (n<2 || edges.size()!=std::size_t(n-1))\
    \ throw std::invalid_argument(\"invalid Prufer tree size\");\n    std::vector<std::vector<int>>\
    \ adj(n);\n    std::vector<int> degree(n);\n    for (auto [u,v]:edges) {\n   \
    \     if (u<0 || u>=n || v<0 || v>=n || u==v) throw std::invalid_argument(\"invalid\
    \ Prufer tree edge\");\n        adj[u].push_back(v); adj[v].push_back(u);\n  \
    \      ++degree[u]; ++degree[v];\n    }\n    std::priority_queue<int,std::vector<int>,std::greater<int>>\
    \ leaves;\n    for (int u=0;u<n;++u) if (degree[u]==1) leaves.push(u);\n    std::vector<int>\
    \ code;\n    code.reserve(n-2);\n    for (int i=0;i<n-2;++i) {\n        if (leaves.empty())\
    \ throw std::invalid_argument(\"Prufer input is not a tree\");\n        int u=leaves.top();\
    \ leaves.pop();\n        degree[u]=0;\n        for (int v:adj[u]) if (degree[v]>0)\
    \ {\n            code.push_back(v);\n            if (--degree[v]==1) leaves.push(v);\n\
    \            break;\n        }\n    }\n    if (leaves.size()!=2) throw std::invalid_argument(\"\
    Prufer input is not a tree\");\n    return code;\n}\n\ninline std::vector<std::pair<int,int>>\
    \ decode_prufer(std::span<const int> code) {\n    if (code.size()>std::size_t(std::numeric_limits<int>::max()-2))\n\
    \        throw std::length_error(\"Prufer code too large\");\n    const int n=int(code.size())+2;\n\
    \    std::vector<int> degree(n,1);\n    for (int v:code) {\n        if (v<0 ||\
    \ v>=n) throw std::out_of_range(\"invalid Prufer symbol\");\n        ++degree[v];\n\
    \    }\n    std::priority_queue<int,std::vector<int>,std::greater<int>> leaves;\n\
    \    for (int u=0;u<n;++u) if (degree[u]==1) leaves.push(u);\n    std::vector<std::pair<int,int>>\
    \ edges;\n    edges.reserve(n-1);\n    for (int v:code) {\n        int u=leaves.top();\
    \ leaves.pop();\n        edges.emplace_back(u,v);\n        if (--degree[v]==1)\
    \ leaves.push(v);\n    }\n    int u=leaves.top(); leaves.pop();\n    edges.emplace_back(u,leaves.top());\n\
    \    return edges;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/tree/PruferCode.hpp
  requiredBy:
  - tests/daily_graph_toolbox.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/PruferCode.hpp
layout: document
title: "Pr\xFCfer \u7B26\u53F7\u306E\u5909\u63DB"
---

頂点に 0 始まりのラベルが付いた木に対し、最小ラベルの葉を順に削除したときの隣接頂点列を求める。逆に、その列から木を復元する。

頂点番号は $0,\ldots,N-1$ で、$N\geq2$。辺に重みはなく、根も指定しない。

## API

- `encode_prufer(n,edges)`: ラベル付き木を長さ $N-2$ の整数列に変換する。残りが二頂点になるまで、最小番号の葉を削除してその隣接頂点を順に記録する。辺数が $N-1$ でない、端点が範囲外、自己ループがある、または入力が木でない場合は `std::invalid_argument`。
- `decode_prufer(code)`：頂点数を列長 $+2$ として無向木の辺リストを復元します。
  各記号は $0$ 以上 $N$ 未満でなければ `std::out_of_range`。同じラベルが何度現れてもよい。復元後の頂点数が `INT_MAX` を超える列長は `std::length_error`。

空の符号は二頂点を結ぶ一辺を表します。一頂点と空の木に対する符号化は例外です。
無向辺の両端や辺リスト自体の順序を変えても、同じ木なら符号は変わりません。頂点数を固定するとラベル付き木と符号は一対一に対応する。頂点 $v$ の次数は、符号に現れる回数 $+1$。復号した辺は葉を除いた順に並び、最後は残る二頂点の辺。

## 計算量

変換・復元の時間は $O(N\log N)$、領域は $O(N)$。最小番号の葉は優先度付きキューで管理する。

```cpp
#include "daily/tree/PruferCode.hpp"
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>> e = { {0,2}, {1,2}, {2,3} };
    auto c=encode_prufer(4,e);
    return !(c==std::vector<int>{2,2} && decode_prufer(c).size()==3);
}
```
