---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_34.cpp
    title: tests/sequence_transforms/range2_34.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TreeLocalTwoColorBaskets.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeLocalTwoColorBaskets.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TreeLocalTwoColorBaskets.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeLocalTwoColorBaskets.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TreeLocalTwoColorBaskets.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::int64_t tree_local_two_color_baskets(const std::vector<std::pair<int,\
    \ int>> &a, int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <=\
    \ 0) {\n    throw std::invalid_argument(\"nonpositive capacity\");\n  }\n  if\
    \ (k > std::numeric_limits<int>::max() / 2 - 1) {\n    throw std::length_error(\"\
    basket capacity\");\n  }\n  using I = std::int64_t;\n  I red = 0, blue = 0;\n\
    \  for (auto [r, b] : a) {\n    if (r < 0 || b < 0) {\n      throw std::invalid_argument(\"\
    negative stock\");\n    }\n    red += r;\n    blue += b;\n  }\n  if (red + blue\
    \ < k) {\n    return 0;\n  }\n  std::vector<char> dp(k);\n  dp[0] = 1;\n  std::vector<int>\
    \ pref(2 * k + 1);\n  for (auto [r, b] : a) {\n    int l = std::max(1, k - b),\
    \ h = std::min(r, k - 1);\n    if (l > h) {\n      continue;\n    }\n    for (int\
    \ j = 0; j < 2 * k; ++j) {\n      pref[j + 1] = pref[j] + dp[j % k];\n    }\n\
    \    for (int j = 0; j < k; ++j) {\n      if (pref[j + k - l + 1] > pref[j + k\
    \ - h]) {\n        dp[j] = 1;\n      }\n    }\n  }\n  I best = 0;\n  for (int\
    \ u = 0; u < k; ++u) {\n    if (dp[u]) {\n      I unused = (red - u) % k + (blue\
    \ + u) % k;\n      best = std::max(best, (red + blue - unused) / k);\n    }\n\
    \  }\n  return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TreeLocalTwoColorBaskets.hpp
  requiredBy:
  - tests/sequence_transforms/range2_34.cpp
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TreeLocalTwoColorBaskets.hpp
layout: document
title: "\u5404\u7FA4\u306E\u4E8C\u5024\u500B\u6570\u3092 K \u500B\u305A\u3064\u306E\
  \u540C\u5024\u307E\u305F\u306F\u540C\u4E00\u7FA4\u306B\u5206\u3051\u308B\u6700\u5927\
  \u7D44\u6570"
---

群ごとの二値要素数と整数 K が与えられる。K 個を1組として、すべて同じ値なら異なる群から選んでもよく、二値を含む組は同じ群のみから選ぶ。作れる組数を最大化する。

## API

`eez::daily::tree_local_two_color_baskets(stock,k)`

満杯にできる籠の最大数を int64_t で返す。余りは捨ててよい。 各産地の在庫は非負 int、$K$ は正の int。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(NK)$ 時間、$O(K)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/TreeLocalTwoColorBaskets.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(tree_local_two_color_baskets({ {2,1},{0,2} },3)==1);
}
~~~

## 成立する理由

同じ産地の混色籠をまとめて詰め直せば、単色籠と高々一つの混色籠にできる。混色に使った赤の個数を $K$ で割った余りを DP し、残りは各色ごと純色で詰める。各産地で使える赤の数は一つの区間なので、遷移は円環上の区間存在判定になる。

**関連問題：** [CF1348E](https://codeforces.com/contest/1348/problem/E)
