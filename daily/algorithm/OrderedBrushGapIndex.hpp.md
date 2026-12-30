---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_05.cpp
    title: tests/sequence_transforms/range2_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedBrushGapIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedBrushGapIndex.hpp
  bundledCode: "#line 2 \"daily/algorithm/OrderedBrushGapIndex.hpp\"\n           \
    \  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedBrushGapIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedBrushGapIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nclass OrderedBrushGapIndex\
    \ {\n  std::vector<int> prefix_, suffix_;\n\npublic:\n  explicit OrderedBrushGapIndex(const\
    \ std::vector<int> &a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    int\
    \ n = static_cast<int>(a.size());\n    prefix_.assign(n + 1, 0);\n    suffix_.assign(n\
    \ + 1, 0);\n    auto scan = [&](bool back, std::vector<int> &cost) {\n      std::vector<int>\
    \ st;\n      int count = 0;\n      for (int j = 0; j < n; ++j) {\n        int\
    \ i = back ? n - 1 - j : j;\n        while (!st.empty() && st.back() > a[i]) {\n\
    \          st.pop_back();\n        }\n        if (st.empty() || st.back() != a[i])\
    \ {\n          st.push_back(a[i]);\n          ++count;\n        }\n        cost[back\
    \ ? i : i + 1] = count;\n      }\n    };\n    scan(false, prefix_);\n    scan(true,\
    \ suffix_);\n  }\n  int strokes(int l, int r) const {\n    if (l < 0 || l > r\
    \ || static_cast<std::size_t>(r) >= prefix_.size()) {\n      throw std::out_of_range(\"\
    bad gap\");\n    }\n    return l == r ? prefix_.back() : prefix_[l] + suffix_[r];\n\
    \  }\n};\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedBrushGapIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedBrushGapIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nclass OrderedBrushGapIndex\
    \ {\n  std::vector<int> prefix_, suffix_;\n\npublic:\n  explicit OrderedBrushGapIndex(const\
    \ std::vector<int> &a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    int\
    \ n = static_cast<int>(a.size());\n    prefix_.assign(n + 1, 0);\n    suffix_.assign(n\
    \ + 1, 0);\n    auto scan = [&](bool back, std::vector<int> &cost) {\n      std::vector<int>\
    \ st;\n      int count = 0;\n      for (int j = 0; j < n; ++j) {\n        int\
    \ i = back ? n - 1 - j : j;\n        while (!st.empty() && st.back() > a[i]) {\n\
    \          st.pop_back();\n        }\n        if (st.empty() || st.back() != a[i])\
    \ {\n          st.push_back(a[i]);\n          ++count;\n        }\n        cost[back\
    \ ? i : i + 1] = count;\n      }\n    };\n    scan(false, prefix_);\n    scan(true,\
    \ suffix_);\n  }\n  int strokes(int l, int r) const {\n    if (l < 0 || l > r\
    \ || static_cast<std::size_t>(r) >= prefix_.size()) {\n      throw std::out_of_range(\"\
    bad gap\");\n    }\n    return l == r ? prefix_.back() : prefix_[l] + suffix_[r];\n\
    \  }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrderedBrushGapIndex.hpp
  requiredBy:
  - tests/sequence_transforms/range2_05.cpp
  timestamp: '2026-12-27 02:11:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedBrushGapIndex.hpp
layout: document
title: "\u6307\u5B9A\u9664\u5916\u533A\u9593\u3092\u6B8B\u3059\u8272\u756A\u53F7\u306E\
  \u975E\u6E1B\u5C11\u4E0A\u66F8\u304D\u306E\u6700\u5C0F\u64CD\u4F5C\u56DE\u6570"
---

数値が大きいほど濃い色を表す目標列が与えられる。区間を同一値で上書きできるが、既に設定済みの値を下げる上書きは不可。指定区間を未更新として、それ以外を目標値にする最小操作回数を区間ごとに求める。

## API

`eez::daily::OrderedBrushGapIndex(colors); strokes(l,r)`

複数の空白区間候補を独立に問い合わせる索引。 大きい値が濃色。0 始まり。空の空白区間（$l=r$）なら列全体を跨いで塗れる。範囲外は `out_of_range`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築時間・領域 $O(N)$、問い合わせ $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedBrushGapIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    OrderedBrushGapIndex p({1,2,1}); assert(p.strokes(1,2)==2 && p.strokes(1,1)==2);
}
~~~

## 成立する理由

左から筆の色を増加スタックで管理する。目標より濃い筆はこの点を越えられず、取り除く必要がある。そのあと同色筆が残れば再利用でき、無ければ新しい一筆が必要。この選択は下界を達成する。空白が非空なら筆がそこを越えることはできず、左右の独立な最小値を足す。

**関連問題：** [USACO 2021 January Silver No Time to Paint](https://usaco.org/index.php?page=viewproblem2&cpid=1087)
