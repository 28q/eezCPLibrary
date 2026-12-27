---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_51.cpp
    title: tests/sequence_transforms/range2_51.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PairedRowLexicographicSubsequence.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairedRowLexicographicSubsequence.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PairedRowLexicographicSubsequence.hpp: line 3: #pragma once\
    \ found in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairedRowLexicographicSubsequence.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PairedRowLexicographicSubsequence.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <limits>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct PairedRowLexSelection {\n  std::vector<int> indices, sequence;\n};\ninline\
    \ PairedRowLexSelection paired_row_lexicographic_subsequence(const std::vector<int>\
    \ &a,\n                                                                  const\
    \ std::vector<int> &b) {\n  if (a.size() != b.size() || a.empty()) {\n    throw\
    \ std::invalid_argument(\"require two nonempty aligned rows\");\n  }\n  if (a.size()\
    \ > std::size_t(std::numeric_limits<int>::max() / 2)) {\n    throw std::length_error(\"\
    sequence too long\");\n  }\n  int n = int(a.size()), minimum = *std::min_element(a.begin(),\
    \ a.end()), best = -1;\n  for (int i = 0; i < n; ++i) {\n    if (a[i] == minimum\
    \ && (best < 0 || b[i] < b[best])) {\n      best = i;\n    }\n  }\n  if (b[best]\
    \ <= minimum) {\n    return {{best}, {a[best], b[best]}};\n  }\n  std::vector<int>\
    \ suffix(n);\n  suffix[n - 1] = a.back();\n  for (int i = n - 2; i >= 0; --i)\
    \ {\n    suffix[i] = std::min(a[i], suffix[i + 1]);\n  }\n  int beta = b[std::find(a.begin(),\
    \ a.end(), minimum) - a.begin()];\n  std::vector<int> take, optional;\n  for (int\
    \ i = 0; i < n; ++i) {\n    if (a[i] == suffix[i]) {\n      if (a[i] < beta) {\n\
    \        take.push_back(i);\n      } else if (a[i] == beta) {\n        optional.push_back(i);\n\
    \      }\n    }\n  }\n  auto it = std::find_if(take.begin(), take.end(), [&](int\
    \ j) { return b[j] != beta; });\n  if (it != take.end() && b[*it] > beta) {\n\
    \    take.insert(take.end(), optional.begin(), optional.end());\n  }\n  std::vector<int>\
    \ seq;\n  for (int i : take) {\n    seq.push_back(a[i]);\n  }\n  for (int i :\
    \ take) {\n    seq.push_back(b[i]);\n  }\n  return {std::move(take), std::move(seq)};\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PairedRowLexicographicSubsequence.hpp
  requiredBy:
  - tests/sequence_transforms/range2_51.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PairedRowLexicographicSubsequence.hpp
layout: document
title: "\u540C\u3058\u6DFB\u5B57\u3067\u5207\u308A\u51FA\u3057\u305F\u4E0A\u4E0B\u4E8C\
  \u5217\u3092\u9023\u7D50\u3057\u3066\u8F9E\u66F8\u9806\u6700\u5C0F\u5316\u3059\u308B"
---

同じ長さの整数列 $A,B$ から共通の非空添字列 $I$ を選ぶ。$A[I]$ を並べた後に $B[I]$ を連結した列を辞書順で最小にする。

## API

`eez::daily::paired_row_lexicographic_subsequence(a,b)`

indices は選択添字、sequence は辞書順最小列。 入力は非空・同長。先頭一致の場合は短い列を小さいとする。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/PairedRowLexicographicSubsequence.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=paired_row_lexicographic_subsequence({1,3,2},{4,0,5}); assert(q.sequence==std::vector<int>({1,2,4,5}));
}
~~~

## 成立する理由

最小の上段値 $m$ に対し、対応する下段の最小値が $m$ 以下ならその一組でよい。それ以外では最初の下段値 $b$ が確定する。下段に入るより小さい上段の接尾最小値はすべて取る方がよい。$b$ と等しい上段を取るかは、固定済み下段で最初の $b$ 以外が $b$ より大きいかで決まる。なければ短い方が勝つ。

**関連問題：** [ARC134D](https://atcoder.jp/contests/arc134/tasks/arc134_d)
