---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dynamic_range_xor_basis.cpp
    title: tests/daily_dynamic_range_xor_basis.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicRangeXorBasis.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicRangeXorBasis.hpp
  bundledCode: "#line 2 \"daily/data-structure/DynamicRangeXorBasis.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicRangeXorBasis.hpp.html\n\
    #include <array>\n#include <bit>\n#include <concepts>\n#include <cstddef>\n#include\
    \ <limits>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\ntemplate<std::unsigned_integral UInt>\n\
    requires (!std::same_as<UInt, bool>)\nclass DynamicRangeXorBasis {\n    static\
    \ constexpr int W = std::numeric_limits<UInt>::digits;\npublic:\n    class Basis\
    \ {\n        friend class DynamicRangeXorBasis;\n        std::array<UInt, W> pivot_{};\n\
    \        std::size_t length_ = 0;\n        int rank_ = 0;\n\n        void insert(UInt\
    \ x) {\n            while (x) {\n                const int b = std::bit_width(x)\
    \ - 1;\n                if (!pivot_[b]) {\n                    pivot_[b] = x;\n\
    \                    ++rank_;\n                    return;\n                }\n\
    \                x ^= pivot_[b];\n            }\n        }\n\n        void join(const\
    \ Basis& rhs) {\n            if (rank_ == W) return;\n            if (rhs.rank_\
    \ == W) {\n                pivot_ = rhs.pivot_;\n                rank_ = W;\n\
    \                return;\n            }\n            for (const UInt x : rhs.pivot_)\
    \ insert(x);\n        }\n\n    public:\n        int rank() const { return rank_;\
    \ }\n\n        bool contains(UInt x) const {\n            while (x) {\n      \
    \          const int b = std::bit_width(x) - 1;\n                if (!pivot_[b])\
    \ return false;\n                x ^= pivot_[b];\n            }\n            return\
    \ true;\n        }\n\n        // Every reachable target is attained by exactly\
    \ 2^exponent index subsets.\n        std::optional<std::size_t> multiplicity_exponent(UInt\
    \ target, UInt seed = 0) const {\n            if (!contains(static_cast<UInt>(target\
    \ ^ seed))) return std::nullopt;\n            return length_ - rank_;\n      \
    \  }\n\n        UInt minimum(UInt seed = 0) const {\n            for (int b =\
    \ W - 1; b >= 0; --b)\n                if (static_cast<UInt>(seed ^ pivot_[b])\
    \ < seed) seed ^= pivot_[b];\n            return seed;\n        }\n\n        UInt\
    \ maximum(UInt seed = 0) const {\n            for (int b = W - 1; b >= 0; --b)\n\
    \                if (static_cast<UInt>(seed ^ pivot_[b]) > seed) seed ^= pivot_[b];\n\
    \            return seed;\n        }\n\n        // k indexes distinct unsigned\
    \ values of seed XOR subset XOR.\n        std::optional<UInt> kth(UInt k, UInt\
    \ seed = 0) const {\n            if (rank_ < W && (k >> rank_)) return std::nullopt;\n\
    \            int remaining = rank_;\n            for (int b = W - 1; b >= 0; --b)\
    \ if (pivot_[b]) {\n                const bool want = (k >> --remaining) & UInt{1};\n\
    \                if (want != static_cast<bool>((seed >> b) & UInt{1})) seed ^=\
    \ pivot_[b];\n            }\n            return seed;\n        }\n\n        UInt\
    \ count_less(UInt bound, UInt seed = 0) const {\n            UInt answer = 0;\n\
    \            // While higher bits match, a free pivot splits completions equally.\n\
    \            // At a fixed bit, the number of remaining pivots is at most W -\
    \ 1.\n            int remaining = rank_;\n            for (int b = W - 1; b >=\
    \ 0; --b) {\n                const bool wanted = (bound >> b) & UInt{1};\n   \
    \             const bool current = (seed >> b) & UInt{1};\n                if\
    \ (pivot_[b]) {\n                    --remaining;\n                    if (wanted)\
    \ answer += static_cast<UInt>(UInt{1} << remaining);\n                    if (wanted\
    \ != current) seed ^= pivot_[b];\n                } else if (wanted != current)\
    \ {\n                    if (wanted) answer += static_cast<UInt>(UInt{1} << remaining);\n\
    \                    return answer;\n                }\n            }\n      \
    \      return answer;\n        }\n    };\n\n    explicit DynamicRangeXorBasis(std::vector<UInt>\
    \ values, std::size_t block_size = W)\n        : values_(std::move(values)), block_(block_size)\
    \ {\n        if (!block_) throw std::invalid_argument(\"DynamicRangeXorBasis block\
    \ size\");\n        const std::size_t blocks = size() / block_ + (size() % block_\
    \ != 0);\n        while (base_ < blocks) {\n            if (base_ > tree_.max_size()\
    \ / 4) throw std::length_error(\"DynamicRangeXorBasis size\");\n            base_\
    \ *= 2;\n        }\n        tree_.resize(base_ * 2);\n        for (std::size_t\
    \ i = 0; i < blocks; ++i) rebuild(i);\n        for (std::size_t i = base_ - 1;\
    \ i; --i) pull(i);\n    }\n\n    std::size_t size() const { return values_.size();\
    \ }\n    UInt get(std::size_t i) const { return values_.at(i); }\n    void set(std::size_t\
    \ i, UInt x) {\n        if (values_.at(i) == x) return;\n        values_[i] =\
    \ x;\n        const std::size_t block_index = i / block_;\n        rebuild(block_index);\n\
    \        for (std::size_t p = (base_ + block_index) / 2; p; p /= 2) pull(p);\n\
    \    }\n\n    Basis query(std::size_t l, std::size_t r) const {\n        if (l\
    \ > r || r > size()) throw std::out_of_range(\"DynamicRangeXorBasis range\");\n\
    \        Basis ans;\n        const std::size_t first = l / block_ + (l % block_\
    \ != 0);\n        const std::size_t last = r / block_;\n        if (first >= last)\
    \ {\n            for (std::size_t i = l; i < r; ++i) ans.insert(values_[i]);\n\
    \            ans.length_ = r - l;\n            return ans;\n        }\n      \
    \  for (std::size_t i = l; i < first * block_; ++i) ans.insert(values_[i]);\n\
    \        for (std::size_t i = last * block_; i < r; ++i) ans.insert(values_[i]);\n\
    \        for (std::size_t a = first + base_, b = last + base_; a < b; a /= 2,\
    \ b /= 2) {\n            if (a % 2) ans.join(tree_[a++]);\n            if (b %\
    \ 2) ans.join(tree_[--b]);\n        }\n        ans.length_ = r - l;\n        return\
    \ ans;\n    }\n\nprivate:\n    std::vector<UInt> values_;\n    std::size_t block_,\
    \ base_ = 1;\n    std::vector<Basis> tree_;\n\n    void pull(std::size_t p) {\n\
    \        tree_[p] = tree_[2 * p];\n        tree_[p].join(tree_[2 * p + 1]);\n\
    \    }\n\n    void rebuild(std::size_t b) {\n        Basis next;\n        const\
    \ std::size_t l = b * block_;\n        const std::size_t length = (size() - l\
    \ < block_) ? size() - l : block_;\n        for (std::size_t i = l; i < l + length;\
    \ ++i) next.insert(values_[i]);\n        tree_[base_ + b] = next;\n    }\n};\n\
    \n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicRangeXorBasis.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicRangeXorBasis.hpp.html\n\
    #include <array>\n#include <bit>\n#include <concepts>\n#include <cstddef>\n#include\
    \ <limits>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\ntemplate<std::unsigned_integral UInt>\n\
    requires (!std::same_as<UInt, bool>)\nclass DynamicRangeXorBasis {\n    static\
    \ constexpr int W = std::numeric_limits<UInt>::digits;\npublic:\n    class Basis\
    \ {\n        friend class DynamicRangeXorBasis;\n        std::array<UInt, W> pivot_{};\n\
    \        std::size_t length_ = 0;\n        int rank_ = 0;\n\n        void insert(UInt\
    \ x) {\n            while (x) {\n                const int b = std::bit_width(x)\
    \ - 1;\n                if (!pivot_[b]) {\n                    pivot_[b] = x;\n\
    \                    ++rank_;\n                    return;\n                }\n\
    \                x ^= pivot_[b];\n            }\n        }\n\n        void join(const\
    \ Basis& rhs) {\n            if (rank_ == W) return;\n            if (rhs.rank_\
    \ == W) {\n                pivot_ = rhs.pivot_;\n                rank_ = W;\n\
    \                return;\n            }\n            for (const UInt x : rhs.pivot_)\
    \ insert(x);\n        }\n\n    public:\n        int rank() const { return rank_;\
    \ }\n\n        bool contains(UInt x) const {\n            while (x) {\n      \
    \          const int b = std::bit_width(x) - 1;\n                if (!pivot_[b])\
    \ return false;\n                x ^= pivot_[b];\n            }\n            return\
    \ true;\n        }\n\n        // Every reachable target is attained by exactly\
    \ 2^exponent index subsets.\n        std::optional<std::size_t> multiplicity_exponent(UInt\
    \ target, UInt seed = 0) const {\n            if (!contains(static_cast<UInt>(target\
    \ ^ seed))) return std::nullopt;\n            return length_ - rank_;\n      \
    \  }\n\n        UInt minimum(UInt seed = 0) const {\n            for (int b =\
    \ W - 1; b >= 0; --b)\n                if (static_cast<UInt>(seed ^ pivot_[b])\
    \ < seed) seed ^= pivot_[b];\n            return seed;\n        }\n\n        UInt\
    \ maximum(UInt seed = 0) const {\n            for (int b = W - 1; b >= 0; --b)\n\
    \                if (static_cast<UInt>(seed ^ pivot_[b]) > seed) seed ^= pivot_[b];\n\
    \            return seed;\n        }\n\n        // k indexes distinct unsigned\
    \ values of seed XOR subset XOR.\n        std::optional<UInt> kth(UInt k, UInt\
    \ seed = 0) const {\n            if (rank_ < W && (k >> rank_)) return std::nullopt;\n\
    \            int remaining = rank_;\n            for (int b = W - 1; b >= 0; --b)\
    \ if (pivot_[b]) {\n                const bool want = (k >> --remaining) & UInt{1};\n\
    \                if (want != static_cast<bool>((seed >> b) & UInt{1})) seed ^=\
    \ pivot_[b];\n            }\n            return seed;\n        }\n\n        UInt\
    \ count_less(UInt bound, UInt seed = 0) const {\n            UInt answer = 0;\n\
    \            // While higher bits match, a free pivot splits completions equally.\n\
    \            // At a fixed bit, the number of remaining pivots is at most W -\
    \ 1.\n            int remaining = rank_;\n            for (int b = W - 1; b >=\
    \ 0; --b) {\n                const bool wanted = (bound >> b) & UInt{1};\n   \
    \             const bool current = (seed >> b) & UInt{1};\n                if\
    \ (pivot_[b]) {\n                    --remaining;\n                    if (wanted)\
    \ answer += static_cast<UInt>(UInt{1} << remaining);\n                    if (wanted\
    \ != current) seed ^= pivot_[b];\n                } else if (wanted != current)\
    \ {\n                    if (wanted) answer += static_cast<UInt>(UInt{1} << remaining);\n\
    \                    return answer;\n                }\n            }\n      \
    \      return answer;\n        }\n    };\n\n    explicit DynamicRangeXorBasis(std::vector<UInt>\
    \ values, std::size_t block_size = W)\n        : values_(std::move(values)), block_(block_size)\
    \ {\n        if (!block_) throw std::invalid_argument(\"DynamicRangeXorBasis block\
    \ size\");\n        const std::size_t blocks = size() / block_ + (size() % block_\
    \ != 0);\n        while (base_ < blocks) {\n            if (base_ > tree_.max_size()\
    \ / 4) throw std::length_error(\"DynamicRangeXorBasis size\");\n            base_\
    \ *= 2;\n        }\n        tree_.resize(base_ * 2);\n        for (std::size_t\
    \ i = 0; i < blocks; ++i) rebuild(i);\n        for (std::size_t i = base_ - 1;\
    \ i; --i) pull(i);\n    }\n\n    std::size_t size() const { return values_.size();\
    \ }\n    UInt get(std::size_t i) const { return values_.at(i); }\n    void set(std::size_t\
    \ i, UInt x) {\n        if (values_.at(i) == x) return;\n        values_[i] =\
    \ x;\n        const std::size_t block_index = i / block_;\n        rebuild(block_index);\n\
    \        for (std::size_t p = (base_ + block_index) / 2; p; p /= 2) pull(p);\n\
    \    }\n\n    Basis query(std::size_t l, std::size_t r) const {\n        if (l\
    \ > r || r > size()) throw std::out_of_range(\"DynamicRangeXorBasis range\");\n\
    \        Basis ans;\n        const std::size_t first = l / block_ + (l % block_\
    \ != 0);\n        const std::size_t last = r / block_;\n        if (first >= last)\
    \ {\n            for (std::size_t i = l; i < r; ++i) ans.insert(values_[i]);\n\
    \            ans.length_ = r - l;\n            return ans;\n        }\n      \
    \  for (std::size_t i = l; i < first * block_; ++i) ans.insert(values_[i]);\n\
    \        for (std::size_t i = last * block_; i < r; ++i) ans.insert(values_[i]);\n\
    \        for (std::size_t a = first + base_, b = last + base_; a < b; a /= 2,\
    \ b /= 2) {\n            if (a % 2) ans.join(tree_[a++]);\n            if (b %\
    \ 2) ans.join(tree_[--b]);\n        }\n        ans.length_ = r - l;\n        return\
    \ ans;\n    }\n\nprivate:\n    std::vector<UInt> values_;\n    std::size_t block_,\
    \ base_ = 1;\n    std::vector<Basis> tree_;\n\n    void pull(std::size_t p) {\n\
    \        tree_[p] = tree_[2 * p];\n        tree_[p].join(tree_[2 * p + 1]);\n\
    \    }\n\n    void rebuild(std::size_t b) {\n        Basis next;\n        const\
    \ std::size_t l = b * block_;\n        const std::size_t length = (size() - l\
    \ < block_) ? size() - l : block_;\n        for (std::size_t i = l; i < l + length;\
    \ ++i) next.insert(values_[i]);\n        tree_[base_ + b] = next;\n    }\n};\n\
    \n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/DynamicRangeXorBasis.hpp
  requiredBy:
  - tests/daily_dynamic_range_xor_basis.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/DynamicRangeXorBasis.hpp
