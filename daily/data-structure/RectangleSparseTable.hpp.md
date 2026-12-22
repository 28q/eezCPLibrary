---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_sparse_persistent_statistics.cpp
    title: tests/daily_sparse_persistent_statistics.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/RectangleSparseTable.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RectangleSparseTable.hpp
  bundledCode: "#line 2 \"daily/data-structure/RectangleSparseTable.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RectangleSparseTable.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Op is associative,\
    \ commutative and idempotent.\ntemplate<class T, class Op>\nclass RectangleSparseTable\
    \ {\n    using S = std::size_t;\n    struct Layer {\n        S width = 0;\n  \
    \      std::vector<T> values;\n        T at(S y, S x) const { return values[y\
    \ * width + x]; }\n    };\n    S h_, w_, logs_w_;\n    [[no_unique_address]] Op\
    \ op_;\n    std::vector<Layer> layers_;\n    const Layer& layer(S a, S b) const\
    \ { return layers_[a * logs_w_ + b]; }\n\npublic:\n    explicit RectangleSparseTable(const\
    \ std::vector<std::vector<T>>& grid, Op op)\n        : h_(grid.size()), w_(h_\
    \ ? grid.front().size() : 0),\n          logs_w_(std::bit_width(w_)), op_(std::move(op))\
    \ {\n        for (const auto& row : grid)\n            if (row.size() != w_) throw\
    \ std::invalid_argument(\"RectangleSparseTable ragged grid\");\n        if (!w_)\
    \ return;\n        const S logs_h = std::bit_width(h_);\n        layers_.resize(logs_h\
    \ * logs_w_);\n        for (S a = 0; a < logs_h; ++a) for (S b = 0; b < logs_w_;\
    \ ++b) {\n            const S rows = h_ - (S(1) << a) + 1, cols = w_ - (S(1) <<\
    \ b) + 1;\n            auto& cur = layers_[a * logs_w_ + b];\n            cur.width\
    \ = cols;\n            if (rows > cur.values.max_size() / cols) throw std::length_error(\"\
    RectangleSparseTable dimensions\");\n            cur.values.reserve(rows * cols);\n\
    \            for (S y = 0; y < rows; ++y) for (S x = 0; x < cols; ++x) {\n   \
    \             if (b) {\n                    const auto& src = layer(a, b - 1);\n\
    \                    cur.values.push_back(op_(src.at(y, x), src.at(y, x + (S(1)\
    \ << (b - 1)))));\n                } else if (a) {\n                    const\
    \ auto& src = layer(a - 1, 0);\n                    cur.values.push_back(op_(src.at(y,\
    \ x), src.at(y + (S(1) << (a - 1)), x)));\n                } else cur.values.push_back(grid[y][x]);\n\
    \            }\n        }\n    }\n    S height() const { return h_; }\n    S width()\
    \ const { return w_; }\n    std::optional<T> fold(S y0, S x0, S y1, S x1) const\
    \ {\n        if (y0 > y1 || x0 > x1 || y1 > h_ || x1 > w_) throw std::out_of_range(\"\
    RectangleSparseTable range\");\n        if (y0 == y1 || x0 == x1) return std::nullopt;\n\
    \        S a = std::bit_width(y1 - y0) - 1, b = std::bit_width(x1 - x0) - 1;\n\
    \        const auto& s = layer(a, b);\n        const S y = y1 - (S(1) << a), x\
    \ = x1 - (S(1) << b);\n        return op_(op_(s.at(y0, x0), s.at(y0, x)), op_(s.at(y,\
    \ x0), s.at(y, x)));\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RectangleSparseTable.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/RectangleSparseTable.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Op is associative,\
    \ commutative and idempotent.\ntemplate<class T, class Op>\nclass RectangleSparseTable\
    \ {\n    using S = std::size_t;\n    struct Layer {\n        S width = 0;\n  \
    \      std::vector<T> values;\n        T at(S y, S x) const { return values[y\
    \ * width + x]; }\n    };\n    S h_, w_, logs_w_;\n    [[no_unique_address]] Op\
    \ op_;\n    std::vector<Layer> layers_;\n    const Layer& layer(S a, S b) const\
    \ { return layers_[a * logs_w_ + b]; }\n\npublic:\n    explicit RectangleSparseTable(const\
    \ std::vector<std::vector<T>>& grid, Op op)\n        : h_(grid.size()), w_(h_\
    \ ? grid.front().size() : 0),\n          logs_w_(std::bit_width(w_)), op_(std::move(op))\
    \ {\n        for (const auto& row : grid)\n            if (row.size() != w_) throw\
    \ std::invalid_argument(\"RectangleSparseTable ragged grid\");\n        if (!w_)\
    \ return;\n        const S logs_h = std::bit_width(h_);\n        layers_.resize(logs_h\
    \ * logs_w_);\n        for (S a = 0; a < logs_h; ++a) for (S b = 0; b < logs_w_;\
    \ ++b) {\n            const S rows = h_ - (S(1) << a) + 1, cols = w_ - (S(1) <<\
    \ b) + 1;\n            auto& cur = layers_[a * logs_w_ + b];\n            cur.width\
    \ = cols;\n            if (rows > cur.values.max_size() / cols) throw std::length_error(\"\
    RectangleSparseTable dimensions\");\n            cur.values.reserve(rows * cols);\n\
    \            for (S y = 0; y < rows; ++y) for (S x = 0; x < cols; ++x) {\n   \
    \             if (b) {\n                    const auto& src = layer(a, b - 1);\n\
    \                    cur.values.push_back(op_(src.at(y, x), src.at(y, x + (S(1)\
    \ << (b - 1)))));\n                } else if (a) {\n                    const\
    \ auto& src = layer(a - 1, 0);\n                    cur.values.push_back(op_(src.at(y,\
    \ x), src.at(y + (S(1) << (a - 1)), x)));\n                } else cur.values.push_back(grid[y][x]);\n\
    \            }\n        }\n    }\n    S height() const { return h_; }\n    S width()\
    \ const { return w_; }\n    std::optional<T> fold(S y0, S x0, S y1, S x1) const\
    \ {\n        if (y0 > y1 || x0 > x1 || y1 > h_ || x1 > w_) throw std::out_of_range(\"\
    RectangleSparseTable range\");\n        if (y0 == y1 || x0 == x1) return std::nullopt;\n\
    \        S a = std::bit_width(y1 - y0) - 1, b = std::bit_width(x1 - x0) - 1;\n\
    \        const auto& s = layer(a, b);\n        const S y = y1 - (S(1) << a), x\
    \ = x1 - (S(1) << b);\n        return op_(op_(s.at(y0, x0), s.at(y0, x)), op_(s.at(y,\
    \ x0), s.at(y, x)));\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/RectangleSparseTable.hpp
  requiredBy:
  - tests/daily_sparse_persistent_statistics.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/RectangleSparseTable.hpp
