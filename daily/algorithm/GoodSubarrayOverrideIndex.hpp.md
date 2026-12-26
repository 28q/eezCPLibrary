---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_14.cpp
    title: tests/sequence_transforms/range2_14.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GoodSubarrayOverrideIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GoodSubarrayOverrideIndex.hpp
  bundledCode: "#line 2 \"daily/algorithm/GoodSubarrayOverrideIndex.hpp\"\n      \
    \       // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GoodSubarrayOverrideIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GoodSubarrayOverrideIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nclass GoodSubarrayOverrideIndex\
    \ {\n  using L = std::int64_t;\n  int n_;\n  std::size_t cap_ = 1;\n  std::vector<int>\
    \ v_, pre_, tree_;\n  std::vector<L> acc_, tail_;\n  int first(std::size_t p,\
    \ int l, int r, int after, int z) const {\n    if (r <= after || tree_[p] <= z)\
    \ {\n      return n_;\n    }\n    if (r - l == 1) {\n      return l;\n    }\n\
    \    int m = l + (r - l) / 2;\n    int x = first(2 * p, l, m, after, z);\n   \
    \ return x != n_ ? x : first(2 * p + 1, m, r, after, z);\n  }\n\npublic:\n  explicit\
    \ GoodSubarrayOverrideIndex(const std::vector<int> &a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    n_\
    \ = (int)a.size();\n    v_.resize(n_);\n    pre_.resize(a.size() + 1);\n    acc_.resize(a.size()\
    \ + 1);\n    tail_.resize(a.size() + 1);\n    while (cap_ < a.size()) {\n    \
    \  cap_ *= 2;\n    }\n    tree_.assign(2 * cap_, 0);\n    for (int i = 0; i <\
    \ n_; ++i) {\n      if (a[i] <= 0) {\n        throw std::invalid_argument(\"nonpositive\
    \ entry\");\n      }\n      v_[i] = std::max(0, i + 1 - a[i]);\n      tree_[cap_\
    \ + i] = v_[i];\n      pre_[i + 1] = std::max(pre_[i], v_[i]);\n      acc_[i +\
    \ 1] = acc_[i] + pre_[i + 1];\n    }\n    for (std::size_t i = cap_; i-- > 1;)\
    \ {\n      tree_[i] = std::max(tree_[2 * i], tree_[2 * i + 1]);\n    }\n    std::vector<int>\
    \ st;\n    for (int i = n_; i-- > 0;) {\n      while (!st.empty() && v_[st.back()]\
    \ <= v_[i]) {\n        st.pop_back();\n      }\n      int j = st.empty() ? n_\
    \ : st.back();\n      tail_[i] = L(j - i) * v_[i] + tail_[j];\n      st.push_back(i);\n\
    \    }\n  }\n  L original() const { return L(n_) * (n_ + 1) / 2 - acc_.back();\
    \ }\n  L with_point(int i, int x) const {\n    if (i < 0 || i >= n_) {\n     \
    \ throw std::out_of_range(\"invalid position\");\n    }\n    if (x <= 0) {\n \
    \     throw std::invalid_argument(\"nonpositive replacement\");\n    }\n    int\
    \ z = std::max(pre_[i], i + 1 - x), j = first(1, 0, (int)cap_, i + 1, z);\n  \
    \  return L(n_) * (n_ + 1) / 2 - acc_[i] - L(j - i) * z - tail_[j];\n  }\n};\n\
    } // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GoodSubarrayOverrideIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GoodSubarrayOverrideIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nclass GoodSubarrayOverrideIndex\
    \ {\n  using L = std::int64_t;\n  int n_;\n  std::size_t cap_ = 1;\n  std::vector<int>\
    \ v_, pre_, tree_;\n  std::vector<L> acc_, tail_;\n  int first(std::size_t p,\
    \ int l, int r, int after, int z) const {\n    if (r <= after || tree_[p] <= z)\
    \ {\n      return n_;\n    }\n    if (r - l == 1) {\n      return l;\n    }\n\
    \    int m = l + (r - l) / 2;\n    int x = first(2 * p, l, m, after, z);\n   \
    \ return x != n_ ? x : first(2 * p + 1, m, r, after, z);\n  }\n\npublic:\n  explicit\
    \ GoodSubarrayOverrideIndex(const std::vector<int> &a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    n_\
    \ = (int)a.size();\n    v_.resize(n_);\n    pre_.resize(a.size() + 1);\n    acc_.resize(a.size()\
    \ + 1);\n    tail_.resize(a.size() + 1);\n    while (cap_ < a.size()) {\n    \
    \  cap_ *= 2;\n    }\n    tree_.assign(2 * cap_, 0);\n    for (int i = 0; i <\
    \ n_; ++i) {\n      if (a[i] <= 0) {\n        throw std::invalid_argument(\"nonpositive\
    \ entry\");\n      }\n      v_[i] = std::max(0, i + 1 - a[i]);\n      tree_[cap_\
    \ + i] = v_[i];\n      pre_[i + 1] = std::max(pre_[i], v_[i]);\n      acc_[i +\
    \ 1] = acc_[i] + pre_[i + 1];\n    }\n    for (std::size_t i = cap_; i-- > 1;)\
    \ {\n      tree_[i] = std::max(tree_[2 * i], tree_[2 * i + 1]);\n    }\n    std::vector<int>\
    \ st;\n    for (int i = n_; i-- > 0;) {\n      while (!st.empty() && v_[st.back()]\
    \ <= v_[i]) {\n        st.pop_back();\n      }\n      int j = st.empty() ? n_\
    \ : st.back();\n      tail_[i] = L(j - i) * v_[i] + tail_[j];\n      st.push_back(i);\n\
    \    }\n  }\n  L original() const { return L(n_) * (n_ + 1) / 2 - acc_.back();\
    \ }\n  L with_point(int i, int x) const {\n    if (i < 0 || i >= n_) {\n     \
    \ throw std::out_of_range(\"invalid position\");\n    }\n    if (x <= 0) {\n \
    \     throw std::invalid_argument(\"nonpositive replacement\");\n    }\n    int\
    \ z = std::max(pre_[i], i + 1 - x), j = first(1, 0, (int)cap_, i + 1, z);\n  \
    \  return L(n_) * (n_ + 1) / 2 - acc_[i] - L(j - i) * z - tail_[j];\n  }\n};\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/GoodSubarrayOverrideIndex.hpp
  requiredBy:
  - tests/sequence_transforms/range2_14.cpp
  timestamp: '2026-12-27 03:05:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GoodSubarrayOverrideIndex.hpp
