---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/GuardedOrderArrangements.hpp
    title: "GCD\u30FB\u7D20\u6570\u9577\u30FB\u5076\u5947\u6761\u4EF6\u4ED8\u304D\u4EA4\
      \u63DB\u306B\u3088\u308B\u6574\u5217"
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
    \ daily/algorithm/GuardedOrderArrangements.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"../../daily/algorithm/GuardedOrderArrangements.hpp\"\n#include\
    \ <cassert>\n#include <iostream>\n#include <random>\n#include <set>\nusing namespace\
    \ eez::daily::arrangement;\nusing V = std::vector<int>;\nusing U = std::uint64_t;\n\
    static U num = 0;\n#define OK(expr)                                          \
    \                                                   \\\n    do {             \
    \                                                                            \
    \            \\\n        ++num;                                              \
    \                                                 \\\n        if (!(expr)) { \
    \                                                                            \
    \          \\\n            std::cerr << \"line \" << __LINE__ << \"\\n\";    \
    \                                                    \\\n            std::abort();\
    \                                                                            \
    \        \\\n        }                                                       \
    \                                             \\\n    } while (false)\nstd::vector<V>\
    \ words(int n, int d) {\n    std::vector<V> rows(1);\n    while (n--) {\n    \
    \    std::vector<V> next;\n        for (V v : rows) {\n            v.push_back(0);\n\
    \            for (int i = 0; i < d; ++i) {\n                v.back() = i;\n  \
    \              next.push_back(v);\n            }\n        }\n        rows.swap(next);\n\
    \    }\n    return rows;\n}\ntemplate <class F> std::map<V, int> orbit(const V\
    \ &s, F neighbors) {\n    std::map<V, int> d;\n    std::queue<V> q;\n    q.push(s);\n\
    \    d[s] = 0;\n    while (!q.empty()) {\n        V v = q.front();\n        q.pop();\n\
    \        int k = d[v];\n        neighbors(v, [&](const V &w) {\n            if\
    \ (d.emplace(w, k + 1).second)\n                q.push(w);\n        });\n    }\n\
    \    return d;\n}\nvoid moves(const V &p, int m, auto emit) {\n    const int n\
    \ = p.size();\n    V v = p;\n    for (int i = 0; i < n; ++i)\n        for (int\
    \ j = i + 1; j < n; ++j) {\n            if ((m == 1 && std::gcd(p[i], p[j]) ==\
    \ *std::min_element(p.begin(), p.end())) ||\n                (m == 2 && j == i\
    \ + 1)) {\n                std::swap(v[i], v[j]);\n                emit(v);\n\
    \                std::swap(v[i], v[j]);\n            }\n        }\n    if (m ==\
    \ 0)\n        for (int i = 0; i + 2 < n; ++i)\n            if ((p[i] + p[i + 1]\
    \ + p[i + 2]) % 2 == 0) {\n                v = p;\n                std::sort(v.begin()\
    \ + i, v.begin() + i + 3);\n                do {\n                    emit(v);\n\
    \                } while (std::next_permutation(v.begin() + i, v.begin() + i +\
    \ 3));\n            }\n    if (m == 3)\n        for (int k = 1; k * 2 <= n; ++k)\
    \ {\n            v = p;\n            std::swap_ranges(v.begin(), v.begin() + k,\
    \ v.end() - k);\n            emit(v);\n        }\n}\nvoid equivalence(const std::vector<V>\
    \ &all, int m) {\n    std::map<V, int> label;\n    int id = 0;\n    for (auto\
    \ v : all)\n        if (!label.contains(v)) {\n            auto d = orbit(v, [&](auto\
    \ a, auto f) { moves(a, m, f); });\n            for (auto &[b, k] : d) {\n   \
    \             (void)k;\n                label[b] = id;\n            }\n      \
    \      ++id;\n        }\n    for (auto &a : all)\n        for (auto &b : all)\
    \ {\n            bool z = m == 0   ? permute_even_sum_triples(a, b)\n        \
    \             : m == 1 ? swap_when_gcd_is_minimum(a, b)\n                    \
    \          : swap_equal_ends(a, b);\n            OK(z == (label[a] == label[b]));\n\
    \        }\n}\nauto distances(V s) {\n    std::map<V, int> d;\n    std::priority_queue<std::pair<int,\
    \ V>, std::vector<std::pair<int, V>>, std::greater<>> pq;\n    d[s] = 0;\n   \
    \ pq.emplace(0, s);\n    while (!pq.empty()) {\n        auto [cost, v] = pq.top();\n\
    \        pq.pop();\n        if (d[v] != cost)\n            continue;\n       \
    \ for (int i = 0; i < (int)v.size(); ++i)\n            for (int j = 0; j < i;\
    \ ++j) {\n                V w = v;\n                std::swap(w[i], w[j]);\n \
    \               int c = cost + i + j;\n                if (!d.contains(w) || c\
    \ < d[w]) {\n                    d[w] = c;\n                    pq.emplace(c,\
    \ w);\n                }\n            }\n    }\n    return d;\n}\nint main() {\n\
    \    for (int n = 0; n <= 5; ++n) {\n        auto w = words(n, 3);\n        equivalence(w,\
    \ 0);\n        equivalence(w, 3);\n        for (auto &a : w)\n            for\
    \ (int &x : a)\n                x = (x + 1) * 2;\n        equivalence(w, 1);\n\
    \    }\n    for (int n = 0; n <= 6; ++n)\n        for (auto p : words(n, 3)) {\n\
    \            auto inv = [](const V &v) {\n                int r = 0;\n       \
    \         for (int i = 0; i < (int)v.size(); ++i)\n                    for (int\
    \ j = 0; j < i; ++j)\n                        r += v[j] > v[i];\n            \
    \    return r;\n            };\n            auto z = best_inversion_swap(p);\n\
    \            OK(bool(z) == (n >= 2));\n            if (z) {\n                int\
    \ best = 999, ways = 0;\n                for (int i = 0; i < n; ++i)\n       \
    \             for (int j = 0; j < i; ++j) {\n                        V v = p;\n\
    \                        std::swap(v[i], v[j]);\n                        int d\
    \ = inv(v) - inv(p);\n                        if (d < best) {\n              \
    \              best = d;\n                            ways = 0;\n            \
    \            }\n                        if (d == best)\n                     \
    \       ++ways;\n                    }\n                V v = p;\n           \
    \     std::swap(v[z->example.first], v[z->example.second]);\n                OK(z->change\
    \ == best && z->choices == U(ways) && inv(v) - inv(p) == best);\n            }\n\
    \            for (bool lower : {true, false}) {\n                std::optional<V>\
    \ best;\n                for (int i = 0; i < n; ++i)\n                    for\
    \ (int j = 0; j < i; ++j) {\n                        auto v = p;\n           \
    \             std::swap(v[i], v[j]);\n                        if (lower ? v <\
    \ p : p < v) {\n                            if (!best || (lower ? *best < v :\
    \ v < *best))\n                                best = v;\n                   \
    \     }\n                    }\n                auto pair = nearest_by_one_swap(p,\
    \ lower);\n                OK(bool(pair) == bool(best));\n                if (pair)\
    \ {\n                    auto v = p;\n                    std::swap(v[pair->first],\
    \ v[pair->second]);\n                    OK(v == *best);\n                }\n\
    \            }\n        }\n    for (int n = 0; n <= 5; ++n) {\n        auto all\
    \ = words(n, 3);\n        for (auto a : all) {\n            auto dist = distances(a);\n\
    \            for (auto b : all) {\n                int best = 999;\n         \
    \       for (const auto &[v, d] : dist) {\n                    bool ok = true;\n\
    \                    for (int i = 0; i < n; ++i)\n                        ok &=\
    \ v[i] != b[i];\n                    if (ok)\n                        best = std::min(best,\
    \ d);\n                }\n                auto z = position_cost_avoid_equal(a,\
    \ b);\n                OK((best != 999) == bool(z));\n                if (z)\n\
    \                    OK(*z == U(best));\n            }\n        }\n    }\n   \
    \ for (int n = 0; n <= 7; ++n) {\n        V p(n);\n        std::iota(p.begin(),\
    \ p.end(), 0);\n        do {\n            V q = p;\n            for (auto [i,\
    \ j] : sort_with_prime_lengths(q)) {\n                int len = j - i + 1;\n \
    \               OK(i >= 0 && i < j && j < n);\n                for (int d = 2;\
    \ d * d <= len; ++d)\n                    OK(len % d != 0);\n                std::swap(q[i],\
    \ q[j]);\n            }\n            OK(std::is_sorted(q.begin(), q.end()));\n\
    \        } while (std::next_permutation(p.begin(), p.end()));\n    }\n    std::mt19937\
    \ rng(9804);\n    for (int trial = 0; trial < 7000; ++trial) {\n        int n\
    \ = rng() % 8;\n        V a(n), b(n);\n        for (auto &x : a)\n           \
    \ x = rng() % std::max(1, n);\n        for (auto &x : b)\n            x = rng()\
    \ % std::max(1, n);\n        if (trial % 2) {\n            std::iota(a.begin(),\
    \ a.end(), 0);\n            std::iota(b.begin(), b.end(), 0);\n            std::shuffle(b.begin(),\
    \ b.end(), rng);\n            for (int i = 0; i < n; ++i)\n                if\
    \ (rng() & 1)\n                    std::swap(a[i], b[i]);\n        }\n       \
    \ int best = 99;\n        for (int s = 0; s < (1 << n); ++s) {\n            std::set<int>\
    \ x, y;\n            int c = 0;\n            for (int i = 0; i < n; ++i) {\n \
    \               bool t = s >> i & 1;\n                c += t;\n              \
    \  x.insert(t ? b[i] : a[i]);\n                y.insert(t ? a[i] : b[i]);\n  \
    \          }\n            if (x == y && (int)x.size() == n)\n                best\
    \ = std::min(best, c);\n        }\n        auto r = flip_into_two_permutations(a,\
    \ b);\n        OK(bool(r) == (best != 99));\n        if (r) {\n            OK((int)r->size()\
    \ == best);\n            for (int i : *r)\n                std::swap(a[i], b[i]);\n\
    \            std::sort(a.begin(), a.end());\n            std::sort(b.begin(),\
    \ b.end());\n            OK(a == b && std::adjacent_find(a.begin(), a.end()) ==\
    \ a.end());\n        }\n        V v(n), at(n), want;\n        for (int i = 0;\
    \ i < n; ++i) {\n            v[i] = int(rng() % 11) - 5;\n            at[i] =\
    \ rng() % (i + 1);\n            want.insert(want.begin() + at[i], v[i]);\n   \
    \     }\n        OK(reconstruct_indexed_insertions(v, at) == want);\n        V\
    \ id(n), k(n);\n        std::iota(id.begin(), id.end(), 0);\n        std::shuffle(id.begin(),\
    \ id.end(), rng);\n        for (int i = 0; i < n; ++i)\n            for (int j\
    \ = 0; j < i; ++j)\n                k[id[i]] += v[id[j]] >= v[id[i]];\n      \
    \  if (trial % 2 && n)\n            k[rng() % n] = rng() % (n + 1);\n        auto\
    \ valid = [&](const V &p) {\n            for (int i = 0; i < n; ++i) {\n     \
    \           int cnt = 0;\n                for (int j = 0; j < i; ++j)\n      \
    \              cnt += v[p[j]] >= v[p[i]];\n                if (k[p[i]] != cnt)\n\
    \                    return false;\n            }\n            return true;\n\
    \        };\n        std::sort(id.begin(), id.end());\n        bool can = false;\n\
    \        do {\n            if (valid(id)) {\n                can = true;\n   \
    \             break;\n            }\n        } while (std::next_permutation(id.begin(),\
    \ id.end()));\n        auto q = queue_from_taller_counts(v, k);\n        OK(bool(q)\
    \ == can);\n        if (q)\n            OK(valid(*q));\n    }\n    OK(best_inversion_swap({std::numeric_limits<int>::max(),\
    \ -1})->change == -1);\n    bool threw = false;\n    try {\n        reconstruct_indexed_insertions({1},\
    \ {1});\n    } catch (const std::invalid_argument &) {\n        threw = true;\n\
    \    }\n    OK(threw);\n    std::cout << num << \" finite oracle/replay checks\\\
    n\";\n}\n"
  dependsOn:
  - daily/algorithm/GuardedOrderArrangements.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/guarded_order_arrangements.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:34:35+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/guarded_order_arrangements.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/guarded_order_arrangements.cpp
- /library/tests/sequence_transforms/guarded_order_arrangements.cpp.html
title: tests/sequence_transforms/guarded_order_arrangements.cpp
---
