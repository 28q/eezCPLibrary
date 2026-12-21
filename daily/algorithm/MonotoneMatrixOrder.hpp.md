---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_monotone_matrix_order.cpp
    title: tests/daily_monotone_matrix_order.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneMatrixOrder.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneMatrixOrder.hpp
  bundledCode: "#line 2 \"daily/algorithm/MonotoneMatrixOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneMatrixOrder.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <functional>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n\
    #include <type_traits>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Access, class Less = std::less<>>\nclass MonotoneMatrixOrder\
    \ {\n    using U = std::uint64_t;\npublic:\n    using Value = std::remove_cvref_t<std::invoke_result_t<const\
    \ Access&, std::size_t, std::size_t>>;\n    struct Cell {\n        std::size_t\
    \ row, column;\n    };\n    struct Rank {\n        U less, equal;\n        std::optional<Cell>\
    \ first_equal;\n    };\n    struct Selection {\n        Value value;\n       \
    \ Rank ranks;\n    };\n\n    MonotoneMatrixOrder(std::size_t rows, std::size_t\
    \ columns, Access access, Less less = {})\n        : access_(std::move(access)),\
    \ less_(std::move(less)),\n          h_(std::min(rows,columns)), w_(std::max(rows,columns)),\
    \ transpose_(rows > columns) {\n        if (h_ && w_ > std::numeric_limits<U>::max()\
    \ / h_)\n            throw std::length_error(\"MonotoneMatrixOrder size\");\n\
    \    }\n\n    U size() const { return static_cast<U>(h_) * w_; }\n\n    U count_less(const\
    \ Value& bound) const { return cut<false>(bound); }\n\n    U count_band(const\
    \ Value& low, const Value& high) const {\n        if (less_(high,low)) return\
    \ 0;\n        return cut<true>(high) - cut<false>(low);\n    }\n\n    Rank rank(const\
    \ Value& bound) const {\n        std::vector<std::size_t> lower(h_), upper(h_);\n\
    \        const auto a = cut<false>(bound,&lower), b = cut<true>(bound,&upper);\n\
    \        return summarize(a,b,lower,upper);\n    }\n\n    std::optional<Selection>\
    \ kth(U k) const {\n        if (k >= size()) return std::nullopt;\n        std::vector<std::size_t>\
    \ start(h_,0), stop(h_,w_), lower(h_), upper(h_);\n        struct Candidate {\
    \ Value value; U weight; };\n        std::vector<Candidate> pivots;\n        pivots.reserve(h_);\n\
    \        while (true) {\n            pivots.clear();\n            U active = 0;\n\
    \            for (std::size_t i = 0; i < h_; ++i) if (start[i] < stop[i]) {\n\
    \                const auto width = stop[i] - start[i];\n                pivots.push_back({get(i,start[i]+width/2),\
    \ static_cast<U>(width)});\n                active += width;\n            }\n\
    \            std::sort(pivots.begin(),pivots.end(),[&](const Candidate& a,const\
    \ Candidate& b) {\n                return less_(a.value,b.value);\n          \
    \  });\n            U cumulative = 0;\n            std::size_t p = 0;\n      \
    \      while ((cumulative += pivots[p].weight) <= active/2) ++p;\n           \
    \ const auto& pivot = pivots[p].value;\n\n            const U a = cut<false>(pivot,&lower),\
    \ b = cut<true>(pivot,&upper);\n            if (k < a) {\n                for\
    \ (std::size_t i = 0; i < h_; ++i) stop[i] = std::max(start[i],std::min(stop[i],lower[i]));\n\
    \            } else if (k >= b) {\n                for (std::size_t i = 0; i <\
    \ h_; ++i) start[i] = std::min(stop[i],std::max(start[i],upper[i]));\n       \
    \     } else {\n                auto ranks = summarize(a,b,lower,upper);\n   \
    \             // Equivalent values under Less need not be identical; return the\
    \ witness's value.\n                const auto witness = *ranks.first_equal;\n\
    \                return Selection{std::invoke(access_,witness.row,witness.column),ranks};\n\
    \            }\n        }\n    }\n\nprivate:\n    Access access_;\n    Less less_;\n\
    \    std::size_t h_, w_;\n    bool transpose_;\n\n    decltype(auto) get(std::size_t\
    \ i, std::size_t j) const {\n        return transpose_ ? std::invoke(access_,j,i)\
    \ : std::invoke(access_,i,j);\n    }\n\n    template<bool Inclusive>\n    U cut(const\
    \ Value& value, std::vector<std::size_t>* boundary = nullptr) const {\n      \
    \  if (!h_) return 0;\n        const auto before = [&](std::size_t i,std::size_t\
    \ j) {\n            if constexpr (Inclusive) return !less_(value,get(i,j));\n\
    \            else return less_(get(i,j),value);\n        };\n        U sum = 0;\n\
    \        std::size_t reach = w_;\n        const bool bisect = static_cast<std::size_t>(std::bit_width(w_))\
    \ <= w_/h_;\n        for (std::size_t i = 0; i < h_; ++i) {\n            if (bisect)\
    \ {\n                std::size_t lo = 0, hi = reach;\n                while (lo\
    \ < hi) {\n                    const auto m = lo+(hi-lo)/2;\n                \
    \    if (before(i,m)) lo = m+1;\n                    else hi = m;\n          \
    \      }\n                reach = lo;\n            } else {\n                while\
    \ (reach && !before(i,reach-1)) --reach;\n            }\n            if (boundary)\
    \ (*boundary)[i] = reach;\n            sum += reach;\n        }\n        return\
    \ sum;\n    }\n\n    Rank summarize(U a, U b, const std::vector<std::size_t>&\
    \ lower,\n                   const std::vector<std::size_t>& upper) const {\n\
    \        Rank answer{a,b-a,std::nullopt};\n        for (std::size_t i = 0; i <\
    \ h_; ++i) if (lower[i] < upper[i]) {\n            const Cell c = transpose_ ?\
    \ Cell{lower[i],i} : Cell{i,lower[i]};\n            if (!answer.first_equal ||\
    \ std::pair{c.row,c.column} <\n                std::pair{answer.first_equal->row,answer.first_equal->column})\
    \ answer.first_equal = c;\n        }\n        return answer;\n    }\n};\n\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneMatrixOrder.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneMatrixOrder.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <functional>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n\
    #include <type_traits>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Access, class Less = std::less<>>\nclass MonotoneMatrixOrder\
    \ {\n    using U = std::uint64_t;\npublic:\n    using Value = std::remove_cvref_t<std::invoke_result_t<const\
    \ Access&, std::size_t, std::size_t>>;\n    struct Cell {\n        std::size_t\
    \ row, column;\n    };\n    struct Rank {\n        U less, equal;\n        std::optional<Cell>\
    \ first_equal;\n    };\n    struct Selection {\n        Value value;\n       \
    \ Rank ranks;\n    };\n\n    MonotoneMatrixOrder(std::size_t rows, std::size_t\
    \ columns, Access access, Less less = {})\n        : access_(std::move(access)),\
    \ less_(std::move(less)),\n          h_(std::min(rows,columns)), w_(std::max(rows,columns)),\
    \ transpose_(rows > columns) {\n        if (h_ && w_ > std::numeric_limits<U>::max()\
    \ / h_)\n            throw std::length_error(\"MonotoneMatrixOrder size\");\n\
    \    }\n\n    U size() const { return static_cast<U>(h_) * w_; }\n\n    U count_less(const\
    \ Value& bound) const { return cut<false>(bound); }\n\n    U count_band(const\
    \ Value& low, const Value& high) const {\n        if (less_(high,low)) return\
    \ 0;\n        return cut<true>(high) - cut<false>(low);\n    }\n\n    Rank rank(const\
    \ Value& bound) const {\n        std::vector<std::size_t> lower(h_), upper(h_);\n\
    \        const auto a = cut<false>(bound,&lower), b = cut<true>(bound,&upper);\n\
    \        return summarize(a,b,lower,upper);\n    }\n\n    std::optional<Selection>\
    \ kth(U k) const {\n        if (k >= size()) return std::nullopt;\n        std::vector<std::size_t>\
    \ start(h_,0), stop(h_,w_), lower(h_), upper(h_);\n        struct Candidate {\
    \ Value value; U weight; };\n        std::vector<Candidate> pivots;\n        pivots.reserve(h_);\n\
    \        while (true) {\n            pivots.clear();\n            U active = 0;\n\
    \            for (std::size_t i = 0; i < h_; ++i) if (start[i] < stop[i]) {\n\
    \                const auto width = stop[i] - start[i];\n                pivots.push_back({get(i,start[i]+width/2),\
    \ static_cast<U>(width)});\n                active += width;\n            }\n\
    \            std::sort(pivots.begin(),pivots.end(),[&](const Candidate& a,const\
    \ Candidate& b) {\n                return less_(a.value,b.value);\n          \
    \  });\n            U cumulative = 0;\n            std::size_t p = 0;\n      \
    \      while ((cumulative += pivots[p].weight) <= active/2) ++p;\n           \
    \ const auto& pivot = pivots[p].value;\n\n            const U a = cut<false>(pivot,&lower),\
    \ b = cut<true>(pivot,&upper);\n            if (k < a) {\n                for\
    \ (std::size_t i = 0; i < h_; ++i) stop[i] = std::max(start[i],std::min(stop[i],lower[i]));\n\
    \            } else if (k >= b) {\n                for (std::size_t i = 0; i <\
    \ h_; ++i) start[i] = std::min(stop[i],std::max(start[i],upper[i]));\n       \
    \     } else {\n                auto ranks = summarize(a,b,lower,upper);\n   \
    \             // Equivalent values under Less need not be identical; return the\
    \ witness's value.\n                const auto witness = *ranks.first_equal;\n\
    \                return Selection{std::invoke(access_,witness.row,witness.column),ranks};\n\
    \            }\n        }\n    }\n\nprivate:\n    Access access_;\n    Less less_;\n\
    \    std::size_t h_, w_;\n    bool transpose_;\n\n    decltype(auto) get(std::size_t\
    \ i, std::size_t j) const {\n        return transpose_ ? std::invoke(access_,j,i)\
    \ : std::invoke(access_,i,j);\n    }\n\n    template<bool Inclusive>\n    U cut(const\
    \ Value& value, std::vector<std::size_t>* boundary = nullptr) const {\n      \
    \  if (!h_) return 0;\n        const auto before = [&](std::size_t i,std::size_t\
    \ j) {\n            if constexpr (Inclusive) return !less_(value,get(i,j));\n\
    \            else return less_(get(i,j),value);\n        };\n        U sum = 0;\n\
    \        std::size_t reach = w_;\n        const bool bisect = static_cast<std::size_t>(std::bit_width(w_))\
    \ <= w_/h_;\n        for (std::size_t i = 0; i < h_; ++i) {\n            if (bisect)\
    \ {\n                std::size_t lo = 0, hi = reach;\n                while (lo\
    \ < hi) {\n                    const auto m = lo+(hi-lo)/2;\n                \
    \    if (before(i,m)) lo = m+1;\n                    else hi = m;\n          \
    \      }\n                reach = lo;\n            } else {\n                while\
    \ (reach && !before(i,reach-1)) --reach;\n            }\n            if (boundary)\
    \ (*boundary)[i] = reach;\n            sum += reach;\n        }\n        return\
    \ sum;\n    }\n\n    Rank summarize(U a, U b, const std::vector<std::size_t>&\
    \ lower,\n                   const std::vector<std::size_t>& upper) const {\n\
    \        Rank answer{a,b-a,std::nullopt};\n        for (std::size_t i = 0; i <\
    \ h_; ++i) if (lower[i] < upper[i]) {\n            const Cell c = transpose_ ?\
    \ Cell{lower[i],i} : Cell{i,lower[i]};\n            if (!answer.first_equal ||\
    \ std::pair{c.row,c.column} <\n                std::pair{answer.first_equal->row,answer.first_equal->column})\
    \ answer.first_equal = c;\n        }\n        return answer;\n    }\n};\n\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MonotoneMatrixOrder.hpp
  requiredBy:
  - tests/daily_monotone_matrix_order.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MonotoneMatrixOrder.hpp
