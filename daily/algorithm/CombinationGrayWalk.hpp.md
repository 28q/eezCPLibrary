---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_integer_and_sparse_tools.cpp
    title: tests/daily_integer_and_sparse_tools.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CombinationGrayWalk.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CombinationGrayWalk.hpp
  bundledCode: "#line 2 \"daily/algorithm/CombinationGrayWalk.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CombinationGrayWalk.hpp.html\n\
    #include <bit>\n#include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\n\nstruct CombinationGrayStep {\n    std::uint64_t mask;\n    unsigned removed,added;\
    \ // Both equal n on the first combination.\n};\n\n// Consecutive k-subsets differ\
    \ by exactly one removal and one insertion.\n// Return false from visit to stop\
    \ early.\ntemplate<class Visit>\nbool combination_gray_walk(unsigned n,unsigned\
    \ k,Visit visit) {\n    if(n>64||k>n)throw std::invalid_argument(\"combination\
    \ Gray walk dimensions\");\n    using U=std::uint64_t;\n    U previous=0;\n  \
    \  bool first=true;\n    const auto dfs=[&](auto&& self,unsigned left,unsigned\
    \ need,U prefix,bool reverse)->bool {\n        if(!need||need==left){\n      \
    \      const U low=left==64?~U{0}:(U{1}<<left)-1;\n            const U mask=need?prefix|low:prefix;\n\
    \            const bool keep=first ? visit(CombinationGrayStep{mask,n,n}) :\n\
    \                visit(CombinationGrayStep{mask,unsigned(std::countr_zero(previous&~mask)),\n\
    \                                                unsigned(std::countr_zero(mask&~previous))});\n\
    \            previous=mask;first=false;\n            return keep;\n        }\n\
    \        const U top=U{1}<<(left-1);\n        if(reverse)\n            return\
    \ self(self,left-1,need-1,prefix|top,false)&&self(self,left-1,need,prefix,true);\n\
    \        return self(self,left-1,need,prefix,false)&&self(self,left-1,need-1,prefix|top,true);\n\
    \    };\n    return dfs(dfs,n,k,U{0},false);\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CombinationGrayWalk.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CombinationGrayWalk.hpp.html\n\
    #include <bit>\n#include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\n\nstruct CombinationGrayStep {\n    std::uint64_t mask;\n    unsigned removed,added;\
    \ // Both equal n on the first combination.\n};\n\n// Consecutive k-subsets differ\
    \ by exactly one removal and one insertion.\n// Return false from visit to stop\
    \ early.\ntemplate<class Visit>\nbool combination_gray_walk(unsigned n,unsigned\
    \ k,Visit visit) {\n    if(n>64||k>n)throw std::invalid_argument(\"combination\
    \ Gray walk dimensions\");\n    using U=std::uint64_t;\n    U previous=0;\n  \
    \  bool first=true;\n    const auto dfs=[&](auto&& self,unsigned left,unsigned\
    \ need,U prefix,bool reverse)->bool {\n        if(!need||need==left){\n      \
    \      const U low=left==64?~U{0}:(U{1}<<left)-1;\n            const U mask=need?prefix|low:prefix;\n\
    \            const bool keep=first ? visit(CombinationGrayStep{mask,n,n}) :\n\
    \                visit(CombinationGrayStep{mask,unsigned(std::countr_zero(previous&~mask)),\n\
    \                                                unsigned(std::countr_zero(mask&~previous))});\n\
    \            previous=mask;first=false;\n            return keep;\n        }\n\
    \        const U top=U{1}<<(left-1);\n        if(reverse)\n            return\
    \ self(self,left-1,need-1,prefix|top,false)&&self(self,left-1,need,prefix,true);\n\
    \        return self(self,left-1,need,prefix,false)&&self(self,left-1,need-1,prefix|top,true);\n\
    \    };\n    return dfs(dfs,n,k,U{0},false);\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CombinationGrayWalk.hpp
  requiredBy:
  - tests/daily_integer_and_sparse_tools.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CombinationGrayWalk.hpp
layout: document
title: "\u56FA\u5B9A\u500B\u6570\u306E\u7D44\u5408\u305B\u306EGray\u9806\u5217\u6319"
---

$N$ 要素から $K$ 個を選ぶ全組合せを、連続する組合せが1要素の交換で移り合う順に列挙する。

## API

- `combination_gray_walk(n,k,visit)`：$0\le k\le n\le64$。コールバックは `CombinationGrayStep{mask,removed,added}` を受けます。
  `mask` は $0$ 始まりの要素番号に対応する `uint64_t` のビット集合です。
- 最初だけ `removed=added=n` で、有効な要素番号ではありません。以降は直前の組合せから外す要素・入れる要素が得られます。
  $K=0$ と $K=N$ も各 1 通りで、初回のコールバックだけを呼びます。
- コールバックが `false` を返すと直ちに打ち切る。最後の組合せで `false` を返した場合も関数の戻り値は `false`。打ち切ると関数は `false`、すべてのコールバックが続行を返した場合のみ `true` です。

## 計算量

全列挙に $O(\binom NK)$ 時間、追加領域は $O(N)$。途中で止めた場合、呼び出したコールバック数を $T$ とすると時間は $O(N+T)$。いずれもコールバック内の処理時間・保持領域は除きます。各遷移で差分だけを使って集計を更新できます。

~~~cpp
#include "daily/algorithm/CombinationGrayWalk.hpp"
#include <cassert>
int main() {
    int count=0;
    auto ok=eez::daily::combination_gray_walk(4,2,[&](auto step){
        assert(std::popcount(step.mask)==2);
        ++count;
        return true;
    });
    assert(ok && count==6);
}
~~~
