---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_41.cpp
    title: tests/sequence_transforms/range2_41.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UpperBoundedXorSumChoice.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UpperBoundedXorSumChoice.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/UpperBoundedXorSumChoice.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UpperBoundedXorSumChoice.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UpperBoundedXorSumChoice.hpp.html\n\
    #pragma once\n#include <array>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct UpperBoundedXorChoice {\n  std::uint64_t sum, x;\n};\n\
    inline UpperBoundedXorChoice upper_bounded_xor_sum_choice(const std::vector<std::uint64_t>\
    \ &v,\n                                                          std::uint64_t\
    \ k) {\n  using U = std::uint64_t;\n  if (v.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many values\");\n  }\n  using O =\
    \ std::optional<UpperBoundedXorChoice>;\n  std::array<O, 2> dp{UpperBoundedXorChoice{0,\
    \ 0}, std::nullopt};\n  auto put = [](O &b, UpperBoundedXorChoice z) {\n    if\
    \ (!b || z.sum > b->sum || (z.sum == b->sum && z.x < b->x)) {\n      b = z;\n\
    \    }\n  };\n  for (int i = 63; i >= 0; --i) {\n    U ones = 0;\n    for (U a\
    \ : v) {\n      ones += (a >> i) & 1;\n    }\n    int lim = int((k >> i) & 1);\n\
    \    std::array<O, 2> w{};\n    for (int small = 0; small <= 1; ++small) {\n \
    \     if (dp[small]) {\n        for (int b = 0; b <= 1; ++b) {\n          if (!small\
    \ && b > lim) {\n            continue;\n          }\n          U diff = b ? U(v.size())\
    \ - ones : ones;\n          if (diff > ((std::numeric_limits<U>::max() - dp[small]->sum)\
    \ >> i)) {\n            throw std::overflow_error(\"maximum XOR sum exceeds uint64\"\
    );\n          }\n          put(w[small || b < lim], {dp[small]->sum + (diff <<\
    \ i), dp[small]->x | (U(b) << i)});\n        }\n      }\n    }\n    dp = w;\n\
    \  }\n  if (dp[1]) {\n    put(dp[0], *dp[1]);\n  }\n  return *dp[0];\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/UpperBoundedXorSumChoice.hpp
  requiredBy:
  - tests/sequence_transforms/range2_41.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UpperBoundedXorSumChoice.hpp
layout: document
title: "\u4E0A\u9650\u4EE5\u4E0B\u306E\u5171\u901A XOR \u5024\u3067\u7DCF\u548C\u3092\
  \u6700\u5927\u5316\u3059\u308B"
---

非負整数列の全要素に同じ整数 $X$ を XOR する。$0\le X\le K$ の範囲で変換後の総和を最大にする $X$ と最大値を求める。

## API

`eez::daily::upper_bounded_xor_sum_choice(values,k)`

最適な $X$ が複数なら最小のものを返す。 値・上限は uint64_t、最適な和が uint64_t に入らないとき overflow_error。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 64 bit 幅 $W$ として $O(W(N+1))$ 時間、追加空間 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/UpperBoundedXorSumChoice.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=upper_bounded_xor_sum_choice({1,6,3},7); assert(q.sum==14 && q.x==4);
}
~~~

## 成立する理由

各ビットを立てる利得はそのビットで 0 の要素数、立てない利得は 1 の要素数で決まる。上位から上限と一致中・既に小さいの二状態で最大値と最小の引数を更新する。

**関連問題：** [ABC117D](https://atcoder.jp/contests/abc117/tasks/abc117_d)
