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
    - https://28q.github.io/eezCPLibrary/daily/string/MinimumBlockErases.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/MinimumBlockErases.hpp
  bundledCode: "#line 2 \"daily/string/MinimumBlockErases.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/MinimumBlockErases.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <string_view>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// One operation erases any nonempty interval of the current word.\ninline\
    \ std::optional<std::size_t> minimum_block_erases(\n        std::string_view p,\
    \ std::string_view q, std::size_t cell_limit=50'000'000) {\n    if(q.size()>p.size())\
    \ return std::nullopt;\n    if(p==q) return 0;\n    if(q.empty()) return !p.empty();\n\
    \    if(p.size()>cell_limit/q.size()) throw std::length_error(\"block erase cell\
    \ limit\");\n    const auto m=q.size(), inf=std::numeric_limits<std::size_t>::max();\n\
    \    std::vector<std::size_t> kept(m+1,inf),cut(m+1,inf);\n    kept[0]=0;\n  \
    \  for(auto c:p) {\n        for(std::size_t j=m;;--j) {\n            auto opened=kept[j]==inf\
    \ ? inf : kept[j]+1;\n            cut[j]=std::min(cut[j],opened);\n          \
    \  kept[j]=(j && q[j-1]==c) ? std::min(kept[j-1],cut[j-1]) : inf;\n          \
    \  if(!j) break;\n        }\n    }\n    const auto cost=std::min(kept[m],cut[m]);\n\
    \    if(cost==inf) return std::nullopt;\n    return cost;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/MinimumBlockErases.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/MinimumBlockErases.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <string_view>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// One operation erases any nonempty interval of the current word.\ninline\
    \ std::optional<std::size_t> minimum_block_erases(\n        std::string_view p,\
    \ std::string_view q, std::size_t cell_limit=50'000'000) {\n    if(q.size()>p.size())\
    \ return std::nullopt;\n    if(p==q) return 0;\n    if(q.empty()) return !p.empty();\n\
    \    if(p.size()>cell_limit/q.size()) throw std::length_error(\"block erase cell\
    \ limit\");\n    const auto m=q.size(), inf=std::numeric_limits<std::size_t>::max();\n\
    \    std::vector<std::size_t> kept(m+1,inf),cut(m+1,inf);\n    kept[0]=0;\n  \
    \  for(auto c:p) {\n        for(std::size_t j=m;;--j) {\n            auto opened=kept[j]==inf\
    \ ? inf : kept[j]+1;\n            cut[j]=std::min(cut[j],opened);\n          \
    \  kept[j]=(j && q[j-1]==c) ? std::min(kept[j-1],cut[j-1]) : inf;\n          \
    \  if(!j) break;\n        }\n    }\n    const auto cost=std::min(kept[m],cut[m]);\n\
    \    if(cost==inf) return std::nullopt;\n    return cost;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/MinimumBlockErases.hpp
  requiredBy:
  - tests/fixed_string_operations_01.cpp
  timestamp: '2026-12-25 01:44:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/MinimumBlockErases.hpp
layout: document
title: "\u76EE\u6A19\u3092\u6B8B\u3059\u305F\u3081\u306E\u6700\u5C11\u533A\u9593\u524A\
  \u9664"
---

## 問題

1 回で現在の文字列の空でない任意の連続区間を削除できる。$P$ を $Q$ に変える最少回数を求める。

## API

`minimum_block_erases(P,Q,cell_limit=50000000)`（名前空間 `eez::daily`）。`optional<size_t>`。空の目標、同じ入力も扱う。一般 DP が上限 $NM$ を超えれば `length_error`。

## 判定と計算量

残る文字が確定すると、削れる元の位置はそれらの間の空隙に分かれる。非空の空隙は各 1 手必要で、まとめて削れば達成できる。埋め込みを選ぶ DP は直前が保持か削除かを区別し、削除区間を新しく始めた時だけ 1 を加える。

$N=\lvert P\rvert, M=\lvert Q\rvert$。最悪時間 $O(NM)$、補助領域 $O(M)$（空の目標は $O(1)$）。

## 使用例

~~~cpp
#include "daily/string/MinimumBlockErases.hpp"
#include <array>
#include <cassert>
int main() {
    assert(eez::daily::minimum_block_erases("axbcy","abc")==2);
    assert(!eez::daily::minimum_block_erases("ba","ab"));
}
~~~
