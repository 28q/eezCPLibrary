---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_07.cpp
    title: tests/sequence_transforms/range2_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BundleRatioOfferBlocks.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BundleRatioOfferBlocks.hpp
  bundledCode: "#line 2 \"daily/algorithm/BundleRatioOfferBlocks.hpp\"\n         \
    \    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BundleRatioOfferBlocks.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BundleRatioOfferBlocks.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct BundleRatioBlock {\n  int end;\n  std::int64_t\
    \ common;\n};\ninline std::vector<BundleRatioBlock>\nbundle_ratio_offer_blocks(const\
    \ std::vector<std::pair<int, int>> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::vector<BundleRatioBlock>\
    \ out;\n  std::int64_t lcm = 1, g = 0;\n  for (int i = 0; i < static_cast<int>(a.size());\
    \ ++i) {\n    auto [u, v] = a[i];\n    if (u <= 0 || v <= 0) {\n      throw std::invalid_argument(\"\
    positive offers required\");\n    }\n    auto product = std::int64_t(u) * v, ng\
    \ = std::gcd(g, product),\n         factor = v / std::gcd(lcm, std::int64_t(v));\n\
    \    if (lcm > ng / factor || ng % (lcm * factor) != 0) {\n      out.push_back({i,\
    \ lcm});\n      lcm = v;\n      g = product;\n    } else {\n      lcm *= factor;\n\
    \      g = ng;\n    }\n  }\n  if (!a.empty()) {\n    out.push_back({static_cast<int>(a.size()),\
    \ lcm});\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BundleRatioOfferBlocks.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BundleRatioOfferBlocks.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct BundleRatioBlock {\n  int end;\n  std::int64_t\
    \ common;\n};\ninline std::vector<BundleRatioBlock>\nbundle_ratio_offer_blocks(const\
    \ std::vector<std::pair<int, int>> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::vector<BundleRatioBlock>\
    \ out;\n  std::int64_t lcm = 1, g = 0;\n  for (int i = 0; i < static_cast<int>(a.size());\
    \ ++i) {\n    auto [u, v] = a[i];\n    if (u <= 0 || v <= 0) {\n      throw std::invalid_argument(\"\
    positive offers required\");\n    }\n    auto product = std::int64_t(u) * v, ng\
    \ = std::gcd(g, product),\n         factor = v / std::gcd(lcm, std::int64_t(v));\n\
    \    if (lcm > ng / factor || ng % (lcm * factor) != 0) {\n      out.push_back({i,\
    \ lcm});\n      lcm = v;\n      g = product;\n    } else {\n      lcm *= factor;\n\
    \      g = ng;\n    }\n  }\n  if (!a.empty()) {\n    out.push_back({static_cast<int>(a.size()),\
    \ lcm});\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BundleRatioOfferBlocks.hpp
  requiredBy:
  - tests/sequence_transforms/range2_07.cpp
  timestamp: '2026-12-27 02:27:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BundleRatioOfferBlocks.hpp
layout: document
title: "\u5404\u70B9\u306E\u500D\u6570\u30FB\u7D04\u6570\u6761\u4EF6\u306B\u5171\u901A\
  \u89E3\u304C\u3042\u308B\u6700\u5C11\u533A\u9593\u3078\u5206\u3051\u308B"
---

正整数の組 $(a_i,b_i)$ の列を最少個数の連続区間に分ける。各区間では共通の正整数 $x$ を選び、その区間の全ての組に対して $b_i\mid x$ かつ $x\mid a_i b_i$ を満たすこと。

## API

`eez::daily::bundle_ratio_offer_blocks(offers)`

最少区間分割の各右端と、区間ごとの実現可能な共通倍数。 各ペア `(a_i,b_i)` は正の int。0 以下は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $U=\max_i a_i b_i$ として時間 $O(N\log(U+1))$、出力込みの領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/BundleRatioOfferBlocks.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=bundle_ratio_offer_blocks({ {2,3},{3,2},{1,5} }); assert(p.size()==2 && p[0].common==6);
}
~~~

## 成立する理由

共通の値が存在する必要十分条件は、全ての $b_i$ の LCM が全ての $a_i b_i$ の GCD を割ること。伸ばすと LCM は減らず GCD は増えない（整除の意味で単調）ため、初めて失敗する直前で切る貪欲が最少区間数を達成する。LCM は GCD を超えるかを先に除算で判定し、64-bit をはみ出す乗算をしない。

**関連問題：** [CF1798C](https://codeforces.com/problemset/problem/1798/C)
