---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_20.cpp
    title: tests/sequence_transforms/range2_20.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ConsecutiveWindowRepairIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConsecutiveWindowRepairIndex.hpp
  bundledCode: "#line 2 \"daily/algorithm/ConsecutiveWindowRepairIndex.hpp\"\n   \
    \          // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConsecutiveWindowRepairIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ConsecutiveWindowRepairIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <set>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nclass ConsecutiveWindowRepairIndex {\n \
    \ using I = std::int64_t;\n  using P = std::pair<int, int>;\n  int n_, k_, w_;\n\
    \  std::vector<int> cost_;\n  std::vector<I> tail_;\n  std::vector<P> rmq_;\n\
    \  P min_at(int l, int r) const {\n    P best{std::numeric_limits<int>::max(),\
    \ 0};\n    for (l += w_, r += w_; l < r; l /= 2, r /= 2) {\n      if (l & 1) {\n\
    \        best = std::min(best, rmq_[l++]);\n      }\n      if (r & 1) {\n    \
    \    best = std::min(best, rmq_[--r]);\n      }\n    }\n    return best;\n  }\n\
    \npublic:\n  ConsecutiveWindowRepairIndex(const std::vector<int> &a, int k) :\
    \ k_(k) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    n_\
    \ = static_cast<int>(a.size());\n    if (k <= 0 || k > n_) {\n      throw std::invalid_argument(\"\
    invalid window length\");\n    }\n    w_ = n_ - k + 1;\n    std::map<I, int> freq;\n\
    \    std::multiset<int> counts;\n    auto edit = [&](int i, int d) {\n      I\
    \ key = static_cast<I>(a[i]) - i;\n      int &f = freq[key];\n      if (f) {\n\
    \        counts.erase(counts.find(f));\n      }\n      f += d;\n      if (f) {\n\
    \        counts.insert(f);\n      } else {\n        freq.erase(key);\n      }\n\
    \    };\n    for (int i = 0; i < n_; ++i) {\n      edit(i, 1);\n      if (i >=\
    \ k) {\n        edit(i - k, -1);\n      }\n      if (i + 1 >= k) {\n        cost_.push_back(k\
    \ - *counts.rbegin());\n      }\n    }\n    rmq_.resize(2 * w_);\n    tail_.resize(w_\
    \ + 1);\n    std::vector<int> st;\n    for (int i = w_ - 1; i >= 0; --i) {\n \
    \     while (!st.empty() && cost_[st.back()] >= cost_[i]) {\n        st.pop_back();\n\
    \      }\n      int j = st.empty() ? w_ : st.back();\n      tail_[i] = static_cast<I>(j\
    \ - i) * cost_[i] + tail_[j];\n      st.push_back(i);\n      rmq_[w_ + i] = {cost_[i],\
    \ i};\n    }\n    for (int i = w_ - 1; i > 0; --i) {\n      rmq_[i] = std::min(rmq_[2\
    \ * i], rmq_[2 * i + 1]);\n    }\n  }\n  int window_cost(int i) const {\n    if\
    \ (i < 0 || i >= w_) {\n      throw std::out_of_range(\"window start\");\n   \
    \ }\n    return cost_[i];\n  }\n  I prefix_repair_total(int l, int r) const {\n\
    \    if (l < 0 || r < l || r > n_) {\n      throw std::out_of_range(\"range\"\
    );\n    }\n    if (r - l < k_) {\n      return 0;\n    }\n    int end = r - k_\
    \ + 1;\n    auto [c, m] = min_at(l, end);\n    return tail_[l] - tail_[m] + static_cast<I>(end\
    \ - m) * c;\n  }\n};\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConsecutiveWindowRepairIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ConsecutiveWindowRepairIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <set>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nclass ConsecutiveWindowRepairIndex {\n \
    \ using I = std::int64_t;\n  using P = std::pair<int, int>;\n  int n_, k_, w_;\n\
    \  std::vector<int> cost_;\n  std::vector<I> tail_;\n  std::vector<P> rmq_;\n\
    \  P min_at(int l, int r) const {\n    P best{std::numeric_limits<int>::max(),\
    \ 0};\n    for (l += w_, r += w_; l < r; l /= 2, r /= 2) {\n      if (l & 1) {\n\
    \        best = std::min(best, rmq_[l++]);\n      }\n      if (r & 1) {\n    \
    \    best = std::min(best, rmq_[--r]);\n      }\n    }\n    return best;\n  }\n\
    \npublic:\n  ConsecutiveWindowRepairIndex(const std::vector<int> &a, int k) :\
    \ k_(k) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    n_\
    \ = static_cast<int>(a.size());\n    if (k <= 0 || k > n_) {\n      throw std::invalid_argument(\"\
    invalid window length\");\n    }\n    w_ = n_ - k + 1;\n    std::map<I, int> freq;\n\
    \    std::multiset<int> counts;\n    auto edit = [&](int i, int d) {\n      I\
    \ key = static_cast<I>(a[i]) - i;\n      int &f = freq[key];\n      if (f) {\n\
    \        counts.erase(counts.find(f));\n      }\n      f += d;\n      if (f) {\n\
    \        counts.insert(f);\n      } else {\n        freq.erase(key);\n      }\n\
    \    };\n    for (int i = 0; i < n_; ++i) {\n      edit(i, 1);\n      if (i >=\
    \ k) {\n        edit(i - k, -1);\n      }\n      if (i + 1 >= k) {\n        cost_.push_back(k\
    \ - *counts.rbegin());\n      }\n    }\n    rmq_.resize(2 * w_);\n    tail_.resize(w_\
    \ + 1);\n    std::vector<int> st;\n    for (int i = w_ - 1; i >= 0; --i) {\n \
    \     while (!st.empty() && cost_[st.back()] >= cost_[i]) {\n        st.pop_back();\n\
    \      }\n      int j = st.empty() ? w_ : st.back();\n      tail_[i] = static_cast<I>(j\
    \ - i) * cost_[i] + tail_[j];\n      st.push_back(i);\n      rmq_[w_ + i] = {cost_[i],\
    \ i};\n    }\n    for (int i = w_ - 1; i > 0; --i) {\n      rmq_[i] = std::min(rmq_[2\
    \ * i], rmq_[2 * i + 1]);\n    }\n  }\n  int window_cost(int i) const {\n    if\
    \ (i < 0 || i >= w_) {\n      throw std::out_of_range(\"window start\");\n   \
    \ }\n    return cost_[i];\n  }\n  I prefix_repair_total(int l, int r) const {\n\
    \    if (l < 0 || r < l || r > n_) {\n      throw std::out_of_range(\"range\"\
    );\n    }\n    if (r - l < k_) {\n      return 0;\n    }\n    int end = r - k_\
    \ + 1;\n    auto [c, m] = min_at(l, end);\n    return tail_[l] - tail_[m] + static_cast<I>(end\
    \ - m) * c;\n  }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ConsecutiveWindowRepairIndex.hpp
  requiredBy:
  - tests/sequence_transforms/range2_20.cpp
  timestamp: '2026-12-27 03:21:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ConsecutiveWindowRepairIndex.hpp
