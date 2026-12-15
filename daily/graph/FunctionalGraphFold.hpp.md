---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/functional_graph_fold.cpp
    title: tests/functional_graph_fold.cpp
  - icon: ':warning:'
    path: verify/custom/functional_graph_fold.cpp
    title: verify/custom/functional_graph_fold.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://github.com/28q/eezCPLibrary
  bundledCode: "#line 2 \"daily/graph/FunctionalGraphFold.hpp\"\n// eez CP Library:\
    \ https://github.com/28q/eezCPLibrary\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ T, class Combine>\nclass FunctionalGraphFold {\n    using U = std::uint64_t;\n\
    \    using Size = std::size_t;\n    struct Vertex { int depth = 0, jump = 0, cycle\
    \ = -1, pos = 0; };\n    std::vector<int> next_, cyclic_;\n    std::vector<Vertex>\
    \ data_;\n    std::vector<std::pair<int, int>> cycles_; // (offset, length) in\
    \ successor order.\n    std::vector<T> label_, aggregate_, seg_;\n    Size base_\
    \ = 1;\n    T id_;\n    Combine combine_;\n\n    void check(int v) const {\n \
    \       if (v < 0 || static_cast<Size>(v) >= next_.size())\n            throw\
    \ std::out_of_range(\"functional graph vertex outside graph\");\n    }\n\n   \
    \ int tail(int v, int target, T* result) const {\n        while (data_[v].depth\
    \ > target) {\n            const int up = data_[v].jump;\n            if (data_[up].depth\
    \ >= target) {\n                if (result) *result = combine_(*result, aggregate_[v]);\n\
    \                v = up;\n            } else {\n                if (result) *result\
    \ = combine_(*result, label_[v]);\n                v = next_[v];\n           \
    \ }\n        }\n        return v;\n    }\n\n    T range(Size l, Size r) const\
    \ {\n        T left = id_, right = id_;\n        for (l += base_, r += base_;\
    \ l < r; l /= 2, r /= 2) {\n            if (l % 2) left = combine_(left, seg_[l++]);\n\
    \            if (r % 2) right = combine_(seg_[--r], right);\n        }\n     \
    \   return combine_(left, right);\n    }\n\n    T cyclic_fold(int start, int end,\
    \ int at, int steps) const {\n        if (steps <= end - at) return range(at,\
    \ at + steps);\n        return combine_(range(at, end), range(start, start + (steps\
    \ - (end - at))));\n    }\n\npublic:\n    struct Occurrences { U first, period;\
    \ };\n\n    FunctionalGraphFold(std::span<const int> successor, std::span<const\
    \ T> labels,\n                        T identity, Combine combine)\n        :\
    \ id_(std::move(identity)), combine_(std::move(combine)) {\n        if (successor.size()\
    \ != labels.size())\n            throw std::invalid_argument(\"functional graph\
    \ needs one label per vertex\");\n        if (successor.size() > static_cast<Size>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many functional graph vertices\");\n\
    \        const int n = static_cast<int>(successor.size());\n        next_.assign(successor.begin(),\
    \ successor.end());\n        data_.resize(n);\n        label_.assign(labels.begin(),\
    \ labels.end());\n        aggregate_.assign(n, id_);\n        std::vector<int>\
    \ indegree(n), peeled;\n        peeled.reserve(n);\n        for (int w : successor)\
    \ { check(w); ++indegree[w]; }\n        for (int v = 0; v < n; ++v) if (!indegree[v])\
    \ peeled.push_back(v);\n        for (Size i = 0; i < peeled.size(); ++i) {\n \
    \           const int w = next_[peeled[i]];\n            if (--indegree[w] ==\
    \ 0) peeled.push_back(w);\n        }\n        for (int v = 0; v < n; ++v) {\n\
    \            if (!indegree[v] || data_[v].cycle != -1) continue;\n           \
    \ const int c = static_cast<int>(cycles_.size()), off = static_cast<int>(cyclic_.size());\n\
    \            int w = v;\n            do {\n                data_[w] = {0, w, c,\
    \ static_cast<int>(cyclic_.size()) - off};\n                cyclic_.push_back(w);\n\
    \                w = next_[w];\n            } while (w != v);\n            cycles_.emplace_back(off,\
    \ static_cast<int>(cyclic_.size()) - off);\n        }\n        for (auto it =\
    \ peeled.rbegin(); it != peeled.rend(); ++it) {\n            const int v = *it,\
    \ p = next_[v], a = data_[p].jump, b = data_[a].jump;\n            data_[v] =\
    \ {data_[p].depth + 1, p, data_[p].cycle, data_[p].pos};\n            if (data_[p].depth\
    \ - data_[a].depth == data_[a].depth - data_[b].depth) {\n                data_[v].jump\
    \ = b;\n                aggregate_[v] = combine_(combine_(label_[v], aggregate_[p]),\
    \ aggregate_[a]);\n            } else aggregate_[v] = label_[v];\n        }\n\
    \        // No padded cycle is needed for queries; power-of-two padding only backs\
    \ the segment tree.\n        if (cyclic_.size() > seg_.max_size() / 4)\n     \
    \       throw std::length_error(\"functional graph cycle table too large\");\n\
    \        while (base_ < cyclic_.size()) base_ *= 2;\n        seg_.assign(2 * base_,\
    \ id_);\n        for (Size i = 0; i < cyclic_.size(); ++i) seg_[base_ + i] = label_[cyclic_[i]];\n\
    \        for (Size i = base_; --i;) seg_[i] = combine_(seg_[2 * i], seg_[2 * i\
    \ + 1]);\n    }\n\n    int jump(int v, U steps) const {\n        check(v);\n \
    \       const U depth = data_[v].depth;\n        if (steps < depth) return tail(v,\
    \ static_cast<int>(depth - steps), nullptr);\n        const auto& d = data_[v];\n\
    \        const auto [start, length] = cycles_[d.cycle];\n        return cyclic_[start\
    \ + (U(d.pos) + (steps - depth) % length) % length];\n    }\n\n    T fold(int\
    \ v, U steps) const {\n        check(v);\n        const U depth = data_[v].depth;\n\
    \        T result = id_;\n        if (steps <= depth) {\n            tail(v, static_cast<int>(depth\
    \ - steps), &result);\n            return result;\n        }\n        tail(v,\
    \ 0, &result);\n        const auto& d = data_[v];\n        const auto [start,\
    \ length] = cycles_[d.cycle];\n        U laps = (steps - depth) / length;\n  \
    \      const int rem = static_cast<int>((steps - depth) % length), at = start\
    \ + d.pos;\n        if (laps) {\n            T lap = cyclic_fold(start, start\
    \ + length, at, length);\n            while (laps) {\n                if (laps\
    \ & 1) result = combine_(result, lap);\n                laps >>= 1;\n        \
    \        if (laps) lap = combine_(lap, lap);\n            }\n        }\n     \
    \   return rem ? combine_(result, cyclic_fold(start, start + length, at, rem))\
    \ : result;\n    }\n\n    std::optional<Occurrences> occurrences(int from, int\
    \ target) const {\n        check(from); check(target);\n        const auto& a\
    \ = data_[from];\n        const auto& b = data_[target];\n        if (a.cycle\
    \ != b.cycle) return std::nullopt;\n        if (b.depth) {\n            if (a.depth\
    \ < b.depth || tail(from, b.depth, nullptr) != target) return std::nullopt;\n\
    \            return Occurrences{U(a.depth - b.depth), 0};\n        }\n       \
    \ const U len = cycles_[a.cycle].second;\n        return Occurrences{U(a.depth)\
    \ + (U(b.pos) + len - a.pos) % len, len};\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once\n// eez CP Library: https://github.com/28q/eezCPLibrary\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\ntemplate<class T, class Combine>\nclass FunctionalGraphFold\
    \ {\n    using U = std::uint64_t;\n    using Size = std::size_t;\n    struct Vertex\
    \ { int depth = 0, jump = 0, cycle = -1, pos = 0; };\n    std::vector<int> next_,\
    \ cyclic_;\n    std::vector<Vertex> data_;\n    std::vector<std::pair<int, int>>\
    \ cycles_; // (offset, length) in successor order.\n    std::vector<T> label_,\
    \ aggregate_, seg_;\n    Size base_ = 1;\n    T id_;\n    Combine combine_;\n\n\
    \    void check(int v) const {\n        if (v < 0 || static_cast<Size>(v) >= next_.size())\n\
    \            throw std::out_of_range(\"functional graph vertex outside graph\"\
    );\n    }\n\n    int tail(int v, int target, T* result) const {\n        while\
    \ (data_[v].depth > target) {\n            const int up = data_[v].jump;\n   \
    \         if (data_[up].depth >= target) {\n                if (result) *result\
    \ = combine_(*result, aggregate_[v]);\n                v = up;\n            }\
    \ else {\n                if (result) *result = combine_(*result, label_[v]);\n\
    \                v = next_[v];\n            }\n        }\n        return v;\n\
    \    }\n\n    T range(Size l, Size r) const {\n        T left = id_, right = id_;\n\
    \        for (l += base_, r += base_; l < r; l /= 2, r /= 2) {\n            if\
    \ (l % 2) left = combine_(left, seg_[l++]);\n            if (r % 2) right = combine_(seg_[--r],\
    \ right);\n        }\n        return combine_(left, right);\n    }\n\n    T cyclic_fold(int\
    \ start, int end, int at, int steps) const {\n        if (steps <= end - at) return\
    \ range(at, at + steps);\n        return combine_(range(at, end), range(start,\
    \ start + (steps - (end - at))));\n    }\n\npublic:\n    struct Occurrences {\
    \ U first, period; };\n\n    FunctionalGraphFold(std::span<const int> successor,\
    \ std::span<const T> labels,\n                        T identity, Combine combine)\n\
    \        : id_(std::move(identity)), combine_(std::move(combine)) {\n        if\
    \ (successor.size() != labels.size())\n            throw std::invalid_argument(\"\
    functional graph needs one label per vertex\");\n        if (successor.size()\
    \ > static_cast<Size>(std::numeric_limits<int>::max()))\n            throw std::length_error(\"\
    too many functional graph vertices\");\n        const int n = static_cast<int>(successor.size());\n\
    \        next_.assign(successor.begin(), successor.end());\n        data_.resize(n);\n\
    \        label_.assign(labels.begin(), labels.end());\n        aggregate_.assign(n,\
    \ id_);\n        std::vector<int> indegree(n), peeled;\n        peeled.reserve(n);\n\
    \        for (int w : successor) { check(w); ++indegree[w]; }\n        for (int\
    \ v = 0; v < n; ++v) if (!indegree[v]) peeled.push_back(v);\n        for (Size\
    \ i = 0; i < peeled.size(); ++i) {\n            const int w = next_[peeled[i]];\n\
    \            if (--indegree[w] == 0) peeled.push_back(w);\n        }\n       \
    \ for (int v = 0; v < n; ++v) {\n            if (!indegree[v] || data_[v].cycle\
    \ != -1) continue;\n            const int c = static_cast<int>(cycles_.size()),\
    \ off = static_cast<int>(cyclic_.size());\n            int w = v;\n          \
    \  do {\n                data_[w] = {0, w, c, static_cast<int>(cyclic_.size())\
    \ - off};\n                cyclic_.push_back(w);\n                w = next_[w];\n\
    \            } while (w != v);\n            cycles_.emplace_back(off, static_cast<int>(cyclic_.size())\
    \ - off);\n        }\n        for (auto it = peeled.rbegin(); it != peeled.rend();\
    \ ++it) {\n            const int v = *it, p = next_[v], a = data_[p].jump, b =\
    \ data_[a].jump;\n            data_[v] = {data_[p].depth + 1, p, data_[p].cycle,\
    \ data_[p].pos};\n            if (data_[p].depth - data_[a].depth == data_[a].depth\
    \ - data_[b].depth) {\n                data_[v].jump = b;\n                aggregate_[v]\
    \ = combine_(combine_(label_[v], aggregate_[p]), aggregate_[a]);\n           \
    \ } else aggregate_[v] = label_[v];\n        }\n        // No padded cycle is\
    \ needed for queries; power-of-two padding only backs the segment tree.\n    \
    \    if (cyclic_.size() > seg_.max_size() / 4)\n            throw std::length_error(\"\
    functional graph cycle table too large\");\n        while (base_ < cyclic_.size())\
    \ base_ *= 2;\n        seg_.assign(2 * base_, id_);\n        for (Size i = 0;\
    \ i < cyclic_.size(); ++i) seg_[base_ + i] = label_[cyclic_[i]];\n        for\
    \ (Size i = base_; --i;) seg_[i] = combine_(seg_[2 * i], seg_[2 * i + 1]);\n \
    \   }\n\n    int jump(int v, U steps) const {\n        check(v);\n        const\
    \ U depth = data_[v].depth;\n        if (steps < depth) return tail(v, static_cast<int>(depth\
    \ - steps), nullptr);\n        const auto& d = data_[v];\n        const auto [start,\
    \ length] = cycles_[d.cycle];\n        return cyclic_[start + (U(d.pos) + (steps\
    \ - depth) % length) % length];\n    }\n\n    T fold(int v, U steps) const {\n\
    \        check(v);\n        const U depth = data_[v].depth;\n        T result\
    \ = id_;\n        if (steps <= depth) {\n            tail(v, static_cast<int>(depth\
    \ - steps), &result);\n            return result;\n        }\n        tail(v,\
    \ 0, &result);\n        const auto& d = data_[v];\n        const auto [start,\
    \ length] = cycles_[d.cycle];\n        U laps = (steps - depth) / length;\n  \
    \      const int rem = static_cast<int>((steps - depth) % length), at = start\
    \ + d.pos;\n        if (laps) {\n            T lap = cyclic_fold(start, start\
    \ + length, at, length);\n            while (laps) {\n                if (laps\
    \ & 1) result = combine_(result, lap);\n                laps >>= 1;\n        \
    \        if (laps) lap = combine_(lap, lap);\n            }\n        }\n     \
    \   return rem ? combine_(result, cyclic_fold(start, start + length, at, rem))\
    \ : result;\n    }\n\n    std::optional<Occurrences> occurrences(int from, int\
    \ target) const {\n        check(from); check(target);\n        const auto& a\
    \ = data_[from];\n        const auto& b = data_[target];\n        if (a.cycle\
    \ != b.cycle) return std::nullopt;\n        if (b.depth) {\n            if (a.depth\
    \ < b.depth || tail(from, b.depth, nullptr) != target) return std::nullopt;\n\
    \            return Occurrences{U(a.depth - b.depth), 0};\n        }\n       \
    \ const U len = cycles_[a.cycle].second;\n        return Occurrences{U(a.depth)\
    \ + (U(b.pos) + len - a.pos) % len, len};\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/FunctionalGraphFold.hpp
  requiredBy:
  - tests/functional_graph_fold.cpp
  - verify/custom/functional_graph_fold.cpp
  timestamp: '2026-12-16 01:38:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/FunctionalGraphFold.hpp
