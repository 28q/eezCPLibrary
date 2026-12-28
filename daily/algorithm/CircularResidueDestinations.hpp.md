---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_55.cpp
    title: tests/sequence_transforms/range2_55.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CircularResidueDestinations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularResidueDestinations.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CircularResidueDestinations.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularResidueDestinations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CircularResidueDestinations.hpp.html\n\
    #pragma once\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <map>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline\
    \ std::vector<int> circular_residue_destinations(const std::vector<int> &legs,\
    \ int mod,\n                                                      int residue\
    \ = 0) {\n  using I = std::int64_t;\n  if (mod <= 0) {\n    throw std::invalid_argument(\"\
    positive modulus required\");\n  }\n  if (legs.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 4)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ int(legs.size());\n  if (!n) {\n    return {};\n  }\n  auto norm = [&](I x)\
    \ {\n    I t = x % mod;\n    return int(t < 0 ? t + mod : t);\n  };\n  std::vector<int>\
    \ pref(2 * n + 1), out(n);\n  for (int i = 0; i < 2 * n; ++i) {\n    pref[i +\
    \ 1] = norm(I(pref[i]) + legs[i % n]);\n  }\n  std::map<int, int> freq;\n  for\
    \ (int j = 1; j < n; ++j) {\n    ++freq[pref[j]];\n  }\n  for (int i = 0; i <\
    \ n; ++i) {\n    auto it = freq.find(norm(I(pref[i]) + residue));\n    out[i]\
    \ = it == freq.end() ? 0 : it->second;\n    if (n > 1) {\n      auto v = freq.find(pref[i\
    \ + 1]);\n      if (--v->second == 0) {\n        freq.erase(v);\n      }\n   \
    \   ++freq[pref[i + n]];\n    }\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CircularResidueDestinations.hpp
  requiredBy:
  - tests/sequence_transforms/range2_55.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CircularResidueDestinations.hpp
layout: document
title: "\u5186\u5468\u3092\u4E00\u5468\u672A\u6E80\u9032\u3093\u3067\u6240\u5B9A\u306E\
  \u5270\u4F59\u306B\u306A\u308B\u7D42\u70B9\u3092\u59CB\u70B9\u5225\u306B\u6570\u3048\
  \u308B"
---

円周順の各辺の整数重みと法 $M$ が与えられる。各始点から向きを変えずに別の頂点へ進み、和が指定剰余になる終点数を求める。

## API

`eez::daily::circular_residue_destinations(legs,mod,residue=0)`

出力 [s] は始点 s の件数。空移動および一周ちょうどの移動は数えない。 法は正、辺・指定剰余は負でもよい。$N\le\lfloor\mathrm{INT\_MAX}/4\rfloor$。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/CircularResidueDestinations.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((circular_residue_destinations({1,2,3},3)==std::vector<int>{1,0,1}));
}
~~~

## 成立する理由

二周分の接頭和を法で正規化する。始点 s の候補終点は次の N−1 個で、接頭剰余が始点の剰余と目標の和ならよい。始点を進めてこの固定長窓の頻度を更新する。

**関連問題：** [ABC367D](https://atcoder.jp/contests/abc367/tasks/abc367_d)
