---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/independent_set_index.cpp
    title: tests/independent_set_index.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-maximum-independent-set.test.cpp
    title: verify/verify-yosupo-graph/yosupo-maximum-independent-set.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/IndependentSetIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/IndependentSetIndex.hpp
  bundledCode: "#line 2 \"daily/graph/IndependentSetIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/IndependentSetIndex.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass IndependentSetIndex {\npublic:\n    using Mask\
    \ = std::uint64_t;\n    using Score = __int128_t;\n    struct Result { Score score;\
    \ Mask vertices; };\n\nprivate:\n    using R = std::uint32_t;\n    using Size\
    \ = std::size_t;\n    unsigned left_ = 0;\n    Mask full_ = 0, loops_ = 0, positive_\
    \ = 0;\n    std::vector<std::int64_t> weights_;\n    std::vector<Mask> neighbors_;\n\
    \    std::vector<Score> right_score_;\n    std::vector<R> right_mask_;\n\n   \
    \ static bool better(Result a, Result b) {\n        return a.score > b.score ||\
    \ (a.score == b.score && a.vertices < b.vertices);\n    }\n\npublic:\n    IndependentSetIndex(std::span<const\
    \ std::int64_t> weights,\n                        std::span<const std::pair<int,\
    \ int>> edges,\n                        Size max_table_entries = Size(1) << 23)\
    \ {\n        if (weights.size() > 46) throw std::length_error(\"independent set\
    \ supports at most 46 vertices\");\n        const auto n = static_cast<unsigned>(weights.size());\n\
    \        left_ = (n + 1) / 2;\n        const Size states = Size(1) << (n - left_);\n\
    \        if (states > max_table_entries) throw std::length_error(\"independent\
    \ set right table budget exceeded\");\n        full_ = (Mask(1) << n) - 1;\n \
    \       weights_.assign(weights.begin(), weights.end());\n        neighbors_.resize(n);\n\
    \        for (unsigned i = 0; i < n; ++i) if (weights_[i] > 0) positive_ |= Mask(1)\
    \ << i;\n        for (const auto& [u, v] : edges) {\n            if (u < 0 ||\
    \ v < 0 || static_cast<unsigned>(u) >= n || static_cast<unsigned>(v) >= n)\n \
    \               throw std::out_of_range(\"independent set edge endpoint outside\
    \ graph\");\n            if (u == v) loops_ |= Mask(1) << u;\n            else\
    \ {\n                neighbors_[u] |= Mask(1) << v;\n                neighbors_[v]\
    \ |= Mask(1) << u;\n            }\n        }\n        right_score_.resize(states);\n\
    \        right_mask_.resize(states);\n        for (Size s = 1; s < states; ++s)\
    \ {\n            const auto i = std::countr_zero(s);\n            const unsigned\
    \ v = left_ + i;\n            const Size rest = s & (s - 1);\n            Result\
    \ best{right_score_[rest], right_mask_[rest]};\n            if (((positive_ &\
    \ ~loops_) >> v) & 1) {\n                const Size next = rest & ~(neighbors_[v]\
    \ >> left_);\n                const Result include{right_score_[next] + weights_[v],\
    \ right_mask_[next] | (R(1) << i)};\n                if (better(include, best))\
    \ best = include;\n            }\n            right_score_[s] = best.score;\n\
    \            right_mask_[s] = static_cast<R>(best.vertices);\n        }\n    }\n\
    \n    Mask full_mask() const { return full_; }\n\n    std::optional<Result> best(Mask\
    \ allowed, Mask required = 0) const {\n        if ((allowed | required) & ~full_)\n\
    \            throw std::out_of_range(\"independent set query mask outside graph\"\
    );\n        if ((required & ~allowed) || (required & loops_)) return std::nullopt;\n\
    \        Score fixed = 0;\n        Mask free = allowed & positive_ & ~loops_ &\
    \ ~required;\n        for (Mask r = required; r; r &= r - 1) {\n            const\
    \ auto i = std::countr_zero(r);\n            if (neighbors_[i] & required) return\
    \ std::nullopt;\n            fixed += weights_[i];\n            free &= ~neighbors_[i];\n\
    \        }\n        Result answer{fixed, required};\n        const Mask left =\
    \ free & ((Mask(1) << left_) - 1);\n        const auto visit = [&](const auto&\
    \ self, Mask todo, Mask right, Result current) -> void {\n            if (!todo)\
    \ {\n                current.score += right_score_[right];\n                current.vertices\
    \ |= Mask(right_mask_[right]) << left_;\n                if (better(current, answer))\
    \ answer = current;\n                return;\n            }\n            const\
    \ auto i = std::countr_zero(todo);\n            todo &= todo - 1;\n          \
    \  self(self, todo, right, current);\n            self(self, todo & ~neighbors_[i],\
    \ right & ~(neighbors_[i] >> left_),\n                 Result{current.score +\
    \ weights_[i], current.vertices | (Mask(1) << i)});\n        };\n        visit(visit,\
    \ left, free >> left_, answer);\n        return answer;\n    }\n};\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/IndependentSetIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/IndependentSetIndex.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass IndependentSetIndex {\npublic:\n    using Mask\
    \ = std::uint64_t;\n    using Score = __int128_t;\n    struct Result { Score score;\
    \ Mask vertices; };\n\nprivate:\n    using R = std::uint32_t;\n    using Size\
    \ = std::size_t;\n    unsigned left_ = 0;\n    Mask full_ = 0, loops_ = 0, positive_\
    \ = 0;\n    std::vector<std::int64_t> weights_;\n    std::vector<Mask> neighbors_;\n\
    \    std::vector<Score> right_score_;\n    std::vector<R> right_mask_;\n\n   \
    \ static bool better(Result a, Result b) {\n        return a.score > b.score ||\
    \ (a.score == b.score && a.vertices < b.vertices);\n    }\n\npublic:\n    IndependentSetIndex(std::span<const\
    \ std::int64_t> weights,\n                        std::span<const std::pair<int,\
    \ int>> edges,\n                        Size max_table_entries = Size(1) << 23)\
    \ {\n        if (weights.size() > 46) throw std::length_error(\"independent set\
    \ supports at most 46 vertices\");\n        const auto n = static_cast<unsigned>(weights.size());\n\
    \        left_ = (n + 1) / 2;\n        const Size states = Size(1) << (n - left_);\n\
    \        if (states > max_table_entries) throw std::length_error(\"independent\
    \ set right table budget exceeded\");\n        full_ = (Mask(1) << n) - 1;\n \
    \       weights_.assign(weights.begin(), weights.end());\n        neighbors_.resize(n);\n\
    \        for (unsigned i = 0; i < n; ++i) if (weights_[i] > 0) positive_ |= Mask(1)\
    \ << i;\n        for (const auto& [u, v] : edges) {\n            if (u < 0 ||\
    \ v < 0 || static_cast<unsigned>(u) >= n || static_cast<unsigned>(v) >= n)\n \
    \               throw std::out_of_range(\"independent set edge endpoint outside\
    \ graph\");\n            if (u == v) loops_ |= Mask(1) << u;\n            else\
    \ {\n                neighbors_[u] |= Mask(1) << v;\n                neighbors_[v]\
    \ |= Mask(1) << u;\n            }\n        }\n        right_score_.resize(states);\n\
    \        right_mask_.resize(states);\n        for (Size s = 1; s < states; ++s)\
    \ {\n            const auto i = std::countr_zero(s);\n            const unsigned\
    \ v = left_ + i;\n            const Size rest = s & (s - 1);\n            Result\
    \ best{right_score_[rest], right_mask_[rest]};\n            if (((positive_ &\
    \ ~loops_) >> v) & 1) {\n                const Size next = rest & ~(neighbors_[v]\
    \ >> left_);\n                const Result include{right_score_[next] + weights_[v],\
    \ right_mask_[next] | (R(1) << i)};\n                if (better(include, best))\
    \ best = include;\n            }\n            right_score_[s] = best.score;\n\
    \            right_mask_[s] = static_cast<R>(best.vertices);\n        }\n    }\n\
    \n    Mask full_mask() const { return full_; }\n\n    std::optional<Result> best(Mask\
    \ allowed, Mask required = 0) const {\n        if ((allowed | required) & ~full_)\n\
    \            throw std::out_of_range(\"independent set query mask outside graph\"\
    );\n        if ((required & ~allowed) || (required & loops_)) return std::nullopt;\n\
    \        Score fixed = 0;\n        Mask free = allowed & positive_ & ~loops_ &\
    \ ~required;\n        for (Mask r = required; r; r &= r - 1) {\n            const\
    \ auto i = std::countr_zero(r);\n            if (neighbors_[i] & required) return\
    \ std::nullopt;\n            fixed += weights_[i];\n            free &= ~neighbors_[i];\n\
    \        }\n        Result answer{fixed, required};\n        const Mask left =\
    \ free & ((Mask(1) << left_) - 1);\n        const auto visit = [&](const auto&\
    \ self, Mask todo, Mask right, Result current) -> void {\n            if (!todo)\
    \ {\n                current.score += right_score_[right];\n                current.vertices\
    \ |= Mask(right_mask_[right]) << left_;\n                if (better(current, answer))\
    \ answer = current;\n                return;\n            }\n            const\
    \ auto i = std::countr_zero(todo);\n            todo &= todo - 1;\n          \
    \  self(self, todo, right, current);\n            self(self, todo & ~neighbors_[i],\
    \ right & ~(neighbors_[i] >> left_),\n                 Result{current.score +\
    \ weights_[i], current.vertices | (Mask(1) << i)});\n        };\n        visit(visit,\
    \ left, free >> left_, answer);\n        return answer;\n    }\n};\n\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/IndependentSetIndex.hpp
  requiredBy:
  - tests/independent_set_index.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-maximum-independent-set.test.cpp
