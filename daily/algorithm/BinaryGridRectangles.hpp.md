---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_binary_grid_rectangles.cpp
    title: tests/daily_binary_grid_rectangles.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BinaryGridRectangles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BinaryGridRectangles.hpp
  bundledCode: "#line 2 \"daily/algorithm/BinaryGridRectangles.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BinaryGridRectangles.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <tuple>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass BinaryGridRectangles {\npublic:\n    struct\
    \ Box {\n        std::size_t top = 0, left = 0, bottom = 0, right = 0;\n     \
    \   std::uint64_t area() const {\n            return std::uint64_t(bottom - top)\
    \ * std::uint64_t(right - left);\n        }\n        friend bool operator==(const\
    \ Box&, const Box&) = default;\n    };\n    struct Profile {\n        std::optional<std::uint64_t>\
    \ rectangle_count = 0, square_count = 0;\n        Box largest_rectangle, largest_square;\n\
    \        friend bool operator==(const Profile&, const Profile&) = default;\n \
    \   };\n\nprivate:\n    struct Bar { std::size_t left, height; };\n    static\
    \ constexpr auto max_count = std::numeric_limits<std::uint64_t>::max();\n    std::size_t\
    \ rows_ = 0;\n    std::vector<std::size_t> heights_, square_;\n    std::vector<Bar>\
    \ stack_;\n    Profile total_;\n\n    static void add_count(std::optional<std::uint64_t>&\
    \ a, std::optional<std::uint64_t> b) {\n        if (!a) return;\n        if (!b\
    \ || *b > max_count - *a) a.reset();\n        else *a += *b;\n    }\n    static\
    \ void take(Box& best, Box b) {\n        if (b.area() > best.area() || (b.area()\
    \ == best.area() &&\n            std::tie(b.top,b.left,b.bottom,b.right) <\n \
    \           std::tie(best.top,best.left,best.bottom,best.right))) best = b;\n\
    \    }\n\npublic:\n    explicit BinaryGridRectangles(std::size_t width) : heights_(width),\
    \ square_(width) {\n        stack_.reserve(width);\n    }\n    std::size_t width()\
    \ const { return heights_.size(); }\n    std::size_t rows() const { return rows_;\
    \ }\n    Profile total() const { return total_; }\n\n    // mask(c) must be a\
    \ non-throwing test for whether column c is usable.\n    template<class Mask>\n\
    \    Profile append_mask(Mask mask) {\n        const auto w = width();\n     \
    \   if (rows_ == std::numeric_limits<std::size_t>::max() ||\n            (w !=\
    \ 0 && rows_ >= max_count / w))\n            throw std::overflow_error(\"grid\
    \ area or row count out of range\");\n        const auto bottom = ++rows_;\n \
    \       Profile row;\n        std::uint64_t ending = 0;\n        std::size_t diag\
    \ = 0, prev = 0;\n        stack_.clear();\n        for (std::size_t c = 0; c <\
    \ w; ++c) {\n            const bool good = static_cast<bool>(mask(c));\n     \
    \       const auto above = square_[c];\n            prev = square_[c] = good ?\
    \ 1 + std::min({diag,above,prev}) : 0;\n            diag = above;\n          \
    \  if (prev != 0) {\n                add_count(row.square_count, prev);\n    \
    \            take(row.largest_square, {bottom-prev,c+1-prev,bottom,c+1});\n  \
    \          }\n\n            const auto h = heights_[c] = good ? heights_[c] +\
    \ 1 : 0;\n            auto left = c;\n            while (!stack_.empty() && stack_.back().height\
    \ >= h) {\n                const auto b = stack_.back();\n                stack_.pop_back();\n\
    \                ending -= std::uint64_t(left-b.left) * b.height;\n          \
    \      take(row.largest_rectangle, {bottom-b.height,b.left,bottom,c});\n     \
    \           left = b.left;\n            }\n            if (h != 0) {\n       \
    \         stack_.push_back({left,h});\n                ending += std::uint64_t(c+1-left)\
    \ * h;\n            }\n            add_count(row.rectangle_count, ending);\n \
    \       }\n        for (const auto b : stack_)\n            take(row.largest_rectangle,\
    \ {bottom-b.height,b.left,bottom,w});\n\n        add_count(total_.rectangle_count,\
    \ row.rectangle_count);\n        add_count(total_.square_count, row.square_count);\n\
    \        take(total_.largest_rectangle, row.largest_rectangle);\n        take(total_.largest_square,\
    \ row.largest_square);\n        return row;\n    }\n\n    template<class Row>\n\
    \    Profile append_row(const Row& row) {\n        if (width() != row.size())\
    \ throw std::invalid_argument(\"grid row width\");\n        return append_mask([&](std::size_t\
    \ c) { return static_cast<bool>(row[c]); });\n    }\n};\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BinaryGridRectangles.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BinaryGridRectangles.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <tuple>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass BinaryGridRectangles {\npublic:\n    struct\
    \ Box {\n        std::size_t top = 0, left = 0, bottom = 0, right = 0;\n     \
    \   std::uint64_t area() const {\n            return std::uint64_t(bottom - top)\
    \ * std::uint64_t(right - left);\n        }\n        friend bool operator==(const\
    \ Box&, const Box&) = default;\n    };\n    struct Profile {\n        std::optional<std::uint64_t>\
    \ rectangle_count = 0, square_count = 0;\n        Box largest_rectangle, largest_square;\n\
    \        friend bool operator==(const Profile&, const Profile&) = default;\n \
    \   };\n\nprivate:\n    struct Bar { std::size_t left, height; };\n    static\
    \ constexpr auto max_count = std::numeric_limits<std::uint64_t>::max();\n    std::size_t\
    \ rows_ = 0;\n    std::vector<std::size_t> heights_, square_;\n    std::vector<Bar>\
    \ stack_;\n    Profile total_;\n\n    static void add_count(std::optional<std::uint64_t>&\
    \ a, std::optional<std::uint64_t> b) {\n        if (!a) return;\n        if (!b\
    \ || *b > max_count - *a) a.reset();\n        else *a += *b;\n    }\n    static\
    \ void take(Box& best, Box b) {\n        if (b.area() > best.area() || (b.area()\
    \ == best.area() &&\n            std::tie(b.top,b.left,b.bottom,b.right) <\n \
    \           std::tie(best.top,best.left,best.bottom,best.right))) best = b;\n\
    \    }\n\npublic:\n    explicit BinaryGridRectangles(std::size_t width) : heights_(width),\
    \ square_(width) {\n        stack_.reserve(width);\n    }\n    std::size_t width()\
    \ const { return heights_.size(); }\n    std::size_t rows() const { return rows_;\
    \ }\n    Profile total() const { return total_; }\n\n    // mask(c) must be a\
    \ non-throwing test for whether column c is usable.\n    template<class Mask>\n\
    \    Profile append_mask(Mask mask) {\n        const auto w = width();\n     \
    \   if (rows_ == std::numeric_limits<std::size_t>::max() ||\n            (w !=\
    \ 0 && rows_ >= max_count / w))\n            throw std::overflow_error(\"grid\
    \ area or row count out of range\");\n        const auto bottom = ++rows_;\n \
    \       Profile row;\n        std::uint64_t ending = 0;\n        std::size_t diag\
    \ = 0, prev = 0;\n        stack_.clear();\n        for (std::size_t c = 0; c <\
    \ w; ++c) {\n            const bool good = static_cast<bool>(mask(c));\n     \
    \       const auto above = square_[c];\n            prev = square_[c] = good ?\
    \ 1 + std::min({diag,above,prev}) : 0;\n            diag = above;\n          \
    \  if (prev != 0) {\n                add_count(row.square_count, prev);\n    \
    \            take(row.largest_square, {bottom-prev,c+1-prev,bottom,c+1});\n  \
    \          }\n\n            const auto h = heights_[c] = good ? heights_[c] +\
    \ 1 : 0;\n            auto left = c;\n            while (!stack_.empty() && stack_.back().height\
    \ >= h) {\n                const auto b = stack_.back();\n                stack_.pop_back();\n\
    \                ending -= std::uint64_t(left-b.left) * b.height;\n          \
    \      take(row.largest_rectangle, {bottom-b.height,b.left,bottom,c});\n     \
    \           left = b.left;\n            }\n            if (h != 0) {\n       \
    \         stack_.push_back({left,h});\n                ending += std::uint64_t(c+1-left)\
    \ * h;\n            }\n            add_count(row.rectangle_count, ending);\n \
    \       }\n        for (const auto b : stack_)\n            take(row.largest_rectangle,\
    \ {bottom-b.height,b.left,bottom,w});\n\n        add_count(total_.rectangle_count,\
    \ row.rectangle_count);\n        add_count(total_.square_count, row.square_count);\n\
    \        take(total_.largest_rectangle, row.largest_rectangle);\n        take(total_.largest_square,\
    \ row.largest_square);\n        return row;\n    }\n\n    template<class Row>\n\
    \    Profile append_row(const Row& row) {\n        if (width() != row.size())\
    \ throw std::invalid_argument(\"grid row width\");\n        return append_mask([&](std::size_t\
    \ c) { return static_cast<bool>(row[c]); });\n    }\n};\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BinaryGridRectangles.hpp
  requiredBy:
  - tests/daily_binary_grid_rectangles.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BinaryGridRectangles.hpp
