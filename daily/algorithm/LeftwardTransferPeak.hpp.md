---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_02.cpp
    title: tests/sequence_transforms/range2_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LeftwardTransferPeak.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeftwardTransferPeak.hpp
  bundledCode: "#line 2 \"daily/algorithm/LeftwardTransferPeak.hpp\"\n           \
    \  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeftwardTransferPeak.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LeftwardTransferPeak.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct LeftwardTransferPeak {\n  int peak;\n  std::vector<std::int64_t> crossings;\n\
    };\n// crossings[i] units travel from i+1 to i; execute edges from right to left.\n\
    inline LeftwardTransferPeak leftward_transfer_peak(const std::vector<int> &a)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many values\");\n  }\n  const int\
    \ n = static_cast<int>(a.size());\n  int h = 0;\n  std::int64_t pref = 0;\n  for\
    \ (int i = 0; i < n; ++i) {\n    if (a[i] < 0) {\n      throw std::invalid_argument(\"\
    nonnegative stock required\");\n    }\n    pref += a[i];\n    h = std::max(h,\
    \ static_cast<int>((pref + i) / (i + 1)));\n  }\n  std::vector<std::int64_t> moved(n\
    \ ? n - 1 : 0);\n  std::int64_t incoming = 0;\n  for (int i = n - 1; i > 0; --i)\
    \ {\n    incoming = std::max<std::int64_t>(0, a[i] + incoming - h);\n    moved[i\
    \ - 1] = incoming;\n  }\n  return {h, std::move(moved)};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeftwardTransferPeak.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LeftwardTransferPeak.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct LeftwardTransferPeak {\n  int peak;\n  std::vector<std::int64_t> crossings;\n\
    };\n// crossings[i] units travel from i+1 to i; execute edges from right to left.\n\
    inline LeftwardTransferPeak leftward_transfer_peak(const std::vector<int> &a)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many values\");\n  }\n  const int\
    \ n = static_cast<int>(a.size());\n  int h = 0;\n  std::int64_t pref = 0;\n  for\
    \ (int i = 0; i < n; ++i) {\n    if (a[i] < 0) {\n      throw std::invalid_argument(\"\
    nonnegative stock required\");\n    }\n    pref += a[i];\n    h = std::max(h,\
    \ static_cast<int>((pref + i) / (i + 1)));\n  }\n  std::vector<std::int64_t> moved(n\
    \ ? n - 1 : 0);\n  std::int64_t incoming = 0;\n  for (int i = n - 1; i > 0; --i)\
    \ {\n    incoming = std::max<std::int64_t>(0, a[i] + incoming - h);\n    moved[i\
    \ - 1] = incoming;\n  }\n  return {h, std::move(moved)};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LeftwardTransferPeak.hpp
  requiredBy:
  - tests/sequence_transforms/range2_02.cpp
  timestamp: '2026-12-27 02:00:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LeftwardTransferPeak.hpp
layout: document
title: "\u5DE6\u96A3\u3078\u306E\u5358\u4F4D\u79FB\u9001\u306B\u3088\u308B\u5217\u306E\
  \u6700\u5927\u5024\u306E\u6700\u5C0F\u5316"
---

非負の整数列で、右の点から左隣へ1単位ずつ移せる。最終列の最大値の最小値と移送量を求める。

## API

`eez::daily::leftward_transfer_peak(a)`

最小最大値 `peak`、各境界を左に渡る量 `crossings`。 右端の境界から順に出力量を移すと、途中で在庫が不足しない。負値は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・$O(N)$ 空間（出力）。

## 使用例

~~~cpp
#include "daily/algorithm/LeftwardTransferPeak.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=leftward_transfer_peak({3,7,1,6});
    assert(x.peak==5 && x.crossings==std::vector<std::int64_t>({2,0,1}));
}
~~~

## 成立する理由

接頭辞の和は減らせないため、各接頭辞平均の天井が最大値の下限となる。その最大を $H$ とし、右から $H$ を超えた分だけ左へ送る。左端で $H$ を超えて余ることは、ある接頭辞の和が長さ×$H$ を超えることを意味するので起こらない。

**関連問題：** [LC2439](https://leetcode.com/problems/minimize-maximum-of-array/)
