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
    - https://28q.github.io/eezCPLibrary/daily/string/EqualChunkNormalForm.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/EqualChunkNormalForm.hpp
  bundledCode: "#line 2 \"daily/string/EqualChunkNormalForm.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/EqualChunkNormalForm.hpp.html\n\
    #include <cstddef>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Delete exactly\
    \ k adjacent equal bytes until no such group remains.\ninline std::string equal_chunk_normal_form(std::string_view\
    \ p, std::size_t k) {\n    if(!k) throw std::invalid_argument(\"equal chunk length\
    \ must be positive\");\n    std::vector<std::pair<char,std::size_t>> st;\n   \
    \ for(auto c:p) {\n        if(st.empty() || st.back().first!=c) st.emplace_back(c,0);\n\
    \        if(++st.back().second==k) st.pop_back();\n    }\n    std::string out;\n\
    \    for(auto [c,count]:st) out.append(count,c);\n    return out;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/EqualChunkNormalForm.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/EqualChunkNormalForm.hpp.html\n\
    #include <cstddef>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Delete exactly\
    \ k adjacent equal bytes until no such group remains.\ninline std::string equal_chunk_normal_form(std::string_view\
    \ p, std::size_t k) {\n    if(!k) throw std::invalid_argument(\"equal chunk length\
    \ must be positive\");\n    std::vector<std::pair<char,std::size_t>> st;\n   \
    \ for(auto c:p) {\n        if(st.empty() || st.back().first!=c) st.emplace_back(c,0);\n\
    \        if(++st.back().second==k) st.pop_back();\n    }\n    std::string out;\n\
    \    for(auto [c,count]:st) out.append(count,c);\n    return out;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/EqualChunkNormalForm.hpp
  requiredBy:
  - tests/fixed_string_operations_01.cpp
  timestamp: '2026-12-25 01:44:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/EqualChunkNormalForm.hpp
layout: document
title: "\u540C\u5B57\u3092\u3061\u3087\u3046\u3069 K \u500B\u305A\u3064\u6D88\u3057\
  \u5C3D\u304F\u3059"
---

## 問題

同じ文字が $K$ 個隣接する部分を選び、その $K$ 個だけを削る。この操作が不可能になるまで続けたときの最終列を求める。

## API

`equal_chunk_normal_form(P,K)`（名前空間 `eez::daily`）。`string` を返す。$K=0$ は `invalid_argument`。途中で止める問題とは契約が異なる。消去回数は $(N-\mathrm{length}(結果))/K$。

## 判定と計算量

重ならない二つの削除は交換可能。重なるなら同一文字の同じランの中にあり、どちらを削っても全く同じ列になる。各手で長さが減るので、長さに関する帰納法で最終列が一意。ランを積むスタックで $K$ 到達時に即座に消去する。

$N=\lvert P\rvert$。時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/string/EqualChunkNormalForm.hpp"
#include <array>
#include <cassert>
int main() {
    assert(eez::daily::equal_chunk_normal_form("deeedbbcccbdaa",3)=="aa");
}
~~~
