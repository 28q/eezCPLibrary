---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/FunctionalGraph.hpp
    title: "\u95A2\u6570\u30B0\u30E9\u30D5\u306E\u9589\u8DEF\u5206\u89E3\u30FB\u30B8\
      \u30E3\u30F3\u30D7\u30FB\u8DDD\u96E2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/dynamic_functional_graph_fold.cpp
    title: benchmarks/dynamic_functional_graph_fold.cpp
  - icon: ':warning:'
    path: tests/fast_dynamic_functional_graph_fold.cpp
    title: tests/fast_dynamic_functional_graph_fold.cpp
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
    - https://28q.github.io/eezCPLibrary/daily/graph/FunctionalGraphFold.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/FunctionalGraphFold.hpp
  bundledCode: "#line 2 \"daily/graph/FunctionalGraphFold.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/FunctionalGraphFold.hpp.html\n\
    #line 2 \"daily/graph/FunctionalGraph.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/FunctionalGraph.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    class FunctionalGraph {\n    template<class, class> friend class FunctionalGraphFold;\n\
    \    using U = std::uint64_t;\n    using Size = std::size_t;\n    struct Vertex\
    \ { int depth = 0, jump = 0, cycle = -1, pos = 0; };\n    std::vector<int> next_,\
    \ cyclic_;\n    std::vector<Vertex> data_;\n    std::vector<std::pair<int, int>>\
    \ cycles_; // (offset, length) in successor order.\n    void check(int v) const\
    \ {\n        if (v < 0 || static_cast<Size>(v) >= next_.size())\n            throw\
    \ std::out_of_range(\"functional graph vertex outside graph\");\n    }\n\n   \
    \ template<class Visit>\n    int tail(int v, int target, Visit visit) const {\n\
    \        while (data_[v].depth > target) {\n            const int up = data_[v].jump;\n\
    \            bool block = data_[up].depth >= target;\n            visit(v, block);\n\
    \            v = block ? up : next_[v];\n        }\n        return v;\n    }\n\
    \    template<class BuildBlock>\n    FunctionalGraph(std::span<const int> successor,\
    \ BuildBlock build) {\n        if (successor.size() > static_cast<Size>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many functional graph vertices\");\n\
    \        const int n = static_cast<int>(successor.size());\n        next_.assign(successor.begin(),\
    \ successor.end());\n        data_.resize(n);\n        std::vector<int> indegree(n),\
    \ peeled;\n        peeled.reserve(n);\n        for (int w : successor) { check(w);\
    \ ++indegree[w]; }\n        for (int v = 0; v < n; ++v) if (!indegree[v]) peeled.push_back(v);\n\
    \        for (Size i = 0; i < peeled.size(); ++i) {\n            const int w =\
    \ next_[peeled[i]];\n            if (--indegree[w] == 0) peeled.push_back(w);\n\
    \        }\n        for (int v = 0; v < n; ++v) {\n            if (!indegree[v]\
    \ || data_[v].cycle != -1) continue;\n            const int c = static_cast<int>(cycles_.size()),\
    \ off = static_cast<int>(cyclic_.size());\n            int w = v;\n          \
    \  do {\n                data_[w] = {0, w, c, static_cast<int>(cyclic_.size())\
    \ - off};\n                cyclic_.push_back(w);\n                w = next_[w];\n\
    \            } while (w != v);\n            cycles_.emplace_back(off, static_cast<int>(cyclic_.size())\
    \ - off);\n        }\n        for (auto it = peeled.rbegin(); it != peeled.rend();\
    \ ++it) {\n            const int v = *it, p = next_[v], a = data_[p].jump, b =\
    \ data_[a].jump;\n            data_[v] = {data_[p].depth + 1, p, data_[p].cycle,\
    \ data_[p].pos};\n            // Merge equal adjacent tail blocks (lengths 1,\
    \ 3, 7, ...).\n            if (data_[p].depth - data_[a].depth == data_[a].depth\
    \ - data_[b].depth) {\n                data_[v].jump = b;\n                build(v,\
    \ p, a, true);\n            } else build(v, p, a, false);\n        }\n    }\n\
    public:\n    explicit FunctionalGraph(std::span<const int> successor)\n      \
    \  : FunctionalGraph(successor, [](int,int,int,bool){}) {}\n    int size() const\
    \ { return static_cast<int>(next_.size()); }\n    int cycle_count() const { return\
    \ static_cast<int>(cycles_.size()); }\n    int cycle_id(int v) const { check(v);\
    \ return data_[v].cycle; }\n    int depth(int v) const { check(v); return data_[v].depth;\
    \ }\n    int entry(int v) const {\n        check(v); const auto& d = data_[v];\n\
    \        return cyclic_[cycles_[d.cycle].first + d.pos];\n    }\n    std::span<const\
    \ int> cycle(int id) const {\n        const auto [off,len] = cycles_.at(id);\n\
    \        return std::span<const int>(cyclic_).subspan(off,len);\n    }\n    int\
    \ jump(int v, U steps) const {\n        check(v);\n        const U depth = data_[v].depth;\n\
    \        if (steps < depth) return tail(v, static_cast<int>(depth - steps), [](int,bool){});\n\
    \        const auto& d = data_[v];\n        const auto [start, length] = cycles_[d.cycle];\n\
    \        return cyclic_[start + (U(d.pos) + (steps - depth) % length) % length];\n\
    \    }\n\n    // First time at target; -1 if unreachable.\n    int distance(int\
    \ from, int target) const {\n        check(from); check(target);\n        const\
    \ auto& a = data_[from]; const auto& b = data_[target];\n        if (a.cycle !=\
    \ b.cycle) return -1;\n        if (b.depth) {\n            if (a.depth < b.depth\
    \ || tail(from, b.depth, [](int,bool){}) != target) return -1;\n            return\
    \ a.depth - b.depth;\n        }\n        const U len = cycles_[a.cycle].second;\n\
    \        return static_cast<int>(U(a.depth) + (U(b.pos) + len - a.pos) % len);\n\
    \    }\n};\n} // namespace eez::daily\n#line 7 \"daily/graph/FunctionalGraphFold.hpp\"\
    \n#include <optional>\n#line 12 \"daily/graph/FunctionalGraphFold.hpp\"\n\nnamespace\
    \ eez::daily {\n\ntemplate<class T, class Combine>\nclass FunctionalGraphFold\
    \ {\n    using U = std::uint64_t;\n    using Size = std::size_t;\n    std::vector<T>\
    \ label_, aggregate_, seg_;\n    Size base_ = 1;\n    T id_;\n    Combine combine_;\n\
    \n    FunctionalGraph graph_;\n\n    T range(Size l, Size r) const {\n       \
    \ T left = id_, right = id_;\n        for (l += base_, r += base_; l < r; l /=\
    \ 2, r /= 2) {\n            if (l % 2) left = combine_(left, seg_[l++]);\n   \
    \         if (r % 2) right = combine_(seg_[--r], right);\n        }\n        return\
    \ combine_(left, right);\n    }\n\n    T cyclic_fold(int start, int end, int at,\
    \ int steps) const {\n        if (steps <= end - at) return range(at, at + steps);\n\
    \        return combine_(range(at, end), range(start, start + (steps - (end -\
    \ at))));\n    }\n\npublic:\n    struct Occurrences { U first, period; };\n\n\
    \    FunctionalGraphFold(std::span<const int> successor, std::span<const T> labels,\n\
    \                        T identity, Combine combine)\n        : label_(labels.begin(),\
    \ successor.size() == labels.size() ? labels.end() :\n                 throw std::invalid_argument(\"\
    functional graph needs one label per vertex\")),\n          aggregate_(labels.size(),\
    \ identity),\n          id_(std::move(identity)), combine_(std::move(combine)),\n\
    \          graph_(successor,\n                 [&](int v, int p, int a, bool block)\
    \ {\n                     if (block) aggregate_[v] = combine_(combine_(label_[v],\
    \ aggregate_[p]), aggregate_[a]);\n                     else aggregate_[v] = label_[v];\n\
    \                 }) {\n        // No padded cycle is needed for queries; power-of-two\
    \ padding only backs the segment tree.\n        if (graph_.cyclic_.size() > seg_.max_size()\
    \ / 4)\n            throw std::length_error(\"functional graph cycle table too\
    \ large\");\n        while (base_ < graph_.cyclic_.size()) base_ *= 2;\n     \
    \   seg_.assign(2 * base_, id_);\n        for (Size i = 0; i < graph_.cyclic_.size();\
    \ ++i) seg_[base_ + i] = label_[graph_.cyclic_[i]];\n        for (Size i = base_;\
    \ --i;) seg_[i] = combine_(seg_[2 * i], seg_[2 * i + 1]);\n    }\n\n    int jump(int\
    \ v, U steps) const { return graph_.jump(v, steps); }\n\n    T fold(int v, U steps)\
    \ const {\n        graph_.check(v);\n        const U depth = graph_.data_[v].depth;\n\
    \        T result = id_;\n        auto visit = [&](int w, bool block) {\n    \
    \        result = combine_(result, block ? aggregate_[w] : label_[w]);\n     \
    \   };\n        if (steps <= depth) {\n            graph_.tail(v, static_cast<int>(depth\
    \ - steps), visit);\n            return result;\n        }\n        graph_.tail(v,\
    \ 0, visit);\n        const auto& d = graph_.data_[v];\n        const auto [start,\
    \ length] = graph_.cycles_[d.cycle];\n        U laps = (steps - depth) / length;\n\
    \        const int rem = static_cast<int>((steps - depth) % length), at = start\
    \ + d.pos;\n        if (laps) {\n            T lap = cyclic_fold(start, start\
    \ + length, at, length);\n            while (laps) {\n                if (laps\
    \ & 1) result = combine_(result, lap);\n                laps >>= 1;\n        \
    \        if (laps) lap = combine_(lap, lap);\n            }\n        }\n     \
    \   return rem ? combine_(result, cyclic_fold(start, start + length, at, rem))\
    \ : result;\n    }\n\n    std::optional<Occurrences> occurrences(int from, int\
    \ target) const {\n        int first = graph_.distance(from, target);\n      \
    \  if (first < 0) return std::nullopt;\n        const auto& b = graph_.data_[target];\n\
    \        return Occurrences{U(first), b.depth ? U(0) : U(graph_.cycles_[b.cycle].second)};\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/FunctionalGraphFold.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/FunctionalGraphFold.hpp.html\n\
    #include \"FunctionalGraph.hpp\"\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class T,\
    \ class Combine>\nclass FunctionalGraphFold {\n    using U = std::uint64_t;\n\
    \    using Size = std::size_t;\n    std::vector<T> label_, aggregate_, seg_;\n\
    \    Size base_ = 1;\n    T id_;\n    Combine combine_;\n\n    FunctionalGraph\
    \ graph_;\n\n    T range(Size l, Size r) const {\n        T left = id_, right\
    \ = id_;\n        for (l += base_, r += base_; l < r; l /= 2, r /= 2) {\n    \
    \        if (l % 2) left = combine_(left, seg_[l++]);\n            if (r % 2)\
    \ right = combine_(seg_[--r], right);\n        }\n        return combine_(left,\
    \ right);\n    }\n\n    T cyclic_fold(int start, int end, int at, int steps) const\
    \ {\n        if (steps <= end - at) return range(at, at + steps);\n        return\
    \ combine_(range(at, end), range(start, start + (steps - (end - at))));\n    }\n\
    \npublic:\n    struct Occurrences { U first, period; };\n\n    FunctionalGraphFold(std::span<const\
    \ int> successor, std::span<const T> labels,\n                        T identity,\
    \ Combine combine)\n        : label_(labels.begin(), successor.size() == labels.size()\
    \ ? labels.end() :\n                 throw std::invalid_argument(\"functional\
    \ graph needs one label per vertex\")),\n          aggregate_(labels.size(), identity),\n\
    \          id_(std::move(identity)), combine_(std::move(combine)),\n         \
    \ graph_(successor,\n                 [&](int v, int p, int a, bool block) {\n\
    \                     if (block) aggregate_[v] = combine_(combine_(label_[v],\
    \ aggregate_[p]), aggregate_[a]);\n                     else aggregate_[v] = label_[v];\n\
    \                 }) {\n        // No padded cycle is needed for queries; power-of-two\
    \ padding only backs the segment tree.\n        if (graph_.cyclic_.size() > seg_.max_size()\
    \ / 4)\n            throw std::length_error(\"functional graph cycle table too\
    \ large\");\n        while (base_ < graph_.cyclic_.size()) base_ *= 2;\n     \
    \   seg_.assign(2 * base_, id_);\n        for (Size i = 0; i < graph_.cyclic_.size();\
    \ ++i) seg_[base_ + i] = label_[graph_.cyclic_[i]];\n        for (Size i = base_;\
    \ --i;) seg_[i] = combine_(seg_[2 * i], seg_[2 * i + 1]);\n    }\n\n    int jump(int\
    \ v, U steps) const { return graph_.jump(v, steps); }\n\n    T fold(int v, U steps)\
    \ const {\n        graph_.check(v);\n        const U depth = graph_.data_[v].depth;\n\
    \        T result = id_;\n        auto visit = [&](int w, bool block) {\n    \
    \        result = combine_(result, block ? aggregate_[w] : label_[w]);\n     \
    \   };\n        if (steps <= depth) {\n            graph_.tail(v, static_cast<int>(depth\
    \ - steps), visit);\n            return result;\n        }\n        graph_.tail(v,\
    \ 0, visit);\n        const auto& d = graph_.data_[v];\n        const auto [start,\
    \ length] = graph_.cycles_[d.cycle];\n        U laps = (steps - depth) / length;\n\
    \        const int rem = static_cast<int>((steps - depth) % length), at = start\
    \ + d.pos;\n        if (laps) {\n            T lap = cyclic_fold(start, start\
    \ + length, at, length);\n            while (laps) {\n                if (laps\
    \ & 1) result = combine_(result, lap);\n                laps >>= 1;\n        \
    \        if (laps) lap = combine_(lap, lap);\n            }\n        }\n     \
    \   return rem ? combine_(result, cyclic_fold(start, start + length, at, rem))\
    \ : result;\n    }\n\n    std::optional<Occurrences> occurrences(int from, int\
    \ target) const {\n        int first = graph_.distance(from, target);\n      \
    \  if (first < 0) return std::nullopt;\n        const auto& b = graph_.data_[target];\n\
    \        return Occurrences{U(first), b.depth ? U(0) : U(graph_.cycles_[b.cycle].second)};\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/graph/FunctionalGraph.hpp
  isVerificationFile: false
  path: daily/graph/FunctionalGraphFold.hpp
  requiredBy:
  - benchmarks/dynamic_functional_graph_fold.cpp
  - verify/custom/functional_graph_fold.cpp
  - tests/functional_graph_fold.cpp
  - tests/fast_dynamic_functional_graph_fold.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/FunctionalGraphFold.hpp
