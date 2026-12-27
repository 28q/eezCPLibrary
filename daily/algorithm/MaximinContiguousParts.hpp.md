---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_44.cpp
    title: tests/sequence_transforms/range2_44.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MaximinContiguousParts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximinContiguousParts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MaximinContiguousParts.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximinContiguousParts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MaximinContiguousParts.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct MaximinContiguousPlan {\n  std::int64_t minimum;\n  std::vector<int> cuts;\n\
    };\ninline MaximinContiguousPlan maximin_contiguous_parts(const std::vector<int>\
    \ &a, int k) {\n  using I = std::int64_t;\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ int(a.size());\n  if (k <= 0 || k > n) {\n    throw std::invalid_argument(\"\
    invalid part count\");\n  }\n  I total = 0;\n  for (int x : a) {\n    if (x <\
    \ 0) {\n      throw std::invalid_argument(\"negative part weight\");\n    }\n\
    \    total += x;\n  }\n  auto enough = [&](I floor) {\n    I s = 0;\n    int count\
    \ = 0;\n    for (int x : a) {\n      s += x;\n      if (s >= floor) {\n      \
    \  s = 0;\n        ++count;\n      }\n    }\n    return count >= k;\n  };\n  I\
    \ l = 0, r = total / k;\n  while (l < r) {\n    I m = l + (r - l + 1) / 2;\n \
    \   if (enough(m)) {\n      l = m;\n    } else {\n      r = m - 1;\n    }\n  }\n\
    \  MaximinContiguousPlan q{l, {0}};\n  I s = 0;\n  for (int i = 0; i < n && int(q.cuts.size())\
    \ < k; ++i) {\n    s += a[i];\n    if (s >= l) {\n      q.cuts.push_back(i + 1);\n\
    \      s = 0;\n    }\n  }\n  q.cuts.push_back(n);\n  return q;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MaximinContiguousParts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_44.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MaximinContiguousParts.hpp
layout: document
title: "\u3061\u3087\u3046\u3069 K \u5206\u5272\u3057\u305F\u6700\u5C0F\u533A\u9593\
  \u548C\u3092\u6700\u5927\u5316\u3059\u308B"
---

非負整数列をちょうど $K$ 個の空でない連続区間に分ける。各区間の和の最小値を最大化し、その分割も求める。

## API

`eez::daily::maximin_contiguous_parts(values,k)`

最大の最小区間和と 0・N を含む境界を返す。ようかんの切断位置は間隔列に変換する。 非空列、$1\le K\le N$。要素は非負 int。候補位置以外で切れるとはみなさない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 全要素和 $S$ として $O(N\log(S+2))$ 時間。返す境界以外 $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MaximinContiguousParts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=maximin_contiguous_parts({7,4,5,10},3); assert(q.minimum==7);
}
~~~

## 成立する理由

全区間に要求する下限を仮定し、その和に達し次第切ると作れる区間数が最大になる。$K$ 個以上作れれば余りを結合できるので、下限について二分探索する。

**関連問題：** [典型90 001](https://atcoder.jp/contests/typical90/tasks/typical90_a)
