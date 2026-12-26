---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_02.cpp
    title: tests/sequence_transforms/range2_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FixedWindowAddSubrangeIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedWindowAddSubrangeIndex.hpp
  bundledCode: "#line 2 \"daily/algorithm/FixedWindowAddSubrangeIndex.hpp\"\n    \
    \         // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedWindowAddSubrangeIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FixedWindowAddSubrangeIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n// p and q\
    \ are fixed; a query may only add to width-k windows contained in [l,r).\nclass\
    \ FixedWindowAddSubrangeIndex {\n  int n_, k_;\n  std::vector<std::int64_t> total_;\n\
    \npublic:\n  FixedWindowAddSubrangeIndex(const std::vector<int> &p, const std::vector<int>\
    \ &q, int k)\n      : n_(0), k_(k) {\n    if (p.size() != q.size() || k <= 0)\
    \ {\n      throw std::invalid_argument(\"invalid window input\");\n    }\n   \
    \ if (p.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n      throw std::length_error(\"too many values\");\n    }\n    n_ = static_cast<int>(p.size());\n\
    \    total_.resize(p.size());\n    for (int i = 0; i < n_; ++i) {\n      total_[i]\
    \ = std::int64_t(q[i]) - p[i] + (i >= k ? total_[i - k] : 0);\n    }\n  }\n  bool\
    \ reachable(int l, int r) const {\n    if (l < 0 || r < l || r > n_) {\n     \
    \ throw std::out_of_range(\"bad subrange\");\n    }\n    if (l == r) {\n     \
    \ return true;\n    }\n    // Sum each residue inside [l,r); missing residues\
    \ have sum zero.\n    std::int64_t ref = 0;\n    for (int j = 0; j < std::min(k_,\
    \ r - l); ++j) {\n      int first = l + j;\n      int last = first + (r - 1 -\
    \ first) / k_ * k_;\n      auto sum = total_[last] - (first >= k_ ? total_[first\
    \ - k_] : 0);\n      if (j == 0) {\n        ref = sum;\n      } else if (sum !=\
    \ ref) {\n        return false;\n      }\n    }\n    return r - l >= k_ || ref\
    \ == 0;\n  }\n};\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedWindowAddSubrangeIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FixedWindowAddSubrangeIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n// p and q\
    \ are fixed; a query may only add to width-k windows contained in [l,r).\nclass\
    \ FixedWindowAddSubrangeIndex {\n  int n_, k_;\n  std::vector<std::int64_t> total_;\n\
    \npublic:\n  FixedWindowAddSubrangeIndex(const std::vector<int> &p, const std::vector<int>\
    \ &q, int k)\n      : n_(0), k_(k) {\n    if (p.size() != q.size() || k <= 0)\
    \ {\n      throw std::invalid_argument(\"invalid window input\");\n    }\n   \
    \ if (p.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n      throw std::length_error(\"too many values\");\n    }\n    n_ = static_cast<int>(p.size());\n\
    \    total_.resize(p.size());\n    for (int i = 0; i < n_; ++i) {\n      total_[i]\
    \ = std::int64_t(q[i]) - p[i] + (i >= k ? total_[i - k] : 0);\n    }\n  }\n  bool\
    \ reachable(int l, int r) const {\n    if (l < 0 || r < l || r > n_) {\n     \
    \ throw std::out_of_range(\"bad subrange\");\n    }\n    if (l == r) {\n     \
    \ return true;\n    }\n    // Sum each residue inside [l,r); missing residues\
    \ have sum zero.\n    std::int64_t ref = 0;\n    for (int j = 0; j < std::min(k_,\
    \ r - l); ++j) {\n      int first = l + j;\n      int last = first + (r - 1 -\
    \ first) / k_ * k_;\n      auto sum = total_[last] - (first >= k_ ? total_[first\
    \ - k_] : 0);\n      if (j == 0) {\n        ref = sum;\n      } else if (sum !=\
    \ ref) {\n        return false;\n      }\n    }\n    return r - l >= k_ || ref\
    \ == 0;\n  }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FixedWindowAddSubrangeIndex.hpp
  requiredBy:
  - tests/sequence_transforms/range2_02.cpp
  timestamp: '2026-12-27 02:00:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FixedWindowAddSubrangeIndex.hpp
layout: document
title: "\u6307\u5B9A\u533A\u9593\u306E\u5185\u5074\u3060\u3051\u3067\u56FA\u5B9A\u5E45\
  \u52A0\u7B97\u3057\u3066\u76EE\u6A19\u306B\u5408\u308F\u305B\u308B"
---

二列 $P,Q$ と窓幅 $K$ を固定する。問い合わせ区間に含まれる長さ $K$ の窓だけに任意の整数を加えて区間内を一致させられるか求める。

## API

`eez::daily::FixedWindowAddSubrangeIndex(p,q,k).reachable(l,r)`

静的な列に対する半開区間 `[l,r)` の到達可否。 $K>0$。添字不正は `out_of_range`。窓が入らない短い区間では同一列の場合だけ成功。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 前処理 $O(N)$ 時間・空間、判定 $O(\min(K,r-l))$ 時間・追加 $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/FixedWindowAddSubrangeIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    FixedWindowAddSubrangeIndex ix({0,0,0},{1,2,1},2);
    assert(ix.reachable(0,3) && !ix.reachable(0,2));
}
~~~

## 成立する理由

幅 $K$ の窓には各剰余類が1回ずつ現れるため、差の剰余類別総和は全部等しい必要がある。逆に、左から窓を足して各点を処理すると最後の $K-1$ 点だけが残る。剰余類別総和の等しさは保たれ、残りのない剰余があるため残差はすべて0。短い区間では欠けた剰余の和0も考慮する。

**関連問題：** [ABC288 D](https://atcoder.jp/contests/abc288/tasks/abc288_d)
