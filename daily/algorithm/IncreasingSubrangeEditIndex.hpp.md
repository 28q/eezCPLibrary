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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingSubrangeEditIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingSubrangeEditIndex.hpp
  bundledCode: "#line 2 \"daily/algorithm/IncreasingSubrangeEditIndex.hpp\"\n    \
    \         // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingSubrangeEditIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingSubrangeEditIndex.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nclass IncreasingSubrangeEditIndex {\n  std::vector<int> a_;\n  std::vector<std::int64_t>\
    \ pref_;\n  std::vector<std::vector<int>> go_;\n  std::vector<std::vector<std::int64_t>>\
    \ sums_;\n\npublic:\n  explicit IncreasingSubrangeEditIndex(const std::vector<int>\
    \ &a) : a_(a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    int\
    \ n = static_cast<int>(a.size()),\n        levels = std::max(1, static_cast<int>(std::bit_width(static_cast<unsigned>(n))));\n\
    \    pref_.assign(n + 1, 0);\n    go_.assign(levels, std::vector<int>(n + 1, n));\n\
    \    sums_.assign(levels, std::vector<std::int64_t>(n + 1));\n    std::vector<int>\
    \ st;\n    for (int i = 0; i < n; ++i) {\n      pref_[i + 1] = pref_[i] + a[i];\n\
    \    }\n    for (int i = n - 1; i >= 0; --i) {\n      while (!st.empty() && a[st.back()]\
    \ <= a[i]) {\n        st.pop_back();\n      }\n      int j = st.empty() ? n :\
    \ st.back();\n      go_[0][i] = j;\n      sums_[0][i] = std::int64_t(a[i]) * (j\
    \ - i);\n      st.push_back(i);\n    }\n    for (int j = 1; j < levels; ++j) {\n\
    \      for (int i = 0; i < n; ++i) {\n        int m = go_[j - 1][i];\n       \
    \ go_[j][i] = go_[j - 1][m];\n        sums_[j][i] = sums_[j - 1][i] + sums_[j\
    \ - 1][m];\n      }\n    }\n  }\n  std::int64_t cost(int l, int r) const {\n \
    \   if (l < 0 || l > r || static_cast<std::size_t>(r) > a_.size()) {\n      throw\
    \ std::out_of_range(\"bad interval\");\n    }\n    if (l == r) {\n      return\
    \ 0;\n    }\n    std::int64_t total = 0;\n    int p = l;\n    for (int j = static_cast<int>(go_.size())\
    \ - 1; j >= 0; --j) {\n      int q = go_[j][p];\n      if (q <= r) {\n       \
    \ total += sums_[j][p];\n        p = q;\n      }\n    }\n    if (p < r) {\n  \
    \    total += std::int64_t(a_[p]) * (r - p);\n    }\n    return total - (pref_[r]\
    \ - pref_[l]);\n  }\n};\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingSubrangeEditIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingSubrangeEditIndex.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nclass IncreasingSubrangeEditIndex {\n  std::vector<int> a_;\n  std::vector<std::int64_t>\
    \ pref_;\n  std::vector<std::vector<int>> go_;\n  std::vector<std::vector<std::int64_t>>\
    \ sums_;\n\npublic:\n  explicit IncreasingSubrangeEditIndex(const std::vector<int>\
    \ &a) : a_(a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    int\
    \ n = static_cast<int>(a.size()),\n        levels = std::max(1, static_cast<int>(std::bit_width(static_cast<unsigned>(n))));\n\
    \    pref_.assign(n + 1, 0);\n    go_.assign(levels, std::vector<int>(n + 1, n));\n\
    \    sums_.assign(levels, std::vector<std::int64_t>(n + 1));\n    std::vector<int>\
    \ st;\n    for (int i = 0; i < n; ++i) {\n      pref_[i + 1] = pref_[i] + a[i];\n\
    \    }\n    for (int i = n - 1; i >= 0; --i) {\n      while (!st.empty() && a[st.back()]\
    \ <= a[i]) {\n        st.pop_back();\n      }\n      int j = st.empty() ? n :\
    \ st.back();\n      go_[0][i] = j;\n      sums_[0][i] = std::int64_t(a[i]) * (j\
    \ - i);\n      st.push_back(i);\n    }\n    for (int j = 1; j < levels; ++j) {\n\
    \      for (int i = 0; i < n; ++i) {\n        int m = go_[j - 1][i];\n       \
    \ go_[j][i] = go_[j - 1][m];\n        sums_[j][i] = sums_[j - 1][i] + sums_[j\
    \ - 1][m];\n      }\n    }\n  }\n  std::int64_t cost(int l, int r) const {\n \
    \   if (l < 0 || l > r || static_cast<std::size_t>(r) > a_.size()) {\n      throw\
    \ std::out_of_range(\"bad interval\");\n    }\n    if (l == r) {\n      return\
    \ 0;\n    }\n    std::int64_t total = 0;\n    int p = l;\n    for (int j = static_cast<int>(go_.size())\
    \ - 1; j >= 0; --j) {\n      int q = go_[j][p];\n      if (q <= r) {\n       \
    \ total += sums_[j][p];\n        p = q;\n      }\n    }\n    if (p < r) {\n  \
    \    total += std::int64_t(a_[p]) * (r - p);\n    }\n    return total - (pref_[r]\
    \ - pref_[l]);\n  }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IncreasingSubrangeEditIndex.hpp
  requiredBy:
  - tests/sequence_transforms/range2_06.cpp
  timestamp: '2026-12-27 02:11:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IncreasingSubrangeEditIndex.hpp
layout: document
title: "\u4EFB\u610F\u306E\u90E8\u5206\u533A\u9593\u3092\u975E\u6E1B\u5C11\u306B\u3059\
  \u308B\u6700\u5C0F\u5358\u4F4D\u52A0\u7B97\u6570\u3092\u7B54\u3048\u308B"
---

固定整数列が与えられる。問い合わせごとに指定区間だけを取り出し、一点を 1 ずつ増やして非減少列にする最少手数を独立に求める。

## API

`eez::daily::IncreasingSubrangeEditIndex(a); cost(l,r)`

前計算後に半開区間 $[l,r)$ の最少手数を返す。 空区間の費用は 0。不正添字は `out_of_range`。入力列は変更しない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 前計算時間・領域 $O(N\log N)$、1 問 $O(\log N)$。

## 使用例

~~~cpp
#include "daily/algorithm/IncreasingSubrangeEditIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    IncreasingSubrangeEditIndex p({7,2,5,8,3}); assert(p.cost(0,5)==12 && p.cost(1,4)==0);
}
~~~

## 成立する理由

最少加算なら各最終値は区間先頭からの接頭辞最大値となる。この値は次に厳密に大きい値が現れるまで一定。単調スタックで次の更新位置を求め、更新点のダブリング表に区間の完成列の総和を併せて記録する。最後に元の区間和を引く。

**関連問題：** [CSES 2416](https://cses.fi/problemset/task/2416/)
