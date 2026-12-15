---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/FunctionalGraphFold.hpp
    title: "\u95A2\u6570\u30B0\u30E9\u30D5\u306E\u30B8\u30E3\u30F3\u30D7\u30FB\u9806\
      \u5E8F\u4ED8\u304D\u96C6\u7D04\u30FB\u5230\u9054\u5468\u671F"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \ + (U(b.pos) + len - a.pos) % len, len};\n    }\n};\n\n} // namespace eez::daily\n\
    #line 2 \"tests/functional_graph_fold.cpp\"\n#include <array>\n#include <cassert>\n\
    #line 5 \"tests/functional_graph_fold.cpp\"\n#include <functional>\n#include <random>\n\
    #line 10 \"tests/functional_graph_fold.cpp\"\n\nusing eez::daily::FunctionalGraphFold;\n\
    using U = std::uint64_t;\nusing M = std::array<U, 4>;\nconstexpr M id{1, 0, 0,\
    \ 1};\n\nstatic M product(M a, M b) {\n    return {a[0]*b[0] + a[1]*b[2], a[0]*b[1]\
    \ + a[1]*b[3],\n            a[2]*b[0] + a[3]*b[2], a[2]*b[1] + a[3]*b[3]};\n}\n\
    \nint main() {\n    std::mt19937_64 rng(998881);\n    for (int it = 0; it < 1100;\
    \ ++it) {\n        const int n = 1 + rng() % 90;\n        std::vector<int> f(n);\n\
    \        std::vector<M> labels(n);\n        for (int i = 0; i < n; ++i) {\n  \
    \          f[i] = rng() % n;\n            labels[i] = it % 2 ? M{rng(), rng(),\
    \ rng(), rng()} : M{1, rng(), 0, 1};\n        }\n        const FunctionalGraphFold\
    \ graph(std::span<const int>(f), std::span<const M>(labels), id, product);\n \
    \       std::vector<std::vector<int>> jump{f};\n        std::vector<std::vector<M>>\
    \ fold{labels};\n        for (int b = 1; b < 64; ++b) {\n            jump.emplace_back(n);\n\
    \            fold.emplace_back(n);\n            for (int v = 0; v < n; ++v) {\n\
    \                const int w = jump[b-1][v];\n                jump[b][v] = jump[b-1][w];\n\
    \                fold[b][v] = product(fold[b-1][v], fold[b-1][w]);\n         \
    \   }\n        }\n        for (int q = 0; q < 100; ++q) {\n            const int\
    \ from = rng() % n, target = rng() % n;\n            const U k = q % 5 == 0 ?\
    \ rng() % n : q % 5 == 1 ? ~U(0) : rng();\n            int at = from;\n      \
    \      M expected = id;\n            for (int b = 0; b < 64; ++b) if ((k >> b)\
    \ & 1) {\n                expected = product(expected, fold[b][at]);\n       \
    \         at = jump[b][at];\n            }\n            assert(graph.jump(from,\
    \ k) == at && graph.fold(from, k) == expected);\n\n            std::vector<int>\
    \ first(n, -1);\n            at = from;\n            int visits = 0;\n       \
    \     while (first[at] == -1) { first[at] = visits++; at = f[at]; }\n        \
    \    const auto got = graph.occurrences(from, target);\n            if (first[target]\
    \ < 0) assert(!got);\n            else {\n                assert(got && got->first\
    \ == U(first[target]));\n                assert(got->period == U(first[target]\
    \ < first[at] ? 0 : visits - first[at]));\n            }\n        }\n    }\n \
    \   constexpr int n = 200000;\n    std::vector<int> f(n);\n    std::vector<U>\
    \ labels(n, 1);\n    for (int i = 0; i < n; ++i) f[i] = i + 1;\n    f.back() =\
    \ n - 1;\n    {\n        const FunctionalGraphFold graph(std::span<const int>(f),\
    \ std::span<const U>(labels), U(0), std::plus<>());\n        for (int i = 1; i\
    \ < n; i += 91) {\n            assert(graph.jump(0, i) == i && graph.fold(0, i)\
    \ == U(i));\n            const auto v = graph.occurrences(0, i);\n           \
    \ assert(v && v->first == U(i) && !v->period);\n        }\n        assert(graph.jump(0,\
    \ ~U(0)) == n - 1 && graph.fold(0, ~U(0)) == ~U(0));\n        assert(!graph.occurrences(n\
    \ - 1, n - 2));\n    }\n    f.back() = 0;\n    {\n        const FunctionalGraphFold\
    \ graph(std::span<const int>(f), std::span<const U>(labels), U(0), std::plus<>());\n\
    \        assert(graph.jump(n - 1, ~U(0)) == int((~U(0) % n + (n - 1)) % n));\n\
    \        assert(graph.fold(n - 1, ~U(0)) == ~U(0));\n        const auto v = graph.occurrences(n\
    \ - 1, n - 2);\n        assert(v && v->first == n - 1 && v->period == n);\n  \
    \  }\n    const FunctionalGraphFold empty(std::span<const int>{}, std::span<const\
    \ U>{}, U(0), std::plus<>());\n    bool bad = false;\n    try { (void)empty.jump(0,\
    \ 0); } catch (const std::out_of_range&) { bad = true; }\n    assert(bad);\n \
    \   bad = false;\n    try {\n        (void)FunctionalGraphFold(std::span<const\
    \ int>(f), std::span<const U>{}, U(0), std::plus<>());\n    } catch (const std::invalid_argument&)\
    \ { bad = true; }\n    assert(bad);\n    f[0] = -1;\n    bad = false;\n    try\
    \ {\n        (void)FunctionalGraphFold(std::span<const int>(f), std::span<const\
    \ U>(labels), U(0), std::plus<>());\n    } catch (const std::out_of_range&) {\
    \ bad = true; }\n    assert(bad);\n}\n"
  code: "#include \"../daily/graph/FunctionalGraphFold.hpp\"\n#include <array>\n#include\
    \ <cassert>\n#include <cstdint>\n#include <functional>\n#include <random>\n#include\
    \ <span>\n#include <stdexcept>\n#include <vector>\n\nusing eez::daily::FunctionalGraphFold;\n\
    using U = std::uint64_t;\nusing M = std::array<U, 4>;\nconstexpr M id{1, 0, 0,\
    \ 1};\n\nstatic M product(M a, M b) {\n    return {a[0]*b[0] + a[1]*b[2], a[0]*b[1]\
    \ + a[1]*b[3],\n            a[2]*b[0] + a[3]*b[2], a[2]*b[1] + a[3]*b[3]};\n}\n\
    \nint main() {\n    std::mt19937_64 rng(998881);\n    for (int it = 0; it < 1100;\
    \ ++it) {\n        const int n = 1 + rng() % 90;\n        std::vector<int> f(n);\n\
    \        std::vector<M> labels(n);\n        for (int i = 0; i < n; ++i) {\n  \
    \          f[i] = rng() % n;\n            labels[i] = it % 2 ? M{rng(), rng(),\
    \ rng(), rng()} : M{1, rng(), 0, 1};\n        }\n        const FunctionalGraphFold\
    \ graph(std::span<const int>(f), std::span<const M>(labels), id, product);\n \
    \       std::vector<std::vector<int>> jump{f};\n        std::vector<std::vector<M>>\
    \ fold{labels};\n        for (int b = 1; b < 64; ++b) {\n            jump.emplace_back(n);\n\
    \            fold.emplace_back(n);\n            for (int v = 0; v < n; ++v) {\n\
    \                const int w = jump[b-1][v];\n                jump[b][v] = jump[b-1][w];\n\
    \                fold[b][v] = product(fold[b-1][v], fold[b-1][w]);\n         \
    \   }\n        }\n        for (int q = 0; q < 100; ++q) {\n            const int\
    \ from = rng() % n, target = rng() % n;\n            const U k = q % 5 == 0 ?\
    \ rng() % n : q % 5 == 1 ? ~U(0) : rng();\n            int at = from;\n      \
    \      M expected = id;\n            for (int b = 0; b < 64; ++b) if ((k >> b)\
    \ & 1) {\n                expected = product(expected, fold[b][at]);\n       \
    \         at = jump[b][at];\n            }\n            assert(graph.jump(from,\
    \ k) == at && graph.fold(from, k) == expected);\n\n            std::vector<int>\
    \ first(n, -1);\n            at = from;\n            int visits = 0;\n       \
    \     while (first[at] == -1) { first[at] = visits++; at = f[at]; }\n        \
    \    const auto got = graph.occurrences(from, target);\n            if (first[target]\
    \ < 0) assert(!got);\n            else {\n                assert(got && got->first\
    \ == U(first[target]));\n                assert(got->period == U(first[target]\
    \ < first[at] ? 0 : visits - first[at]));\n            }\n        }\n    }\n \
    \   constexpr int n = 200000;\n    std::vector<int> f(n);\n    std::vector<U>\
    \ labels(n, 1);\n    for (int i = 0; i < n; ++i) f[i] = i + 1;\n    f.back() =\
    \ n - 1;\n    {\n        const FunctionalGraphFold graph(std::span<const int>(f),\
    \ std::span<const U>(labels), U(0), std::plus<>());\n        for (int i = 1; i\
    \ < n; i += 91) {\n            assert(graph.jump(0, i) == i && graph.fold(0, i)\
    \ == U(i));\n            const auto v = graph.occurrences(0, i);\n           \
    \ assert(v && v->first == U(i) && !v->period);\n        }\n        assert(graph.jump(0,\
    \ ~U(0)) == n - 1 && graph.fold(0, ~U(0)) == ~U(0));\n        assert(!graph.occurrences(n\
    \ - 1, n - 2));\n    }\n    f.back() = 0;\n    {\n        const FunctionalGraphFold\
    \ graph(std::span<const int>(f), std::span<const U>(labels), U(0), std::plus<>());\n\
    \        assert(graph.jump(n - 1, ~U(0)) == int((~U(0) % n + (n - 1)) % n));\n\
    \        assert(graph.fold(n - 1, ~U(0)) == ~U(0));\n        const auto v = graph.occurrences(n\
    \ - 1, n - 2);\n        assert(v && v->first == n - 1 && v->period == n);\n  \
    \  }\n    const FunctionalGraphFold empty(std::span<const int>{}, std::span<const\
    \ U>{}, U(0), std::plus<>());\n    bool bad = false;\n    try { (void)empty.jump(0,\
    \ 0); } catch (const std::out_of_range&) { bad = true; }\n    assert(bad);\n \
    \   bad = false;\n    try {\n        (void)FunctionalGraphFold(std::span<const\
    \ int>(f), std::span<const U>{}, U(0), std::plus<>());\n    } catch (const std::invalid_argument&)\
    \ { bad = true; }\n    assert(bad);\n    f[0] = -1;\n    bad = false;\n    try\
    \ {\n        (void)FunctionalGraphFold(std::span<const int>(f), std::span<const\
    \ U>(labels), U(0), std::plus<>());\n    } catch (const std::out_of_range&) {\
    \ bad = true; }\n    assert(bad);\n}\n"
  dependsOn:
  - daily/graph/FunctionalGraphFold.hpp
  isVerificationFile: false
  path: tests/functional_graph_fold.cpp
  requiredBy: []
  timestamp: '2026-12-16 01:38:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/functional_graph_fold.cpp
layout: document
redirect_from:
- /library/tests/functional_graph_fold.cpp
- /library/tests/functional_graph_fold.cpp.html
title: tests/functional_graph_fold.cpp
---
