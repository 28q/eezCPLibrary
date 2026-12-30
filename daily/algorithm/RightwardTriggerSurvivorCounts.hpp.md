---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_28.cpp
    title: tests/sequence_transforms/range2_28.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RightwardTriggerSurvivorCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RightwardTriggerSurvivorCounts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RightwardTriggerSurvivorCounts.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RightwardTriggerSurvivorCounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RightwardTriggerSurvivorCounts.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct RightwardTriggerSurvivors {\n  int ways;\n  std::vector<int>\
    \ end;\n};\ninline RightwardTriggerSurvivors rightward_trigger_survivors(std::vector<std::pair<int,\
    \ int>> a,\n                                                             int mod\
    \ = 998244353) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (mod\
    \ <= 0) {\n    throw std::invalid_argument(\"nonpositive modulus\");\n  }\n  std::sort(a.begin(),\
    \ a.end());\n  int n = (int)a.size();\n  std::vector<int> end(n), st, dp(n + 1);\n\
    \  dp[n] = 1 % mod;\n  for (int i = n - 1; i >= 0; --i) {\n    auto [x, d] = a[i];\n\
    \    if (d < 0 || (i + 1 < n && x == a[i + 1].first)) {\n      throw std::invalid_argument(\"\
    invalid devices\");\n    }\n    std::int64_t ceiling = (std::int64_t)x + d;\n\
    \    int r = i + 1;\n    while (!st.empty() && a[st.back()].first < ceiling) {\n\
    \      r = end[st.back()];\n      st.pop_back();\n    }\n    end[i] = r;\n   \
    \ st.push_back(i);\n    dp[i] = int((std::int64_t(dp[i + 1]) + dp[r]) % mod);\n\
    \  }\n  return {dp[0], std::move(end)};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RightwardTriggerSurvivorCounts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_28.cpp
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RightwardTriggerSurvivorCounts.hpp
layout: document
title: "\u53F3\u5411\u304D\u534A\u958B\u533A\u9593\u3078\u306E\u518D\u5E30\u524A\u9664\
  \u5F8C\u306E\u76F8\u7570\u306A\u308B\u6B8B\u5B58\u70B9\u96C6\u5408\u6570"
---

相異なる座標を持つ各点に右向きの半開区間を対応させる。一点を削除すると、その区間内の点も再帰的に削除される。任意個の起点を削除した後の相異なる残存点集合数を求める。

## API

`eez::daily::rightward_trigger_survivors(devices,mod)`

法 $M$ での種類数と、座標順に各単独起動が消す区間の右端（半開）を返す。 devices は (座標,距離) の組。座標は int、距離は非負 int、座標順でなくてよい。座標の重複・不正な法は例外。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RightwardTriggerSurvivorCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=rightward_trigger_survivors({ {0,3},{2,1},{5,2} },100); assert(q.ways==6 && q.end[0]==2);
}
~~~

## 成立する理由

右から処理し、すでに求めた連鎖の先頭をスタックに置く。起動区間がその先頭を含むとき、連鎖丸ごとを取り込める。先頭を残す集合と消す集合は交わらない。右側で先に消えた装置があっても、その装置から右へ波及する集合は消去済みである。

**関連問題：** [ABC158F](https://atcoder.jp/contests/abc158/tasks/abc158_f)