layout: document
title: "\u95A2\u6570\u30B0\u30E9\u30D5\u306E\u30B8\u30E3\u30F3\u30D7\u30FB\u9806\u5E8F\
  \u4ED8\u304D\u96C6\u7D04\u30FB\u5230\u9054\u5468\u671F"
---

各頂点の移動先と出辺の値が一つずつ定まったグラフに対して、指定歩数後の頂点、通った辺値の順序付き集約、指定頂点への到達周期を求める。
二進ダブリング表を64層持たず、グラフの大きさに比例するメモリだけを使います。

## API

- `FunctionalGraphFold(successor, labels, identity, combine)`：0-index の次頂点列 `successor` と、
  各頂点から出る辺の値 `labels` をコピーし、遷移も内部に構築する。構築後に元の両列を保持する必要はない。結合は結合律と単位元を持ち、可換である必要はありません。照会で使う `combine` は `const` で呼び出せる必要があります。
  `combine(a,b)` は a の区間に b の区間を続ける順序です。
- `jump(v, k)`：v から k 歩進んだ頂点。集約演算は呼ばない。`occurrences` も同様。
- `fold(v,k)`：$v$ から $k$ 歩で通る辺の値を順に結合します。$k=0$ は単位元。
  $k=1$ なら開始頂点 $v$ から出る辺の値で、到着頂点のラベルではありません。
