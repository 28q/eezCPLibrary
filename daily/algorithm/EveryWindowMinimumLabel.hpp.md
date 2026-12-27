---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_31.cpp
    title: tests/sequence_transforms/range2_31.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EveryWindowMinimumLabel.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EveryWindowMinimumLabel.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/EveryWindowMinimumLabel.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EveryWindowMinimumLabel.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EveryWindowMinimumLabel.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <map>\n#include <optional>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::optional<int>>\
    \ every_window_minimum_label(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::map<int,\
    \ std::pair<int, int>> info;\n  int n = int(a.size());\n  for (int i = 0; i <\
    \ n; ++i) {\n    auto &[last, gap] = info[a[i]];\n    gap = std::max(gap, i +\
    \ 1 - last);\n    last = i + 1;\n  }\n  std::vector<std::optional<int>> out(n);\n\
    \  auto write = [](auto &z, int x) {\n    if (!z || x < *z) {\n      z = x;\n\
    \    }\n  };\n  for (auto [v, p] : info) {\n    write(out[std::max(p.second, n\
    \ + 1 - p.first) - 1], v);\n  }\n  for (int i = 1; i < n; ++i) {\n    if (out[i\
    \ - 1]) {\n      write(out[i], *out[i - 1]);\n    }\n  }\n  return out;\n}\n}\
    \ // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EveryWindowMinimumLabel.hpp
  requiredBy:
  - tests/sequence_transforms/range2_31.cpp
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EveryWindowMinimumLabel.hpp
layout: document
title: "\u5168\u3066\u306E\u9577\u3055 k \u306E\u7A93\u306B\u73FE\u308C\u308B\u6700\
  \u5C0F\u30E9\u30D9\u30EB\u3092\u9577\u3055\u5225\u306B\u6C42\u3081\u308B"
---

整数列に対して、長さ $k$ の連続区間すべてに現れる値のうち最小のものを、各 $k$ について求める。

## API

`eez::daily::every_window_minimum_label(a)`

長さ順の optional 列。共通値がなければ nullopt。 値は任意の int。添字 $k-1$ が長さ $k$ に対応する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EveryWindowMinimumLabel.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=every_window_minimum_label({3,1,3,2}); assert(!p[0] && p[1]==3 && p[2]==1);
}
~~~

## 成立する理由

ラベルのない連続区間の最長長さが $k$ 未満であることが必要十分。左右の番兵を含む最大出現間隔を求め、使える最短長に登録して小さい候補を長い窓へ伝える。

**関連問題：** [CF1416A](https://codeforces.com/contest/1416/problem/A)
