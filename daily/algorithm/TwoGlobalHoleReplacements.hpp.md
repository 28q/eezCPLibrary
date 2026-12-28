---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_60.cpp
    title: tests/sequence_transforms/range2_60.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoGlobalHoleReplacements.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoGlobalHoleReplacements.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TwoGlobalHoleReplacements.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoGlobalHoleReplacements.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoGlobalHoleReplacements.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <cstdlib>\n#include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct TwoHoleFill {\n  std::int64_t difference = 0;\n  int low\
    \ = 1, high = 1;\n  std::vector<int> values;\n};\ninline TwoHoleFill two_global_hole_replacements(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  const int n = int(a.size());\n  I m = std::numeric_limits<int>::max(),\
    \ M = 0, fixed = 0;\n  for (int i = 0; i < n; ++i) {\n    if (a[i] == -1) {\n\
    \      continue;\n    }\n    if (a[i] <= 0) {\n      throw std::invalid_argument(\"\
    nonpositive known value\");\n    }\n    if (i && a[i - 1] != -1) {\n      fixed\
    \ = std::max<I>(fixed, std::llabs(I(a[i]) - a[i - 1]));\n    }\n    if ((i &&\
    \ a[i - 1] == -1) || (i + 1 < n && a[i + 1] == -1)) {\n      m = std::min<I>(m,\
    \ a[i]);\n      M = std::max<I>(M, a[i]);\n    }\n  }\n  TwoHoleFill out;\n  out.values\
    \ = a;\n  if (!M) {\n    for (auto &v : out.values) {\n      if (v == -1) {\n\
    \        v = 1;\n      }\n    }\n    out.difference = fixed;\n    return out;\n\
    \  }\n  auto solve = [&](I D, bool save) {\n    I x = std::min(M, m + D), y =\
    \ std::max(x, M - D);\n    if (save) {\n      out.low = int(x);\n      out.high\
    \ = int(y);\n    }\n    for (int l = 0; l < n;) {\n      if (a[l] != -1) {\n \
    \       ++l;\n        continue;\n      }\n      int r = l + 1;\n      while (r\
    \ < n && a[r] == -1) {\n        ++r;\n      }\n      auto fit = [&](int pos, I\
    \ v) {\n        return pos < 0 || pos == n || std::llabs(I(a[pos]) - v) <= D;\n\
    \      };\n      I first = x, last = x;\n      if (fit(l - 1, x) && fit(r, x))\
    \ {\n      } else if (fit(l - 1, y) && fit(r, y)) {\n        first = last = y;\n\
    \      } else if (r - l >= 2 && y - x <= D && fit(l - 1, x) && fit(r, y)) {\n\
    \        last = y;\n      } else if (r - l >= 2 && y - x <= D && fit(l - 1, y)\
    \ && fit(r, x)) {\n        first = y;\n      } else {\n        return false;\n\
    \      }\n      if (save) {\n        std::fill(out.values.begin() + l, out.values.begin()\
    \ + r, int(first));\n        out.values[r - 1] = int(last);\n      }\n      l\
    \ = r;\n    }\n    return true;\n  };\n  I lo = fixed, hi = std::max(fixed, M\
    \ - m);\n  while (lo < hi) {\n    I mid = lo + (hi - lo) / 2;\n    if (solve(mid,\
    \ false)) {\n      hi = mid;\n    } else {\n      lo = mid + 1;\n    }\n  }\n\
    \  solve(lo, true);\n  out.difference = lo;\n  return out;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoGlobalHoleReplacements.hpp
  requiredBy:
  - tests/sequence_transforms/range2_60.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoGlobalHoleReplacements.hpp
layout: document
title: "\u4E8C\u3064\u306E\u5171\u901A\u7F6E\u63DB\u5024\u3067\u6B20\u640D\u5217\u306E\
  \u6700\u5927\u96A3\u63A5\u5DEE\u3092\u6700\u5C0F\u5316\u3059\u308B"
---

正整数と欠損 −1 の列に対し、全体で二つの正整数を選び、各欠損をどちらかで埋める。隣接差の絶対値の最大を最小化し、置換後の列を返す。

## API

`eez::daily::two_global_hole_replacements(a)`

difference は最適最大差、values は完成列、low と high は共通置換値。 −1 以外は正整数。長さ0・1の最大差は0とする。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $V$ を既知値の幅として $O(N\log(V+2))$ 時間、出力を含め $O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/TwoGlobalHoleReplacements.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto r=two_global_hole_replacements({1,-1,5}); assert(r.difference==2 && r.values[1]==3);
}
~~~

## 成立する理由

欠損に接する既知値の最小・最大を m,M とする。差上限 D で存在する二値は、各端に対応する m+D と M−D へ内側に寄せても被覆を失わない。区間が重なるなら一値で足りる。各欠損ランは同一値で両端に接するか、二値が近く長さ2以上なら途中で切り替えられる。

**関連問題：** [LC3357](https://leetcode.com/problems/minimize-the-maximum-adjacent-element-difference/)