documentation_of: daily/graph/IndependentSetIndex.hpp
layout: document
title: "\u6700\u5927\u91CD\u307F\u72EC\u7ACB\u96C6\u5408\uFF08\u5FC5\u9808\u30FB\u7981\
  \u6B62\u9802\u70B9\u5236\u7D04\uFF09"
---

小さい無向グラフで、使用を許す頂点と必ず使用する頂点を指定して、
重みの合計が最大になる独立集合を求めます。グラフと重みを固定した複数の照会に使えます。

## API

`eez::daily::IndependentSetIndex(weights, edges, max_table_entries)` を構築します。
`weights` は頂点順の64ビット符号付き整数列、`edges` は0-index の無向端点対です。
0頂点から46頂点までを扱います。並行辺は1本と同じで、自己ループを持つ頂点は選べません。

- `full_mask()`：全頂点の `uint64_t` マスク。第 i ビットが頂点 i です。
- `best(allowed, required=0)`：最大重み `score`（`__int128_t`）と選択頂点マスク `vertices`。
  同じ最大重みなら、数値として最小のマスクを返します。
  必須頂点が許可マスク外・自己ループ付き・互いに隣接のいずれかなら `std::nullopt`。
  両マスクとも頂点集合の範囲外に 1 がある場合は、制約の両立を調べる前に例外。
