---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_38.cpp
    title: tests/sequence_transforms/range2_38.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DoubleAndUnitDistance.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DoubleAndUnitDistance.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DoubleAndUnitDistance.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DoubleAndUnitDistance.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DoubleAndUnitDistance.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <map>\n#include <stdexcept>\n\nnamespace eez::daily {\ninline std::int64_t double_and_unit_distance(std::int64_t\
    \ x, std::int64_t y) {\n  if (x < 0 || y < 0) {\n    throw std::invalid_argument(\"\
    negative endpoint\");\n  }\n  using U = std::uint64_t;\n  U start = x;\n  std::map<U,\
    \ U> memo;\n  auto go = [&](auto &&self, U t) -> U {\n    if (t <= start) {\n\
    \      return start - t;\n    }\n    if (t == 1) {\n      return 1;\n    }\n \
    \   auto pos = memo.find(t);\n    if (pos != memo.end()) {\n      return pos->second;\n\
    \    }\n    U best = t - start;\n    if (t % 2 == 0) {\n      best = std::min(best,\
    \ 1 + self(self, t / 2));\n    } else {\n      best = std::min({best, 2 + self(self,\
    \ t / 2), 2 + self(self, t / 2 + 1)});\n    }\n    memo.emplace(t, best);\n  \
    \  return best;\n  };\n  return std::int64_t(go(go, U(y)));\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DoubleAndUnitDistance.hpp
  requiredBy:
  - tests/sequence_transforms/range2_38.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DoubleAndUnitDistance.hpp
layout: document
title: "\u6574\u6570\u306E\u500D\u5316\u30FB\u5358\u4F4D\u5897\u6E1B\u3067\u76EE\u6A19\
  \u306B\u9054\u3059\u308B\u6700\u77ED\u624B\u6570\u3092\u6C42\u3081\u308B"
---

非負整数 $x,y$ が与えられる。現在値を 2 倍するか 1 増減するとき、$x$ から $y$ にする最少手数を求める。

## API

`eez::daily::double_and_unit_distance(x,y)`

全整数の BFS をせず、64 bit 幅の入力に答える。 非負 int64_t 向け。負の入力は invalid_argument。開始値と目標が同じなら 0。

**計算量：** $O(\log^2(y+2))$ 時間、$O(\log(y+2))$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DoubleAndUnitDistance.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(double_and_unit_distance(3,9)==3);
}
~~~

## 成立する理由

最後の倍化の後の単位操作が 2 回以上なら、同じ向きの 2 手を倍化前の 1 手に移せる。よって $y$ が偶数なら $y/2$、奇数なら切り下げ・切り上げ半分だけを遡り、倍化しない場合とも比較する。各深さで得る整数は高々二つ。

**関連問題：** [ABC188F](https://atcoder.jp/contests/abc188/tasks/abc188_f)