layout: document
title: "\u884C\u30FB\u5217\u5358\u8ABF\u884C\u5217\u306E\u9806\u4F4D\u3068\u7B2C k\
  \ \u8981\u7D20"
---

すべての行と列が同じ比較順で非減少な行列が与えられる。
指定値より前にある要素数、同値の要素数、閉値域の要素数、重複を含む第 $k$ 値を求める。
同値のセルが複数ある場合は、行番号・列番号の組が辞書順最小のセルも求める。

セルの値は関数で与えるため、行列そのものを格納しなくてよい。
値に対しては比較だけを行い、加減算や数値の中点を使わない。

## API

- `MonotoneMatrixOrder(rows,cols,access,less)`：行数・列数、値を返す `access(i,j)`、順序を定める比較器で構築する。
  既定は `std::less<>`。セルの添字は $0$ 始まり。
- `size()`：全セル数。
- `count_less(x)`：比較順で $x$ より前にあるセルの数。
- `count_band(low,high)`：比較順で閉区間 $[\mathrm{low},\mathrm{high}]$ に入るセルの数。上下逆なら $0$。
- `rank(x)`： `less`（前にあるセル数）、 `equal`（比較器で同値のセル数）、 `first_equal`（最初の同値セル）。
- `kth(k)`： $0$ 始まりの第 $k$ 値と、その値の `Rank`。範囲外なら `nullopt`。
  値は同値セルのうち `first_equal` にある値を返す。

