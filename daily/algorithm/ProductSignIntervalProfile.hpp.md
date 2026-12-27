---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_52.cpp
    title: tests/sequence_transforms/range2_52.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ProductSignIntervalProfile.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProductSignIntervalProfile.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ProductSignIntervalProfile.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProductSignIntervalProfile.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ProductSignIntervalProfile.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct ProductSignProfile\
    \ {\n  std::array<std::uint64_t, 3> count{};\n  std::array<std::optional<std::pair<int,\
    \ int>>, 3> longest{};\n};\ninline ProductSignProfile product_sign_interval_profile(const\
    \ std::vector<int> &a) {\n  using U = std::uint64_t;\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  ProductSignProfile\
    \ out;\n  std::array<U, 2> cnt{1, 0};\n  std::array<int, 2> first{0, -1};\n  int\
    \ parity = 0, last_zero = -1;\n  auto offer = [&](int t, int l, int r) {\n   \
    \ auto &b = out.longest[t];\n    if (!b || r - l > b->second - b->first || (r\
    \ - l == b->second - b->first && l < b->first)) {\n      b = std::pair{l, r};\n\
    \    }\n  };\n  for (int r = 0; r < int(a.size()); ++r) {\n    if (a[r] == 0)\
    \ {\n      last_zero = r;\n      cnt = {1, 0};\n      first = {r + 1, -1};\n \
    \     parity = 0;\n    } else {\n      parity ^= a[r] < 0;\n      for (int t =\
    \ 0; t < 2; ++t) {\n        int j = t == parity ? 2 : 0;\n        out.count[j]\
    \ += cnt[t];\n        if (first[t] >= 0) {\n          offer(j, first[t], r + 1);\n\
    \        }\n      }\n      if (!cnt[parity]) {\n        first[parity] = r + 1;\n\
    \      }\n      ++cnt[parity];\n    }\n    if (last_zero >= 0) {\n      out.count[1]\
    \ += U(last_zero + 1);\n      offer(1, 0, r + 1);\n    }\n  }\n  return out;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ProductSignIntervalProfile.hpp
  requiredBy:
  - tests/sequence_transforms/range2_52.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ProductSignIntervalProfile.hpp
layout: document
title: "\u7A4D\u306E\u7B26\u53F7\u5225\u306B\u533A\u9593\u6570\u3068\u6700\u9577\u533A\
  \u9593\u3092\u6C42\u3081\u308B"
---

符号付き整数列に対して、積が負・零・正となる非空連続区間数と、その符号になる最長区間を求める。

## API

`eez::daily::product_sign_interval_profile(a)`

count と longest は負・零・正の順。longest は半開区間、未出現なら nullopt。 長さ同値なら最左。積そのものは計算しない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ProductSignIntervalProfile.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=product_sign_interval_profile({-2,0,3}); assert(q.count[0]==1 && q.count[1]==4 && q.count[2]==1);
}
~~~

## 成立する理由

最後の零以降の負数個数の偶奇を追い、各偶奇の累積出現数と初出位置から個数と最長を得る。最後の零以前を始点とする区間はすべて零積である。

**関連問題：** [LC1567](https://leetcode.com/problems/maximum-length-of-subarray-with-positive-product/)
