---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_32.cpp
    title: tests/sequence_transforms/range2_32.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExteriorSeatArrivalMaximum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExteriorSeatArrivalMaximum.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ExteriorSeatArrivalMaximum.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExteriorSeatArrivalMaximum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExteriorSeatArrivalMaximum.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline int exterior_seat_arrival_maximum(int seats, const std::vector<int> &a)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (seats\
    \ < 0) {\n    throw std::invalid_argument(\"negative capacity\");\n  }\n  int\
    \ L = 0, R = 0;\n  std::vector<int> b;\n  for (int x : a) {\n    if (x == -1)\
    \ {\n      ++L;\n    } else if (x == -2) {\n      ++R;\n    } else if (x >= 1\
    \ && x <= seats) {\n      b.push_back(x);\n    } else {\n      throw std::invalid_argument(\"\
    invalid preference\");\n    }\n  }\n  std::sort(b.begin(), b.end());\n  b.erase(std::unique(b.begin(),\
    \ b.end()), b.end());\n  int n = int(b.size()), best = std::min(seats, n + std::max(L,\
    \ R));\n  for (int i = 0; i < n; ++i) {\n    int l = b[i] - 1 - i, r = seats -\
    \ b[i] - (n - i - 1);\n    best = std::max(best, n + std::min(L, l) + std::min(R,\
    \ r));\n  }\n  return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ExteriorSeatArrivalMaximum.hpp
  requiredBy:
  - tests/sequence_transforms/range2_32.cpp
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExteriorSeatArrivalMaximum.hpp
layout: document
title: "\u56FA\u5B9A\u70B9\u6307\u5B9A\u3068\u9078\u629E\u70B9\u306E\u5DE6\u53F3\u7AEF\
  \u62E1\u5F35\u306B\u3088\u308B\u6700\u5927\u9078\u629E\u6570"
---

各要求は固定の整数位置、現在の最左選択位置の一つ左、または最右選択位置の一つ右を指定する。要求順を自由に選べるとき、相異なる位置への最大割当数を求める。

## API

`eez::daily::exterior_seat_arrival_maximum(seats,preferences)`

利用可能な最大席数を返す。 固定席は 1 始まり、-1 は左、-2 は右を希望。無人時の -1 は右端、-2 は左端へ行く。範囲外・占有時は座れない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ExteriorSeatArrivalMaximum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(exterior_seat_arrival_maximum(6,{-1,-1,-2,3,3})==4);
}
~~~

## 成立する理由

初客が可動型なら片方向にしか空席を広げられない。固定席から始めるならその席を軸に左型・右型を独立に詰められる。固定席に着く直前にはその側で固定客を先に入れると、可動客は空いている他の席に回せる。全ての固定軸と片側だけの計画を比較する。

**関連問題：** [CF1824A](https://codeforces.com/contest/1824/problem/A)
