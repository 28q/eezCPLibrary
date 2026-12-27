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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SiteStrideHopCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SiteStrideHopCounts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SiteStrideHopCounts.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SiteStrideHopCounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SiteStrideHopCounts.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::vector<int> site_stride_hop_counts(const std::vector<int>\
    \ &a, int mod = 998244353) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (mod\
    \ <= 0) {\n    throw std::invalid_argument(\"nonpositive modulus\");\n  }\n  int\
    \ n = (int)a.size(), b = int(std::sqrt(static_cast<double>(n)));\n  std::vector<std::vector<int>>\
    \ sum(b + 1);\n  for (int s = 1; s <= b; ++s) {\n    sum[s].resize(s);\n  }\n\
    \  std::vector<int> dp(n);\n  for (int i = n - 1; i >= 0; --i) {\n    int s =\
    \ a[i];\n    if (s <= 0) {\n      throw std::invalid_argument(\"nonpositive stride\"\
    );\n    }\n    std::int64_t v = 1;\n    if (s <= b) {\n      v += sum[s][i % s];\n\
    \    } else {\n      for (std::int64_t j = std::int64_t(i) + s; j < n; j += s)\
    \ {\n        v += dp[static_cast<std::size_t>(j)];\n      }\n    }\n    dp[i]\
    \ = int(v % mod);\n    for (int q = 1; q <= b; ++q) {\n      int &z = sum[q][i\
    \ % q];\n      z = int((std::int64_t(z) + dp[i]) % mod);\n    }\n  }\n  return\
    \ dp;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SiteStrideHopCounts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_28.cpp
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SiteStrideHopCounts.hpp
layout: document
title: "\u73FE\u5728\u5730\u306E\u6B69\u5E45\u306E\u6B63\u306E\u500D\u6570\u3060\u3051\
  \u9032\u3080\u7D4C\u8DEF\u6570"
---

各位置に歩幅が与えられる。現在地の歩幅の正の倍数だけ右へ飛ぶか、その位置で停止する。各出発位置からの異なる経路数を求める。

## API

`eez::daily::site_stride_hop_counts(steps,mod)`

各始点からの経路数を正の法で返す。その場で停止する長さゼロの経路も含む。 歩幅は正の int。到着位置に記された歩幅を次に用いる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\sqrt N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SiteStrideHopCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((site_stride_hop_counts({1,2,1},100)==std::vector<int>{3,1,1}));
}
~~~

## 成立する理由

右から順に経路数を計算する。大きい歩幅なら遷移先が少ない。小さい歩幅なら位置を歩幅で割った剰余ごとに計算済みの値をまとめ、同じ遷移を再度たどらない。

**関連問題：** [ABC335F](https://atcoder.jp/contests/abc335/tasks/abc335_f)
