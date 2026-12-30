---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_06.cpp
    title: tests/sequence_transforms/range2_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StrictShelfHarvest.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictShelfHarvest.hpp
  bundledCode: "#line 2 \"daily/algorithm/StrictShelfHarvest.hpp\"\n             //\
    \ https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictShelfHarvest.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StrictShelfHarvest.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct StrictShelfPlan\
    \ {\n  std::int64_t total;\n  int first;\n  std::vector<int> taken;\n};\ninline\
    \ StrictShelfPlan strict_shelf_harvest(const std::vector<int> &a) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  int n = static_cast<int>(a.size());\n\
    \  std::vector<int> st;\n  std::vector<std::int64_t> d(n);\n  int end = -1;\n\
    \  std::int64_t best = 0;\n  for (int i = 0; i < n; ++i) {\n    if (a[i] < 0)\
    \ {\n      throw std::invalid_argument(\"negative shelf\");\n    }\n    auto g\
    \ = std::int64_t(a[i]) - i;\n    while (!st.empty() && std::int64_t(a[st.back()])\
    \ - st.back() >= g) {\n      st.pop_back();\n    }\n    int j = st.empty() ? -1\
    \ : st.back(), len = std::min(a[i], i - j);\n    d[i] = (j >= 0 ? d[j] : 0) +\
    \ std::int64_t(len) * (2LL * a[i] - len + 1) / 2;\n    if (d[i] > best) {\n  \
    \    best = d[i];\n      end = i;\n    }\n    st.push_back(i);\n  }\n  std::vector<int>\
    \ out;\n  std::int64_t lim = std::numeric_limits<std::int64_t>::max();\n  for\
    \ (int i = end; i >= 0; --i) {\n    lim = std::min<std::int64_t>(a[i], lim - 1);\n\
    \    if (lim <= 0) {\n      break;\n    }\n    out.push_back(static_cast<int>(lim));\n\
    \  }\n  int l = end + 1 - static_cast<int>(out.size());\n  std::reverse(out.begin(),\
    \ out.end());\n  return {best, l, out};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictShelfHarvest.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StrictShelfHarvest.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct StrictShelfPlan\
    \ {\n  std::int64_t total;\n  int first;\n  std::vector<int> taken;\n};\ninline\
    \ StrictShelfPlan strict_shelf_harvest(const std::vector<int> &a) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  int n = static_cast<int>(a.size());\n\
    \  std::vector<int> st;\n  std::vector<std::int64_t> d(n);\n  int end = -1;\n\
    \  std::int64_t best = 0;\n  for (int i = 0; i < n; ++i) {\n    if (a[i] < 0)\
    \ {\n      throw std::invalid_argument(\"negative shelf\");\n    }\n    auto g\
    \ = std::int64_t(a[i]) - i;\n    while (!st.empty() && std::int64_t(a[st.back()])\
    \ - st.back() >= g) {\n      st.pop_back();\n    }\n    int j = st.empty() ? -1\
    \ : st.back(), len = std::min(a[i], i - j);\n    d[i] = (j >= 0 ? d[j] : 0) +\
    \ std::int64_t(len) * (2LL * a[i] - len + 1) / 2;\n    if (d[i] > best) {\n  \
    \    best = d[i];\n      end = i;\n    }\n    st.push_back(i);\n  }\n  std::vector<int>\
    \ out;\n  std::int64_t lim = std::numeric_limits<std::int64_t>::max();\n  for\
    \ (int i = end; i >= 0; --i) {\n    lim = std::min<std::int64_t>(a[i], lim - 1);\n\
    \    if (lim <= 0) {\n      break;\n    }\n    out.push_back(static_cast<int>(lim));\n\
    \  }\n  int l = end + 1 - static_cast<int>(out.size());\n  std::reverse(out.begin(),\
    \ out.end());\n  return {best, l, out};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/StrictShelfHarvest.hpp
  requiredBy:
  - tests/sequence_transforms/range2_06.cpp
  timestamp: '2026-12-27 02:11:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StrictShelfHarvest.hpp
layout: document
title: "\u5404\u9805\u306E\u4E0A\u9650\u5185\u3067\u72ED\u7FA9\u5897\u52A0\u3059\u308B\
  \u9023\u7D9A\u533A\u9593\u306E\u6B63\u6574\u6570\u5217\u306E\u6700\u5927\u7DCF\u548C"
---

非負整数の上限列 A が与えられる。連続区間 [l,r) と、各 i で 1≤B[i]≤A[i]、B[i]<B[i+1] を満たす整数列 B を選び、その総和を最大化する。

## API

`eez::daily::strict_shelf_harvest(a)`

最大冊数と各採用棚から取る冊数。区間左端は 0 始まり。 負の棚在庫は `invalid_argument`。全て 0 なら空区間。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/StrictShelfHarvest.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=strict_shelf_harvest({8,5,2,7,9}); assert(p.total==19);
}
~~~

## 成立する理由

右端 $i$ の最大値を在庫 $a_i$ に固定できる。左へ一つ戻るごとに最大許容値は 1 減り、在庫による新たな制約が効くのは $a_j-j<a_i-i$ を満たす直近の左位置 $j$。これを単調スタックで求め、間の等差列の和と $j$ 終端の最適値を合成する。直前の在庫が 0 の場合はその位置の寄与が無い。

**関連問題：** [LC2355](https://leetcode.com/problems/maximum-number-of-books-you-can-take/)
