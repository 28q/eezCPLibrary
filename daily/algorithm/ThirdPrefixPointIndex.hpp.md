---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_42.cpp
    title: tests/sequence_transforms/range2_42.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThirdPrefixPointIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThirdPrefixPointIndex.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ThirdPrefixPointIndex.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThirdPrefixPointIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThirdPrefixPointIndex.hpp.html\n\
    #pragma once\n#include \"../data-structure/FenwickTree.hpp\"\n#include <array>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nclass ThirdPrefixPointIndex {\n \
    \ using I = std::int64_t;\n  static constexpr int M = 998244353;\n  std::vector<int>\
    \ v;\n  std::array<FenwickTree<I>, 3> f;\n  static int norm(I x) {\n    x %= M;\n\
    \    return int(x < 0 ? x + M : x);\n  }\n\npublic:\n  explicit ThirdPrefixPointIndex(const\
    \ std::vector<int> &a)\n      : v(a.size()),\n        f{FenwickTree<I>(a.size()),\
    \ FenwickTree<I>(a.size()), FenwickTree<I>(a.size())} {\n    if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    for\
    \ (int i = 0; i < int(v.size()); ++i) {\n      set(i, a[i]);\n    }\n  }\n  void\
    \ set(int i, int x) {\n    if (i < 0 || i >= int(v.size())) {\n      throw std::out_of_range(\"\
    point\");\n    }\n    int old = v[i], z = norm(x);\n    v[i] = z;\n    I p = 1;\n\
    \    for (auto &t : f) {\n      t.add(i, z * p % M - old * p % M);\n      p =\
    \ p * i % M;\n    }\n  }\n  std::array<int, 3> prefix(int r) const {\n    if (r\
    \ < 0 || r > int(v.size())) {\n      throw std::out_of_range(\"prefix length\"\
    );\n    }\n    I p = r % M, s0 = f[0].prefix_sum(r) % M, s1 = f[1].prefix_sum(r)\
    \ % M,\n      s2 = f[2].prefix_sum(r) % M;\n    return {int(s0), norm(p * s0 -\
    \ s1),\n            norm(I(norm(p * (p + 1) % M * s0 - (2 * p + 1) * s1 + s2))\
    \ * ((M + 1) / 2))};\n  }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ThirdPrefixPointIndex.hpp
  requiredBy:
  - tests/sequence_transforms/range2_42.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThirdPrefixPointIndex.hpp
layout: document
title: "\u70B9\u4EE3\u5165\u5F8C\u306E\u4E00\u6B21\u30FB\u4E8C\u6B21\u30FB\u4E09\u6B21\
  \u7D2F\u7A4D\u548C\u3092\u307E\u3068\u3081\u3066\u6C42\u3081\u308B"
---

整数列の点を代入する。指定した接頭辞の終点で、累積和を一回・二回・三回と繰り返した値を求める。

## API

`eez::daily::ThirdPrefixPointIndex(values); set(i,x); prefix(r)`

半開接頭辞 [0,r) への三つの累積値を法 998244353 で返す。 $0\le r\le N$。空接頭辞は全て 0。入力・更新値は符号付き int。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N\log N)$、更新・照会 $O(\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ThirdPrefixPointIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    ThirdPrefixPointIndex f({1,2,3}); assert(f.prefix(3)[2]==15); f.set(0,0); assert(f.prefix(3)[2]==9);
}
~~~

## 成立する理由

各要素 $a_i$ が三次累積に現れる回数は $(r-i)(r-i+1)/2$。これを $i$ の多項式に展開し、値・一次・二次モーメントの累積和から答える。

**関連問題：** [ABC256F](https://atcoder.jp/contests/abc256/tasks/abc256_f)
