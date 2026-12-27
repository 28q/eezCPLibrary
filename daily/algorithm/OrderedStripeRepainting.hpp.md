---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_24.cpp
    title: tests/sequence_grid2_24.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_24_samples.cpp
    title: tests/sequence_grid2_24_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedStripeRepainting.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedStripeRepainting.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OrderedStripeRepainting.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedStripeRepainting.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedStripeRepainting.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline std::optional<std::pair<int, std::vector<int>>>\n\
    ordered_stripe_repainting(const Bits &a, const std::string &palette) {\n  auto\
    \ [h, w] = detail::shape(a);\n  if (palette.size() > std::size_t(h)) {\n    return\
    \ std::nullopt;\n  }\n  int k = palette.size();\n  if (!k) {\n    if (h) {\n \
    \     return std::nullopt;\n    }\n    return std::pair{0, std::vector<int>{}};\n\
    \  }\n  if (std::int64_t(h) * k > 30000000) {\n    throw std::length_error(\"\
    stripe traceback\");\n  }\n  constexpr int inf = std::numeric_limits<int>::max();\n\
    \  std::vector<int> dp(k, inf);\n  std::vector<unsigned char> starts(h * k);\n\
    \  for (int r = 0; r < h; ++r) {\n    std::array<int, 256> count{};\n    for (unsigned\
    \ char x : a[r]) {\n      ++count[x];\n    }\n    for (int j = k - 1; j >= 0;\
    \ --j) {\n      int old = dp[j], fresh = j ? dp[j - 1] : (r == 0 ? 0 : inf);\n\
    \      if (fresh < old) {\n        old = fresh;\n        starts[r * k + j] = 1;\n\
    \      }\n      dp[j] = old == inf ? inf : old + w - count[static_cast<unsigned\
    \ char>(palette[j])];\n    }\n  }\n  std::vector<int> begin(k);\n  int j = k -\
    \ 1;\n  for (int r = h - 1; r >= 0 && j >= 0; --r) {\n    if (starts[r * k + j])\
    \ {\n      begin[j--] = r;\n    }\n  }\n  return std::pair{dp.back(), begin};\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrderedStripeRepainting.hpp
  requiredBy:
  - tests/sequence_grid2_24.cpp
  - tests/sequence_grid2_24_samples.cpp
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedStripeRepainting.hpp
layout: document
title: "\u6307\u5B9A\u3057\u305F\u9806\u306E\u6C34\u5E73\u8272\u5E2F\u306B\u5857\u308A\
  \u76F4\u3059\u6700\u5C11\u30DE\u30B9\u6570\u3092\u6C42\u3081\u308B"
---

既に着色された盤と色列に対し、上から指定順の非空な水平帯となるように、最少何マスの色を変えるかを求める。

## API

`ordered_stripe_repainting(board, palette)`。色列が空なら行のない盤だけを受理する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OrderedStripeRepainting.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=ordered_stripe_repainting({"WW","WB","RR"},"WBR"); assert(z && z->first==1 && z->second.size()==3);
}
~~~
{% endraw %}

## 正当性

最終行を直前の帯に追加するか、そこから新しい帯を始めるかの二択。行の色別個数から一致しないマス数を加え、選択を逆にたどって境界を求める。

## 計算量・制約

色列長 $K$、時間 $O(H(W+K))$、空間 $O(HK+K)$。