layout: document
title: "\u70B9\u66F4\u65B0\u3064\u304D\u533A\u9593\u90E8\u5206\u96C6\u5408 XOR \u57FA\
  \u5E95"
---

非負整数列と、要素の置換・区間照会が与えられる。
区間内の添字部分集合を選んで作れる XOR の集合から、最小・最大値、昇順の第 $k$ 値、
指定値未満の種類数を求める。指定値を作る添字部分集合の個数も、2 の指数として求める。

区間外の要素は使わない。空集合の XOR は $0$ とする。
同値の要素も異なる添字なら、部分集合の選び方を別に数える。

## API

- `DynamicRangeXorBasis<UInt>(values, block_size)`：値列から構築する。 `UInt` は符号なし整数型で、 `bool` は対象外。
- `set(i,x)`：第 $i$ 要素を置換する。 `get(i)`：第 $i$ 要素。 `size()`：列の長さ。
- `query(l,r)`：半開区間 $[l,r)$ に対する `Basis` を値で返す。空区間の基底はランク $0$ で、作れる値は $0$ のみ。基底は元の構造を破棄しても使える。範囲外の添字・区間は `std::out_of_range`、幅 $0$ は `std::invalid_argument`。
- `basis.rank()`：部分集合 XOR が張る二元線形空間の次元。異なる値は $2^{\mathrm{rank}}$ 種類。
- `basis.contains(x)`： $x$ が作れるか。
- `basis.minimum(seed)`、 `basis.maximum(seed)`：各部分集合 XOR に `seed` を XOR した結果の最小・最大値。
- `basis.kth(k,seed)`：同じ結果の異なる値を昇順に並べた $0$ 始まり第 $k$ 値。範囲外なら `nullopt`。
- `basis.count_less(x,seed)`：同じ結果のうち $x$ 未満の異なる値の個数。
- `basis.multiplicity_exponent(x,seed)`：結果が $x$ になる部分集合の個数が $2^d$ なら $d$、作れなければ `nullopt`。指数 $d$ は照会区間の長さからランクを引いた値。`contains(x)` は `seed` なしの検査であり、シフト後の値の存在判定には `contains(x ^ seed)` を使う。

`seed` の既定値は $0$。更新前に取得した `Basis` は更新の影響を受けない。
全ビットが自由でも、最小値側から `UInt` が表せる全ての順位を問い合わせられる。
部分集合自体は復元しない。要素数の増減や区間一括更新には非対応。

## 計算量

型のビット数を $W$、ブロック幅を $S$、ブロック数を $M=\lceil N/S\rceil$ とする。既定値は $S=W$。

- 構築 $O(NW+MW^2+W)$、領域 $O(N+(M+1)W)$。空列でも木には固定幅の基底を用意する。
- 点置換・区間基底の取得 $O(SW+W^2\log(M+1))$。同値への置換は定数時間、空区間の基底取得は初期化に $O(W)$。
- 取得済み基底に対する次元照会 $O(1)$、その他の照会 $O(W)$。

ブロックの両端は直接消去し、完全なブロックの基底は木で合成する。
上位ビットから見て基底にそのビットを切り替えるピボットがあれば、
その桁を固定したときの候補数は半分になる。順位照会はこの二分を使う。