- `occurrences(from, target)`：target への到達情報 `{first, period}`。到達不能は `std::nullopt`。
  `period=0` は `first` 歩目に一度だけ到達し、正なら全到達歩数は $\mathrm{first}+j\cdot\mathrm{period}$（$j\ge0$ の整数）です。
  始点と目標が同じなら `first=0`。目標が閉路上なら周期はその閉路長です。

歩数は `uint64_t` の全範囲を扱います。集約値の算術範囲は係数型と `combine` に依存します。
値列と次頂点列の長さが異なる場合は `std::invalid_argument`、
後続頂点や照会の頂点番号が範囲外なら `std::out_of_range`。空のグラフを構築できるが、$k=0$ でも有効な照会頂点はない。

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

頂点数 $N$ に対し、構築・領域は $O(N)$（値のコピー・代入と結合を定数時間とする）。入次数が0の頂点を順番に剥がすと閉路が残ります。
閉路へ入る前の経路は、長さが等しい隣接ブロックを新しい1辺と合わせて
長さ `2^h-1` のブロックに圧縮します（skew binary）。
ジャンプで目標深さを越えるときだけ1辺進み、同じ高さのブロックを展開します。
各高さで使うステップは定数個なので、尾の移動は $O(\log N)$ です。

閉路上では1周分や端数を、閉路を一列に並べたセグメント木から順序を保って求めます。
周回分は二乗法で結合するので、集約は $O(\log N+\log(k+1))$ 回の結合で、$k=0$ なら結合はありません。
到達情報とジャンプは最悪 $O(\log N)$。ジャンプ先が閉路上の場合や、到達情報の目標が閉路上の場合は $O(1)$ です。頂点が $1$ 個なら移動・到達は定数時間、集約は $O(\log(k+1))$ 回の結合。

参考：[Okasaki, Purely Functional Data Structures](https://www.cs.tufts.edu/~nr/cs257/archive/chris-okasaki/dissertation.pdf)。
ローカル例：[ABC367 E](https://atcoder.jp/contests/abc367/tasks/abc367_e)、
[ABC241 E](https://atcoder.jp/contests/abc241/tasks/abc241_e) の公式サンプル。
