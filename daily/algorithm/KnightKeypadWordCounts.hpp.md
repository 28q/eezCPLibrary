---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_41.cpp
    title: tests/sequence_grid2_41.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_41_samples.cpp
    title: tests/sequence_grid2_41_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/KnightKeypadWordCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KnightKeypadWordCounts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/KnightKeypadWordCounts.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/KnightKeypadWordCounts.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KnightKeypadWordCounts.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\nusing KnightKeyCounts = std::array<std::array<std::uint32_t,\
    \ 10>, 10>;\ninline KnightKeyCounts knight_keypad_word_counts(std::uint64_t length,\
    \ std::uint32_t mod) {\n  if (!length || !mod) {\n    throw std::invalid_argument(\"\
    positive length/mod\");\n  }\n  constexpr Cell pos[] = {{3, 1}, {0, 0}, {0, 1},\
    \ {0, 2}, {1, 0},\n                          {1, 1}, {1, 2}, {2, 0}, {2, 1}, {2,\
    \ 2}};\n  KnightKeyCounts m{}, z{};\n  for (int i = 0; i < 10; ++i) {\n    z[i][i]\
    \ = 1 % mod;\n    for (int j = 0; j < 10; ++j) {\n      if (std::abs(pos[i].r\
    \ - pos[j].r) * std::abs(pos[i].c - pos[j].c) == 2) {\n        m[i][j] = 1 % mod;\n\
    \      }\n    }\n  }\n  auto mul = [&](const auto &a, const auto &b) {\n    KnightKeyCounts\
    \ ans{};\n    for (int i = 0; i < 10; ++i) {\n      for (int k = 0; k < 10; ++k)\
    \ {\n        for (int j = 0; j < 10; ++j) {\n          ans[i][j] = (std::uint64_t(a[i][k])\
    \ * b[k][j] + ans[i][j]) % mod;\n        }\n      }\n    }\n    return ans;\n\
    \  };\n  for (--length; length; length >>= 1) {\n    if (length & 1) {\n     \
    \ z = mul(z, m);\n    }\n    m = mul(m, m);\n  }\n  return z;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/KnightKeypadWordCounts.hpp
  requiredBy:
  - tests/sequence_grid2_41.cpp
  - tests/sequence_grid2_41_samples.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/KnightKeypadWordCounts.hpp
layout: document
title: "\u96FB\u8A71\u30C6\u30F3\u30AD\u30FC\u4E0A\u306E\u30CA\u30A4\u30C8\u79FB\u52D5\
  \u3067\u4F5C\u308B\u6841\u5217\u3092\u59CB\u70B9\u30FB\u7D42\u70B9\u5225\u306B\u6570\
  \u3048\u308B"
---

電話テンキー上の数字を始点とし、各次桁へチェスのナイトと同じ跳躍をする。長さLの桁列を始点・終点ごとに数え、任意の正の32bit法で返す。

## API

`knight_keypad_word_counts(length,mod)`。lengthは1以上。数字5は長さ1でのみ登場する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/KnightKeypadWordCounts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=knight_keypad_word_counts(2,1000); assert(z[0][4]==1 && z[5][5]==0);
}
~~~
{% endraw %}

## 正当性

数字同士の合法跳躍を隣接行列にする。L桁の列はL−1回の跳躍なので、行列のL−1乗の各成分が条件に合う列の数。

## 計算量・制約

10キー固定、時間 $O(10^3\log L)$、空間 $O(10^2)$。
