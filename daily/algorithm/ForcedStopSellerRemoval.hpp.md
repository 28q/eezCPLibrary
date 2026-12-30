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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ForcedStopSellerRemoval.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForcedStopSellerRemoval.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ForcedStopSellerRemoval.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForcedStopSellerRemoval.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ForcedStopSellerRemoval.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct ForcedStopRemoval {\n  int stops;\n  std::vector<int> sellers;\n};\ninline\
    \ ForcedStopRemoval forced_stop_seller_removal(int end, int step, const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (end\
    \ <= 0 || step <= 0 || a.empty()) {\n    throw std::invalid_argument(\"invalid\
    \ route or no seller\");\n  }\n  int n = (int)a.size(), prev = 1, base = 1;\n\
    \  auto mid = [&](int l, int r) { return (r - l - 1) / step + 1; };\n  for (int\
    \ i = 0; i < n; ++i) {\n    if (a[i] < 1 || a[i] > end || (i && a[i] <= a[i -\
    \ 1])) {\n      throw std::invalid_argument(\"invalid sellers\");\n    }\n   \
    \ if (a[i] != 1) {\n      base += mid(prev, a[i]);\n    }\n    prev = a[i];\n\
    \  }\n  base += (end - prev) / step;\n  ForcedStopRemoval out{base, {}};\n  for\
    \ (int j = 0; j < n; ++j) {\n    int v = base, l = j ? a[j - 1] : 1, x = a[j];\n\
    \    if (x != 1) {\n      int after = j + 1 < n ? mid(x, a[j + 1]) : (end - x)\
    \ / step;\n      int fused = j + 1 < n ? mid(l, a[j + 1]) : (end - l) / step;\n\
    \      v -= mid(l, x) + after;\n      v += fused;\n    }\n    if (v < out.stops)\
    \ {\n      out.stops = v;\n      out.sellers.clear();\n    }\n    if (v == out.stops)\
    \ {\n      out.sellers.push_back(j);\n    }\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ForcedStopSellerRemoval.hpp
  requiredBy:
  - tests/sequence_transforms/range2_32.cpp
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ForcedStopSellerRemoval.hpp
layout: document
title: "\u56FA\u5B9A\u9593\u9694\u3068\u6307\u5B9A\u70B9\u3067\u306E\u8A2A\u554F\u3092\
  \u4E00\u4EF6\u9664\u5916\u3057\u305F\u3068\u304D\u306E\u6700\u5C0F\u8A2A\u554F\u56DE\
  \u6570"
---

位置1から終点へ進み、指定点または直前訪問位置から D 離れた位置で必ず訪問する。指定点をちょうど1個取り除いたときの最小訪問回数を求める。

## API

`eez::daily::forced_stop_seller_removal(end,step,sellers)`

最少回数と、それを達成する全ての削除可能な店の入力添字。 位置は 1 始まり。店は一つ以上、昇順・重複なし。開始点の店を除いても開始時は休む。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(M)$ 時間、出力込み $O(M)$ 空間（$M$ 店）。

## 使用例

~~~cpp
#include "daily/algorithm/ForcedStopSellerRemoval.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=forced_stop_seller_removal(8,3,{3,6}); assert(p.stops==3 && p.sellers.size()==2);
}
~~~

## 成立する理由

隣り合う二つの強制休止点間で何回休むかは距離だけで決まる。店一つの削除では両隣の二つの区間が一つにまとまるだけなので、元の回数にその差を反映する。

**関連問題：** [CF1858B](https://codeforces.com/contest/1858/problem/B)
