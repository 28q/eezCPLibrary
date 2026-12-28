---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_59.cpp
    title: tests/sequence_transforms/range2_59.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UnequispacedThreeColorTriplets.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnequispacedThreeColorTriplets.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/UnequispacedThreeColorTriplets.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnequispacedThreeColorTriplets.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UnequispacedThreeColorTriplets.hpp.html\n\
    #pragma once\n#include <array>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::vector<std::int64_t> unequispaced_three_color_triplets(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::array<std::int64_t,\
    \ 3> left{}, right{};\n  for (int x : a) {\n    if (x < 0 || x > 2) {\n      throw\
    \ std::invalid_argument(\"color outside 0..2\");\n    }\n    ++right[x];\n  }\n\
    \  const int n = int(a.size());\n  std::vector<std::int64_t> out(n);\n  for (int\
    \ j = 0; j < n; ++j) {\n    int c = a[j], x = (c + 1) % 3, y = (c + 2) % 3;\n\
    \    --right[c];\n    out[j] = left[x] * right[y] + left[y] * right[x];\n    for\
    \ (int d = 1; d <= j && j + d < n; ++d) {\n      if (a[j - d] != c && a[j + d]\
    \ != c && a[j - d] != a[j + d]) {\n        --out[j];\n      }\n    }\n    ++left[c];\n\
    \  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/UnequispacedThreeColorTriplets.hpp
  requiredBy:
  - tests/sequence_transforms/range2_59.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UnequispacedThreeColorTriplets.hpp
layout: document
title: "\u7B49\u9593\u9694\u3067\u306A\u3044\u7570\u8272\u4E09\u3064\u7D44\u3092\u4E2D\
  \u592E\u4F4D\u7F6E\u5225\u306B\u6570\u3048\u308B"
---

3色の列から相異なる色の3位置 $i<j<k$ を選び、$j-i\ne k-j$ となる選び方を各中央位置について求める。

## API

`eez::daily::unequispaced_three_color_triplets(a)`

戻り列の j 番目が中央位置 j の答え。 色は0,1,2。各位置の答えは int64_t。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2)$ 時間、返り値を除き $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/UnequispacedThreeColorTriplets.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(unequispaced_three_color_triplets({0,0,1,2})[2]==1);
}
~~~

## 成立する理由

左側・右側の2色の個数積から全候補を数え、中央から同じ距離にあるペアだけ個別に引く。

**関連問題：** [ABC162D](https://atcoder.jp/contests/abc162/tasks/abc162_d)
