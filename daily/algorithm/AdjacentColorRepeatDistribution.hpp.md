---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_37.cpp
    title: tests/sequence_transforms/range2_37.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentColorRepeatDistribution.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentColorRepeatDistribution.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AdjacentColorRepeatDistribution.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentColorRepeatDistribution.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentColorRepeatDistribution.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<int>\
    \ adjacent_color_repeat_distribution(int n, int colors) {\n  using I = std::int64_t;\n\
    \  constexpr int m = 998244353;\n  if (n < 1 || n >= m || colors < 0) {\n    throw\
    \ std::invalid_argument(\"invalid length or palette\");\n  }\n  std::vector<int>\
    \ inv(n), power(n, 1), a(n);\n  if (n > 1) {\n    inv[1] = 1;\n  }\n  I w = (I(colors)\
    \ - 1 + m) % m;\n  for (int i = 1; i < n; ++i) {\n    power[i] = int(power[i -\
    \ 1] * w % m);\n    if (i >= 2) {\n      inv[i] = int(m - I(m / i) * inv[m % i]\
    \ % m);\n    }\n  }\n  I choose = 1;\n  for (int j = 0; j < n; ++j) {\n    a[j]\
    \ = int(I(colors) * choose % m * power[n - 1 - j] % m);\n    if (j + 1 < n) {\n\
    \      choose = choose * (n - 1 - j) % m * inv[j + 1] % m;\n    }\n  }\n  return\
    \ a;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AdjacentColorRepeatDistribution.hpp
  requiredBy:
  - tests/sequence_transforms/range2_37.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AdjacentColorRepeatDistribution.hpp
layout: document
title: "\u540C\u8272\u306E\u96A3\u63A5\u5BFE\u306E\u500B\u6570\u5225\u306B\u5217\u306E\
  \u5857\u308A\u5206\u3051\u3092\u6570\u3048\u308B"
---

長さ $N$ の列を $C$ 色で塗る。同色の隣接対がちょうど $j$ 個となる塗り分け数をすべての $j$ について求める。

## API

`eez::daily::adjacent_color_repeat_distribution(n,colors)`

法 998244353 における個数分布。先頭から和を取れば「高々 $K$ 個」の答えになる。 $1\le N<998244353$、色数は非負 int。結果長は $N$。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/AdjacentColorRepeatDistribution.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto a=adjacent_color_repeat_distribution(3,2); assert((a==std::vector<int>{2,4,2}));
}
~~~

## 成立する理由

同色とする $j$ 本の境界を決める。先頭は $C$ 通りで、異色境界だけは直前以外の $C-1$ 色から選ぶ。二項係数列と冪列を順に更新し、各 $j$ を定数時間で計算する。

**関連問題：** [ABC167E](https://atcoder.jp/contests/abc167/tasks/abc167_e)
