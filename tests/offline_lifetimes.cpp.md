---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/OfflineLifetimes.hpp
    title: "\u6709\u52B9\u671F\u9593\u4ED8\u304D\u306E\u8FFD\u52A0\u30FB\u524A\u9664\
      \u3092\u30AA\u30D5\u30E9\u30A4\u30F3\u51E6\u7406\u3059\u308B (OfflineLifetimes)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/OfflineLifetimes.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineLifetimes.hpp.html\n\
    \n#include <cassert>\n#include <cstddef>\n#include <span>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct Lifetime { int begin, end, id; };\n\n// At\
    \ each time t, calls answer(t) with all begin <= t < end events applied\n// to\
    \ the initial state. Overlapping occurrences of the same ID apply twice.\n// Application\
    \ order is unspecified; answers must be independent of it.\n// State supplies\
    \ snapshot(), apply(id), rollback(token), answer(t).\n// Outputs written by answer()\
    \ must survive rollback.\ntemplate<class State>\nvoid run_lifetimes(int times,\
    \ std::span<const Lifetime> events, State& state) {\n    assert(times >= 0);\n\
    \    std::size_t size = 1;\n    while (size < std::size_t(times)) size *= 2;\n\
    \    if (times == 0) return;\n    std::vector<std::vector<int>> buckets(2 * size);\n\
    \    for (auto [begin, end, id] : events) {\n        assert(0 <= begin && begin\
    \ <= end && end <= times);\n        auto l = size + begin, r = size + end;\n \
    \       for (; l < r; l /= 2, r /= 2) {\n            if (l % 2) buckets[l++].push_back(id);\n\
    \            if (r % 2) buckets[--r].push_back(id);\n        }\n    }\n    auto\
    \ visit = [&](auto&& self, std::size_t i, std::size_t l, std::size_t r) -> void\
    \ {\n        if (l >= std::size_t(times)) return;\n        const auto saved =\
    \ state.snapshot();\n        for (int id : buckets[i]) state.apply(id);\n    \
    \    if (r-l == 1) state.answer(int(l));\n        else {\n            auto m =\
    \ l+(r-l)/2;\n            self(self, 2*i, l, m);\n            self(self, 2*i+1,\
    \ m, r);\n        }\n        state.rollback(saved);\n    };\n    visit(visit,\
    \ 1, 0, size);\n}\n\n} // namespace eez::daily\n#line 2 \"tests/offline_lifetimes.cpp\"\
    \n\n#include <array>\n#line 5 \"tests/offline_lifetimes.cpp\"\n#include <random>\n\
    \nusing Counts = std::array<int,9>;\nusing eez::daily::Lifetime;\nstruct State\
    \ {\n    Counts count{};\n    std::vector<int> active;\n    std::vector<Counts>\
    \ answers;\n    std::size_t snapshot() const { return active.size(); }\n    void\
    \ apply(int id) { ++count[id+4]; active.push_back(id); }\n    void rollback(std::size_t\
    \ n) {\n        while (active.size() > n) {\n            --count[active.back()+4];\n\
    \            active.pop_back();\n        }\n    }\n    void answer(int t) {\n\
    \        assert(int(answers.size()) == t);\n        answers.push_back(count);\n\
    \    }\n};\n\nint main() {\n    std::mt19937 rng(84314);\n    for (int trial =\
    \ 0; trial < 1500; ++trial) {\n        const int times = rng()%135, n = rng()%210;\n\
    \        std::vector<Lifetime> events;\n        std::vector<Counts> expected(times);\n\
    \        State s;\n        s.apply(1); // pre-existing caller state is not rolled\
    \ back\n        for (auto& x : expected) x = s.count;\n        for (int i = 0;\
    \ i < n; ++i) {\n            int l = rng()%(times+1), r = rng()%(times+1), id\
    \ = int(rng()%9)-4;\n            if (l > r) std::swap(l,r);\n            events.push_back({l,r,id});\n\
    \            for (int t=l; t<r; ++t) ++expected[t][id+4];\n        }\n       \
    \ eez::daily::run_lifetimes(times,events,s);\n        assert(s.active == std::vector<int>{1});\n\
    \        Counts base{};\n        base[5] = 1;\n        assert(s.count == base);\n\
    \        assert(s.answers == expected);\n    }\n}\n"
  code: "#include \"../daily/algorithm/OfflineLifetimes.hpp\"\n\n#include <array>\n\
    #include <cassert>\n#include <random>\n\nusing Counts = std::array<int,9>;\nusing\
    \ eez::daily::Lifetime;\nstruct State {\n    Counts count{};\n    std::vector<int>\
    \ active;\n    std::vector<Counts> answers;\n    std::size_t snapshot() const\
    \ { return active.size(); }\n    void apply(int id) { ++count[id+4]; active.push_back(id);\
    \ }\n    void rollback(std::size_t n) {\n        while (active.size() > n) {\n\
    \            --count[active.back()+4];\n            active.pop_back();\n     \
    \   }\n    }\n    void answer(int t) {\n        assert(int(answers.size()) ==\
    \ t);\n        answers.push_back(count);\n    }\n};\n\nint main() {\n    std::mt19937\
    \ rng(84314);\n    for (int trial = 0; trial < 1500; ++trial) {\n        const\
    \ int times = rng()%135, n = rng()%210;\n        std::vector<Lifetime> events;\n\
    \        std::vector<Counts> expected(times);\n        State s;\n        s.apply(1);\
    \ // pre-existing caller state is not rolled back\n        for (auto& x : expected)\
    \ x = s.count;\n        for (int i = 0; i < n; ++i) {\n            int l = rng()%(times+1),\
    \ r = rng()%(times+1), id = int(rng()%9)-4;\n            if (l > r) std::swap(l,r);\n\
    \            events.push_back({l,r,id});\n            for (int t=l; t<r; ++t)\
    \ ++expected[t][id+4];\n        }\n        eez::daily::run_lifetimes(times,events,s);\n\
    \        assert(s.active == std::vector<int>{1});\n        Counts base{};\n  \
    \      base[5] = 1;\n        assert(s.count == base);\n        assert(s.answers\
    \ == expected);\n    }\n}\n"
  dependsOn:
  - daily/algorithm/OfflineLifetimes.hpp
  isVerificationFile: false
  path: tests/offline_lifetimes.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/offline_lifetimes.cpp
layout: document
redirect_from:
- /library/tests/offline_lifetimes.cpp
- /library/tests/offline_lifetimes.cpp.html
title: tests/offline_lifetimes.cpp
---
