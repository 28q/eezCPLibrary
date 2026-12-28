---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_53.cpp
    title: tests/sequence_transforms/range2_53.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DigitPartitionProductPrefixes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DigitPartitionProductPrefixes.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DigitPartitionProductPrefixes.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DigitPartitionProductPrefixes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DigitPartitionProductPrefixes.hpp.html\n\
    #pragma once\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::vector<int> digit_partition_product_prefixes(const\
    \ std::vector<int> &digits,\n                                                \
    \         int radix = 10, int mod = 998244353) {\n  if (radix < 2 || mod < 1)\
    \ {\n    throw std::invalid_argument(\"invalid radix or modulus\");\n  }\n  std::int64_t\
    \ end = 0, sum = 1 % mod;\n  std::vector<int> out;\n  for (int x : digits) {\n\
    \    if (x < 0 || x >= radix) {\n      throw std::invalid_argument(\"digit outside\
    \ radix\");\n    }\n    end = ((end * radix) % mod + sum * x) % mod;\n    out.push_back(int(end));\n\
    \    sum = (sum + end) % mod;\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DigitPartitionProductPrefixes.hpp
  requiredBy:
  - tests/sequence_transforms/range2_53.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DigitPartitionProductPrefixes.hpp
layout: document
title: "\u6570\u5B57\u5217\u3092\u533A\u5207\u3063\u305F\u5168\u6210\u5206\u7A4D\u306E\
  \u548C\u3092\u63A5\u982D\u8F9E\u5225\u306B\u6C42\u3081\u308B"
---

基数 $B$ の数字列の各非空接頭辞を、すべての位置で自由に区切る。各区切り方で得た整数の積を全通り足す。

## API

`eez::daily::digit_partition_product_prefixes(digits,radix=10,mod=998244353)`

出力 [i] は長さ i+1 の接頭辞の答えを指定法で割った余り。 基数2以上、法1以上。先頭零および値0の成分を許す。

**計算量：** $O(N)$ 時間、出力を除き $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DigitPartitionProductPrefixes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=digit_partition_product_prefixes({1,2,3}); assert(z[2]==188);
}
~~~

## 成立する理由

最後の成分の各候補値に新桁をつなぐと、これまでの値の基数倍に新桁を足す。後者の係数はそれより前の全接頭辞の分割積和の累計であり、空接頭辞は1とする。

**関連問題：** [ABC288F](https://atcoder.jp/contests/abc288/tasks/abc288_f)