layout: document
title: "\u4E8C\u5024\u30B0\u30EA\u30C3\u30C9\u306E\u9577\u65B9\u5F62\u30FB\u6B63\u65B9\
  \u5F62"
---

使用可能なマスと使用できないマスからなる $H\times W$ グリッドが与えられる。
使用可能なマスだけからなる長方形・正方形について、個数と最大面積の座標を求める。

行は上から順に読み込む。各行の読み込み直後は、その行を下端とする図形だけについても同じ情報を求められる。

## API

- `BinaryGridRectangles(w)`：幅 $W$ の空グリッドを作る。
- `append_row(row)`：長さ $W$ の行を追加する。要素を `bool` に変換し、真なら使用可能。
- `append_mask(f)`：列 $c$ に対する `f(c)` の真偽値から次の行を追加する。文字列の `'0'` や `'.'` などを使用可能とする場合に使える。`append_row` では文字が `bool` に変換されるため、`'0'` も真です。
- `total()`：読み込んだ全行の結果。 `rows()`、`width()`：読み込んだ行数と幅。
- `Profile`：`rectangle_count`、`square_count`、`largest_rectangle`、`largest_square`。行追加の返り値は、その行を下端とする図形だけの結果。
- `Box`：`top,left,bottom,right` の半開座標。 `area()` で面積を返す。

