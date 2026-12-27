---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_40.cpp
    title: tests/sequence_transforms/range2_40.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EditableHistogramStrokeCost.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EditableHistogramStrokeCost.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/EditableHistogramStrokeCost.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EditableHistogramStrokeCost.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EditableHistogramStrokeCost.hpp.html\n\
    #pragma once\n#include \"../data-structure/SegmentTree.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::int64_t editable_histogram_stroke_cost(const\
    \ std::vector<int> &h, int k) {\n  using I = std::int64_t;\n  const I inf = std::numeric_limits<I>::max()\
    \ / 2;\n  if (h.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {\n\
    \    throw std::length_error(\"too many bars\");\n  }\n  int n = int(h.size());\n\
    \  if (k < 0 || k > n) {\n    throw std::invalid_argument(\"invalid edit budget\"\
    );\n  }\n  for (int x : h) {\n    if (x < 0) {\n      throw std::invalid_argument(\"\
    negative bar\");\n    }\n  }\n  if (n == k) {\n    return 0;\n  }\n  std::vector<int>\
    \ xs = h;\n  std::sort(xs.begin(), xs.end());\n  xs.erase(std::unique(xs.begin(),\
    \ xs.end()), xs.end());\n  std::vector<int> idx;\n  for (int x : h) {\n    idx.push_back(int(std::lower_bound(xs.begin(),\
    \ xs.end(), x) - xs.begin()));\n  }\n  std::vector<I> v(h.begin(), h.end());\n\
    \  auto mn = [](I x, I y) { return std::min(x, y); };\n  for (int keep = 2; keep\
    \ <= n - k; ++keep) {\n    SegmentTree<I, decltype(mn)> lo(xs.size(), inf, mn),\
    \ hi(xs.size(), inf, mn);\n    std::vector<I> w(n, inf);\n    for (int j = 0;\
    \ j < n; ++j) {\n      int r = idx[j];\n      w[j] = std::min(lo.fold(0, r + 1)\
    \ + h[j], hi.fold(r, xs.size()));\n      if (v[j] < inf) {\n        lo.set(r,\
    \ std::min(lo.get(r), v[j] - h[j]));\n        hi.set(r, std::min(hi.get(r), v[j]));\n\
    \      }\n    }\n    v.swap(w);\n  }\n  return *std::min_element(v.begin(), v.end());\n\
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/algorithm/EditableHistogramStrokeCost.hpp
  requiredBy:
  - tests/sequence_transforms/range2_40.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EditableHistogramStrokeCost.hpp
layout: document
title: "\u9AD8\u3055\u5909\u66F4\u3092 K \u5217\u307E\u3067\u8A31\u3057\u3066\u30D2\
  \u30B9\u30C8\u30B0\u30E9\u30E0\u306E\u6A2A\u5857\u308A\u56DE\u6570\u3092\u6700\u5C0F\
  \u5316\u3059\u308B"
---

非負整数の高さ列が与えられる。高々 $K$ 本を任意の非負高さに変更した後、完成図形内の同じ行の連続マスを一回ずつ塗るときの最少回数を求める。

## API

`eez::daily::editable_histogram_stroke_cost(heights,k)`

変更後の高さ列を列挙せず、必要な横ストローク数を返す。 $0\le K\le N$、各高さは非負 int。ゼロ高を許し、全列変更可能なら 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $S=N-K$ として $O(N\log N+NS\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EditableHistogramStrokeCost.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(editable_histogram_stroke_cost({3,1,4},1)==3);
}
~~~

## 成立する理由

変更しない二つの高さの間で必要な上昇量は高さの正の差以上で、間を片端の高さにそろえれば等号となる。非変更列をちょうど $N-K$ 本選ぶ DP で、直前が高い場合と低い場合の最小値を高さの範囲ごとに取得する。

**関連問題：** [ABC145F](https://atcoder.jp/contests/abc145/tasks/abc145_f)
