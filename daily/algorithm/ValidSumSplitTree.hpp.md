---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_03.cpp
    title: tests/sequence_transforms/range2_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ValidSumSplitTree.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ValidSumSplitTree.hpp
  bundledCode: "#line 2 \"daily/algorithm/ValidSumSplitTree.hpp\"\n             //\
    \ https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ValidSumSplitTree.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ValidSumSplitTree.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct SumSplitStep {\n  int left, middle, right;\n\
    };\n// A child may be an arbitrary singleton; larger children must have sum >=\
    \ threshold.\ninline std::optional<std::vector<SumSplitStep>> valid_sum_split_tree(const\
    \ std::vector<int> &a,\n                                                     \
    \                std::int64_t threshold) {\n  if (std::any_of(a.begin(), a.end(),\
    \ [](int x) { return x < 0; })) {\n    throw std::invalid_argument(\"negative\
    \ entry\");\n  }\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many cells\");\n  }\n  const int\
    \ n = static_cast<int>(a.size());\n  std::vector<SumSplitStep> out;\n  if (n <=\
    \ 1) {\n    return out;\n  }\n  if (n == 2) {\n    out.push_back({0, 1, 2});\n\
    \    return out;\n  }\n  int p = 0;\n  while (p + 1 < n && std::int64_t(a[p])\
    \ + a[p + 1] < threshold) {\n    ++p;\n  }\n  if (p + 1 >= n) {\n    return std::nullopt;\n\
    \  }\n  for (int i = 0; i < p; ++i) {\n    out.push_back({i, i + 1, n});\n  }\n\
    \  for (int r = n; r > p + 2; --r) {\n    out.push_back({p, r - 1, r});\n  }\n\
    \  out.push_back({p, p + 1, p + 2});\n  return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ValidSumSplitTree.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ValidSumSplitTree.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct SumSplitStep {\n  int left, middle, right;\n\
    };\n// A child may be an arbitrary singleton; larger children must have sum >=\
    \ threshold.\ninline std::optional<std::vector<SumSplitStep>> valid_sum_split_tree(const\
    \ std::vector<int> &a,\n                                                     \
    \                std::int64_t threshold) {\n  if (std::any_of(a.begin(), a.end(),\
    \ [](int x) { return x < 0; })) {\n    throw std::invalid_argument(\"negative\
    \ entry\");\n  }\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many cells\");\n  }\n  const int\
    \ n = static_cast<int>(a.size());\n  std::vector<SumSplitStep> out;\n  if (n <=\
    \ 1) {\n    return out;\n  }\n  if (n == 2) {\n    out.push_back({0, 1, 2});\n\
    \    return out;\n  }\n  int p = 0;\n  while (p + 1 < n && std::int64_t(a[p])\
    \ + a[p + 1] < threshold) {\n    ++p;\n  }\n  if (p + 1 >= n) {\n    return std::nullopt;\n\
    \  }\n  for (int i = 0; i < p; ++i) {\n    out.push_back({i, i + 1, n});\n  }\n\
    \  for (int r = n; r > p + 2; --r) {\n    out.push_back({p, r - 1, r});\n  }\n\
    \  out.push_back({p, p + 1, p + 2});\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ValidSumSplitTree.hpp
  requiredBy:
  - tests/sequence_transforms/range2_03.cpp
  timestamp: '2026-12-27 02:00:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ValidSumSplitTree.hpp
layout: document
title: "\u4E21\u5074\u306E\u548C\u306E\u4E0B\u9650\u3092\u5B88\u3063\u3066\u5168\u5217\
  \u3092\u5358\u70B9\u3078\u5206\u5272\u3059\u308B"
---

非負の列を二つの非空区間に分割する操作を繰り返す。各操作の子は一点か、総和が $M$ 以上でなければならない。全列を一点ずつにできるか求める。

## API

`eez::daily::valid_sum_split_tree(a,threshold)`

可能なら分割順 `left,middle,right`（半開）、不可能なら `nullopt`。 空列と一点は空の手順。長さ2はすぐに分割可。負の要素は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・出力を除き $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ValidSumSplitTree.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=valid_sum_split_tree({2,2,1},4);
    assert(x && x->size()==2 && !valid_sum_split_tree({2,1,2},4));
}
~~~

## 成立する理由

長さ3以上なら分割木の最深の内部節点は長さ2で、根以外にあるためその和は閾値以上。逆にそのような隣接対があれば、対を含む側を残して端から一点ずつ剥がせる。値が非負なので対を含む区間の和は下限を割らない。

**関連問題：** [LC2811](https://leetcode.com/problems/check-if-it-is-possible-to-split-array/)