layout: document
title: "\u95A2\u6570\u30B0\u30E9\u30D5\u306E\u30B8\u30E3\u30F3\u30D7\u30FB\u9806\u5E8F\
  \u4ED8\u304D\u96C6\u7D04\u30FB\u5230\u9054\u5468\u671F"
---

各頂点から辺が1本だけ出るグラフで、指定歩数の移動や、通った辺に沿う順序付き集約を行います。
二進ダブリング表を64層持たず、グラフの大きさに比例するメモリだけを使います。

## API

- `FunctionalGraphFold(successor, labels, identity, combine)`：0-index の次頂点列 `successor` と、
  各頂点から出る辺の値 `labels` をコピーします。結合は結合律と単位元を持ち、可換である必要はありません。
  `combine(a,b)` は a の区間に b の区間を続ける順序です。
- `jump(v, k)`：v から k 歩進んだ頂点。集約演算は実行しません。
- `fold(v, k)`：v から k 歩の辺の値を順に結合します。k=0 は単位元です。
- `occurrences(from, target)`：target への到達情報 `{first, period}`。到達不能は `std::nullopt`。
  `period=0` は first 歩目に一度だけ到達し、正なら全到達歩数は `first+j*period`（非負整数 j）です。

歩数は `uint64_t` の全範囲を扱います。集約値の算術範囲は係数型と `combine` に依存します。
値列と次頂点列の長さが異なる場合は `std::invalid_argument`、
頂点番号が範囲外なら `std::out_of_range` を送出します。