長方形の個数には正方形も含む。最大面積が等しい場合は、座標の四つ組が辞書順最小のものを返す。
該当図形がない場合の座標はすべて $0$。
個数が `uint64_t` に収まらないときは、その個数だけ `nullopt` になり、最大図形は引き続き求められる。

行長が不一致なら `std::invalid_argument`。次の行を含めてマス総数が `uint64_t` に、行数が `size_t` に収まらなければ `std::overflow_error`。
マスの判定や値の取り出しは例外を投げないものとする。

## 計算量

幅 $W\geq 1$ なら、構築 $O(W)$、各行 $O(W)$、領域 $O(W)$。幅 $0$ では、構築・各行・領域はそれぞれ $O(1)$。
累計結果の取得は $O(1)$。

各列で下端から連続する使用可能マスの高さを求め、単調スタックで区間最小値の和と最大長方形を計算する。
正方形は右下隅ごとの最大辺長で数える。最大辺長が $s$ なら、その隅に終わる正方形はちょうど $s$ 個。

## 対応する問題

- [AOJ DPL_3_A: Largest Square](https://onlinejudge.u-aizu.ac.jp/problems/DPL_3_A)
- [AOJ DPL_3_B: Largest Rectangle](https://onlinejudge.u-aizu.ac.jp/problems/DPL_3_B)
