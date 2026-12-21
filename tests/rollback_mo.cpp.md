---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/RollbackMo.hpp
    title: "\u8FFD\u52A0\u30FB\u30ED\u30FC\u30EB\u30D0\u30C3\u30AF\u3067\u533A\u9593\
      \u30AF\u30A8\u30EA\u3092\u51E6\u7406\u3059\u308B (Rollback Mo)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/RollbackMo.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RollbackMo.hpp.html\n\
    \n#include <algorithm>\n#include <cassert>\n#include <cmath>\n#include <cstddef>\n\
    #include <span>\n\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// State starts empty. answer(id) records the answer without changing the\n\
    // represented sequence; those outputs must survive rollback.\ntemplate<class\
    \ State>\nvoid rollback_mo(int n, std::span<const std::pair<int,int>> ranges,\
    \ State& state) {\n    assert(n >= 0);\n    if (ranges.empty()) return;\n    const\
    \ int width = std::max(1, int(n / std::sqrt(ranges.size())));\n    struct Query\
    \ { int l, r, block; std::size_t id; };\n    std::vector<Query> pending;\n   \
    \ pending.reserve(ranges.size());\n    const auto empty = state.snapshot();\n\
    \    for (std::size_t id = 0; id < ranges.size(); ++id) {\n        const auto\
    \ [l, r] = ranges[id];\n        assert(0 <= l && l <= r && r <= n);\n        if\
    \ (l == r || l / width == (r-1) / width) {\n            for (int i = l; i < r;\
    \ ++i) state.add_right(i);\n            state.answer(id);\n            state.rollback(empty);\n\
    \        } else {\n            pending.push_back({l, r, l / width, id});\n   \
    \     }\n    }\n    std::sort(pending.begin(), pending.end(), [](const Query&\
    \ a, const Query& b) {\n        if (a.block != b.block) return a.block < b.block;\n\
    \        if (a.r != b.r) return a.r < b.r;\n        return a.id < b.id;\n    });\n\
    \    int block = -1, boundary = 0, right = 0;\n    for (const auto& q : pending)\
    \ {\n        if (q.block != block) {\n            state.rollback(empty);\n   \
    \         block = q.block;\n            // A crossing query guarantees that boundary\
    \ <= n.\n            boundary = right = (block + 1) * width;\n        }\n    \
    \    while (right < q.r) state.add_right(right++);\n        const auto suffix\
    \ = state.snapshot();\n        for (int i = boundary; i > q.l;) state.add_left(--i);\n\
    \        state.answer(q.id);\n        state.rollback(suffix);\n    }\n    state.rollback(empty);\n\
    }\n\n} // namespace eez::daily\n#line 2 \"tests/rollback_mo.cpp\"\n\n#line 4 \"\
    tests/rollback_mo.cpp\"\n#include <deque>\n#include <map>\n#include <random>\n\
    \nstruct Sequence {\n    const std::vector<int>& values;\n    const std::vector<std::pair<int,int>>&\
    \ ranges;\n    std::deque<int> indices;\n    std::vector<bool> added_left;\n \
    \   std::vector<int> answered;\n    static constexpr unsigned base = 31;\n\n \
    \   std::size_t snapshot() const { return added_left.size(); }\n    void add_left(int\
    \ i) { indices.push_front(i); added_left.push_back(true); }\n    void add_right(int\
    \ i) { indices.push_back(i); added_left.push_back(false); }\n    void rollback(std::size_t\
    \ depth) {\n        while (added_left.size() > depth) {\n            if (added_left.back())\
    \ indices.pop_front();\n            else indices.pop_back();\n            added_left.pop_back();\n\
    \        }\n    }\n    void answer(std::size_t id) {\n        assert(++answered[id]\
    \ == 1);\n        auto [l,r] = ranges[id];\n        assert(int(indices.size())\
    \ == r-l);\n        unsigned got = 0, want = 0;\n        for (std::size_t j =\
    \ 0; j < indices.size(); ++j) {\n            assert(indices[j] == l+int(j));\n\
    \            got = base*got + unsigned(values[indices[j]]);\n            want\
    \ = base*want + unsigned(values[l+int(j)]);\n        }\n        assert(got ==\
    \ want); // composition of affine maps x -> 31x + value\n    }\n};\n\nstruct Mode\
    \ {\n    const std::vector<int>& values;\n    std::vector<int> freq;\n    struct\
    \ Change { int v, old_max; };\n    std::vector<Change> history;\n    int best\
    \ = 0;\n    std::vector<int> answers;\n\n    std::size_t snapshot() const { return\
    \ history.size(); }\n    void add_right(int i) {\n        const int v = values[i];\n\
    \        history.push_back({v, best});\n        best = std::max(best, ++freq[v]);\n\
    \    }\n    void add_left(int i) { add_right(i); }\n    void rollback(std::size_t\
    \ depth) {\n        while (history.size() > depth) {\n            auto [v, old]\
    \ = history.back();\n            history.pop_back();\n            --freq[v];\n\
    \            best = old;\n        }\n    }\n    void answer(std::size_t id) {\
    \ assert(answers[id] == -1); answers[id] = best; }\n};\n\nint main() {\n    std::mt19937\
    \ rng(812908);\n    for (int n : {0,1,2,3,9,35,305})\n        for (int q : {0,1,2,5,30,125,1200})\
    \ {\n            std::vector<int> a(n);\n            for (auto& x : a) x = rng()%17;\n\
    \            std::vector<std::pair<int,int>> ranges(q);\n            for (auto&\
    \ [l,r] : ranges) {\n                l = rng()%(n+1); r = rng()%(n+1);\n     \
    \           if (l>r) std::swap(l,r);\n            }\n            Sequence seq{a,\
    \ ranges, {}, {}, std::vector<int>(q)};\n            Mode mode{a, std::vector<int>(17),\
    \ {}, 0, std::vector<int>(q,-1)};\n            for (int run = 0; run < 2; ++run)\
    \ {\n                eez::daily::rollback_mo(n,ranges,seq);\n                eez::daily::rollback_mo(n,ranges,mode);\n\
    \                assert(seq.indices.empty() && seq.added_left.empty());\n    \
    \            assert(mode.best == 0 && mode.history.empty());\n               \
    \ for (int c : mode.freq) assert(c == 0);\n                for (int i = 0; i <\
    \ q; ++i) {\n                    auto [l,r] = ranges[i];\n                   \
    \ int best = 0;\n                    std::map<int,int> f;\n                  \
    \  for (int j = l; j < r; ++j) best = std::max(best, ++f[a[j]]);\n           \
    \         assert(mode.answers[i] == best && seq.answered[i] == 1);\n         \
    \           mode.answers[i] = -1;\n                    seq.answered[i] = 0;\n\
    \                }\n            }\n        }\n}\n"
  code: "#include \"../daily/algorithm/RollbackMo.hpp\"\n\n#include <cassert>\n#include\
    \ <deque>\n#include <map>\n#include <random>\n\nstruct Sequence {\n    const std::vector<int>&\
    \ values;\n    const std::vector<std::pair<int,int>>& ranges;\n    std::deque<int>\
    \ indices;\n    std::vector<bool> added_left;\n    std::vector<int> answered;\n\
    \    static constexpr unsigned base = 31;\n\n    std::size_t snapshot() const\
    \ { return added_left.size(); }\n    void add_left(int i) { indices.push_front(i);\
    \ added_left.push_back(true); }\n    void add_right(int i) { indices.push_back(i);\
    \ added_left.push_back(false); }\n    void rollback(std::size_t depth) {\n   \
    \     while (added_left.size() > depth) {\n            if (added_left.back())\
    \ indices.pop_front();\n            else indices.pop_back();\n            added_left.pop_back();\n\
    \        }\n    }\n    void answer(std::size_t id) {\n        assert(++answered[id]\
    \ == 1);\n        auto [l,r] = ranges[id];\n        assert(int(indices.size())\
    \ == r-l);\n        unsigned got = 0, want = 0;\n        for (std::size_t j =\
    \ 0; j < indices.size(); ++j) {\n            assert(indices[j] == l+int(j));\n\
    \            got = base*got + unsigned(values[indices[j]]);\n            want\
    \ = base*want + unsigned(values[l+int(j)]);\n        }\n        assert(got ==\
    \ want); // composition of affine maps x -> 31x + value\n    }\n};\n\nstruct Mode\
    \ {\n    const std::vector<int>& values;\n    std::vector<int> freq;\n    struct\
    \ Change { int v, old_max; };\n    std::vector<Change> history;\n    int best\
    \ = 0;\n    std::vector<int> answers;\n\n    std::size_t snapshot() const { return\
    \ history.size(); }\n    void add_right(int i) {\n        const int v = values[i];\n\
    \        history.push_back({v, best});\n        best = std::max(best, ++freq[v]);\n\
    \    }\n    void add_left(int i) { add_right(i); }\n    void rollback(std::size_t\
    \ depth) {\n        while (history.size() > depth) {\n            auto [v, old]\
    \ = history.back();\n            history.pop_back();\n            --freq[v];\n\
    \            best = old;\n        }\n    }\n    void answer(std::size_t id) {\
    \ assert(answers[id] == -1); answers[id] = best; }\n};\n\nint main() {\n    std::mt19937\
    \ rng(812908);\n    for (int n : {0,1,2,3,9,35,305})\n        for (int q : {0,1,2,5,30,125,1200})\
    \ {\n            std::vector<int> a(n);\n            for (auto& x : a) x = rng()%17;\n\
    \            std::vector<std::pair<int,int>> ranges(q);\n            for (auto&\
    \ [l,r] : ranges) {\n                l = rng()%(n+1); r = rng()%(n+1);\n     \
    \           if (l>r) std::swap(l,r);\n            }\n            Sequence seq{a,\
    \ ranges, {}, {}, std::vector<int>(q)};\n            Mode mode{a, std::vector<int>(17),\
    \ {}, 0, std::vector<int>(q,-1)};\n            for (int run = 0; run < 2; ++run)\
    \ {\n                eez::daily::rollback_mo(n,ranges,seq);\n                eez::daily::rollback_mo(n,ranges,mode);\n\
    \                assert(seq.indices.empty() && seq.added_left.empty());\n    \
    \            assert(mode.best == 0 && mode.history.empty());\n               \
    \ for (int c : mode.freq) assert(c == 0);\n                for (int i = 0; i <\
    \ q; ++i) {\n                    auto [l,r] = ranges[i];\n                   \
    \ int best = 0;\n                    std::map<int,int> f;\n                  \
    \  for (int j = l; j < r; ++j) best = std::max(best, ++f[a[j]]);\n           \
    \         assert(mode.answers[i] == best && seq.answered[i] == 1);\n         \
    \           mode.answers[i] = -1;\n                    seq.answered[i] = 0;\n\
    \                }\n            }\n        }\n}\n"
  dependsOn:
  - daily/algorithm/RollbackMo.hpp
  isVerificationFile: false
  path: tests/rollback_mo.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/rollback_mo.cpp
layout: document
redirect_from:
- /library/tests/rollback_mo.cpp
- /library/tests/rollback_mo.cpp.html
title: tests/rollback_mo.cpp
---
