---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_21.cpp
    title: tests/sequence_transforms/range2_21.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RequiredInsertVariation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RequiredInsertVariation.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RequiredInsertVariation.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RequiredInsertVariation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RequiredInsertVariation.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::int64_t required_insert_variation(const std::vector<int> &a,\n   \
    \                                           const std::vector<int> &extra) {\n\
    \  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I = std::int64_t;\n\
    \  auto dist = [](I a, I b) { return a < b ? b - a : a - b; };\n  I ans = 0;\n\
    \  for (std::size_t i = 1; i < a.size(); ++i) {\n    ans += dist(a[i], a[i - 1]);\n\
    \  }\n  if (extra.empty()) {\n    return ans;\n  }\n  auto [l, h] = std::minmax_element(extra.begin(),\
    \ extra.end());\n  if (a.empty()) {\n    return dist(*l, *h);\n  }\n  auto [u,\
    \ v] = std::minmax_element(a.begin(), a.end());\n  if (*l < *u) {\n    ans +=\
    \ std::min({dist(*l, a[0]), dist(*l, a.back()), 2 * dist(*l, *u)});\n  }\n  if\
    \ (*h > *v) {\n    ans += std::min({dist(*h, a[0]), dist(*h, a.back()), 2 * dist(*h,\
    \ *v)});\n  }\n  return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RequiredInsertVariation.hpp
  requiredBy:
  - tests/sequence_transforms/range2_21.cpp
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RequiredInsertVariation.hpp
layout: document
title: "\u5FC5\u9808\u5024\u3092\u633F\u5165\u3057\u305F\u5217\u306E\u7DCF\u5909\u52D5\
  \u3092\u6700\u5C0F\u5316\u3059\u308B"
---

整数列 $A$ の順序を保ち、指定された追加値を全て好きな位置・順に挿入する。完成列の隣接絶対差の総和の最小値を求める。

## API

`eez::daily::required_insert_variation(a,extra)`

最少総変動。追加値が整数区間全体なら端点二つを渡すだけでよい。 両列の空入力に対応する。追加値が重複していてもよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N+M)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RequiredInsertVariation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(required_insert_variation({4,7,5},{1,3,9})==12);
}
~~~

## 成立する理由

元の最小値・最大値の間は、隣接値をつなぐ道がすでに訪れている。外側の新しい極値へは端から片道で行くか、既存の極値から往復するかの最小費用だけを払う。下側と上側が両方端から延びるなら、それぞれに適した両端を使える。

**関連問題：** [CF1671D](https://codeforces.com/contest/1671/problem/D)