layout: document
title: "\u56FA\u5B9A\u9577\u306E\u9023\u7D9A\u5897\u52A0\u5217\u3092\u4F5C\u308B\u6700\
  \u5C11\u4FEE\u6B63\u8CBB\u3092\u63A5\u982D\u8F9E\u5225\u306B\u96C6\u8A08\u3059\u308B"
---

整数列と窓長 $K$ を固定する。区間の各接頭辞で、どこかの長さ $K$ の窓を公差一にする最少の点置換数を求め、その総和を返す。

## API

`eez::daily::ConsecutiveWindowRepairIndex(a,k); window_cost(start); prefix_repair_total(l,r)`

窓ごとの置換数、または指定した全接頭辞についての合計。 半開区間 $[l,r)$ の長さ $K$ 以上の接頭辞を数える。それ未満は合計零。$1\le K\le N$。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N\log N)$、各窓 $O(1)$、総和 $O(\log N)$、空間 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/ConsecutiveWindowRepairIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    ConsecutiveWindowRepairIndex q({1,2,1,3,4},2); assert(q.window_cost(1)==1 && q.prefix_repair_total(1,5)==2);
}
~~~

## 成立する理由

公差一なら各位置の $A_i-i$ が等しい。頻度最多の値を残すと最適なので、滑る窓で費用を作る。右に次に安い窓まで同じ費用を払うとした総額を右から蓄え、問い合わせ区間の最初の最安窓で残りを打ち切る。

**関連問題：** [CF2009G2](https://codeforces.com/contest/2009/problem/G2)
