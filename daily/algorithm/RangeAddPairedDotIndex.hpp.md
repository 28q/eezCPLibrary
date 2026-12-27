---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/LazySegmentTree.hpp
    title: "\u9045\u5EF6\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u533A\u9593\u4F5C\
      \u7528\u30FB\u533A\u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_35.cpp
    title: tests/sequence_transforms/range2_35.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RangeAddPairedDotIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RangeAddPairedDotIndex.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RangeAddPairedDotIndex.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RangeAddPairedDotIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RangeAddPairedDotIndex.hpp.html\n\
    #pragma once\n#include \"../data-structure/LazySegmentTree.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nclass RangeAddPairedDotIndex\
    \ {\n  using I = std::int64_t;\n  using F = std::array<int, 2>;\n  struct S {\n\
    \    int n = 0, a = 0, b = 0, ab = 0;\n  };\n  struct Op {\n    int m;\n    S\
    \ operator()(S x, S y) const {\n      return {x.n + y.n, int((I(x.a) + y.a) %\
    \ m), int((I(x.b) + y.b) % m),\n              int((I(x.ab) + y.ab) % m)};\n  \
    \  }\n  };\n  struct Map {\n    int m;\n    S operator()(F f, S x) const {\n \
    \     I u = f[0], v = f[1], cross = (u * v) % m;\n      int ab = int((x.ab + (u\
    \ * x.b) % m + (v * x.a) % m + (cross * x.n) % m) % m);\n      return {x.n, int((x.a\
    \ + u * x.n) % m), int((x.b + v * x.n) % m), ab};\n    }\n  };\n  struct Compose\
    \ {\n    int m;\n    F operator()(F f, F g) const { return {int((I(f[0]) + g[0])\
    \ % m), int((I(f[1]) + g[1]) % m)}; }\n  };\n  int mod_;\n  LazySegmentTree<S,\
    \ F, Op, Map, Compose> tree_;\n  static int norm(int x, int m) {\n    int z =\
    \ x % m;\n    return z < 0 ? z + m : z;\n  }\n  static std::vector<S> build(const\
    \ std::vector<int> &a, const std::vector<int> &b, int m) {\n    if (a.size() >\
    \ static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n      throw\
    \ std::length_error(\"sequence too long\");\n    }\n    if (a.size() != b.size()\
    \ || m <= 0) {\n      throw std::invalid_argument(\"length or modulus\");\n  \
    \  }\n    std::vector<S> out(a.size());\n    for (std::size_t i = 0; i < a.size();\
    \ ++i) {\n      int x = norm(a[i], m), y = norm(b[i], m);\n      out[i] = {1,\
    \ x, y, int(I(x) * y % m)};\n    }\n    return out;\n  }\n\npublic:\n  RangeAddPairedDotIndex(const\
    \ std::vector<int> &a, const std::vector<int> &b, int mod = 998244353)\n     \
    \ : mod_(mod), tree_(build(a, b, mod), S{}, Op{mod}, Map{mod}, Compose{mod}) {}\n\
    \  void add(int l, int r, int da, int db) { tree_.apply(l, r, F{norm(da, mod_),\
    \ norm(db, mod_)}); }\n  int dot(int l, int r) { return tree_.fold(l, r).ab; }\n\
    };\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RangeAddPairedDotIndex.hpp
  requiredBy:
  - tests/sequence_transforms/range2_35.cpp
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RangeAddPairedDotIndex.hpp
layout: document
title: "\u4E8C\u5217\u3078\u306E\u533A\u9593\u52A0\u7B97\u5F8C\u306B\u533A\u9593\u5185\
  \u7A4D\u3092\u7167\u4F1A\u3059\u308B"
---

同じ長さの二整数列に別々の区間加算を繰り返す。任意の半開区間について、対応する要素どうしの積の和を求める。

## API

`eez::daily::RangeAddPairedDotIndex(a,b,mod); add(l,r,da,db); dot(l,r)`

一操作で二列それぞれの増分を与えられる。区間内積は指定した正の法で返す。 値と増分は任意の int。法 1 や合成数でもよく、除算を使わない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N)$、区間加算・内積照会 $O(\log N)$、空間 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/RangeAddPairedDotIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    RangeAddPairedDotIndex p({1,2},{3,4},100); p.add(0,2,1,-1); assert(p.dot(0,2)==13);
}
~~~

## 成立する理由

節点には長さ・二列それぞれの和・積和を置く。増分 $u,v$ による積和の増分は $u\sum b+v\sum a+uv\,n$。加算は成分ごとに合成できる。

**関連問題：** [ABC357F](https://atcoder.jp/contests/abc357/tasks/abc357_f)
