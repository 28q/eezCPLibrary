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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SmallTatamiCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SmallTatamiCount.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SmallTatamiCount.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SmallTatamiCount.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SmallTatamiCount.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::uint64_t small_tatami_count(int h, int w, int a, int b) {\n \
    \ if (h < 0 || w < 0 || std::int64_t(h) * w > 16 || a < 0 || b < 0) {\n    throw\
    \ std::invalid_argument(\"size/stock\");\n  }\n  int s = h * w;\n  if (2LL * a\
    \ + b != s) {\n    return 0;\n  }\n  unsigned full = (1u << s) - 1;\n  auto f\
    \ = [&](auto &&self, unsigned m, int domino, int mono) -> std::uint64_t {\n  \
    \  if (m == full) {\n      return 1;\n    }\n    int v = std::countr_zero((~m)\
    \ & full);\n    unsigned bit = 1u << v;\n    std::uint64_t ans = 0;\n    if (mono)\
    \ {\n      ans += self(self, m | bit, domino, mono - 1);\n    }\n    if (domino)\
    \ {\n      if (v % w + 1 < w && !(m & (bit << 1))) {\n        ans += self(self,\
    \ m | bit | (bit << 1), domino - 1, mono);\n      }\n      if (v / w + 1 < h &&\
    \ !(m & (bit << w))) {\n        ans += self(self, m | bit | (bit << w), domino\
    \ - 1, mono);\n      }\n    }\n    return ans;\n  };\n  return f(f, 0, a, b);\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SmallTatamiCount.hpp
  requiredBy:
  - tests/sequence_grid2_13_samples.cpp
  - tests/sequence_grid2_13.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SmallTatamiCount.hpp
layout: document
title: "1\u7573\u3068\u534A\u7573\u306E\u679A\u6570\u3092\u6307\u5B9A\u3057\u3066\u6577\
  \u304D\u8A70\u3081\u308B\u65B9\u6CD5\u3092\u6570\u3048\u308B"
---

面積16以下の長方形に、2セルのドミノ A 枚と1セルのモノミノ B 枚を敷き詰める。ドミノの向きは自由で、同種の畳を区別しないときの配置数を求める。

## API

`small_tatami_count(h,w,a,b)`。2A+B と面積が一致しない場合は0。0面積は両在庫0のときだけ1。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SmallTatamiCount.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(small_tatami_count(2,2,1,2)==4);
}
~~~
{% endraw %}

## 正当性

最初の未被覆セルを選び、モノミノを置くか、右または下へドミノを置く。左と上はすでに処理済みなので他の分岐はない。各完成配置の最初のタイルは一意であり、同じ配置を置く順序によって重複計数しない。

## 計算量・制約

$S=HW\le16$ として時間 $O(3^S)$、補助領域 $O(S)$。
