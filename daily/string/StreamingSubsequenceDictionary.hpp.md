---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_streaming_subsequence_dictionary.cpp
    title: tests/daily_streaming_subsequence_dictionary.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/StreamingSubsequenceDictionary.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/StreamingSubsequenceDictionary.hpp
  bundledCode: "#line 2 \"daily/string/StreamingSubsequenceDictionary.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/StreamingSubsequenceDictionary.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <string_view>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass StreamingSubsequenceDictionary\
    \ {\n    using Z=std::size_t;\n    static constexpr Z none=std::numeric_limits<Z>::max();\n\
    \    struct Node { Z parent=none,first=none,terminal=none,boundary=none; };\n\
    \    struct Edge { unsigned char byte; Z to,sibling,wait=none; };\n    struct\
    \ Pattern { Z node,other; };\n    std::vector<Node> nodes_{Node{}};\n    std::vector<Edge>\
    \ edges_;\n    std::vector<Pattern> patterns_;\n    std::array<Z,256> waits_{};\n\
    \    Z processed_=0,matched_=0;\n\n    Z extend(Z node,unsigned char c) {\n  \
    \      for (auto e=nodes_[node].first;e!=none;e=edges_[e].sibling)\n         \
    \   if (edges_[e].byte==c) return edges_[e].to;\n        const Z child=nodes_.size(),e=edges_.size();\n\
    \        nodes_.push_back(Node{node});\n        edges_.push_back(Edge{c,child,nodes_[node].first});\n\
    \        nodes_[node].first=e;\n        return child;\n    }\n    void enqueue_children(Z\
    \ node) {\n        for (auto i=nodes_[node].first;i!=none;i=edges_[i].sibling)\
    \ {\n            auto& e=edges_[i];\n            e.wait=waits_[e.byte];\n    \
    \        waits_[e.byte]=i;\n        }\n    }\n\npublic:\n    explicit StreamingSubsequenceDictionary(std::span<const\
    \ std::string_view> words) {\n        patterns_.reserve(words.size());\n     \
    \   for (auto w:words) {\n            Z node=0;\n            for (unsigned char\
    \ c:w) node=extend(node,c);\n            patterns_.push_back({node,nodes_[node].terminal});\n\
    \            nodes_[node].terminal=patterns_.size()-1;\n        }\n        reset();\n\
    \    }\n    Z processed() const { return processed_; }\n    Z matched() const\
    \ { return matched_; }\n\n    void reset() {\n        for (auto& node:nodes_)\
    \ node.boundary=none;\n        waits_.fill(none);\n        nodes_[0].boundary=0;\n\
    \        enqueue_children(0);\n        processed_=matched_=0;\n        for (auto\
    \ k=nodes_[0].terminal;k!=none;k=patterns_[k].other) ++matched_;\n    }\n\n  \
    \  // List only patterns completed by the current byte (empty patterns start completed).\n\
    \    std::vector<Z> push(unsigned char c) {\n        if (processed_==none-1) throw\
    \ std::length_error(\"subsequence stream too long\");\n        ++processed_;\n\
    \        std::vector<Z> out;\n        auto e=waits_[c];\n        waits_[c]=none;\
    \ // Children enqueued below wait for future bytes.\n        for (;e!=none;) {\n\
    \            const auto edge=edges_[e];\n            nodes_[edge.to].boundary=processed_;\n\
    \            enqueue_children(edge.to);\n            for (auto k=nodes_[edge.to].terminal;k!=none;k=patterns_[k].other)\
    \ out.push_back(k);\n            e=edge.wait;\n        }\n        matched_+=out.size();\n\
    \        return out;\n    }\n    std::optional<Z> completion(Z pattern) const\
    \ {\n        const auto b=nodes_[patterns_.at(pattern).node].boundary;\n     \
    \   if (b==none) return std::nullopt;\n        return b;\n    }\n    std::optional<std::vector<Z>>\
    \ embedding(Z pattern) const {\n        if (!completion(pattern)) return std::nullopt;\n\
    \        std::vector<Z> out;\n        for (auto v=patterns_[pattern].node;v;v=nodes_[v].parent)\n\
    \            out.push_back(nodes_[v].boundary-1);\n        std::reverse(out.begin(),out.end());\n\
    \        return out;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/StreamingSubsequenceDictionary.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/StreamingSubsequenceDictionary.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <string_view>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass StreamingSubsequenceDictionary\
    \ {\n    using Z=std::size_t;\n    static constexpr Z none=std::numeric_limits<Z>::max();\n\
    \    struct Node { Z parent=none,first=none,terminal=none,boundary=none; };\n\
    \    struct Edge { unsigned char byte; Z to,sibling,wait=none; };\n    struct\
    \ Pattern { Z node,other; };\n    std::vector<Node> nodes_{Node{}};\n    std::vector<Edge>\
    \ edges_;\n    std::vector<Pattern> patterns_;\n    std::array<Z,256> waits_{};\n\
    \    Z processed_=0,matched_=0;\n\n    Z extend(Z node,unsigned char c) {\n  \
    \      for (auto e=nodes_[node].first;e!=none;e=edges_[e].sibling)\n         \
    \   if (edges_[e].byte==c) return edges_[e].to;\n        const Z child=nodes_.size(),e=edges_.size();\n\
    \        nodes_.push_back(Node{node});\n        edges_.push_back(Edge{c,child,nodes_[node].first});\n\
    \        nodes_[node].first=e;\n        return child;\n    }\n    void enqueue_children(Z\
    \ node) {\n        for (auto i=nodes_[node].first;i!=none;i=edges_[i].sibling)\
    \ {\n            auto& e=edges_[i];\n            e.wait=waits_[e.byte];\n    \
    \        waits_[e.byte]=i;\n        }\n    }\n\npublic:\n    explicit StreamingSubsequenceDictionary(std::span<const\
    \ std::string_view> words) {\n        patterns_.reserve(words.size());\n     \
    \   for (auto w:words) {\n            Z node=0;\n            for (unsigned char\
    \ c:w) node=extend(node,c);\n            patterns_.push_back({node,nodes_[node].terminal});\n\
    \            nodes_[node].terminal=patterns_.size()-1;\n        }\n        reset();\n\
    \    }\n    Z processed() const { return processed_; }\n    Z matched() const\
    \ { return matched_; }\n\n    void reset() {\n        for (auto& node:nodes_)\
    \ node.boundary=none;\n        waits_.fill(none);\n        nodes_[0].boundary=0;\n\
    \        enqueue_children(0);\n        processed_=matched_=0;\n        for (auto\
    \ k=nodes_[0].terminal;k!=none;k=patterns_[k].other) ++matched_;\n    }\n\n  \
    \  // List only patterns completed by the current byte (empty patterns start completed).\n\
    \    std::vector<Z> push(unsigned char c) {\n        if (processed_==none-1) throw\
    \ std::length_error(\"subsequence stream too long\");\n        ++processed_;\n\
    \        std::vector<Z> out;\n        auto e=waits_[c];\n        waits_[c]=none;\
    \ // Children enqueued below wait for future bytes.\n        for (;e!=none;) {\n\
    \            const auto edge=edges_[e];\n            nodes_[edge.to].boundary=processed_;\n\
    \            enqueue_children(edge.to);\n            for (auto k=nodes_[edge.to].terminal;k!=none;k=patterns_[k].other)\
    \ out.push_back(k);\n            e=edge.wait;\n        }\n        matched_+=out.size();\n\
    \        return out;\n    }\n    std::optional<Z> completion(Z pattern) const\
    \ {\n        const auto b=nodes_[patterns_.at(pattern).node].boundary;\n     \
    \   if (b==none) return std::nullopt;\n        return b;\n    }\n    std::optional<std::vector<Z>>\
    \ embedding(Z pattern) const {\n        if (!completion(pattern)) return std::nullopt;\n\
    \        std::vector<Z> out;\n        for (auto v=patterns_[pattern].node;v;v=nodes_[v].parent)\n\
    \            out.push_back(nodes_[v].boundary-1);\n        std::reverse(out.begin(),out.end());\n\
    \        return out;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/StreamingSubsequenceDictionary.hpp
  requiredBy:
  - tests/daily_streaming_subsequence_dictionary.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/StreamingSubsequenceDictionary.hpp
