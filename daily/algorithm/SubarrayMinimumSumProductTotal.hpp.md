---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_30.cpp
    title: tests/sequence_transforms/range2_30.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayMinimumSumProductTotal.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayMinimumSumProductTotal.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SubarrayMinimumSumProductTotal.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayMinimumSumProductTotal.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayMinimumSumProductTotal.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline int subarray_minimum_sum_product_total(const std::vector<int> &a, int mod\
    \ = 1000000007) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (mod\
    \ <= 0) {\n    throw std::invalid_argument(\"nonpositive modulus\");\n  }\n  using\
    \ I = std::int64_t;\n  int n = (int)a.size();\n  auto norm = [&](I z) {\n    z\
    \ %= mod;\n    return z < 0 ? z + mod : z;\n  };\n  std::vector<I> pre(n + 2);\n\
    \  I s = 0;\n  for (int i = 0; i < n; ++i) {\n    s = norm(s + a[i]);\n    pre[i\
    \ + 2] = norm(pre[i + 1] + s);\n  }\n  std::vector<int> st;\n  I ans = 0;\n  for\
    \ (int i = 0; i <= n; ++i) {\n    while (!st.empty() && (i == n || a[st.back()]\
    \ >= a[i])) {\n      int k = st.back();\n      st.pop_back();\n      int p = st.empty()\
    \ ? -1 : st.back();\n      I right = norm(pre[i + 1] - pre[k + 1]), left = norm(pre[k\
    \ + 1] - pre[p + 1]);\n      I all = norm(I(k - p) * right - I(i - k) * left);\n\
    \      ans = norm(ans + all * norm(a[k]));\n    }\n    if (i < n) {\n      st.push_back(i);\n\
    \    }\n  }\n  return int(ans);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SubarrayMinimumSumProductTotal.hpp
  requiredBy:
  - tests/sequence_transforms/range2_30.cpp
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SubarrayMinimumSumProductTotal.hpp
layout: document
title: "\u5404\u533A\u9593\u306E\u6700\u5C0F\u5024\u3068\u7DCF\u548C\u306E\u7A4D\u3092\
  \u5168\u533A\u9593\u3067\u5408\u8A08\u3059\u308B"
---

整数列の各非空連続区間に対し、最小要素と要素和の積をとる。すべての区間についてこの値を足した結果を求める。

## API

`eez::daily::subarray_minimum_sum_product_total(a,mod)`

和を正の法で返す。負の値・重複最小値・合成数の法に対応する。 総和自体は作らず剰余で計算する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SubarrayMinimumSumProductTotal.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(subarray_minimum_sum_product_total({1,3,1,2},1000)==44);
}
~~~

## 成立する理由

同じ最小値では右側を代表にする。単調スタックで各位置が代表になる左右端の範囲を求める。区間和は二つの累積和の差なので、累積和をもう一度積算すれば一人の代表の寄与を定数回で合計できる。

**関連問題：** [LC2281](https://leetcode.com/problems/sum-of-total-strength-of-wizards/)
