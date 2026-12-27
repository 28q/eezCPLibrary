---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_25.cpp
    title: tests/sequence_transforms/range2_25.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RightSupportPeakRaises.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RightSupportPeakRaises.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RightSupportPeakRaises.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RightSupportPeakRaises.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RightSupportPeakRaises.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct SupportedRaisePlan {\n  std::int64_t height;\n  int index;\n\
    \  std::vector<std::pair<int, std::int64_t>> increases;\n};\ninline SupportedRaisePlan\
    \ right_support_peak_raises(const std::vector<int> &a,\n                     \
    \                               std::int64_t budget) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  if (a.empty() || budget < 0) {\n    throw std::invalid_argument(\"\
    empty input or negative budget\");\n  }\n  int n = (int)a.size();\n  std::vector<I>\
    \ pref(n + 1);\n  for (int i = 0; i < n; ++i) {\n    pref[i + 1] = pref[i] + static_cast<I>(a[i])\
    \ + i;\n  }\n  auto check = [&](I h) {\n    int r = 0;\n    for (int l = 0; l\
    \ < n; ++l) {\n      r = std::max(r, l);\n      while (r < n && static_cast<I>(a[r])\
    \ + r < h + l) {\n        ++r;\n      }\n      if (r == n) {\n        break;\n\
    \      }\n      I cost = static_cast<I>(r - l) * (h + l) - (pref[r] - pref[l]);\n\
    \      if (cost <= budget) {\n        return std::pair<int, int>{l, r};\n    \
    \  }\n    }\n    return std::pair<int, int>{-1, -1};\n  };\n  I lo = *std::max_element(a.begin(),\
    \ a.end()), hi = lo + n;\n  while (hi - lo > 1) {\n    I m = lo + (hi - lo) /\
    \ 2;\n    if (check(m).first >= 0) {\n      lo = m;\n    } else {\n      hi =\
    \ m;\n    }\n  }\n  auto [l, r] = check(lo);\n  SupportedRaisePlan out{lo, l,\
    \ {}};\n  for (int j = r - 1; j >= l; --j) {\n    out.increases.emplace_back(j,\
    \ lo + l - j - a[j]);\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RightSupportPeakRaises.hpp
  requiredBy:
  - tests/sequence_transforms/range2_25.cpp
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RightSupportPeakRaises.hpp
layout: document
title: "\u53F3\u96A3\u304C\u81EA\u5206\u4EE5\u4E0A\u306A\u3089\u4E00\u5897\u52A0\u3067\
  \u304D\u308B\u5217\u306E\u6700\u9AD8\u5230\u9054\u70B9\u3092\u5FA9\u5143\u3059\u308B"
---

末尾以外で、現在値が右隣以下の位置だけを一増やせる。手数予算内で列の最大値を最大化し、手順を同位置の連続回数で圧縮して求める。

## API

`eez::daily::right_support_peak_raises(a,budget)`

到達する最大高さ、添字、実行順の (位置,回数) リスト。 空列と負予算は無効。値は任意の int。回数と目標高は int64_t。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RightSupportPeakRaises.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=right_support_peak_raises({1,2,3},3); assert(p.height==4);
}
~~~

## 成立する理由

位置 $i$ に高さ $h$ を作るには元値が十分な点に会うまで右へ一ずつ低い坂が必要。$A_j+j\ge h+i$ が最初に成立する点で止め、足りない量を累積和で求める。基準 $h+i$ が左から右へ単調増加なので、全始点を二ポインタで調べられる。

**関連問題：** [CF1856C](https://codeforces.com/contest/1856/problem/C)