layout: document
title: "\u9759\u7684\u306A\u9577\u65B9\u5F62\u306E\u6700\u5C0F\u5024\u30FB\u51AA\u7B49\
  \u96C6\u7D04"
---

固定された縦 $H$・横 $W$ の格子に対し、指定した半開長方形の集約を求める。演算は最小値などの結合的・可換・冪等なものとする。

## API

- `RectangleSparseTable<T,Op>(grid,op)`：行列の全行は同じ幅でなければならない。幅が異なれば `std::invalid_argument`。行が 0 本なら幅も 0。表を内部に構築して値を保持するため、元の格子は構築後に破棄・変更できる。
- `fold(y0,x0,y1,x1)`：$[y_0,y_1)\times[x_0,x_1)$ の集約を返す。境界は「行、列、行、列」の順で、範囲内の空長方形は `std::nullopt`。
  逆順や範囲外の境界は `std::out_of_range`（空かどうかの判定より先に検査する）。
- `height()` / `width()`：格子の大きさ。

演算は結合的・可換・冪等で、単位元は不要。最小値・最大値・ビット OR などに使えるが、和には使えない。
演算子は const 呼び出しできること。非空照会では四つの部分長方形を3回の演算で結合する。同じ部分長方形を重複して使う場合もあるので、冪等性が必要。各値のコピーと演算の費用は各 $O(1)$ とする。

## 計算量

$H,W>0$ なら前計算・領域 $O(HW\log H\log W)$、照会 $O(1)$。長さ1の軸ではその対数因子を1とする。
$W=0$ なら表は作らず、入力行の幅確認に $O(H)$ 時間・追加領域は定数。
