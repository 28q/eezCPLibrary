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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExactStackTopChanges.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactStackTopChanges.hpp
  bundledCode: "#line 2 \"daily/algorithm/ExactStackTopChanges.hpp\"\n           \
    \  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactStackTopChanges.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExactStackTopChanges.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<int> exact_stack_top_changes(const std::vector<int>\
    \ &a, std::uint64_t k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.empty())\
    \ {\n    return std::nullopt;\n  }\n  if (k == 0) {\n    return a[0];\n  }\n \
    \ if (a.size() == 1) {\n    return k % 2 ? std::nullopt : std::optional<int>(a[0]);\n\
    \  }\n  std::size_t cnt = static_cast<std::size_t>(std::min<std::uint64_t>(a.size(),\
    \ k - 1));\n  std::optional<int> best;\n  if (cnt) {\n    best = *std::max_element(a.begin(),\
    \ a.begin() + cnt);\n  }\n  if (k < a.size() && (!best || *best < a[static_cast<std::size_t>(k)]))\
    \ {\n    best = a[static_cast<std::size_t>(k)];\n  }\n  return best;\n}\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactStackTopChanges.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExactStackTopChanges.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<int> exact_stack_top_changes(const std::vector<int>\
    \ &a, std::uint64_t k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.empty())\
    \ {\n    return std::nullopt;\n  }\n  if (k == 0) {\n    return a[0];\n  }\n \
    \ if (a.size() == 1) {\n    return k % 2 ? std::nullopt : std::optional<int>(a[0]);\n\
    \  }\n  std::size_t cnt = static_cast<std::size_t>(std::min<std::uint64_t>(a.size(),\
    \ k - 1));\n  std::optional<int> best;\n  if (cnt) {\n    best = *std::max_element(a.begin(),\
    \ a.begin() + cnt);\n  }\n  if (k < a.size() && (!best || *best < a[static_cast<std::size_t>(k)]))\
    \ {\n    best = a[static_cast<std::size_t>(k)];\n  }\n  return best;\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ExactStackTopChanges.hpp
  requiredBy:
  - tests/sequence_transforms/range2_06.cpp
  timestamp: '2026-12-27 02:11:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExactStackTopChanges.hpp
layout: document
title: "\u53D6\u308A\u51FA\u3057\u3068\u623B\u3057\u3092\u3061\u3087\u3046\u3069 K\
  \ \u56DE\u884C\u3063\u305F\u5F8C\u306E\u6700\u5927\u306E\u5148\u982D\u5024\u3092\
  \u6C42\u3081\u308B"
---

一手でスタックの先頭を取り出すか、以前取り出してまだ戻していない一要素を先頭に戻す。ちょうど $K$ 手後に先頭に置ける最大値を求める。

## API

`eez::daily::exact_stack_top_changes(a, k)`

最大値。合法手が尽きるか先頭が空になるしかないときは `nullopt`。 初期列は先頭から順。値は負でもよい。$K$ は `uint64_t`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(\min(N,K)+1)$、補助領域 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/ExactStackTopChanges.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=exact_stack_top_changes({5,2,2,4,0,6},4); assert(v && *v==5);
}
~~~

## 成立する理由

最終手までに戻した要素を先頭に置くには、元の添字は $K-2$ 以下でなければならない。全手を取り出しに使えば添字 $K$ も候補である。前者のどの候補も $K\le N$ なら最初に $K-1$ 個取り出して最後に戻せる。$K>N$ なら全てを取り出してから戻す順を選び、余分な偶数手は取り出し・復元で消費する。奇数手余る場合も、二要素以上なら先に別要素を戻してから目標を戻せる（以後は偶数手）。一要素だけの場合は偶奇が強制される。

**関連問題：** [LC2202](https://leetcode.com/problems/maximize-the-topmost-element-after-k-moves/)
