---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ConstrainedArrangementGoals.hpp
    title: "\u76EE\u6A19\u6761\u4EF6\u3092\u6E80\u305F\u3059\u4E26\u3079\u66FF\u3048\
      \u306E\u69CB\u6210\u3068\u6700\u9069\u5316"
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ConstrainedArrangementGoals.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"../../daily/algorithm/ConstrainedArrangementGoals.hpp\"\n#include\
    \ <iostream>\n#include <map>\n#include <set>\n#include <random>\nusing namespace\
    \ eez::daily::arrangement;\nusing V = std::vector<int>;\nusing U = std::uint64_t;\n\
    static U num = 0;\n#define OK(e)                                             \
    \                                                   \\\n    do {             \
    \                                                                            \
    \            \\\n        ++num;                                              \
    \                                                 \\\n        if (!(e)) {    \
    \                                                                            \
    \          \\\n            std::cerr << __LINE__ << \"\\n\";                 \
    \                                                  \\\n            std::abort();\
    \                                                                            \
    \        \\\n        }                                                       \
    \                                             \\\n    } while (false)\nV id(int\
    \ n) {\n    V a(n);\n    std::iota(a.begin(), a.end(), 0);\n    return a;\n}\n\
    int inv(const V &a) {\n    int c = 0;\n    for (int j = 0; j < (int)a.size();\
    \ ++j)\n        for (int i = 0; i < j; ++i)\n            c += a[i] > a[j];\n \
    \   return c;\n}\nstd::vector<V> words(int n, int d) {\n    std::vector<V> a(1);\n\
    \    while (n--) {\n        std::vector<V> b;\n        for (auto v : a) {\n  \
    \          v.push_back(0);\n            for (int i = 0; i < d; ++i) {\n      \
    \          v.back() = i;\n                b.push_back(v);\n            }\n   \
    \     }\n        a.swap(b);\n    }\n    return a;\n}\nusing E = std::optional<int>;\n\
    bool replay(const std::vector<E> &events, const V &values) {\n    std::multiset<int>\
    \ q;\n    int t = 0;\n    for (E e : events) {\n        if (!e) {\n          \
    \  if (t == (int)values.size())\n                return false;\n            q.insert(values[t++]);\n\
    \        } else {\n            if (q.empty() || *q.begin() != *e)\n          \
    \      return false;\n            q.erase(q.begin());\n        }\n    }\n    return\
    \ q.empty() && t == (int)values.size();\n}\nint main() {\n    std::mt19937 rng(2913);\n\
    \    for (int n = 0; n <= 8; ++n) {\n        std::set<std::pair<int, int>> shapes;\n\
    \        V p = id(n);\n        do {\n            int a = 0, b = 0;\n         \
    \   for (int i = 1; i + 1 < n; ++i) {\n                a += p[i] > p[i - 1] &&\
    \ p[i] > p[i + 1];\n                b += p[i] < p[i - 1] && p[i] < p[i + 1];\n\
    \            }\n            shapes.emplace(a, b);\n            if (n > 7)\n  \
    \              continue;\n            auto plan = lexicographically_largest_suffix_packets(p);\n\
    \            V want, got;\n            for (auto [l, r] : plan)\n            \
    \    got.insert(got.end(), p.begin() + l, p.begin() + r);\n            for (int\
    \ s = 0; s < (1 << std::max(0, n - 1)); ++s) {\n                V w;\n       \
    \         int end = n;\n                for (int i = n - 2; i >= -1; --i)\n  \
    \                  if (i < 0 || (s >> i & 1)) {\n                        w.insert(w.end(),\
    \ p.begin() + i + 1, p.begin() + end);\n                        end = i + 1;\n\
    \                    }\n                want = std::max(want, w);\n          \
    \  }\n            OK(want == got);\n            for (int first = 0; first < 2;\
    \ ++first) {\n                auto q = p;\n                auto rounds = forced_odd_even_sort_rounds(q,\
    \ first);\n                OK((int)rounds.size() <= n);\n                int phase\
    \ = first;\n                for (const auto &edges : rounds) {\n             \
    \       V expected;\n                    for (int i = phase; i + 1 < n; i += 2)\n\
    \                        if (q[i] > q[i + 1]) {\n                            expected.push_back(i);\n\
    \                            std::swap(q[i], q[i + 1]);\n                    \
    \    }\n                    OK(expected == edges);\n                    phase\
    \ ^= 1;\n                }\n                OK(q == id(n));\n            }\n \
    \       } while (std::next_permutation(p.begin(), p.end()));\n        for (int\
    \ a = 0; a <= n + 1; ++a)\n            for (int b = 0; b <= n + 1; ++b) {\n  \
    \              auto out = arrange_peak_valley_counts(n, a, b);\n             \
    \   OK(bool(out) == shapes.contains({a, b}));\n                if (out) {\n  \
    \                  int A = 0, B = 0;\n                    auto v = *out;\n   \
    \                 for (int i = 1; i + 1 < n; ++i) {\n                        A\
    \ += v[i] > v[i - 1] && v[i] > v[i + 1];\n                        B += v[i] <\
    \ v[i - 1] && v[i] < v[i + 1];\n                    }\n                    std::sort(v.begin(),\
    \ v.end());\n                    OK(A == a && B == b && v == id(n));\n       \
    \         }\n            }\n        for (int l = 0; l <= n; ++l)\n           \
    \ for (int r = l; r <= n; ++r) {\n                std::set<int> sums;\n      \
    \          for (int m = 0; m < (1 << n); ++m) {\n                    int k = 0,\
    \ sum = 0;\n                    for (int i = 0; i < n; ++i)\n                \
    \        if (m >> i & 1) {\n                            ++k;\n               \
    \             sum += i + 1;\n                        }\n                    if\
    \ (k == r - l)\n                        sums.insert(sum);\n                }\n\
    \                for (int s = -1; s <= n * (n + 1) / 2 + 1; ++s) {\n         \
    \           auto v = permutation_with_interval_sum(n, l, r, s);\n            \
    \        OK(bool(v) == sums.contains(s));\n                    if (v) {\n    \
    \                    OK(std::accumulate(v->begin() + l, v->begin() + r, 0) ==\
    \ s);\n                        std::sort(v->begin(), v->end());\n            \
    \            for (int i = 0; i < n; ++i)\n                            OK((*v)[i]\
    \ == i + 1);\n                    }\n                }\n            }\n      \
    \  for (auto v : words(n, 2)) {\n            auto plan = minimum_adjacent_swaps_to_alternate_parity(v);\n\
    \            V values = v;\n            std::sort(values.begin(), values.end());\n\
    \            int best = 999;\n            do {\n                bool alt = true;\n\
    \                for (int i = 1; i < n; ++i)\n                    alt &= values[i]\
    \ != values[i - 1];\n                if (!alt)\n                    continue;\n\
    \                int j[2]{};\n                V p2;\n                for (int\
    \ t : values) {\n                    while (v[j[t]] != t)\n                  \
    \      ++j[t];\n                    p2.push_back(j[t]++);\n                }\n\
    \                best = std::min(best, inv(p2));\n            } while (std::next_permutation(values.begin(),\
    \ values.end()));\n            OK((best < 999) == bool(plan));\n            if\
    \ (plan) {\n                OK(plan->swaps == best && inv(plan->indices) == best);\n\
    \                for (int i = 1; i < n; ++i)\n                    OK(v[plan->indices[i]]\
    \ != v[plan->indices[i - 1]]);\n            }\n        }\n    }\n    for (int\
    \ n = 0; n <= 300; ++n) {\n        auto v = nonaveraging_permutation(n);\n   \
    \     V pos(n);\n        for (int i = 0; i < n; ++i)\n            pos[v[i]] =\
    \ i;\n        for (int a = 0; a < n; ++a)\n            for (int b = a + 2; b <\
    \ n; b += 2)\n                OK((pos[a] < pos[(a + b) / 2]) == (pos[b] < pos[(a\
    \ + b) / 2]));\n        std::sort(v.begin(), v.end());\n        OK(v == id(n));\n\
    \    }\n    for (int t = 0; t < 3500; ++t) {\n        int n = rng() % 8;\n   \
    \     V a(n), b(n);\n        std::vector<PairScoreBlock> blocks(n);\n        for\
    \ (int i = 0; i < n; ++i) {\n            a[i] = rng() % 5;\n            b[i] =\
    \ rng() % 5;\n            blocks[i] = {static_cast<std::uint32_t>(a[i]), static_cast<std::uint32_t>(b[i])};\n\
    \        }\n        auto score = [&](const V &p) {\n            int s = 0, prior\
    \ = 0;\n            for (int i : p) {\n                s += prior * b[i];\n  \
    \              prior += a[i];\n            }\n            return s;\n        };\n\
    \        int ways = 0, best = 0;\n        auto p = id(n);\n        do {\n    \
    \        bool win = true;\n            for (int i = 0; i < n; ++i)\n         \
    \       win &= a[p[i]] > b[i];\n            ways += win;\n            best = std::max(best,\
    \ score(p));\n        } while (std::next_permutation(p.begin(), p.end()));\n \
    \       OK(count_all_winning_assignments(a, b, 17) == unsigned(ways % 17));\n\
    \        OK(score(order_blocks_by_cross_score(blocks)) == best);\n        for\
    \ (int &x : a)\n            x = rng() % std::max(1, n);\n        auto cost = circular_assignment_rotation_costs(a);\n\
    \        for (int r = 0; r < n; ++r) {\n            int s = 0;\n            for\
    \ (int i = 0; i < n; ++i) {\n                int d = std::abs((i + r) % n - a[i]);\n\
    \                s += std::min(d, n - d);\n            }\n            OK(cost[r]\
    \ == s);\n        }\n    }\n    for (int n = 0; n <= 4; ++n) {\n        V event(n,\
    \ 0);\n        event.insert(event.end(), n, 1);\n        do {\n            for\
    \ (V vals : words(n, 3)) {\n                std::vector<E> events;\n         \
    \       int i = 0;\n                for (int e : event)\n                    events.push_back(e\
    \ ? E(vals[i++]) : E{});\n                auto z = recover_priority_queue_insertions(events);\n\
    \                std::sort(vals.begin(), vals.end());\n                bool can\
    \ = false;\n                do {\n                    if (replay(events, vals))\
    \ {\n                        can = true;\n                        break;\n   \
    \                 }\n                } while (std::next_permutation(vals.begin(),\
    \ vals.end()));\n                OK(bool(z) == can);\n                if (z)\n\
    \                    OK(replay(events, *z));\n            }\n        } while (std::next_permutation(event.begin(),\
    \ event.end()));\n    }\n    std::cout << num << \" oracle / witness checks\\\
    n\";\n}\n"
  dependsOn:
  - daily/algorithm/ConstrainedArrangementGoals.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/constrained_arrangement_goals.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:34:35+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/constrained_arrangement_goals.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/constrained_arrangement_goals.cpp
- /library/tests/sequence_transforms/constrained_arrangement_goals.cpp.html
title: tests/sequence_transforms/constrained_arrangement_goals.cpp
---
