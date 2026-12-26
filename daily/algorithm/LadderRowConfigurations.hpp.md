---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_13.cpp
    title: tests/sequence_grid2_13.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_13_samples.cpp
    title: tests/sequence_grid2_13_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LadderRowConfigurations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LadderRowConfigurations.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/LadderRowConfigurations.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/LadderRowConfigurations.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LadderRowConfigurations.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline std::vector<std::uint32_t> ladder_row_configurations(int\
    \ h, int w, int start,\n                                                     \
    \       std::uint32_t mod) {\n  if (h < 0 || w < 1 || w > 16 || start < 0 || start\
    \ >= w || !mod) {\n    throw std::invalid_argument(\"ladder dimensions/start/modulus\"\
    );\n  }\n  std::vector<std::array<int, 3>> freq(w);\n  for (unsigned m = 0; m\
    \ < (1u << (w - 1)); ++m) {\n    if (m & (m << 1)) {\n      continue;\n    }\n\
    \    for (int c = 0; c < w; ++c) {\n      int to = c;\n      if (c && (m >> (c\
    \ - 1) & 1)) {\n        --to;\n      } else if (m >> c & 1) {\n        ++to;\n\
    \      }\n      ++freq[c][to - c + 1];\n    }\n  }\n  std::vector<std::uint32_t>\
    \ dp(w), next(w);\n  dp[start] = 1 % mod;\n  for (int t = 0; t < h; ++t) {\n \
    \   for (int c = 0; c < w; ++c) {\n      std::uint64_t x = 0;\n      for (int\
    \ a = std::max(0, c - 1); a <= std::min(w - 1, c + 1); ++a) {\n        x += std::uint64_t(dp[a])\
    \ * freq[a][c - a + 1];\n      }\n      next[c] = static_cast<std::uint32_t>(x\
    \ % mod);\n    }\n    dp.swap(next);\n  }\n  return dp;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LadderRowConfigurations.hpp
  requiredBy:
  - tests/sequence_grid2_13_samples.cpp
  - tests/sequence_grid2_13.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LadderRowConfigurations.hpp
layout: document
title: "\u96A3\u308A\u5408\u3046\u6A2A\u68D2\u3092\u7F6E\u304B\u306A\u3044\u3042\u307F\
  \u3060\u304F\u3058\u306E\u5230\u7740\u5217\u5225\u306E\u500B\u6570"
---

W 本の縦線に H 段の横棒を置き、同じ段に隣接する横棒がない配置だけを許す。指定列から下りたときの到着列別の配置数を求める。

## API

`ladder_row_configurations(h,w,start,mod)`。1≤W≤16、開始列0始まり。与えた既設横棒を修復する問題ではなく、すべてのH段の配置の計数。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LadderRowConfigurations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert((ladder_row_configurations(1,3,0,100)==std::vector<std::uint32_t>{2,1,0}));
}
~~~
{% endraw %}

## 正当性

1段の横棒集合をビットマスクで列挙し、隣接する1がないマスクだけ採用する。各列から左・右・そのままへの個数が分かるので、独立なH段を3方向の遷移としてDPで積み重ねる。

## 計算量・制約

時間 $O(W2^W+HW)$、領域 $O(W)$。
