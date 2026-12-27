---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_23.cpp
    title: tests/sequence_grid2_23.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_23_samples.cpp
    title: tests/sequence_grid2_23_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SpacedTurnPathCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SpacedTurnPathCount.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SpacedTurnPathCount.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SpacedTurnPathCount.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SpacedTurnPathCount.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline std::uint32_t spaced_turn_path_count(const\
    \ Bits &a, std::uint32_t mod) {\n  auto [h, w] = detail::bits(a);\n  if (!mod)\
    \ {\n    throw std::invalid_argument(\"modulus\");\n  }\n  if (!h || !w || a[0][0]\
    \ == '1') {\n    return 0;\n  }\n  if (h == 1 && w == 1) {\n    return 1 % mod;\n\
    \  }\n  using U = std::uint64_t;\n  using P = std::array<std::uint32_t, 4>;\n\
    \  std::vector<P> prev(w);\n  for (int r = 0; r < h; ++r) {\n    P left{};\n \
    \   for (int c = 0; c < w; ++c) {\n      P p{};\n      if (a[r][c] == '0') {\n\
    \        p[0] = (U(left[0]) + left[1]) % mod;\n        p[1] = left[2];\n     \
    \   p[2] = (U(prev[c][2]) + prev[c][3]) % mod;\n        p[3] = prev[c][0];\n \
    \       if (r == 0 && c == 1) {\n          p[0] = 1 % mod;\n        }\n      \
    \  if (r == 1 && c == 0) {\n          p[2] = 1 % mod;\n        }\n      }\n  \
    \    left = prev[c] = p;\n    }\n  }\n  U ans = 0;\n  for (auto x : prev.back())\
    \ {\n    ans += x;\n  }\n  return ans % mod;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SpacedTurnPathCount.hpp
  requiredBy:
  - tests/sequence_grid2_23.cpp
  - tests/sequence_grid2_23_samples.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SpacedTurnPathCount.hpp
layout: document
title: "\u9023\u7D9A\u3057\u305F\u4E8C\u4EA4\u70B9\u3067\u66F2\u304C\u3089\u306A\u3044\
  \u5358\u8ABF\u7D4C\u8DEF\u3092\u6570\u3048\u308B"
---

壁付き格子で右または下だけに進む。一度曲がった直後の交点では直進しなければならないとき、左上から右下への経路数を求める。

## API

`spaced_turn_path_count(wall,mod)`。1は壁。第一歩は曲がりに数えない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SpacedTurnPathCount.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(spaced_turn_path_count({"00","00"},100000)==2);
}
~~~
{% endraw %}

## 正当性

直前の向きと、その直前で曲がったかを状態にする。直進はどの状態からも可、転向は直前が転向でない場合だけ可。各経路は方向列と一対一である。

## 計算量・制約

時間 $O(HW)$、空間 $O(W)$。
