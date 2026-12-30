---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_38.cpp
    title: tests/sequence_transforms/range2_38.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ReflectingDieFirstArrival.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReflectingDieFirstArrival.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ReflectingDieFirstArrival.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReflectingDieFirstArrival.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ReflectingDieFirstArrival.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::vector<int> reflecting_die_first_arrival(int n, int m, int k) {\n\
    \  using I = std::int64_t;\n  constexpr int mod = 998244353;\n  if (n < 1 || m\
    \ < 1 || m > n || m % mod == 0 || k < 0) {\n    throw std::invalid_argument(\"\
    invalid die or horizon\");\n  }\n  if (std::max(n, k) > std::numeric_limits<int>::max()\
    \ / 2) {\n    throw std::length_error(\"walk too big\");\n  }\n  I inv = 1, base\
    \ = m % mod;\n  for (int e = mod - 2; e; e /= 2, base = base * base % mod) {\n\
    \    if (e % 2) {\n      inv = inv * base % mod;\n    }\n  }\n  std::vector<int>\
    \ ans(k + 1), v(n);\n  v[0] = 1;\n  for (int t = 1; t <= k; ++t) {\n    std::vector<I>\
    \ d(n + 2);\n    auto add = [&](int l, int r, I value) {\n      if (l <= r) {\n\
    \        d[l] += value;\n        d[r + 1] -= value;\n      }\n    };\n    for\
    \ (int i = 0; i < n; ++i) {\n      I w = v[i] * inv % mod;\n      add(i + 1, std::min(n,\
    \ i + m), w);\n      if (i + m > n) {\n        add(2 * n - (i + m), n - 1, w);\n\
    \      }\n    }\n    I p = 0;\n    for (int j = 0; j <= n; ++j) {\n      p = (p\
    \ + d[j]) % mod;\n      if (p < 0) {\n        p += mod;\n      }\n      if (j\
    \ == n) {\n        ans[t] = int(p);\n      } else {\n        v[j] = int(p);\n\
    \      }\n    }\n  }\n  return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ReflectingDieFirstArrival.hpp
  requiredBy:
  - tests/sequence_transforms/range2_38.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ReflectingDieFirstArrival.hpp
layout: document
title: "\u53F3\u7AEF\u53CD\u5C04\u306E\u96E2\u6563\u4E00\u69D8\u30E9\u30F3\u30C0\u30E0\
  \u30A6\u30A9\u30FC\u30AF\u306E\u521D\u5230\u9054\u78BA\u7387\uFF08\u56DE\u6570\u5225\
  \uFF09"
---

位置0から各回に 1,…,M の整数を一様に選び加算する。終点 N を超える移動は終点で反射する。各回数に初めて終点 N に到達する確率を求める。

## API

`eez::daily::reflecting_die_first_arrival(n,faces,k)`

第 0 手から第 $K$ 手までの初到達確率を法 998244353 で返す。累積すれば期限内成功確率。 $1\le M\le N$、$M$ は法の倍数でない。$K\ge0$。一手中に終点を通過するだけでは到達扱いにしない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(KN+\log M_0)$ 時間、$O(N+K)$ 空間（固定の法 $M_0=998244353$）。

## 使用例

~~~cpp
#include "daily/algorithm/ReflectingDieFirstArrival.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=reflecting_die_first_arrival(2,1,3); assert((q==std::vector<int>{0,0,1,0}));
}
~~~

## 成立する理由

未到達の各位置から、折返し前後の行先はそれぞれ一つの連続区間。二つの差分加算で遷移し、終点に止まった質量だけ次の状態から除く。

**関連問題：** [ABC275E](https://atcoder.jp/contests/abc275/tasks/abc275_e)
