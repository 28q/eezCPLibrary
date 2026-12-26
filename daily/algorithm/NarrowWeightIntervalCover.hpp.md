---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/LazySegmentTree.hpp
    title: "\u9045\u5EF6\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u533A\u9593\u4F5C\
      \u7528\u30FB\u533A\u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_22.cpp
    title: tests/sequence_transforms/range2_22.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NarrowWeightIntervalCover.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NarrowWeightIntervalCover.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/NarrowWeightIntervalCover.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NarrowWeightIntervalCover.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NarrowWeightIntervalCover.hpp.html\n\
    #pragma once\n#include \"../data-structure/LazySegmentTree.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct WeightedCoverSegment {\n  int l, r, weight;\n};\nstruct WeightBandCover\
    \ {\n  std::int64_t width = 0;\n  std::vector<int> chosen;\n};\ninline std::optional<WeightBandCover>\n\
    narrow_weight_interval_cover(int d, const std::vector<WeightedCoverSegment> &a)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (d <\
    \ 0) {\n    throw std::invalid_argument(\"negative endpoint\");\n  }\n  const\
    \ int m = (int)a.size();\n  std::vector<int> coords{0, d};\n  for (auto [l, r,\
    \ w] : a) {\n    (void)w;\n    if (l < 0 || r <= l || r > d) {\n      throw std::invalid_argument(\"\
    invalid closed interval\");\n    }\n    coords.push_back(l);\n    coords.push_back(r);\n\
    \  }\n  if (!d) {\n    return WeightBandCover{};\n  }\n  std::sort(coords.begin(),\
    \ coords.end());\n  coords.erase(std::unique(coords.begin(), coords.end()), coords.end());\n\
    \  std::vector<int> id(m), lo(m), hi(m);\n  std::iota(id.begin(), id.end(), 0);\n\
    \  std::sort(id.begin(), id.end(), [&](int i, int j) { return a[i].weight < a[j].weight;\
    \ });\n  for (int i = 0; i < m; ++i) {\n    lo[i] = (int)(std::lower_bound(coords.begin(),\
    \ coords.end(), a[i].l) - coords.begin());\n    hi[i] = (int)(std::lower_bound(coords.begin(),\
    \ coords.end(), a[i].r) - coords.begin());\n  }\n  const int inf = std::numeric_limits<int>::max();\n\
    \  auto cover = make_lazy_segment_tree<int>(\n      std::vector<int>(coords.size()\
    \ - 1, 0), inf, [](int x, int y) { return std::min(x, y); },\n      [](int f,\
    \ int v) { return v == std::numeric_limits<int>::max() ? v : v + f; },\n     \
    \ [](int x, int y) { return x + y; });\n  int left = 0, bl = -1, br = -1;\n  std::int64_t\
    \ best = std::numeric_limits<std::int64_t>::max();\n  for (int r = 0; r < m; ++r)\
    \ {\n    int p = id[r];\n    cover.apply(lo[p], hi[p], 1);\n    while (left <=\
    \ r && cover.all_fold() > 0) {\n      std::int64_t w = static_cast<std::int64_t>(a[p].weight)\
    \ - a[id[left]].weight;\n      if (w < best) {\n        best = w;\n        bl\
    \ = left;\n        br = r + 1;\n      }\n      int q = id[left++];\n      cover.apply(lo[q],\
    \ hi[q], -1);\n    }\n  }\n  if (bl < 0) {\n    return std::nullopt;\n  }\n  return\
    \ WeightBandCover{best, std::vector<int>(id.begin() + bl, id.begin() + br)};\n\
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/algorithm/NarrowWeightIntervalCover.hpp
  requiredBy:
  - tests/sequence_transforms/range2_22.cpp
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NarrowWeightIntervalCover.hpp
layout: document
title: "\u91CD\u307F\u306E\u5E45\u3092\u6700\u5C0F\u5316\u3057\u3066\u7AEF\u304B\u3089\
  \u7AEF\u307E\u3067\u533A\u9593\u3092\u3064\u306A\u3050"
---

閉区間に符号付き重みがある。選んだ区間を乗り継いで整数直線の零から $D$ に行けるようにするとき、最大重みと最小重みの差を最小にする。

## API

`eez::daily::narrow_weight_interval_cover(d,intervals)`

実現する指示番号と最小重み幅。つなげないと nullopt。 各区間は $0\le l<r\le D$。$D=0$ には空の選択を返す。番号は入力順。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(M\log M)$ 時間、$O(M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/NarrowWeightIntervalCover.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=narrow_weight_interval_cover(4,{ {0,2,3},{2,4,5},{1,4,8} }); assert(p && p->width==2);
}
~~~

## 成立する理由

重みを昇順に並べ、許す重み帯を一つの窓にする。両端を動かして端点間の各隙間の被覆数を区間加減算し、全隙間の最小被覆数が正の間は左端を詰められる。

**関連問題：** [CF1555E](https://codeforces.com/contest/1555/problem/E)