```cpp
#include "daily/graph/FunctionalGraphFold.hpp"
#include <cassert>
#include <cstdint>
#include <functional>
#include <span>

int main() {
    const int next[]{1, 2, 1};
    const std::uint64_t cost[]{4, 7, 1};
    const eez::daily::FunctionalGraphFold graph(std::span<const int>(next),
        std::span<const std::uint64_t>(cost), std::uint64_t(0), std::plus<>());
    assert(graph.jump(0, 3) == 1);
    assert(graph.fold(0, 3) == 12);
    const auto hit = graph.occurrences(0, 1);
    assert(hit && hit->first == 1 && hit->period == 2);
}
```

## アルゴリズム・計算量

構築・メモリは O(n) です。入次数が0の頂点を順番に剥がすと閉路が残ります。
閉路へ入る前の経路は、長さが等しい隣接ブロックを新しい1辺と合わせて
長さ `2^h-1` のブロックに圧縮します（skew binary）。
ジャンプで目標深さを越えるときだけ1辺進み、同じ高さのブロックを展開します。
各高さで使うステップは定数個なので、尾の移動は O(log(n+1)) です。

閉路上では1周分や端数を、閉路を一列に並べたセグメント木から順序を保って求めます。
周回分は二乗法で結合するので、到達情報とジャンプは O(log(n+1))、
集約は O(log(n+1)+log(k+1)) です。

参考：[Okasaki, Purely Functional Data Structures](https://www.cs.tufts.edu/~nr/cs257/archive/chris-okasaki/dissertation.pdf)。
ローカル例：[ABC367 E](https://atcoder.jp/contests/abc367/tasks/abc367_e)、
[ABC241 E](https://atcoder.jp/contests/abc241/tasks/abc241_e) の公式サンプル。
