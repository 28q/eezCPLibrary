---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/OrderingRepairPlans.hpp
    title: "\u56FA\u5B9A\u70B9\u3092\u542B\u3080\u5217\u306E\u4FEE\u5FA9\u3068\u7F6E\
      \u63DB\u5236\u7D04\u306E\u5206\u89E3"
  - icon: ':warning:'
    path: daily/algorithm/PermutationConstructionPuzzles.hpp
    title: "\u9806\u5217\u306E\u9006\u69CB\u6210\u30FB\u5408\u610F\u9806\u4F4D\u30FB\
      \u8DDD\u96E2\u5236\u7D04"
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
    \ daily/algorithm/PermutationConstructionPuzzles.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"../../daily/algorithm/PermutationConstructionPuzzles.hpp\"\n#include\
    \ \"../../daily/algorithm/OrderingRepairPlans.hpp\"\n#include <iostream>\n#include\
    \ <random>\n#include <set>\nusing namespace eez::daily::arrangement;\nusing V\
    \ = std::vector<int>;\nusing U = std::uint64_t;\nstatic U checks = 0;\n#define\
    \ OK(e)                                                                      \
    \                          \\\n    do {                                      \
    \                                                               \\\n        ++checks;\
    \                                                                            \
    \                \\\n        if (!(e)) {                                     \
    \                                                     \\\n            std::cerr\
    \ << __LINE__ << \"\\n\";                                                    \
    \               \\\n            std::abort();                                \
    \                                                    \\\n        }           \
    \                                                                            \
    \             \\\n    } while (false)\nV id(int n) {\n    V p(n);\n    std::iota(p.begin(),\
    \ p.end(), 0);\n    return p;\n}\nstd::vector<V> perms(int n) {\n    auto p =\
    \ id(n);\n    std::vector<V> a;\n    do {\n        a.push_back(p);\n    } while\
    \ (std::next_permutation(p.begin(), p.end()));\n    return a;\n}\nstd::vector<V>\
    \ words(int n, int d) {\n    std::vector<V> a(1);\n    while (n--) {\n       \
    \ std::vector<V> b;\n        for (auto v : a) {\n            v.push_back(0);\n\
    \            for (int x = 0; x < d; ++x) {\n                v.back() = x;\n  \
    \              b.push_back(v);\n            }\n        }\n        a.swap(b);\n\
    \    }\n    return a;\n}\nV stackout(const V &p) {\n    V stack, out;\n    for\
    \ (int x : p) {\n        while (!stack.empty() && stack.back() < x) {\n      \
    \      out.push_back(stack.back());\n            stack.pop_back();\n        }\n\
    \        stack.push_back(x);\n    }\n    while (!stack.empty()) {\n        out.push_back(stack.back());\n\
    \        stack.pop_back();\n    }\n    return out;\n}\nV bst(V p) {\n    std::vector<std::array<int,\
    \ 2>> child(p.size(), std::array{-1, -1});\n    if (p.empty())\n        return\
    \ {};\n    for (int j = 1; j < (int)p.size(); ++j) {\n        int root = p.front();\n\
    \        for (;;) {\n            int &c = child[root][p[j] > root];\n        \
    \    if (c < 0) {\n                c = p[j];\n                break;\n       \
    \     }\n            root = c;\n        }\n    }\n    V sig{p.front()};\n    for\
    \ (auto [l, r] : child) {\n        sig.push_back(l);\n        sig.push_back(r);\n\
    \    }\n    return sig;\n}\nV ng(const V &p) {\n    int n = p.size();\n    V q(n);\n\
    \    for (int i = 0; i < n; ++i) {\n        int j = i + 1;\n        while (j <\
    \ n && p[j] < p[i])\n            ++j;\n        q[i] = j;\n    }\n    return q;\n\
    }\nint discord(const V &p, const V &q) {\n    V at(p.size());\n    for (int j\
    \ = 0; j < (int)p.size(); ++j)\n        at[p[j]] = j;\n    int c = 0;\n    for\
    \ (int j = 0; j < (int)p.size(); ++j)\n        for (int i = 0; i < j; ++i)\n \
    \           c += at[q[i]] > at[q[j]];\n    return c;\n}\nstd::int64_t dot(const\
    \ V &a, const V &b) {\n    std::int64_t s = 0;\n    for (int i = 0; i < (int)a.size();\
    \ ++i)\n        s += std::int64_t(a[i]) * b[i];\n    return s;\n}\nint cross(std::vector<Swap>\
    \ a) {\n    int c = 0;\n    for (auto &x : a)\n        if (x.first > x.second)\n\
    \            std::swap(x.first, x.second);\n    std::sort(a.begin(), a.end());\n\
    \    for (int j = 0; j < (int)a.size(); ++j)\n        for (int i = 0; i < j; ++i)\n\
    \            c += a[j].first < a[i].second && a[i].second < a[j].second;\n   \
    \ return c;\n}\nvoid generate_matchings(V free, std::vector<Swap> &now, auto &&visit)\
    \ {\n    if (free.empty()) {\n        visit(now);\n        return;\n    }\n  \
    \  for (int i = 1; i < (int)free.size(); ++i) {\n        V v = free;\n       \
    \ int l = v[0], r = v[i];\n        v.erase(v.begin() + i);\n        v.erase(v.begin());\n\
    \        now.emplace_back(l, r);\n        generate_matchings(v, now, visit);\n\
    \        now.pop_back();\n    }\n}\nint main() {\n    std::mt19937 rng(611873);\n\
    \    for (int n = 0; n <= 8; ++n) {\n        auto all = perms(n);\n        std::map<V,\
    \ int> pre, bshape, rc;\n        V succession(n + 1);\n        std::set<V> ngs;\n\
    \        std::set<int> jumps;\n        U divides = 0;\n        for (const V &p\
    \ : all) {\n            for (bool start : {false, true}) {\n                const\
    \ auto z = alternating_extrema_adjacent_plan(p, start);\n                V live\
    \ = p;\n                U total = 0;\n                OK(z.steps.size() == p.size());\n\
    \                for (int i = 0; i < n; ++i) {\n                    const auto\
    \ step = z.steps[i];\n                    const bool left = (i % 2 == 0) == start;\n\
    \                    int at = int((left ? std::min_element(live.begin(), live.end())\n\
    \                                       : std::max_element(live.begin(), live.end()))\
    \ -\n                                 live.begin());\n                    int\
    \ value = live[at], count = 0;\n                    OK(step.to_left == left &&\
    \ step.value == value && p[step.original_index] == value);\n                 \
    \   while (left ? at > 0 : at + 1 < int(live.size())) {\n                    \
    \    int next = at + (left ? -1 : 1);\n                        std::swap(live[at],\
    \ live[next]);\n                        at = next;\n                        ++count;\n\
    \                    }\n                    if (left)\n                      \
    \  live.erase(live.begin());\n                    else\n                     \
    \   live.pop_back();\n                    total += count;\n                  \
    \  OK(step.swaps == count);\n                }\n                OK(z.total_swaps\
    \ == total);\n            }\n            ++pre[stackout(p)];\n            ++bshape[bst(p)];\n\
    \            ngs.insert(ng(p));\n            int k = 0;\n            std::set<int>\
    \ d;\n            bool div = true;\n            for (int i = 0; i < n; ++i) {\n\
    \                if (i) {\n                    k += p[i] == p[i - 1] + 1;\n  \
    \                  d.insert(std::abs(p[i] - p[i - 1]));\n                }\n \
    \               div &= !(int(p[i] + 1) % (i + 1)) || !((i + 1) % (p[i] + 1));\n\
    \            }\n            ++succession[k];\n            jumps.insert(int(d.size()));\n\
    \            divides += div;\n            V best = p;\n            for (int l\
    \ = 0; l < n; ++l)\n                for (int r = l; r < n; ++r) {\n          \
    \          V v = p;\n                    std::reverse(v.begin() + l, v.begin()\
    \ + r + 1);\n                    best = std::min(best, v);\n                }\n\
    \            ++rc[best];\n        }\n        for (const V &p : all) {\n      \
    \      OK(stack_sort_preimages(p) == unsigned(pre[p]));\n            OK(same_bst_insertion_orders(p)\
    \ == unsigned(bshape[bst(p)]));\n            OK(count_preimages_of_best_reversal(p)\
    \ == (U)rc[p]);\n        }\n        for (int k = 0; k <= n; ++k) {\n         \
    \   OK(count_exact_preserved_adjacencies(n, k) == unsigned(succession[k]));\n\
    \            auto v = permutation_with_k_neighbor_distances(n, k);\n         \
    \   OK(bool(v) == jumps.contains(k));\n            if (v) {\n                std::set<int>\
    \ d;\n                for (int i = 1; i < n; ++i)\n                    d.insert(std::abs((*v)[i]\
    \ - (*v)[i - 1]));\n                std::sort(v->begin(), v->end());\n       \
    \         OK(*v == id(n) && (int)d.size() == k);\n            }\n        }\n \
    \       OK(count_divisible_position_permutations(n) == divides);\n        for\
    \ (int t = 0; t < 600; ++t) {\n            V q = ng(all[rng() % all.size()]);\n\
    \            for (int &x : q) {\n                auto w = rng() % 5;\n       \
    \         if (w < 2)\n                    x = -1;\n                else if (!w\
    \ || w == 4)\n                    x = rng() % (n + 1);\n            }\n      \
    \      auto matches = [&](const V &a) {\n                for (int i = 0; i < n;\
    \ ++i)\n                    if (q[i] != -1 && q[i] != a[i])\n                \
    \        return false;\n                return true;\n            };\n       \
    \     bool possible = false;\n            for (auto &v : ngs)\n              \
    \  if (matches(v)) {\n                    possible = true;\n                 \
    \   break;\n                }\n            auto ans = realize_next_greater_positions(q);\n\
    \            OK(bool(ans) == possible);\n            if (ans) {\n            \
    \    OK(matches(ng(*ans)));\n                std::sort(ans->begin(), ans->end());\n\
    \                OK(*ans == id(n));\n            }\n        }\n    }\n    for\
    \ (int n = 1; n <= 6; ++n) {\n        V v{1};\n        for (int i = 2; i <= n;\
    \ ++i) {\n            v.push_back(i);\n            v.push_back(i);\n        }\n\
    \        V best;\n        do {\n            V prev(n + 1, -1);\n            bool\
    \ fits = true;\n            for (int i = 0; i < (int)v.size(); ++i) {\n      \
    \          int k = v[i];\n                if (prev[k] >= 0 && i - prev[k] != k)\
    \ {\n                    fits = false;\n                    break;\n         \
    \       }\n                prev[k] = i;\n            }\n            if (fits)\n\
    \                best = std::max(best, v);\n        } while (std::next_permutation(v.begin(),\
    \ v.end()));\n        auto r = greatest_distanced_sequence(n);\n        OK(r.status\
    \ == DistancedStatus::found && r.values == best);\n        OK(greatest_distanced_sequence(n,\
    \ 0).status == DistancedStatus::limit);\n    }\n    for (int trial = 0; trial\
    \ < 1400; ++trial) {\n        int n = rng() % 7;\n        V a(n), b(n), wish(n);\n\
    \        std::vector<bool> fixed(n), down(n);\n        for (int i = 0; i < n;\
    \ ++i) {\n            a[i] = int(rng() % 11) - 4;\n            b[i] = int(rng()\
    \ % 11) - 4;\n            wish[i] = rng() % n;\n            fixed[i] = rng() %\
    \ 4 == 0;\n            down[i] = rng() & 1;\n        }\n        auto all = perms(n);\n\
    \        std::vector<V> ballots;\n        for (int j = 0; j < 3; ++j)\n      \
    \      ballots.push_back(all[rng() % all.size()]);\n        int best = 999, most\
    \ = -1;\n        bool side = false;\n        for (const V &p : all) {\n      \
    \      int cost = 0;\n            for (const V &vote : ballots)\n            \
    \    cost += discord(p, vote);\n            best = std::min(best, cost);\n   \
    \         int sat = 0;\n            bool good = true, s = true;\n            for\
    \ (int i = 0; i < n; ++i) {\n                sat += p[i] == wish[i];\n       \
    \         good &= p[i] != i;\n                s &= down[i] ? p[i] + 1 <= a[i]\
    \ : p[i] + 1 >= a[i];\n            }\n            if (good)\n                most\
    \ = std::max(most, sat);\n            side |= s;\n        }\n        auto kc =\
    \ minimum_total_adjacent_consensus(n, ballots);\n        int actual = 0;\n   \
    \     for (auto &x : ballots)\n            actual += discord(kc.order, x);\n \
    \       OK(kc.cost == (U)best && actual == best);\n        auto gd = maximize_receiving_preferences(wish);\n\
    \        OK(bool(gd) == (most >= 0));\n        if (gd) {\n            int sat\
    \ = 0;\n            for (int i = 0; i < n; ++i) {\n                OK(gd->recipient[i]\
    \ != i);\n                sat += gd->recipient[i] == wish[i];\n            }\n\
    \            auto pp = gd->recipient;\n            std::sort(pp.begin(), pp.end());\n\
    \            OK(sat == most && gd->satisfied == most && pp == id(n));\n      \
    \  }\n        auto slots = one_sided_permutation_slots(a, down);\n        OK(bool(slots)\
    \ == side);\n        if (slots) {\n            for (int i = 0; i < n; ++i)\n \
    \               OK(down[i] ? (*slots)[i] <= a[i] : (*slots)[i] >= a[i]);\n   \
    \     }\n        int edit = 999;\n        for (int mask = 0; mask < (1 << n);\
    \ ++mask) {\n            bool ok = true;\n            int prev = -1;\n       \
    \     for (int i = 0; i < n; ++i) {\n                if (mask >> i & 1) {\n  \
    \                  if (prev >= 0 && a[i] - a[prev] < i - prev)\n             \
    \           ok = false;\n                    prev = i;\n                } else\
    \ if (fixed[i])\n                    ok = false;\n            }\n            if\
    \ (ok)\n                edit = std::min(edit, n - std::popcount(unsigned(mask)));\n\
    \        }\n        auto e = strict_replacements_with_anchors(a, fixed);\n   \
    \     OK(bool(e) == (edit != 999));\n        if (e)\n            OK(*e == edit);\n\
    \        std::int64_t opt = dot(a, b);\n        std::set<Interval> er;\n     \
    \   int len = n + 1;\n        for (int l = 0; l <= n; ++l)\n            for (int\
    \ r = l; r <= n; ++r) {\n                V v = a;\n                std::reverse(v.begin()\
    \ + l, v.begin() + r);\n                opt = std::max(opt, dot(v, b));\n    \
    \            v = a;\n                v.erase(v.begin() + l, v.begin() + r);\n\
    \                if (!std::is_sorted(v.begin(), v.end()))\n                  \
    \  continue;\n                if (r - l < len) {\n                    len = r\
    \ - l;\n                    er.clear();\n                }\n                if\
    \ (r - l == len)\n                    er.emplace(l, r);\n            }\n     \
    \   auto rd = maximize_dot_after_reversal(a, b);\n        V v = a;\n        std::reverse(v.begin()\
    \ + rd.interval.first, v.begin() + rd.interval.second);\n        OK(rd.value ==\
    \ opt && dot(v, b) == opt);\n        if (!len)\n            er = {{0, 0}};\n \
    \       auto out = shortest_erasures_for_sorted_remainder(a);\n        OK((std::set<Interval>(out.begin(),\
    \ out.end()) == er));\n        auto fuel = starting_credit_for_all_rotations(a);\n\
    \        for (int t = 0; t < n; ++t) {\n            int bal = 0, need = 0;\n \
    \           for (int j = 0; j < n; ++j) {\n                bal += a[(t + j) %\
    \ n];\n                need = std::max(need, -bal);\n            }\n         \
    \   OK(fuel[t] == need);\n        }\n    }\n    for (int n = 0; n <= 4; ++n) {\n\
    \        auto all = perms(n);\n        std::set<V> possible;\n        for (const\
    \ V &x : all)\n            for (const V &y : all) {\n                V z(n);\n\
    \                for (int i = 0; i < n; ++i)\n                    z[i] = std::max(x[i],\
    \ y[i]);\n                possible.insert(z);\n            }\n        for (auto\
    \ p : words(n, std::max(1, n))) {\n            auto z = decompose_into_pointwise_max_permutations(p);\n\
    \            OK(bool(z) == possible.contains(p));\n            if (z) {\n    \
    \            for (int i = 0; i < n; ++i)\n                    OK(std::max(z->first[i],\
    \ z->second[i]) == p[i]);\n                std::sort(z->first.begin(), z->first.end());\n\
    \                std::sort(z->second.begin(), z->second.end());\n            \
    \    OK(z->first == id(n) && z->second == id(n));\n            }\n        }\n\
    \    }\n    for (int t = 0; t < 600; ++t) {\n        int n = rng() % 7;\n    \
    \    V perm = id(2 * n);\n        std::shuffle(perm.begin(), perm.end(), rng);\n\
    \        int f = rng() % (n + 1);\n        std::vector<Swap> fixed;\n        for\
    \ (int i = 0; i < 2 * f; i += 2)\n            fixed.emplace_back(perm[i], perm[i\
    \ + 1]);\n        int best = -1;\n        V rem(perm.begin() + 2 * f, perm.end());\n\
    \        auto init = fixed;\n        generate_matchings(rem, init, [&](auto &a)\
    \ { best = std::max(best, cross(a)); });\n        auto z = maximize_completed_chord_crossings(n,\
    \ fixed);\n        fixed.insert(fixed.end(), z.added.begin(), z.added.end());\n\
    \        OK(best == z.crossings && cross(fixed) == best);\n    }\n    std::cout\
    \ << checks << \" oracle/witness checks\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/PermutationConstructionPuzzles.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/OrderingRepairPlans.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/final_permutation_families.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:41:42+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/final_permutation_families.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/final_permutation_families.cpp
- /library/tests/sequence_transforms/final_permutation_families.cpp.html
title: tests/sequence_transforms/final_permutation_families.cpp
---
