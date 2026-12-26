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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeSubsequenceBlockCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonochromeSubsequenceBlockCount.hpp
  bundledCode: "#line 2 \"daily/algorithm/MonochromeSubsequenceBlockCount.hpp\"\n\
    \             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonochromeSubsequenceBlockCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeSubsequenceBlockCount.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct MonochromeBlocksCount {\n  int length, ways;\n};\ninline MonochromeBlocksCount\
    \ monochrome_subsequence_blocks(const std::vector<int> &a, int k,\n          \
    \                                                 int mod) {\n  if (a.size() >\
    \ static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (k <= 0 || mod <= 0) {\n\
    \    throw std::invalid_argument(\"nonpositive block length or modulus\");\n \
    \ }\n  using S = MonochromeBlocksCount;\n  S done{0, 1 % mod};\n  if (k > (int)a.size())\
    \ {\n    return done;\n  }\n  if (k == 1) {\n    return {(int)a.size(), 1 % mod};\n\
    \  }\n  std::map<int, std::vector<S>> part;\n  auto put = [&](S &x, S y) {\n \
    \   if (y.length < 0) {\n      return;\n    }\n    if (y.length > x.length) {\n\
    \      x = y;\n    } else if (y.length == x.length) {\n      x.ways = (int)((std::int64_t(x.ways)\
    \ + y.ways) % mod);\n    }\n  };\n  for (int c : a) {\n    auto &tab = part[c];\n\
    \    S start = done;\n    int old = (int)tab.size();\n    if (old == k - 1) {\n\
    \      auto closed = tab.back();\n      if (closed.length >= 0) {\n        ++closed.length;\n\
    \        put(done, closed);\n      }\n    } else {\n      tab.push_back({-1, 0});\n\
    \    }\n    for (int j = (int)tab.size() - 1; j >= 1; --j) {\n      auto prev\
    \ = tab[j - 1];\n      if (prev.length >= 0) {\n        ++prev.length;\n     \
    \   put(tab[j], prev);\n      }\n    }\n    ++start.length;\n    put(tab[0], start);\n\
    \  }\n  return done;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonochromeSubsequenceBlockCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeSubsequenceBlockCount.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct MonochromeBlocksCount {\n  int length, ways;\n};\ninline MonochromeBlocksCount\
    \ monochrome_subsequence_blocks(const std::vector<int> &a, int k,\n          \
    \                                                 int mod) {\n  if (a.size() >\
    \ static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (k <= 0 || mod <= 0) {\n\
    \    throw std::invalid_argument(\"nonpositive block length or modulus\");\n \
    \ }\n  using S = MonochromeBlocksCount;\n  S done{0, 1 % mod};\n  if (k > (int)a.size())\
    \ {\n    return done;\n  }\n  if (k == 1) {\n    return {(int)a.size(), 1 % mod};\n\
    \  }\n  std::map<int, std::vector<S>> part;\n  auto put = [&](S &x, S y) {\n \
    \   if (y.length < 0) {\n      return;\n    }\n    if (y.length > x.length) {\n\
    \      x = y;\n    } else if (y.length == x.length) {\n      x.ways = (int)((std::int64_t(x.ways)\
    \ + y.ways) % mod);\n    }\n  };\n  for (int c : a) {\n    auto &tab = part[c];\n\
    \    S start = done;\n    int old = (int)tab.size();\n    if (old == k - 1) {\n\
    \      auto closed = tab.back();\n      if (closed.length >= 0) {\n        ++closed.length;\n\
    \        put(done, closed);\n      }\n    } else {\n      tab.push_back({-1, 0});\n\
    \    }\n    for (int j = (int)tab.size() - 1; j >= 1; --j) {\n      auto prev\
    \ = tab[j - 1];\n      if (prev.length >= 0) {\n        ++prev.length;\n     \
    \   put(tab[j], prev);\n      }\n    }\n    ++start.length;\n    put(tab[0], start);\n\
    \  }\n  return done;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MonochromeSubsequenceBlockCount.hpp
  requiredBy:
  - tests/sequence_transforms/range2_14.cpp
  timestamp: '2026-12-27 03:05:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MonochromeSubsequenceBlockCount.hpp
layout: document
title: "\u540C\u8272\u306E\u56FA\u5B9A\u9577\u30D6\u30ED\u30C3\u30AF\u3092\u4E26\u3079\
  \u305F\u6700\u9577\u90E8\u5206\u5217\u3092\u6570\u3048\u308B"
---

色列から部分列を選び、選んだ列を長さ $K$ の同色ブロックに分解する。選べる最大長と、その長さを達成する添字列の個数を求める。

## API

`eez::daily::monochrome_subsequence_blocks(a,k,mod)`

最長長と指定法での通り数。何も選べなければ空列が一通り。 色は任意の `int`。歩数 $K$ と法は正、合成数法でもよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N(K+\log N))$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MonochromeSubsequenceBlockCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=monochrome_subsequence_blocks({1,2,1,1},2,1000); assert(p.length==2 && p.ways==3);
}
~~~

## 成立する理由

完成した列と、色・未完成ブロック長ごとの最適な列を保持する。新しい点は飛ばすか、同色の未完成列へ足すか、完成列から新ブロックを始めるかのどれか。異なる遷移は選ぶ添字が違うため、同じ長さでは数を加えてよい。

**関連問題：** [CF1811G2](https://codeforces.com/contest/1811/problem/G2)
