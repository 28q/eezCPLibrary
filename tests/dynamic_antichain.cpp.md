---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/DynamicAntichain.hpp
    title: "\u6839\u4ED8\u304D\u68EE\u306E\u52D5\u7684\u6700\u5927\u91CD\u307F\u53CD\
      \u9396 (DynamicMaximumWeightAntichain)"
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
    \ daily/data-structure/DynamicAntichain.hpp: line 2: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/data-structure/DynamicAntichain.hpp\"\n\n#include <cassert>\n\
    #include <climits>\n#include <numeric>\n#include <random>\n\nusing eez::daily::DynamicMaximumWeightAntichain;\n\
    \nstatic bool ancestor(const std::vector<int>& p, int a, int b) {\n    for (;\
    \ b != -1; b = p[b]) if (a == b) return true;\n    return a == -1;\n}\nstatic\
    \ long long exhaustive(const std::vector<int>& p,\n    const std::vector<long\
    \ long>& w, int root) {\n    long long best = 0;\n    for (unsigned mask = 1;\
    \ mask < (1u << p.size()); ++mask) {\n        bool good = true;\n        long\
    \ long sum = 0;\n        for (int v = 0; v < int(p.size()); ++v) if ((mask >>\
    \ v) & 1u) {\n            good &= ancestor(p, root, v);\n            for (int\
    \ u = p[v]; u != -1; u = p[u])\n                good &= !((mask >> u) & 1u);\n\
    \            sum += w[v];\n        }\n        if (good) best = std::max(best,\
    \ sum);\n    }\n    return best;\n}\n// Recompute from scratch by recursive traversal\
    \ on the small oracle forests.\nstatic long long rec(const std::vector<int>& p,\n\
    \    const std::vector<long long>& w, int root) {\n    long long sum = 0;\n  \
    \  for (int v = 0; v < int(p.size()); ++v)\n        if (p[v] == root) sum += rec(p,\
    \ w, v);\n    return root == -1 ? sum : std::max(w[root], sum);\n}\nint main()\
    \ {\n    std::mt19937 rng(371984);\n    for (int n : {0, 1, 2, 5, 8, 17, 84, 229})\
    \ {\n        for (int t = 0; t < 28; ++t) {\n            std::vector<int> order(n),\
    \ p(n);\n            std::iota(order.begin(), order.end(), 0);\n            std::shuffle(order.begin(),\
    \ order.end(), rng);\n            for (int i = 0; i < n; ++i) {\n            \
    \    int k = int(rng() % (i + 1));\n                p[order[i]] = k == i ? -1\
    \ : order[k];\n            }\n            std::vector<long long> w(n);\n     \
    \       DynamicMaximumWeightAntichain d(p, w);\n            for (int q = 0; q\
    \ < 90; ++q) {\n                if (n) {\n                    int v = int(rng()\
    \ % n);\n                    d.set_weight(v, w[v] = int(rng() % 201) - 100);\n\
    \                }\n                auto expected = [&](int v) {\n           \
    \         return n <= 8 ? exhaustive(p, w, v) : rec(p, w, v);\n              \
    \  };\n                assert(d.best_all() == expected(-1));\n               \
    \ for (int i = 0; i < std::min(3, n); ++i) {\n                    int v = int(rng()\
    \ % n);\n                    assert(d.best_subtree(v) == expected(v));\n     \
    \           }\n            }\n        }\n    }\n    DynamicMaximumWeightAntichain\
    \ bounds({-1, 0, 0, 2, 2},\n                                          {0, 0, 0,\
    \ 0, LLONG_MAX});\n    assert(bounds.best_all() == LLONG_MAX);\n    bounds.set_weight(4,\
    \ LLONG_MIN);\n    assert(bounds.best_all() == 0);\n    bounds.set_weight(3, LLONG_MAX);\n\
    \    assert(bounds.best_all() == LLONG_MAX);\n    for (const std::vector<int>&\
    \ p : {std::vector<int>{1, 0}, {0}, {3}, {-2}}) {\n        bool rejected = false;\n\
    \        try {\n            DynamicMaximumWeightAntichain d(p, std::vector<long\
    \ long>(p.size()));\n        } catch (const std::invalid_argument&) { rejected\
    \ = true; }\n        assert(rejected);\n    }\n    std::vector<int> path(100000);\n\
    \    std::iota(path.begin(), path.end(), -1);\n    DynamicMaximumWeightAntichain\
    \ deep(path, std::vector<long long>(path.size(), -5));\n    deep.set_weight(99999,\
    \ 7);\n    deep.set_weight(42, 18);\n    assert(deep.best_all() == 18 && deep.best_subtree(43)\
    \ == 7);\n}\n"
  dependsOn:
  - daily/data-structure/DynamicAntichain.hpp
  isVerificationFile: false
  path: tests/dynamic_antichain.cpp
  requiredBy: []
  timestamp: '2026-12-15 22:14:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/dynamic_antichain.cpp
layout: document
redirect_from:
- /library/tests/dynamic_antichain.cpp
- /library/tests/dynamic_antichain.cpp.html
title: tests/dynamic_antichain.cpp
---
