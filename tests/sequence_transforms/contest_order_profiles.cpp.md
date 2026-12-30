---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ContestOrderProfiles.hpp
    title: "\u9806\u4F4D\u30FB\u63A5\u982D\u8F9E\u30BD\u30FC\u30C8\u30FB\u5024\u306E\
      \u7981\u6B62\u6761\u4EF6\u4ED8\u304D\u7F6E\u63DB\u69CB\u6210"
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
    \ daily/algorithm/ContestOrderProfiles.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../../daily/algorithm/ContestOrderProfiles.hpp\"\n#include <iostream>\n\
    #include <queue>\n#include <random>\nusing namespace eez::daily::arrangement;\n\
    using V = std::vector<int>;\nusing T = std::array<int, 3>;\nusing U = std::uint64_t;\n\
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
    auto windows(const V &v) {\n    std::vector<T> out;\n    for (int i = 2; i < (int)v.size();\
    \ ++i) {\n        T t{v[i - 2], v[i - 1], v[i]};\n        std::sort(t.begin(),\
    \ t.end());\n        out.push_back(t);\n    }\n    std::sort(out.begin(), out.end());\n\
    \    return out;\n}\nV mx(V a) {\n    for (int i = 1; i < (int)a.size(); ++i)\n\
    \        a[i] = std::max(a[i], a[i - 1]);\n    return a;\n}\nint collect(const\
    \ V &p) {\n    int t = 0, r = 0, n = p.size();\n    while (t < n) {\n        ++r;\n\
    \        for (int x : p)\n            if (x == t)\n                ++t;\n    }\n\
    \    return r;\n}\nstd::vector<V> words(int n, int d) {\n    std::vector<V> list(1);\n\
    \    while (n--) {\n        std::vector<V> more;\n        for (auto v : list)\
    \ {\n            v.push_back(0);\n            for (int i = 0; i < d; ++i) {\n\
    \                v.back() = i;\n                more.push_back(v);\n         \
    \   }\n        }\n        list.swap(more);\n    }\n    return list;\n}\nstd::vector<U>\
    \ ors(const std::vector<U> &a, const V &ix) {\n    std::vector<U> out;\n    U\
    \ cur = 0;\n    for (int i : ix) {\n        cur |= a[i];\n        out.push_back(cur);\n\
    \    }\n    return out;\n}\nint main() {\n    std::mt19937 rng(761877);\n    for\
    \ (int n = 0; n <= 8; ++n) {\n        V goal = id(n), p = goal;\n        std::map<V,\
    \ std::pair<V, V>> ext;\n        std::map<std::vector<T>, std::vector<V>> triple;\n\
    \        do {\n            auto &e = ext[mx(p)];\n            if (e.first.empty())\n\
    \                e.first = p;\n            e.second = p;\n            triple[windows(p)].push_back(p);\n\
    \            auto packet = sort_by_reversing_packet_order(p);\n            V v\
    \ = p;\n            OK((int)packet.size() <= std::max(0, n - 1));\n          \
    \  for (auto lens : packet) {\n                std::vector<V> seq;\n         \
    \       int at = 0;\n                for (int l : lens) {\n                  \
    \  OK(l > 0 && at + l <= n);\n                    seq.emplace_back(v.begin() +\
    \ at, v.begin() + at + l);\n                    at += l;\n                }\n\
    \                OK(at == n && lens.size() >= 2);\n                v.clear();\n\
    \                while (!seq.empty()) {\n                    v.insert(v.end(),\
    \ seq.back().begin(), seq.back().end());\n                    seq.pop_back();\n\
    \                }\n            }\n            OK(v == goal);\n            for\
    \ (int k = 1; k <= n; ++k) {\n                int t = best_fixed_window_sort(p,\
    \ k);\n                V best;\n                for (int l = 0; l + k <= n; ++l)\
    \ {\n                    v = p;\n                    std::sort(v.begin() + l,\
    \ v.begin() + l + k);\n                    best = std::max(best, v);\n       \
    \         }\n                v = p;\n                std::sort(v.begin() + t,\
    \ v.begin() + t + k);\n                OK(v == best);\n            }\n       \
    \     if (n <= 7) {\n                CollectingNumberRounds c(p);\n          \
    \      v = p;\n                OK(c.rounds() == collect(v));\n               \
    \ for (int j = 0; j < n; ++j) {\n                    int k = int(rng() % n);\n\
    \                    std::swap(v[j], v[k]);\n                    OK(c.swap_positions(j,\
    \ k) == collect(v));\n                }\n            }\n        } while (std::next_permutation(p.begin(),\
    \ p.end()));\n        for (const auto &[q, e] : ext) {\n            auto out =\
    \ permutations_with_prefix_maxima(q);\n            OK(out && out->least == e.first\
    \ && out->greatest == e.second);\n        }\n        for (const auto &[trip, list]\
    \ : triple)\n            OK(restore_unordered_triple_windows(n, trip) == list);\n\
    \        for (int t = 0; t < 200; ++t) {\n            V q(n);\n            for\
    \ (int &x : q)\n                x = int(rng() % (n + 3)) - 1;\n            OK(bool(permutations_with_prefix_maxima(q))\
    \ == ext.contains(q));\n        }\n        if (n >= 3)\n            for (int t\
    \ = 0; t < 150; ++t) {\n                std::vector<T> tri(n - 2);\n         \
    \       for (auto &x : tri) {\n                    for (int &j : x)\n        \
    \                j = rng() % n;\n                    std::sort(x.begin(), x.end());\n\
    \                }\n                std::sort(tri.begin(), tri.end());\n     \
    \           auto f = triple.find(tri);\n                auto out = restore_unordered_triple_windows(n,\
    \ tri);\n                OK(f == triple.end() ? out.empty() : f->second == out);\n\
    \            }\n    }\n    for (int n = 0; n <= 6; ++n) {\n        auto all =\
    \ words(n, 3);\n        std::map<V, int> group;\n        int code = 0;\n     \
    \   for (auto p : all)\n            if (!group.contains(p)) {\n              \
    \  std::queue<V> todo;\n                todo.push(p);\n                group[p]\
    \ = code;\n                while (!todo.empty()) {\n                    auto v\
    \ = todo.front();\n                    todo.pop();\n                    for (int\
    \ i = 0; i < n; ++i)\n                        for (int j = 0; j < i; ++j)\n  \
    \                          if (v[i] == v[j]) {\n                             \
    \   V w = v;\n                                std::reverse(w.begin() + j, w.begin()\
    \ + i + 1);\n                                if (group.emplace(w, code).second)\n\
    \                                    todo.push(w);\n                         \
    \   }\n                }\n                ++code;\n            }\n        for\
    \ (const auto &[p, g] : group)\n            for (const auto &[q, h] : group)\n\
    \                OK(reverse_between_equal_endpoints(p, q) == (g == h));\n    }\n\
    \    for (int n = 0; n <= 6; ++n) {\n        V goal = id(n);\n        for (int\
    \ t = 0; t < 6; ++t) {\n            V color(n);\n            for (int &x : color)\n\
    \                x = rng() % 3;\n            std::queue<V> q;\n            std::map<V,\
    \ std::pair<int, int>> d;\n            d[goal] = {0, 0};\n            q.push(goal);\n\
    \            while (!q.empty()) {\n                auto v = q.front();\n     \
    \           q.pop();\n                auto [depth, score] = d[v];\n          \
    \      for (int j = 0; j < n; ++j)\n                    for (int i = 0; i < j;\
    \ ++i) {\n                        std::swap(v[i], v[j]);\n                   \
    \     int r = score + (color[i] == color[j]);\n                        auto [it,\
    \ fresh] = d.emplace(v, std::pair{depth + 1, r});\n                        if\
    \ (fresh)\n                            q.push(v);\n                        else\
    \ if (it->second.first == depth + 1)\n                            it->second.second\
    \ = std::max(it->second.second, r);\n                        std::swap(v[i], v[j]);\n\
    \                    }\n            }\n            for (auto &[v, c] : d) {\n\
    \                auto a = maximize_same_color_shortest_swaps(v, color);\n    \
    \            OK(a.swaps == c.first && a.reward == c.second);\n            }\n\
    \        }\n    }\n    for (int rep = 0; rep < 1800; ++rep) {\n        int n =\
    \ rng() % 9;\n        auto p = id(n);\n        std::shuffle(p.begin(), p.end(),\
    \ rng);\n        int k = rng() % 10;\n        V todo = p, team(n);\n        int\
    \ who = 0;\n        while (!todo.empty()) {\n            int j = int(std::max_element(todo.begin(),\
    \ todo.end()) - todo.begin());\n            int l = std::max(0, j - k), r = std::min((int)todo.size(),\
    \ j + k + 1);\n            for (int i = l; i < r; ++i)\n                team[todo[i]]\
    \ = who;\n            todo.erase(todo.begin() + l, todo.begin() + r);\n      \
    \      who ^= 1;\n        }\n        auto a = alternating_priority_neighborhood_draft(p,\
    \ k);\n        for (int i = 0; i < n; ++i)\n            OK(a[i] == team[p[i]]);\n\
    \        std::vector<std::pair<int, bool>> ops;\n        auto w = p;\n       \
    \ for (int t = 0; t < 15; ++t) {\n            int r = rng() % (n + 1);\n     \
    \       bool asc = rng() & 1;\n            ops.emplace_back(r, asc);\n       \
    \     std::sort(w.begin(), w.begin() + r);\n            if (!asc)\n          \
    \      std::reverse(w.begin(), w.begin() + r);\n        }\n        OK(apply_prefix_sort_schedule(p,\
    \ ops) == w);\n        std::vector<U> bits(n);\n        for (auto &x : bits)\n\
    \            x = rng() % 32;\n        auto v = id(n);\n        std::vector<U>\
    \ best;\n        do {\n            best = std::max(best, ors(bits, v));\n    \
    \    } while (std::next_permutation(v.begin(), v.end()));\n        OK(ors(bits,\
    \ maximum_prefix_or_order(bits)) == best);\n    }\n    std::cout << num << \"\
    \ oracle/replay checks\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/ContestOrderProfiles.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/contest_order_profiles.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:34:35+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/contest_order_profiles.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/contest_order_profiles.cpp
- /library/tests/sequence_transforms/contest_order_profiles.cpp.html
title: tests/sequence_transforms/contest_order_profiles.cpp
---