layout: document
title: "\u8F9E\u66F8\u30D1\u30BF\u30FC\u30F3\u306E\u30B9\u30C8\u30EA\u30FC\u30DF\u30F3\
  \u30B0\u90E8\u5206\u5217\u7167\u5408"
---

## 問題

固定したバイト列パターンの集合に対して、本文を1バイトずつ受け取る。各パターンが最初に部分列として現れる位置と、対応する本文の添字列を求める。

## API

- `StreamingSubsequenceDictionary(words)`：`string_view` の列を渡す。重複パターンは 0-indexed 入力番号ごとに数える。
- `push(byte)`：今回初めて一致したパターンの入力番号を返す。処理済みバイト数が `SIZE_MAX-1` に達した後の追加は `std::length_error`。順序は未規定。本文を保持しない。
- `completion(id)`：一致に必要な最短接頭辞の長さ。未一致なら `nullopt`。
- `embedding(id)`：辞書順で最小の0始まり添字列。未一致なら `std::nullopt`、空パターンなら空の添字列を返す。範囲外の ID は `completion`, `embedding` ともに `std::out_of_range`。
- `matched()`：一致済みの件数。`processed()`：入力済みバイト数。`reset()`：本文を空に戻す。
- 空パターンの一致時点は0。初期状態から件数には含み、`push` の結果には現れない。

~~~cpp
#include "daily/string/StreamingSubsequenceDictionary.hpp"
#include <cassert>
int main() {
    const std::string_view patterns[] = {"aa","ab",""};
    eez::daily::StreamingSubsequenceDictionary d(patterns);
    assert(d.matched()==1 && d.push('a').empty());
    const auto ids=d.push('b');
    assert(ids.size()==1 && ids[0]==1 && d.completion(1)==2);
}
~~~

## 計算量

辞書の総長 $D$、パターン数 $P$、接頭辞トライの節点数 $V$、文字種数 $\sigma\le256$ とする。
構築は $O(D\sigma+P)$、領域は $O(V+P)$。
リセット間に入力した本文長 $T$ に対し、全 `push` の合計は $O(T+V+P)$。
時点・件数照会は $O(1)$、未一致の照会は定数時間。一致の添字復元はパターン長 $L$ に対して $O(L)$（空なら定数時間）、リセットは $O(V+P)$。

各接頭辞が初めて実現したときに、子が待つバイトを登録する。同じ入力バイトは、そのバイトの処理中に登録された待機には使わない。