layout: document
title: "\u4EEE\u306E\u4E00\u70B9\u7F6E\u63DB\u5F8C\u306B\u533A\u9593\u5185\u9806\u4F4D\
  \u4EE5\u4E0A\u306E\u5024\u3092\u3082\u3064\u533A\u9593\u6570\u3092\u6C42\u3081\u308B"
---

正整数列の各問い合わせで一点を仮に置換する。各位置の値がその区間での1始まり順位以上になる非空区間の数を返す。問い合わせごとに元の列へ戻る。

## API

`eez::daily::GoodSubarrayOverrideIndex(a); original(); with_point(i,x)`

無変更の個数と、独立な仮置換ごとの個数。 元値・置換値とも正。添字は0始まり。回答は `int64_t`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 前処理 $O(N)$ 時間・空間、一回 $O(\log N)$。

## 使用例

~~~cpp
#include "daily/algorithm/GoodSubarrayOverrideIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    GoodSubarrayOverrideIndex p({1,1,1}); assert(p.original()==3 && p.with_point(1,2)==4);
}
~~~

## 成立する理由

$v_i=\max(0,i+1-a_i)$ とすると、右端 $r$ に対して許される最小の左端は $v_0,\ldots,v_r$ の最大。置換前の接頭最大と新しい一点を超える右側最初の値までは高さ一定。その先の接頭最大の総量は次の大きい要素を用いて各位置から前計算する。

**関連問題：** [CF1736C2](https://codeforces.com/contest/1736/problem/C2)
