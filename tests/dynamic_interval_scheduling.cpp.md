---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/DynamicIntervalScheduling.hpp
    title: "\u52D5\u7684\u533A\u9593\u30B9\u30B1\u30B8\u30E5\u30FC\u30EA\u30F3\u30B0\
      \ (DynamicIntervalScheduling)"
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
    \ daily/data-structure/DynamicIntervalScheduling.hpp: line 2: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"../daily/data-structure/DynamicIntervalScheduling.hpp\"\n\n#include\
    \ <cassert>\n#include <climits>\n#include <map>\n#include <random>\n\nusing eez::daily::DynamicIntervalScheduling;\n\
    using Jobs = std::vector<std::pair<long long, long long>>;\n\n// Independent DAG\
    \ DP: at each endpoint either wait or take a job ending here.\nstatic void check(const\
    \ DynamicIntervalScheduling& ds, const Jobs& jobs,\n                  const std::vector<bool>&\
    \ active, long long l, long long r) {\n    std::map<long long, int> dp;\n    for\
    \ (auto [s, e] : jobs) dp[s] = dp[e] = 0;\n    int best = 0;\n    for (auto& [t,\
    \ value] : dp) {\n        value = best;\n        for (int i = 0; i < int(jobs.size());\
    \ ++i) {\n            auto [s, e] = jobs[i];\n            if (active[i] && l <=\
    \ s && e == t && t <= r)\n                value = std::max(value, dp.at(s) + 1);\n\
    \        }\n        best = value;\n    }\n    assert(ds.count(l, r) == best);\n\
    \    auto ids = ds.select(l, r);\n    assert(int(ids.size()) == best);\n    for\
    \ (int i : ids) {\n        assert(0 <= i && i < int(jobs.size()) && active[i]);\n\
    \        auto [s, e] = jobs[i];\n        assert(l <= s && e <= r);\n        l\
    \ = e;\n    }\n}\n\nint main() {\n    Jobs edge{{0, 2}, {LLONG_MIN, 0}, {2, LLONG_MAX},\
    \ {0, 2}, {-1, 2}};\n    DynamicIntervalScheduling ds(edge);\n    check(ds, edge,\
    \ std::vector<bool>(5, true), LLONG_MIN, LLONG_MAX);\n    assert((ds.select(LLONG_MIN,\
    \ LLONG_MAX) == std::vector<int>{1, 0, 2}));\n    ds.set(0, false);\n    assert((ds.select(0,\
    \ 2) == std::vector<int>{3}));\n    ds.set(3, false);\n    assert(ds.count(0,\
    \ 2) == 0 && ds.count(-1, 2) == 1);\n\n    std::mt19937 rng(712367);\n    for\
    \ (int n : {0, 1, 2, 7, 16, 35, 100}) {\n        for (bool initial : {false, true})\
    \ {\n            Jobs jobs;\n            for (int i = 0; i < n; ++i) {\n     \
    \           int s = int(rng() % 40) - 20;\n                jobs.emplace_back(s,\
    \ s + 1 + int(rng() % 10));\n            }\n            DynamicIntervalScheduling\
    \ schedule(jobs, initial);\n            std::vector<bool> active(n, initial);\n\
    \            for (int q = 0; q < 500; ++q) {\n                if (n) {\n     \
    \               int i = int(rng() % n);\n                    active[i] = rng()\
    \ % 2;\n                    schedule.set(i, active[i]);\n                }\n \
    \               int l = int(rng() % 51) - 20, r = int(rng() % 51) - 20;\n    \
    \            if (q % 5 && l > r) std::swap(l, r);\n                check(schedule,\
    \ jobs, active, l, r);\n            }\n        }\n    }\n\n    Jobs chain;\n \
    \   for (int i = 0; i < 100000; ++i) chain.emplace_back(i, i + 1);\n    DynamicIntervalScheduling\
    \ large(std::move(chain));\n    assert(large.count(0, 100000) == 100000);\n  \
    \  large.set(50000, false);\n    assert(large.count(121, 99001) == 99001 - 121\
    \ - 1);\n}\n"
  dependsOn:
  - daily/data-structure/DynamicIntervalScheduling.hpp
  isVerificationFile: false
  path: tests/dynamic_interval_scheduling.cpp
  requiredBy: []
  timestamp: '2026-12-15 22:10:44+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/dynamic_interval_scheduling.cpp
layout: document
redirect_from:
- /library/tests/dynamic_interval_scheduling.cpp
- /library/tests/dynamic_interval_scheduling.cpp.html
title: tests/dynamic_interval_scheduling.cpp
---
