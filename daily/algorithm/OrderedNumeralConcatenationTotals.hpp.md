---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_54.cpp
    title: tests/sequence_transforms/range2_54.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedNumeralConcatenationTotals.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedNumeralConcatenationTotals.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OrderedNumeralConcatenationTotals.hpp: line 3: #pragma once\
    \ found in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedNumeralConcatenationTotals.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedNumeralConcatenationTotals.hpp.html\n\
    #pragma once\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::vector<int> ordered_numeral_concatenation_totals(const\
    \ std::vector<int> &a,\n                                                     \
    \        int radix = 10, int mod = 998244353) {\n  if (radix < 2 || mod < 1) {\n\
    \    throw std::invalid_argument(\"invalid radix or modulus\");\n  }\n  using\
    \ I = std::int64_t;\n  I sum = 0, count = 0;\n  std::vector<int> ans;\n  for (int\
    \ x : a) {\n    if (x < 0) {\n      throw std::invalid_argument(\"negative numeral\"\
    );\n    }\n    I scale = radix % mod;\n    for (int v = x; v >= radix; v /= radix)\
    \ {\n      scale = scale * radix % mod;\n    }\n    ans.push_back(int((sum * scale\
    \ % mod + count * x) % mod));\n    sum = (sum + x) % mod;\n    count = (count\
    \ + 1) % mod;\n  }\n  return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrderedNumeralConcatenationTotals.hpp
  requiredBy:
  - tests/sequence_transforms/range2_54.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedNumeralConcatenationTotals.hpp
layout: document
title: "\u524D\u65B9\u306E\u5404\u6570\u3092\u9023\u7D50\u3057\u305F\u5024\u306E\u7DCF\
  \u548C\u3092\u7D42\u70B9\u5225\u306B\u6C42\u3081\u308B"
---

基数 $B$ において、各位置 $j$ より前の各整数を $a_j$ の前に並べた数を作る。これらの総和を $j$ ごとに求める。

## API

`eez::daily::ordered_numeral_concatenation_totals(a,radix=10,mod=998244353)`

指定法での連結値の和。前後の順を逆にした組は数えない。 入力は非負 int、基数2以上、法は正。0の桁数は1。

**計算量：** 各整数の桁数の合計に比例する時間、出力外は $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedNumeralConcatenationTotals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((ordered_numeral_concatenation_totals({1,23,4})==std::vector<int>{0,123,248}));
}
~~~

## 成立する理由

右側の桁数だけ左側全体を桁上げする。以前の値の和とその個数を保つことで、同じ右端を使う全ての連結を一括で加えられる。

**関連問題：** [ABC353D](https://atcoder.jp/contests/abc353/tasks/abc353_d)
