---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_39.cpp
    title: tests/sequence_transforms/range2_39.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PlaylistTimeOccupancy.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PlaylistTimeOccupancy.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PlaylistTimeOccupancy.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PlaylistTimeOccupancy.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PlaylistTimeOccupancy.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <map>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::vector<int> playlist_time_occupancy(const std::vector<int>\
    \ &a, int x) {\n  using I = std::int64_t;\n  constexpr int m = 998244353;\n  if\
    \ (a.empty() || x < 0) {\n    throw std::invalid_argument(\"invalid playlist\"\
    );\n  }\n  if (a.size() >= m || x > std::numeric_limits<int>::max() / 2) {\n \
    \   throw std::length_error(\"playlist domain too large\");\n  }\n  std::map<int,\
    \ int> freq;\n  for (int t : a) {\n    if (t <= 0) {\n      throw std::invalid_argument(\"\
    nonpositive duration\");\n    }\n    ++freq[t];\n  }\n  I inv = 1, t = I(a.size());\n\
    \  for (int e = m - 2; e; e /= 2, t = t * t % m) {\n    if (e % 2) {\n      inv\
    \ = inv * t % m;\n    }\n  }\n  std::vector<int> dp(x + 1), p(x + 2);\n  dp[0]\
    \ = 1;\n  for (int i = 0; i <= x; ++i) {\n    I v = dp[i] * inv % m;\n    p[i\
    \ + 1] = int((I(p[i]) + v) % m);\n    for (auto [d, f] : freq) {\n      if (d\
    \ > x - i) {\n        break;\n      }\n      dp[i + d] = int((dp[i + d] + v *\
    \ f) % m);\n    }\n  }\n  std::vector<int> ans;\n  for (int d : a) {\n    ans.push_back(int((I(p[x\
    \ + 1]) - p[std::max(0, x - d + 1)] + m) % m));\n  }\n  return ans;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PlaylistTimeOccupancy.hpp
  requiredBy:
  - tests/sequence_transforms/range2_39.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PlaylistTimeOccupancy.hpp
layout: document
title: "\u9577\u3055\u304C\u7570\u306A\u308B\u9805\u3092\u4E00\u69D8\u306B\u9078\u629E\
  \u3057\u9023\u7D50\u3057\u305F\u5217\u306E\u6307\u5B9A\u6642\u523B\u3067\u306E\u5B58\
  \u5728\u78BA\u7387"
---

正整数長 T[i] の要素を、各回独立一様に1つ選んで連結する。指定時刻 X+0.5 が各番号の要素のどれに含まれているか、その確率を求める。

## API

`eez::daily::playlist_time_occupancy(durations,x)`

各項目の確率を元の順番で法 998244353 として返す。同じ長さでも番号は区別する。 空リスト、非正の長さ、負の時刻は不可。項目数は法より小さい。

**計算量：** 相異なる長さを $D$ として $O(N\log N+XD+N+X)$ 時間、$O(N+X)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/PlaylistTimeOccupancy.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=playlist_time_occupancy({1,1},8); assert(q[0]==499122177 && q[1]==499122177);
}
~~~

## 成立する理由

各整数時刻に新たな項目が始まる確率を、長さごとにまとめた遷移で求める。長さ $t$ の番号が再生中なのは開始が $X-t+1$ 以降のときで、開始確率の範囲和から各番号の確率が得られる。

**関連問題：** [ABC323E](https://atcoder.jp/contests/abc323/tasks/abc323_e)
