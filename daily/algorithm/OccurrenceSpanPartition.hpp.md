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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OccurrenceSpanPartition.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OccurrenceSpanPartition.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OccurrenceSpanPartition.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OccurrenceSpanPartition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OccurrenceSpanPartition.hpp.html\n\
    #pragma once\n#include \"../data-structure/LazySegmentTree.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <map>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::int64_t\
    \ occurrence_span_partition(const std::vector<int> &a, int k) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  using I = std::int64_t;\n\
    \  const int n = (int)a.size();\n  if (k < 0 || k > n || (!k && n)) {\n    throw\
    \ std::invalid_argument(\"invalid number of blocks\");\n  }\n  if (!n) {\n   \
    \ return 0;\n  }\n  const I inf = std::numeric_limits<I>::max();\n  std::map<int,\
    \ int> last;\n  std::vector<int> prev(n, -1);\n  for (int i = 0; i < n; ++i) {\n\
    \    auto it = last.find(a[i]);\n    if (it != last.end()) {\n      prev[i] =\
    \ it->second;\n    }\n    last[a[i]] = i;\n  }\n  std::vector<I> old(n + 1, inf),\
    \ now(n + 1, inf);\n  old[0] = 0;\n  for (int t = 0; t < k; ++t) {\n    auto st\
    \ = make_lazy_segment_tree<I>(\n        std::vector<I>(old.begin(), old.end()\
    \ - 1), inf, [](I x, I y) { return std::min(x, y); },\n        [](I f, I v) {\
    \ return v == std::numeric_limits<I>::max() ? v : v + f; },\n        [](I x, I\
    \ y) { return x + y; });\n    std::fill(now.begin(), now.end(), inf);\n    for\
    \ (int i = 0; i < n; ++i) {\n      if (prev[i] >= 0) {\n        st.apply(0, prev[i]\
    \ + 1, i - prev[i]);\n      }\n      now[i + 1] = st.fold(0, i + 1);\n    }\n\
    \    old.swap(now);\n  }\n  return old[n];\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/algorithm/OccurrenceSpanPartition.hpp
  requiredBy:
  - tests/sequence_transforms/range2_22.cpp
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OccurrenceSpanPartition.hpp
layout: document
title: "\u540C\u5024\u306E\u6700\u521D\u3068\u6700\u5F8C\u306E\u8DDD\u96E2\u548C\u304C\
  \u6700\u5C0F\u306B\u306A\u308B\u3088\u3046\u306B\u5206\u5272\u3059\u308B"
---

列をちょうど $K$ 個の非空連続区間に切る。各区間・各値で最初と最後の出現位置の差をとり、その総和を最小にする。

## API

`eez::daily::occurrence_span_partition(a,k)`

区間内の出現幅の最小合計。 空入力は $K=0$ のみ。それ以外は $1\le K\le N$。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(KN\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OccurrenceSpanPartition.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(occurrence_span_partition({1,2,1,2},2)==0);
}
~~~

## 成立する理由

右端を一つ延ばすと、直前の同値位置も含む区間だけに両位置の距離が加算される。全ての最後の切れ目候補をまとめて区間加算し、最小値を取ると次段の最適値になる。

**関連問題：** [CF1527E](https://codeforces.com/contest/1527/problem/E)
