---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/IndependentSetIndex.hpp
    title: "\u6700\u5927\u91CD\u307F\u72EC\u7ACB\u96C6\u5408\uFF08\u5FC5\u9808\u30FB\
      \u7981\u6B62\u9802\u70B9\u5236\u7D04\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \ eez::daily\n#line 2 \"tests/independent_set_index.cpp\"\n#include <cassert>\n\
    #line 5 \"tests/independent_set_index.cpp\"\n#include <iostream>\n#include <limits>\n\
    #line 8 \"tests/independent_set_index.cpp\"\n#include <random>\n#line 12 \"tests/independent_set_index.cpp\"\
    \n\nusing eez::daily::IndependentSetIndex;\nusing Mask = IndependentSetIndex::Mask;\n\
    using Score = IndependentSetIndex::Score;\nusing Result = IndependentSetIndex::Result;\n\
    using Edge = std::pair<int,int>;\n\nstatic std::vector<Result> independent(const\
    \ std::vector<std::int64_t>& w, const std::vector<Edge>& e) {\n    const Mask\
    \ n = Mask(1) << w.size();\n    std::vector<Result> out;\n    for (Mask mask =\
    \ 0; mask < n; ++mask) {\n        bool okay = true;\n        for (const auto&\
    \ [u, v] : e)\n            if (((mask >> u) & 1) && ((mask >> v) & 1)) { okay\
    \ = false; break; }\n        if (!okay) continue;\n        Score score = 0;\n\
    \        for (std::size_t j = 0; j < w.size(); ++j) if ((mask >> j) & 1) score\
    \ += w[j];\n        out.push_back({score, mask});\n    }\n    return out;\n}\n\
    \nstatic std::size_t cases, impossible;\nstatic void check(const IndependentSetIndex&\
    \ index, const std::vector<Result>& oracle, Mask a, Mask r) {\n    std::optional<Result>\
    \ expected;\n    for (const auto& x : oracle) if (!(x.vertices & ~a) && (r & x.vertices)\
    \ == r) {\n        if (!expected || x.score > expected->score) expected = x;\n\
    \    }\n    const auto actual = index.best(a, r);\n    assert(actual.has_value()\
    \ == expected.has_value());\n    if (actual) assert(actual->score == expected->score\
    \ && actual->vertices == expected->vertices);\n    else ++impossible;\n    ++cases;\n\
    }\n\nint main() {\n    std::mt19937_64 rng(99648);\n    for (int n = 0; n <= 4;\
    \ ++n) {\n        std::vector<Edge> all;\n        for (int i = 0; i < n; ++i)\
    \ for (int j = i + 1; j < n; ++j) all.emplace_back(i,j);\n        for (Mask graph\
    \ = 0; graph < (Mask(1) << all.size()); ++graph) {\n            std::vector<Edge>\
    \ e;\n            std::vector<std::int64_t> w(n);\n            for (std::size_t\
    \ i = 0; i < all.size(); ++i) if ((graph >> i) & 1) e.push_back(all[i]);\n   \
    \         for (int i = 0; i < n; ++i) w[i] = static_cast<int>((graph + i) % 5)\
    \ - 2;\n            const IndependentSetIndex index(w,e);\n            const auto\
    \ oracle = independent(w,e);\n            for (Mask a = 0; a <= index.full_mask();\
    \ ++a)\n                for (Mask r = 0; r <= index.full_mask(); ++r) check(index,\
    \ oracle, a, r);\n        }\n    }\n    constexpr auto H = std::numeric_limits<std::int64_t>::max();\n\
    \    constexpr auto L = std::numeric_limits<std::int64_t>::min();\n    const std::int64_t\
    \ presets[]{L,H,1,-1,0,2,0,1};\n    for (int t = 0; t < 2000; ++t) {\n       \
    \ const int n = 1 + rng() % 11, m = rng() % 31;\n        std::vector<std::int64_t>\
    \ w(n);\n        for (auto& x : w) x = presets[rng() % 8];\n        std::vector<Edge>\
    \ e;\n        for (int i = 0; i < m; ++i) e.emplace_back(rng() % n,rng() % n);\n\
    \        const IndependentSetIndex idx(w,e);\n        const auto oracle = independent(w,e);\n\
    \        check(idx, oracle, idx.full_mask(), 0);\n        for (int i = 0; i <\
    \ 30; ++i) {\n            const Mask a = rng() & idx.full_mask();\n          \
    \  Mask r = rng() & idx.full_mask();\n            if (i % 2) r &= a;\n       \
    \     check(idx, oracle, a, r);\n        }\n    }\n    constexpr Mask full = (Mask(1)\
    \ << 46) - 1;\n    {\n        const IndependentSetIndex empty(std::vector<std::int64_t>(46,H),\
    \ {});\n        const auto val = empty.best(full);\n        assert(val && val->vertices\
    \ == full && val->score == Score(46)*H);\n    }\n    {\n        std::vector<Edge>\
    \ all;\n        for (int i = 0; i < 46; ++i) for (int j = i+1; j < 46; ++j) all.emplace_back(i,j);\n\
    \        const IndependentSetIndex clique(std::vector<std::int64_t>(46,H), all);\n\
    \        assert(clique.best(full)->vertices == 1 && !clique.best(full,3));\n \
    \       assert(clique.best(full, Mask(1) << 45)->vertices == (Mask(1) << 45));\n\
    \    }\n    const IndependentSetIndex loop(std::vector<std::int64_t>{H,L}, std::vector<Edge>{{0,0}});\n\
    \    assert(!loop.best(3,1) && loop.best(3,2)->score == L && loop.best(3)->vertices\
    \ == 0);\n    bool bad = false;\n    try { (void)loop.best(4); } catch (const\
    \ std::out_of_range&) { bad = true; }\n    assert(bad);\n    bad = false;\n  \
    \  try { (void)IndependentSetIndex(std::vector<std::int64_t>(46,1), {}, 255);\
    \ }\n    catch (const std::length_error&) { bad = true; }\n    assert(bad);\n\
    \    bad = false;\n    try { (void)IndependentSetIndex(std::vector<std::int64_t>(1,1),\
    \ std::vector<Edge>{{0,1}}); }\n    catch (const std::out_of_range&) { bad = true;\
    \ }\n    assert(bad);\n    std::cout << cases << \" induced/required subset oracles,\
    \ including \" << impossible << \" infeasible\\n\";\n}\n"
  code: "#include \"../daily/graph/IndependentSetIndex.hpp\"\n#include <cassert>\n\
    #include <cstddef>\n#include <cstdint>\n#include <iostream>\n#include <limits>\n\
    #include <optional>\n#include <random>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nusing eez::daily::IndependentSetIndex;\nusing Mask = IndependentSetIndex::Mask;\n\
    using Score = IndependentSetIndex::Score;\nusing Result = IndependentSetIndex::Result;\n\
    using Edge = std::pair<int,int>;\n\nstatic std::vector<Result> independent(const\
    \ std::vector<std::int64_t>& w, const std::vector<Edge>& e) {\n    const Mask\
    \ n = Mask(1) << w.size();\n    std::vector<Result> out;\n    for (Mask mask =\
    \ 0; mask < n; ++mask) {\n        bool okay = true;\n        for (const auto&\
    \ [u, v] : e)\n            if (((mask >> u) & 1) && ((mask >> v) & 1)) { okay\
    \ = false; break; }\n        if (!okay) continue;\n        Score score = 0;\n\
    \        for (std::size_t j = 0; j < w.size(); ++j) if ((mask >> j) & 1) score\
    \ += w[j];\n        out.push_back({score, mask});\n    }\n    return out;\n}\n\
    \nstatic std::size_t cases, impossible;\nstatic void check(const IndependentSetIndex&\
    \ index, const std::vector<Result>& oracle, Mask a, Mask r) {\n    std::optional<Result>\
    \ expected;\n    for (const auto& x : oracle) if (!(x.vertices & ~a) && (r & x.vertices)\
    \ == r) {\n        if (!expected || x.score > expected->score) expected = x;\n\
    \    }\n    const auto actual = index.best(a, r);\n    assert(actual.has_value()\
    \ == expected.has_value());\n    if (actual) assert(actual->score == expected->score\
    \ && actual->vertices == expected->vertices);\n    else ++impossible;\n    ++cases;\n\
    }\n\nint main() {\n    std::mt19937_64 rng(99648);\n    for (int n = 0; n <= 4;\
    \ ++n) {\n        std::vector<Edge> all;\n        for (int i = 0; i < n; ++i)\
    \ for (int j = i + 1; j < n; ++j) all.emplace_back(i,j);\n        for (Mask graph\
    \ = 0; graph < (Mask(1) << all.size()); ++graph) {\n            std::vector<Edge>\
    \ e;\n            std::vector<std::int64_t> w(n);\n            for (std::size_t\
    \ i = 0; i < all.size(); ++i) if ((graph >> i) & 1) e.push_back(all[i]);\n   \
    \         for (int i = 0; i < n; ++i) w[i] = static_cast<int>((graph + i) % 5)\
    \ - 2;\n            const IndependentSetIndex index(w,e);\n            const auto\
    \ oracle = independent(w,e);\n            for (Mask a = 0; a <= index.full_mask();\
    \ ++a)\n                for (Mask r = 0; r <= index.full_mask(); ++r) check(index,\
    \ oracle, a, r);\n        }\n    }\n    constexpr auto H = std::numeric_limits<std::int64_t>::max();\n\
    \    constexpr auto L = std::numeric_limits<std::int64_t>::min();\n    const std::int64_t\
    \ presets[]{L,H,1,-1,0,2,0,1};\n    for (int t = 0; t < 2000; ++t) {\n       \
    \ const int n = 1 + rng() % 11, m = rng() % 31;\n        std::vector<std::int64_t>\
    \ w(n);\n        for (auto& x : w) x = presets[rng() % 8];\n        std::vector<Edge>\
    \ e;\n        for (int i = 0; i < m; ++i) e.emplace_back(rng() % n,rng() % n);\n\
    \        const IndependentSetIndex idx(w,e);\n        const auto oracle = independent(w,e);\n\
    \        check(idx, oracle, idx.full_mask(), 0);\n        for (int i = 0; i <\
    \ 30; ++i) {\n            const Mask a = rng() & idx.full_mask();\n          \
    \  Mask r = rng() & idx.full_mask();\n            if (i % 2) r &= a;\n       \
    \     check(idx, oracle, a, r);\n        }\n    }\n    constexpr Mask full = (Mask(1)\
    \ << 46) - 1;\n    {\n        const IndependentSetIndex empty(std::vector<std::int64_t>(46,H),\
    \ {});\n        const auto val = empty.best(full);\n        assert(val && val->vertices\
    \ == full && val->score == Score(46)*H);\n    }\n    {\n        std::vector<Edge>\
    \ all;\n        for (int i = 0; i < 46; ++i) for (int j = i+1; j < 46; ++j) all.emplace_back(i,j);\n\
    \        const IndependentSetIndex clique(std::vector<std::int64_t>(46,H), all);\n\
    \        assert(clique.best(full)->vertices == 1 && !clique.best(full,3));\n \
    \       assert(clique.best(full, Mask(1) << 45)->vertices == (Mask(1) << 45));\n\
    \    }\n    const IndependentSetIndex loop(std::vector<std::int64_t>{H,L}, std::vector<Edge>{{0,0}});\n\
    \    assert(!loop.best(3,1) && loop.best(3,2)->score == L && loop.best(3)->vertices\
    \ == 0);\n    bool bad = false;\n    try { (void)loop.best(4); } catch (const\
    \ std::out_of_range&) { bad = true; }\n    assert(bad);\n    bad = false;\n  \
    \  try { (void)IndependentSetIndex(std::vector<std::int64_t>(46,1), {}, 255);\
    \ }\n    catch (const std::length_error&) { bad = true; }\n    assert(bad);\n\
    \    bad = false;\n    try { (void)IndependentSetIndex(std::vector<std::int64_t>(1,1),\
    \ std::vector<Edge>{{0,1}}); }\n    catch (const std::out_of_range&) { bad = true;\
    \ }\n    assert(bad);\n    std::cout << cases << \" induced/required subset oracles,\
    \ including \" << impossible << \" infeasible\\n\";\n}\n"
  dependsOn:
  - daily/graph/IndependentSetIndex.hpp
  isVerificationFile: false
  path: tests/independent_set_index.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/independent_set_index.cpp
layout: document
redirect_from:
- /library/tests/independent_set_index.cpp
- /library/tests/independent_set_index.cpp.html
title: tests/independent_set_index.cpp
---
