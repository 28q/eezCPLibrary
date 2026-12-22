---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_greedy_optimization.cpp
    title: tests/daily_greedy_optimization.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/HuffmanTree.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/HuffmanTree.hpp
  bundledCode: "#line 2 \"daily/optimization/HuffmanTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/HuffmanTree.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <queue>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct HuffmanTree {\n    static constexpr auto none\
    \ = std::numeric_limits<std::size_t>::max();\n    struct Node { std::uint64_t\
    \ weight; std::size_t left = none, right = none; };\n    std::vector<Node> nodes;\n\
    \    std::vector<std::size_t> length;\n    std::size_t root = none;\n    std::uint64_t\
    \ cost = 0;\n};\n\n// Leaf i is the i-th symbol. Internal nodes are appended in\
    \ merge order.\ninline HuffmanTree huffman_tree(const std::vector<std::uint64_t>&\
    \ weights) {\n    HuffmanTree out;\n    using Entry = std::pair<std::uint64_t,\
    \ std::size_t>;\n    std::vector<Entry> leaves;\n    leaves.reserve(weights.size());\n\
    \    if (weights.size() > (out.nodes.max_size() + 1) / 2)\n        throw std::length_error(\"\
    Huffman tree too large\");\n    if (!weights.empty()) out.nodes.reserve(weights.size()\
    \ * 2 - 1);\n    for (std::size_t i = 0; i < weights.size(); ++i) {\n        leaves.emplace_back(weights[i],i);\n\
    \        out.nodes.push_back({weights[i]});\n    }\n    std::priority_queue<Entry,\
    \ std::vector<Entry>, std::greater<>> queue(std::greater<>{}, std::move(leaves));\n\
    \    constexpr auto max = std::numeric_limits<std::uint64_t>::max();\n    while\
    \ (queue.size() > 1) {\n        const auto [w,i] = queue.top(); queue.pop();\n\
    \        const auto [v,j] = queue.top(); queue.pop();\n        if (v > max - w\
    \ || w + v > max - out.cost)\n            throw std::overflow_error(\"Huffman\
    \ objective outside uint64\");\n        out.cost += w + v;\n        queue.emplace(w\
    \ + v,out.nodes.size());\n        out.nodes.push_back({w + v,i,j});\n    }\n \
    \   if (queue.empty()) return out;\n    out.root = queue.top().second;\n    std::vector<std::size_t>\
    \ depth(out.nodes.size());\n    for (std::size_t i = out.nodes.size(); i-- > weights.size();)\
    \ {\n        auto node = out.nodes[i];\n        depth[node.left] = depth[node.right]\
    \ = depth[i] + 1;\n    }\n    out.length.assign(depth.begin(), depth.begin() +\
    \ weights.size());\n    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/HuffmanTree.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/HuffmanTree.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <queue>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct HuffmanTree {\n    static constexpr auto none\
    \ = std::numeric_limits<std::size_t>::max();\n    struct Node { std::uint64_t\
    \ weight; std::size_t left = none, right = none; };\n    std::vector<Node> nodes;\n\
    \    std::vector<std::size_t> length;\n    std::size_t root = none;\n    std::uint64_t\
    \ cost = 0;\n};\n\n// Leaf i is the i-th symbol. Internal nodes are appended in\
    \ merge order.\ninline HuffmanTree huffman_tree(const std::vector<std::uint64_t>&\
    \ weights) {\n    HuffmanTree out;\n    using Entry = std::pair<std::uint64_t,\
    \ std::size_t>;\n    std::vector<Entry> leaves;\n    leaves.reserve(weights.size());\n\
    \    if (weights.size() > (out.nodes.max_size() + 1) / 2)\n        throw std::length_error(\"\
    Huffman tree too large\");\n    if (!weights.empty()) out.nodes.reserve(weights.size()\
    \ * 2 - 1);\n    for (std::size_t i = 0; i < weights.size(); ++i) {\n        leaves.emplace_back(weights[i],i);\n\
    \        out.nodes.push_back({weights[i]});\n    }\n    std::priority_queue<Entry,\
    \ std::vector<Entry>, std::greater<>> queue(std::greater<>{}, std::move(leaves));\n\
    \    constexpr auto max = std::numeric_limits<std::uint64_t>::max();\n    while\
    \ (queue.size() > 1) {\n        const auto [w,i] = queue.top(); queue.pop();\n\
    \        const auto [v,j] = queue.top(); queue.pop();\n        if (v > max - w\
    \ || w + v > max - out.cost)\n            throw std::overflow_error(\"Huffman\
    \ objective outside uint64\");\n        out.cost += w + v;\n        queue.emplace(w\
    \ + v,out.nodes.size());\n        out.nodes.push_back({w + v,i,j});\n    }\n \
    \   if (queue.empty()) return out;\n    out.root = queue.top().second;\n    std::vector<std::size_t>\
    \ depth(out.nodes.size());\n    for (std::size_t i = out.nodes.size(); i-- > weights.size();)\
    \ {\n        auto node = out.nodes[i];\n        depth[node.left] = depth[node.right]\
    \ = depth[i] + 1;\n    }\n    out.length.assign(depth.begin(), depth.begin() +\
    \ weights.size());\n    return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/HuffmanTree.hpp
  requiredBy:
  - tests/daily_greedy_optimization.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/HuffmanTree.hpp
layout: document
title: "\u6700\u5C0F\u8CBB\u7528\u306E\u4E8C\u5206\u30DE\u30FC\u30B8\u6728"
---

非負の重み列に対して、各内部節点の重みを子の重みの和としたとき、内部節点の重み和が最小となる二分木を求める。

## API

- `huffman_tree(weights)`：入力は `vector<uint64_t>`。重み0も葉として残す。戻り値の `nodes` は重みと左右の子の番号を持つ。葉の番号は0始まりの入力順で、子を持たないときは `HuffmanTree::none`。
  内部節点は併合順に後ろへ追加するため、子の番号は親より小さい。空でない入力では節点は $2N-1$ 個。
- `root` は根の番号、`length[i]` は葉 $i$ の深さ、`cost` は各葉の重みと深さの積の総和。
- 空入力では `root=HuffmanTree::none`、節点・深さの配列は空。葉1個では `root=0`、深さと費用は0。重みが同じ候補では節点番号が小さい方を優先する。

## 使用例

重み1の葉を先にまとめる。入力順の深さは2、2、1で、重み付きの深さの和は8。

~~~cpp
#include "daily/optimization/HuffmanTree.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const auto r = huffman_tree({1,1,4});
    assert(r.length[0] == 2 && r.length[1] == 2 && r.length[2] == 1);
    assert(r.cost == 8 && r.nodes[r.root].weight == 6);
}
~~~

## 制約（適用条件）

- 内部節点の重みまたは累積費用が `uint64_t` に収まらなければ `std::overflow_error`。
- $N\geq2$ で時間 $O(N\log N)$、空間 $O(N)$。
