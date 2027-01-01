---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_05.cpp
    title: tests/sequence_grid2_05.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_05_samples.cpp
    title: tests/sequence_grid2_05_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MixedApartmentLights.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MixedApartmentLights.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MixedApartmentLights.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/MixedApartmentLights.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MixedApartmentLights.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::pair<int, int> mixed_apartment_lights(const Bits &g, int k) {\n\
    \  auto [h, w] = detail::bits(g);\n  (void)h;\n  if (k < 0 || k > w / 4) {\n \
    \   throw std::invalid_argument(\"pair quota\");\n  }\n  int lo = 0, hi = 0;\n\
    \  for (const auto &s : g) {\n    int ones = static_cast<int>(std::count(s.begin(),\
    \ s.end(), '1'));\n    auto take = [&](bool lit) {\n      int got = 0;\n     \
    \ for (int j = 0; j + 1 < w && got < k;) {\n        if ((s[j] == '1' && s[j +\
    \ 1] == '1') == lit) {\n          ++got;\n          j += 2;\n        } else {\n\
    \          ++j;\n        }\n      }\n      return got;\n    };\n    lo += ones\
    \ - take(true);\n    hi += ones - (k - take(false));\n  }\n  return {lo, hi};\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MixedApartmentLights.hpp
  requiredBy:
  - tests/sequence_grid2_05_samples.cpp
  - tests/sequence_grid2_05.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MixedApartmentLights.hpp
layout: document
title: "\u4E8C\u5024\u5217\u3092\u5358\u72EC\u30BB\u30EB\u3068 K \u500B\u306E\u96A3\
  \u63A5\u30DA\u30A2\u306B\u5206\u3051\u308B\u975E\u96F6\u7D44\u6570\u306E\u6700\u5C0F\
  \u30FB\u6700\u5927"
---

各行の窓の点灯状況が与えられる。横隣接2セルをまとめた部屋を行ごとにちょうど K 個、残りを単独の部屋にする。点灯セルを一つでも含む部屋の最少数と最多数を求める。

## API

`mixed_apartment_lights(g,k)`。0は消灯、1は点灯。$0\leq K\leq\lfloor W/4\rfloor$。CF原問題では $K=\lfloor W/4\rfloor$。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MixedApartmentLights.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert((mixed_apartment_lights({"1100","1010"},1)==std::pair{3,4}));
}
~~~
{% endraw %}

## 正当性

点灯数から「両方とも点灯のペア」の数を引いたものが答え。両点灯ペア数を増やすときは11を、減らすときは11以外を左端から貪欲にペアにする。パス上では該当辺の終了が最も早いものを取ると最大本数が残る。K未満で終わるなら不足分は空いている隣接2セルで補える。実際、p個のペアを取り、残りに隣接セルがなければ未使用セルは高々 p+1 個で $W\leq 3p+1$。$p<K\leq W/4$ とは両立しない。

## 計算量・制約

時間 $O(HW)$、追加領域 $O(1)$。幅0のとき行検査 $O(H)$。
