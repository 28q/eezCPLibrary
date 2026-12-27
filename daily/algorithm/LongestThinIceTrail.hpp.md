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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LongestThinIceTrail.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongestThinIceTrail.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/LongestThinIceTrail.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/LongestThinIceTrail.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongestThinIceTrail.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline int longest_thin_ice_trail(const Bits &a, std::uint64_t max_prefixes\
    \ = 2000000) {\n  auto [h, w] = detail::bits(a);\n  int n = h * w;\n  std::vector<unsigned\
    \ char> seen(n);\n  std::vector<std::pair<int, int>> st;\n  std::uint64_t count\
    \ = 0;\n  int best = 0;\n  auto push = [&](int x) {\n    if (count == max_prefixes)\
    \ {\n      throw std::length_error(\"ice path prefix budget\");\n    }\n    ++count;\n\
    \    st.emplace_back(x, 0);\n    seen[x] = 1;\n    best = std::max(best, int(st.size()));\n\
    \  };\n  for (int s = 0; s < n; ++s) {\n    if (a[s / w][s % w] == '1') {\n  \
    \    push(s);\n      while (!st.empty()) {\n        auto [i, k] = st.back();\n\
    \        if (k == 4) {\n          seen[i] = 0;\n          st.pop_back();\n   \
    \       continue;\n        }\n        ++st.back().second;\n        int r = i /\
    \ w + detail::dr[k], c = i % w + detail::dc[k];\n        if (r >= 0 && r < h &&\
    \ c >= 0 && c < w && !seen[r * w + c] && a[r][c] == '1') {\n          push(r *\
    \ w + c);\n        }\n      }\n    }\n  }\n  return best;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LongestThinIceTrail.hpp
  requiredBy:
  - tests/sequence_grid2_23_samples.cpp
  - tests/sequence_grid2_23.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LongestThinIceTrail.hpp
layout: document
title: "\u5272\u3063\u305F\u6C37\u306B\u623B\u3089\u305A\u6B69\u3051\u308B\u6700\u5927\
  \u30DE\u30B9\u6570\u3092\u6C42\u3081\u308B"
---

四近傍でつながる薄氷のどこからでも出発できる。一度踏んだマスには二度と戻れない。何マスを続けて踏めるかの最大値を求める。

## API

`longest_thin_ice_trail(ice, max_prefixes=2000000)`。1は氷。残り0件という結果を探索打切りに流用しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LongestThinIceTrail.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(longest_thin_ice_trail({"11","10"})==3);
}
~~~
{% endraw %}

## 正当性

全ての開始マスから未訪問の隣を選ぶ全単純路を列挙する。スタックから戻ると現在のマスは再使用可能になるため、経路間の印は混ざらない。

## 計算量・制約

実際の単純路の接頭辞数を $P$ として時間 $O(HW+P)$、空間 $O(HW)$。最悪は指数的であり、呼出側が探索件数の上限を指定できる。
