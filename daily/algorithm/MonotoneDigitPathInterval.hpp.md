---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_34.cpp
    title: tests/sequence_grid2_34.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_34_samples.cpp
    title: tests/sequence_grid2_34_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneDigitPathInterval.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneDigitPathInterval.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MonotoneDigitPathInterval.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneDigitPathInterval.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneDigitPathInterval.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline std::uint64_t monotone_digit_path_interval(std::uint64_t\
    \ lo, std::uint64_t hi,\n                                                  const\
    \ std::string &moves) {\n  if (hi >= 10000000000000000ULL || lo > hi || moves.size()\
    \ != 6 ||\n      std::count(moves.begin(), moves.end(), 'D') != 3 ||\n      std::count(moves.begin(),\
    \ moves.end(), 'R') != 3) {\n    throw std::invalid_argument(\"digit path\");\n\
    \  }\n  std::array<bool, 16> on{};\n  int pos = 0;\n  on[0] = true;\n  for (char\
    \ c : moves) {\n    pos += c == 'D' ? 4 : 1;\n    on[pos] = true;\n  }\n  auto\
    \ upto = [&](std::uint64_t x) {\n    std::array<int, 16> a{};\n    for (int j\
    \ = 15; j >= 0; --j) {\n      a[j] = x % 10;\n      x /= 10;\n    }\n    using\
    \ Row = std::array<std::array<std::uint64_t, 10>, 2>;\n    Row dp{};\n    dp[1][0]\
    \ = 1;\n    for (int j = 0; j < 16; ++j) {\n      Row next{};\n      for (int\
    \ eq = 0; eq < 2; ++eq) {\n        for (int p = 0; p < 10; ++p) {\n          for\
    \ (int d = on[j] ? p : 0; d <= (eq ? a[j] : 9); ++d) {\n            next[eq &&\
    \ d == a[j]][on[j] ? d : p] += dp[eq][p];\n          }\n        }\n      }\n \
    \     dp = next;\n    }\n    std::uint64_t n = 0;\n    for (auto &row : dp) {\n\
    \      for (auto v : row) {\n        n += v;\n      }\n    }\n    return n;\n\
    \  };\n  return upto(hi) - (lo ? upto(lo - 1) : 0);\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MonotoneDigitPathInterval.hpp
  requiredBy:
  - tests/sequence_grid2_34.cpp
  - tests/sequence_grid2_34_samples.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MonotoneDigitPathInterval.hpp
layout: document
title: "\u6570\u5B57\u3092\u76E4\u306B\u4E26\u3079\u305F\u3068\u304D\u6307\u5B9A\u7D4C\
  \u8DEF\u304C\u975E\u6E1B\u5C11\u306B\u306A\u308B\u533A\u9593\u5185\u306E\u6574\u6570\
  \u3092\u6570\u3048\u308B"
---

非負整数を先頭0埋めした16桁を行優先で4×4に並べ、指定した右3歩・下3歩の経路で数字を読む。入力区間[L,R]のうち、その7桁が非減少になる整数を数える。

## API

`monotone_digit_path_interval(lo,hi,moves)`。0≤L≤R<10¹⁶。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MonotoneDigitPathInterval.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(monotone_digit_path_interval(0,19,"RRRDDD")==20);
}
~~~
{% endraw %}

## 正当性

経路が通る行優先添字は単調増加するので、数字を上位桁から処理できる。上限との一致・未満と直前の選択数字を状態に持ち、経路外の桁は自由、経路上の桁は前の数字以上だけを許す。二つの累計の差で閉区間を得る。

## 計算量・制約

桁数を $D=16$ として時間 $O(10^2 D)$、補助空間 $O(D+10)$。
