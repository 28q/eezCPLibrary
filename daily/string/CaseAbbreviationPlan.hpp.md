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
    - https://28q.github.io/eezCPLibrary/daily/string/CaseAbbreviationPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/CaseAbbreviationPlan.hpp
  bundledCode: "#line 2 \"daily/string/CaseAbbreviationPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/CaseAbbreviationPlan.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n\
    #include <string>\n#include <string_view>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Lowercase ASCII letters can be deleted or capitalized; uppercase are\
    \ immutable.\n// One character per original byte: '=' kept uppercase, '^' capitalized,\
    \ '-' deleted.\ninline std::optional<std::string> case_abbreviation_plan(\n  \
    \      std::string_view p, std::string_view q, std::size_t cell_limit = 20'000'000)\
    \ {\n    auto upper=[](char c){return 'A'<=c && c<='Z';};\n    auto lower=[](char\
    \ c){return 'a'<=c && c<='z';};\n    for (auto c:p) if (!upper(c) && !lower(c))\
    \ return std::nullopt;\n    for (auto c:q) if (!upper(c)) return std::nullopt;\n\
    \    if (q.size()>p.size()) return std::nullopt;\n    if (p.size()==std::numeric_limits<std::size_t>::max())\
    \ throw std::length_error(\"input length\");\n    const auto cols=q.size()+1;\n\
    \    if ((p.size()+1)>cell_limit/cols) throw std::length_error(\"abbreviation\
    \ cell limit\");\n    std::vector<char> from((p.size()+1)*cols);\n    from[0]='.';\n\
    \    for(std::size_t i=0;i<p.size();++i) {\n        char c=p[i]; bool lo=lower(c);\n\
    \        for(std::size_t j=0;j<cols;++j) if(from[i*cols+j]) {\n            if(lo)\
    \ from[(i+1)*cols+j]='-';\n            if(j<q.size() && (lo? static_cast<char>(c-'a'+'A'):c)==q[j])\n\
    \                from[(i+1)*cols+j+1]=lo?'^':'=';\n        }\n    }\n    if(!from.back())\
    \ return std::nullopt;\n    std::string ops(p.size(),'=');\n    auto j=q.size();\n\
    \    for(auto i=p.size();i;--i){\n        ops[i-1]=from[i*cols+j];\n        j-=ops[i-1]!='-';\n\
    \    }\n    return ops;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/CaseAbbreviationPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/CaseAbbreviationPlan.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n\
    #include <string>\n#include <string_view>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Lowercase ASCII letters can be deleted or capitalized; uppercase are\
    \ immutable.\n// One character per original byte: '=' kept uppercase, '^' capitalized,\
    \ '-' deleted.\ninline std::optional<std::string> case_abbreviation_plan(\n  \
    \      std::string_view p, std::string_view q, std::size_t cell_limit = 20'000'000)\
    \ {\n    auto upper=[](char c){return 'A'<=c && c<='Z';};\n    auto lower=[](char\
    \ c){return 'a'<=c && c<='z';};\n    for (auto c:p) if (!upper(c) && !lower(c))\
    \ return std::nullopt;\n    for (auto c:q) if (!upper(c)) return std::nullopt;\n\
    \    if (q.size()>p.size()) return std::nullopt;\n    if (p.size()==std::numeric_limits<std::size_t>::max())\
    \ throw std::length_error(\"input length\");\n    const auto cols=q.size()+1;\n\
    \    if ((p.size()+1)>cell_limit/cols) throw std::length_error(\"abbreviation\
    \ cell limit\");\n    std::vector<char> from((p.size()+1)*cols);\n    from[0]='.';\n\
    \    for(std::size_t i=0;i<p.size();++i) {\n        char c=p[i]; bool lo=lower(c);\n\
    \        for(std::size_t j=0;j<cols;++j) if(from[i*cols+j]) {\n            if(lo)\
    \ from[(i+1)*cols+j]='-';\n            if(j<q.size() && (lo? static_cast<char>(c-'a'+'A'):c)==q[j])\n\
    \                from[(i+1)*cols+j+1]=lo?'^':'=';\n        }\n    }\n    if(!from.back())\
    \ return std::nullopt;\n    std::string ops(p.size(),'=');\n    auto j=q.size();\n\
    \    for(auto i=p.size();i;--i){\n        ops[i-1]=from[i*cols+j];\n        j-=ops[i-1]!='-';\n\
    \    }\n    return ops;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/CaseAbbreviationPlan.hpp
  requiredBy:
  - tests/fixed_string_operations_01.cpp
  timestamp: '2026-12-25 01:44:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/CaseAbbreviationPlan.hpp
layout: document
title: "\u5C0F\u6587\u5B57\u3092\u524A\u9664\u307E\u305F\u306F\u5927\u6587\u5B57\u5316\
  \u3057\u3066\u7565\u8A18\u3092\u4F5C\u308B"
---

## 問題

英字列 $P$ と大文字列 $Q$ が与えられる。元からの大文字には触れず、小文字は削除するか対応する大文字にする。$Q$ を得る手順を求める。

## API

`case_abbreviation_plan(P,Q,cell_limit=20000000)`（名前空間 `eez::daily`）。`optional<string>`。`-` は削除、`^` は大文字化、`=` は元の大文字の保持。不正な文字や到達不能は `nullopt`。必要な DP 表が上限を超えると `length_error`。

## 判定と計算量

双方の接頭辞が一致可能かを DP する。次の小文字は削除で目標側の長さを保つか、大文字化後に一致する目標の次の文字を消費する。大文字の遷移は対応する一致しかない。各状態に選んだ遷移を記録し逆順に復元する。変更回数は元の小文字の個数で固定。

$N=\lvert P\rvert, M=\lvert Q\rvert$。両方非空なら時間・領域 $O(NM)$。目標が空なら時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/string/CaseAbbreviationPlan.hpp"
#include <array>
#include <cassert>
int main() {
    auto w=eez::daily::case_abbreviation_plan("daBcd","ABC");
    assert(w && *w=="-^=^-");
}
~~~
