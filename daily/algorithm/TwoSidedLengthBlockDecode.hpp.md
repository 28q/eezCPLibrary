---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_21.cpp
    title: tests/sequence_transforms/range2_21.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoSidedLengthBlockDecode.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoSidedLengthBlockDecode.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TwoSidedLengthBlockDecode.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoSidedLengthBlockDecode.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoSidedLengthBlockDecode.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct TwoSidedLengthBlock {\n  int l, r, header;\n};\ninline\
    \ std::optional<std::vector<TwoSidedLengthBlock>>\ntwo_sided_length_block_decode(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ (int)a.size();\n  std::vector<int> from(n + 1, -1), head(n + 1, -1);\n  from[0]\
    \ = 0;\n  for (int i = 0; i < n; ++i) {\n    if (a[i] <= 0) {\n      continue;\n\
    \    }\n    if (from[i] >= 0 && a[i] < n - i) {\n      int r = i + a[i] + 1;\n\
    \      from[r] = i;\n      head[r] = i;\n    }\n    if (a[i] <= i && from[i -\
    \ a[i]] >= 0) {\n      from[i + 1] = i - a[i];\n      head[i + 1] = i;\n    }\n\
    \  }\n  if (from[n] < 0) {\n    return std::nullopt;\n  }\n  std::vector<TwoSidedLengthBlock>\
    \ out;\n  for (int r = n; r; r = from[r]) {\n    out.push_back({from[r], r, head[r]});\n\
    \  }\n  std::reverse(out.begin(), out.end());\n  return out;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoSidedLengthBlockDecode.hpp
  requiredBy:
  - tests/sequence_transforms/range2_21.cpp
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoSidedLengthBlockDecode.hpp
layout: document
title: "\u533A\u9593\u9577\u3068\u7B49\u3057\u3044\u5024\u3092\u5DE6\u53F3\u7AEF\u306E\
  \u3069\u3061\u3089\u304B\u306B\u6301\u3064\u30D6\u30ED\u30C3\u30AF\u5206\u5272\u5224\
  \u5B9A"
---

連続した非空のデータの左端または右端に、そのデータ数と等しい正の長さ印が一つ付く。受信列全体をそのようなブロックに分けられるか判定する。

## API

`eez::daily::two_sided_length_block_decode(a)`

成功なら各ブロック全体 [l,r) と長さ印の添字。失敗なら nullopt。 データは任意の int。データ削除や並べ替えはしない。空入力は空の分割。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/TwoSidedLengthBlockDecode.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=two_sided_length_block_decode({2,8,9,7,1}); assert(p && p->size()==2);
}
~~~

## 成立する理由

確定し得る各ブロックの長さと境界は長さ印から一意。左印なら確定済み始点から終点へ、右印なら印が終点の候補として対応する始点の到達性を読む。到達した終点ごとに一つの親を持てばよい。

**関連問題：** [CF1741E](https://codeforces.com/contest/1741/problem/E)
