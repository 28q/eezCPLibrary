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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrdinalDivisiblePartitions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrdinalDivisiblePartitions.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OrdinalDivisiblePartitions.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrdinalDivisiblePartitions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrdinalDivisiblePartitions.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::vector<int> ordinal_divisible_partitions(const std::vector<std::int64_t>\
    \ &a,\n                                                     int mod = 1000000007)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (mod\
    \ <= 0) {\n    throw std::invalid_argument(\"nonpositive modulus\");\n  }\n  int\
    \ n = (int)a.size();\n  std::vector<int> prev(n + 1), out(n + 1);\n  prev[0] =\
    \ 1 % mod;\n  out[0] = n ? 0 : prev[0];\n  for (int k = 1; k <= n; ++k) {\n  \
    \  std::vector<int> next(n + 1), bin(k);\n    int rem = 0;\n    for (int i = 0;\
    \ i < n; ++i) {\n      bin[rem] = int((std::int64_t(bin[rem]) + prev[i]) % mod);\n\
    \      auto z = a[i] % k;\n      rem = int((std::int64_t(rem) + z + k) % k);\n\
    \      next[i + 1] = bin[rem];\n    }\n    out[k] = next[n];\n    prev.swap(next);\n\
    \  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrdinalDivisiblePartitions.hpp
  requiredBy:
  - tests/sequence_transforms/range2_28.cpp
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrdinalDivisiblePartitions.hpp
layout: document
title: "\u7B2C k \u533A\u9593\u306E\u548C\u304C k \u306E\u500D\u6570\u306B\u306A\u308B\
  \u5206\u5272"
---

整数列を空でない連続区間に分ける。左から第 $k$ 区間の総和が $k$ で割り切れる分割数を、区間数別に求める。

## API

`eez::daily::ordinal_divisible_partitions(values,mod)`

長さ $N+1$ の配列の添字 $k$ に、ちょうど $k$ 区間に分ける方法数を法 $M$ で返す。 値は符号付き64ビット。法は正の int、素数でなくてよい。空列では空分割を一通りとする。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrdinalDivisiblePartitions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto a=ordinal_divisible_partitions({1,2,3,4},1000); assert((a==std::vector<int>{0,1,1,0,1}));
}
~~~

## 成立する理由

区間の和が $k$ の倍数になる条件は、両端で累積和の剰余が一致すること。区間数ごとに前段の通り数を剰余別に足し、現在の位置には直前までの端点だけを使う。累積和そのものを作らないので全長の和が64ビットを超えてもよい。

**関連問題：** [ABC207E](https://atcoder.jp/contests/abc207/tasks/abc207_e)