- 構築時の `max_table_entries` は右半分の前処理表の上限で、既定は $2^{23}$ 項目。頂点数と表の上限を先に検査し、辺端点を検査してから表を確保する。
  空グラフでも表を 1 項目作る。上限や頂点数制限を超える場合は `std::length_error`、範囲外の端点やビットは `std::out_of_range` です。

```cpp
#include "daily/graph/IndependentSetIndex.hpp"
#include <cassert>
#include <cstdint>
#include <utility>
#include <vector>

int main() {
    const std::vector<std::int64_t> w{4, 7, -2, 4};
    const std::vector<std::pair<int, int>> edges{ {0, 1}, {1, 3} };
    const eez::daily::IndependentSetIndex index(w, edges);
    const auto a = index.best(index.full_mask());
    assert(a && a->score == 8 && a->vertices == 9); // 頂点 0, 3
    const auto b = index.best(index.full_mask(), 4);
    assert(b && b->score == 6 && b->vertices == 13); // さらに頂点 2
    assert(!index.best(index.full_mask(), 3)); // 0 と 1 は隣接
}
```

## 計算量

頂点を左 L 個と右 R 個（R は n の半分を切り捨て）に分けます。
右側の全ての許可部分集合について、1頂点を含める場合と含めない場合を比較して表を作ります。
照会では必須頂点とその隣接頂点を処理し、左側の残りを選ぶごとに右側の表を使います。
必須頂点は重みが負でも採用する。必須がなければ空集合も候補で、全ての重みが非正なら空集合になる。
重みが非正の非必須頂点は、削除しても重みが減らずマスクが小さくなるので探索から除けます。

前処理時間は O(n+m+2^R)、保存メモリは O(n+2^R) です。
右側の二つの配列の要素は1項目あたり16バイトと4バイトで、46頂点では表だけで160 MiB。左側の候補数が多いと各照会も指数時間で、46頂点なら高速という保証はない。
1照会の時間は、左側に残る選択候補数 f に対し O(n+2^f) です。
GCC / Clang の128ビット整数拡張を使います。

検証：[Maximum Independent Set](https://judge.yosupo.jp/problem/maximum_independent_set)（単位重み・全頂点許可）。
重みと必須条件は、独立した部分集合全探索で検証します。
