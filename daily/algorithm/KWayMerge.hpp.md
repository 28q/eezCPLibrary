---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_offline_toolkit.cpp
    title: tests/daily_offline_toolkit.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/KWayMerge.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KWayMerge.hpp
  bundledCode: "#line 2 \"daily/algorithm/KWayMerge.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/KWayMerge.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <optional>\n\
    #include <span>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T, class Compare = std::less<>>\nclass KWayMerge {\npublic:\n\
    \    struct Position { std::size_t source, index; };\n\nprivate:\n    std::vector<std::span<const\
    \ T>> sources_;\n    std::vector<Position> heap_;\n    Compare comp_;\n\n    auto\
    \ later() const {\n        return [this](Position a, Position b) {\n         \
    \   if (comp_(value(b), value(a))) return true;\n            if (comp_(value(a),\
    \ value(b))) return false;\n            return a.source > b.source;\n        };\n\
    \    }\n\npublic:\n    // The sorted underlying arrays are borrowed; only their\
    \ views are copied.\n    explicit KWayMerge(std::vector<std::span<const T>> sources,\
    \ Compare comp = {})\n        : sources_(std::move(sources)), comp_(std::move(comp))\
    \ {\n        for (std::size_t i = 0; i < sources_.size(); ++i)\n            if\
    \ (!sources_[i].empty()) heap_.push_back({i,0});\n        std::make_heap(heap_.begin(),\
    \ heap_.end(), later());\n    }\n\n    bool empty() const { return heap_.empty();\
    \ }\n    std::optional<Position> top() const {\n        if (empty()) return std::nullopt;\n\
    \        return heap_.front();\n    }\n    const T& value(Position p) const {\
    \ return sources_[p.source][p.index]; }\n\n    std::optional<Position> pop() {\n\
    \        if (empty()) return std::nullopt;\n        std::pop_heap(heap_.begin(),\
    \ heap_.end(), later());\n        auto head = heap_.back();\n        heap_.pop_back();\n\
    \        const auto [i,j] = head;\n        if (j + 1 < sources_[i].size()) {\n\
    \            heap_.push_back({i,j+1});\n            std::push_heap(heap_.begin(),\
    \ heap_.end(), later());\n        }\n        return head;\n    }\n};\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KWayMerge.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/KWayMerge.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <functional>\n#include <optional>\n\
    #include <span>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T, class Compare = std::less<>>\nclass KWayMerge {\npublic:\n\
    \    struct Position { std::size_t source, index; };\n\nprivate:\n    std::vector<std::span<const\
    \ T>> sources_;\n    std::vector<Position> heap_;\n    Compare comp_;\n\n    auto\
    \ later() const {\n        return [this](Position a, Position b) {\n         \
    \   if (comp_(value(b), value(a))) return true;\n            if (comp_(value(a),\
    \ value(b))) return false;\n            return a.source > b.source;\n        };\n\
    \    }\n\npublic:\n    // The sorted underlying arrays are borrowed; only their\
    \ views are copied.\n    explicit KWayMerge(std::vector<std::span<const T>> sources,\
    \ Compare comp = {})\n        : sources_(std::move(sources)), comp_(std::move(comp))\
    \ {\n        for (std::size_t i = 0; i < sources_.size(); ++i)\n            if\
    \ (!sources_[i].empty()) heap_.push_back({i,0});\n        std::make_heap(heap_.begin(),\
    \ heap_.end(), later());\n    }\n\n    bool empty() const { return heap_.empty();\
    \ }\n    std::optional<Position> top() const {\n        if (empty()) return std::nullopt;\n\
    \        return heap_.front();\n    }\n    const T& value(Position p) const {\
    \ return sources_[p.source][p.index]; }\n\n    std::optional<Position> pop() {\n\
    \        if (empty()) return std::nullopt;\n        std::pop_heap(heap_.begin(),\
    \ heap_.end(), later());\n        auto head = heap_.back();\n        heap_.pop_back();\n\
    \        const auto [i,j] = head;\n        if (j + 1 < sources_[i].size()) {\n\
    \            heap_.push_back({i,j+1});\n            std::push_heap(heap_.begin(),\
    \ heap_.end(), later());\n        }\n        return head;\n    }\n};\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/KWayMerge.hpp
  requiredBy:
  - tests/daily_offline_toolkit.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/KWayMerge.hpp
layout: document
title: "\u6574\u5217\u6E08\u307F\u8907\u6570\u5217\u306E\u9010\u6B21\u30DE\u30FC\u30B8"
---

整列済みの複数列に対して、全要素を整列順に先頭から取り出す。各要素の元の列番号と添字も求める。

## API

- `KWayMerge(sources, comp={})`：整列済みの列を参照する `std::span<const T>` のベクトルを渡す。既定は昇順。
- `top()`：次の位置を返す。`pop()`：次の位置 `{source,index}` を返して進む。空ならどちらも `std::nullopt`。
- `value(position)`：元の要素を `const T&` で参照します。返された有効な位置を渡すこと。範囲検査は行いません。
- `empty()`：候補が残っていないか。同値は列番号が小さい方を優先し、同じ列では元の順を保ちます。
  空の列を飛ばしても、返す `source` は元の列番号のままです。

## 制約（適用条件）

- 各入力列は同じ狭義弱順序で整列済みであること。比較関数の呼び出しは `const` から可能であること。ビューは元データを借用します。
  マージや参照の利用中に元データを破棄・無効化したり、順序を変えたりしてはいけません。
## 計算量

入力列数を $K$、非空の列数を $H$ とします。構築・領域は $O(K)$。現在残っている非空列の数を $h$ とすると、取り出しは 1 回 $O(\log(h+1))$（$h=0$ でも定数）。初期状態では $h=H$ で、列を使い切るごとに減ります。
`top`、`value`、`empty` は $O(1)$。