行・列の単調性は呼び出し側で保証する。比較器は狭義弱順序で、値参照の結果は照会中に変化してはならない。
セル数は `uint64_t` に収まる必要がある。値はコピー可能で、ソート可能な通常の値型を使う。

## 計算量

小さい方の次元を $H$、大きい方を $W$、セル数を $P=HW$ とする。
以下ではセル参照と値比較を $O(1)$ とする。$P\le1$ の照会と、$H\le1$ の追加ソートは定数時間。

- 個数照会と順位は $O(\min(H+W,\,H\log W))$。個数照会の追加領域 $O(1)$、順位の追加領域 $O(H)$。
- 第 $k$ 値は上記の順位照会と行ごとの候補のソートを $O(\log P)$ 回行う。
  各回の追加ソートは $O(H\log H)$、追加領域は全体で $O(H)$。

行ごとに残っている候補セルの中央を取り、その行の残数で重み付けした中央値を試す。
答えがこの値と同値でなければ、残ったセルの定数割合を除ける。
単調境界は階段状にたどり、横長の場合は行ごとの二分探索に切り替える。

## Verify

[LeetCode 378 - Kth Smallest Element in a Sorted Matrix](https://leetcode.com/problems/kth-smallest-element-in-a-sorted-matrix/)
は、与えられた正方行列について第 $k$ 値のみを求める場合。
