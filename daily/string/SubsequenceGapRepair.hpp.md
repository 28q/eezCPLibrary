---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/fixed_string_operations_01.cpp
    title: tests/fixed_string_operations_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/SubsequenceGapRepair.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/SubsequenceGapRepair.hpp
  bundledCode: "#line 2 \"daily/string/SubsequenceGapRepair.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/SubsequenceGapRepair.hpp.html\n\
    #include <cstddef>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Shortest [l,r) in Q to discard so the rest is a\
    \ subsequence of P; ties minimize l.\ninline std::pair<std::size_t,std::size_t>\
    \ subsequence_gap_repair(\n        std::string_view p,std::string_view q) {\n\
    \    const auto m=q.size();\n    std::vector<std::size_t> suffix(m+1);\n    suffix[m]=p.size();\n\
    \    auto j=m;\n    for(auto i=p.size(); j && i;) { --i; if(q[j-1]==p[i]) suffix[--j]=i;\
    \ }\n    std::pair<std::size_t,std::size_t> best{0,j};\n    std::size_t i=0;\n\
    \    for(std::size_t l=1;l<=m;++l) {\n        while(i<p.size() && p[i]!=q[l-1])\
    \ ++i;\n        if(i==p.size()) break;\n        ++i;\n        if(j<l) j=l;\n \
    \       while(j<m && suffix[j]<i) ++j;\n        if(j-l<best.second-best.first)\
    \ best={l,j};\n    }\n    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/SubsequenceGapRepair.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/SubsequenceGapRepair.hpp.html\n\
    #include <cstddef>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Shortest [l,r) in Q to discard so the rest is a\
    \ subsequence of P; ties minimize l.\ninline std::pair<std::size_t,std::size_t>\
    \ subsequence_gap_repair(\n        std::string_view p,std::string_view q) {\n\
    \    const auto m=q.size();\n    std::vector<std::size_t> suffix(m+1);\n    suffix[m]=p.size();\n\
    \    auto j=m;\n    for(auto i=p.size(); j && i;) { --i; if(q[j-1]==p[i]) suffix[--j]=i;\
    \ }\n    std::pair<std::size_t,std::size_t> best{0,j};\n    std::size_t i=0;\n\
    \    for(std::size_t l=1;l<=m;++l) {\n        while(i<p.size() && p[i]!=q[l-1])\
    \ ++i;\n        if(i==p.size()) break;\n        ++i;\n        if(j<l) j=l;\n \
    \       while(j<m && suffix[j]<i) ++j;\n        if(j-l<best.second-best.first)\
    \ best={l,j};\n    }\n    return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/SubsequenceGapRepair.hpp
  requiredBy:
  - tests/fixed_string_operations_01.cpp
  timestamp: '2026-12-25 01:44:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/SubsequenceGapRepair.hpp
layout: document
title: "\u76EE\u6A19\u306E 1 \u533A\u9593\u3092\u53D6\u308A\u9664\u3044\u3066\u90E8\
  \u5206\u5217\u306B\u3059\u308B"
---

## 問題

文字列 $P,Q$ が与えられる。$Q$ の半開区間を 1 つだけ取り除き、残りを $P$ の部分列にする。捨てる文字数を最小化する。

## API

`subsequence_gap_repair(P,Q)`（名前空間 `eez::daily`）。`pair<size_t,size_t>`。変更不要なら `[0,0)`。$P$ に一致する文字がなくても $Q$ 全体の削除で解が存在する。

## 判定と計算量

$Q$ の各接尾辞をできるだけ右に埋めた位置を記録する。残す接頭辞を左から 1 文字ずつ最も左に埋めながら、それと衝突しない最長の残す接尾辞を単調なポインタで追えばよい。

$N=\lvert P\rvert, M=\lvert Q\rvert$。時間 $O(N+M)$、領域 $O(M)$。

## 使用例

~~~cpp
#include "daily/string/SubsequenceGapRepair.hpp"
#include <array>
#include <cassert>
int main() {
    auto [l,r]=eez::daily::subsequence_gap_repair("abacaba","bzaa");
    assert(l==1 && r==2);
}
~~~
