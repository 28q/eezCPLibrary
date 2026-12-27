---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_51.cpp
    title: tests/sequence_transforms/range2_51.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedSequenceInversionCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedSequenceInversionCounts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RepeatedSequenceInversionCounts.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedSequenceInversionCounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedSequenceInversionCounts.hpp.html\n\
    #pragma once\n#include \"InversionCount.hpp\"\n#include <algorithm>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nclass RepeatedSequenceInversionCounts {\n\
    \  using U = std::uint64_t;\n  static constexpr U mod = 1000000007;\n  U inside\
    \ = 0, cross = 0;\n\npublic:\n  explicit RepeatedSequenceInversionCounts(const\
    \ std::vector<int> &a) {\n    if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    inside\
    \ = inversion_count(a) % mod;\n    auto v = a;\n    std::sort(v.begin(), v.end());\n\
    \    for (std::size_t l = 0; l < v.size();) {\n      std::size_t r = l + 1;\n\
    \      while (r < v.size() && v[r] == v[l]) {\n        ++r;\n      }\n      cross\
    \ = (cross + U(l) * (r - l)) % mod;\n      l = r;\n    }\n  }\n  int count(U repetitions)\
    \ const {\n    U k = repetitions % mod, choose = k * ((k + mod - 1) % mod) % mod\
    \ * 500000004 % mod;\n    return int((k * inside + choose * cross) % mod);\n \
    \ }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/InversionCount.hpp
  isVerificationFile: false
  path: daily/algorithm/RepeatedSequenceInversionCounts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_51.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RepeatedSequenceInversionCounts.hpp
layout: document
title: "\u540C\u3058\u5217\u3092\u6307\u5B9A\u56DE\u6570\u3060\u3051\u9023\u7D50\u3057\
  \u305F\u8EE2\u5012\u6570\u3092\u8A08\u7B97\u3059\u308B"
---

固定した整数列 $A$ を $K$ 回連結した列における、左の値が右より厳密に大きい添字対の数を求める。

## API

`eez::daily::RepeatedSequenceInversionCounts(a)`

count(k) は $10^9+7$ で割った非負剰余。連結後の列を実体化しない。 重複値を許し、$K=0$ なら 0。複数の $K$ に再利用できる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N\log N)$ 時間・$O(N)$ 作業空間、その後は $O(1)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/RepeatedSequenceInversionCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    RepeatedSequenceInversionCounts q({2,1}); assert(q.count(3)==6);
}
~~~

## 成立する理由

同じコピー内の転倒は元の転倒数の $K$ 倍。異なる二コピー間の転倒は、元列で大小が異なる二点を選ぶ数に等しく、コピーの組ごとに同じ。その係数は $\binom K2$。

**関連問題：** [JSC2019予選B](https://atcoder.jp/contests/jsc2019-qual/tasks/jsc2019_qual_b)
