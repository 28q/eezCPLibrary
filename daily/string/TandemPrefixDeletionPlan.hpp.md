---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/ZAlgorithm.hpp
    title: "\u5404\u4F4D\u7F6E\u3068\u63A5\u982D\u8F9E\u306E\u6700\u9577\u4E00\u81F4\
      \uFF08Z \u30A2\u30EB\u30B4\u30EA\u30BA\u30E0\uFF09"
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
    - https://28q.github.io/eezCPLibrary/daily/string/TandemPrefixDeletionPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/TandemPrefixDeletionPlan.hpp
  bundledCode: "#line 2 \"daily/string/TandemPrefixDeletionPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/TandemPrefixDeletionPlan.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <optional>\n#include <stdexcept>\n\
    #include <string_view>\n#include <vector>\n#line 2 \"daily/string/ZAlgorithm.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/ZAlgorithm.hpp.html\n#line\
    \ 6 \"daily/string/ZAlgorithm.hpp\"\n\nnamespace eez::daily {\n\ntemplate<class\
    \ Seq>\nstd::vector<std::size_t> z_algorithm(const Seq& s) {\n    const std::size_t\
    \ n = s.size();\n    std::vector<std::size_t> z(n);\n    if (!n) return z;\n \
    \   z[0] = n;\n    for (std::size_t i = 1, l = 0, r = 0; i < n; ++i) {\n     \
    \   if (i < r) z[i] = std::min(r - i, z[i - l]);\n        while (z[i] < n - i\
    \ && s[z[i]] == s[i + z[i]]) ++z[i];\n        if (i + z[i] > r) {\n          \
    \  l = i;\n            r = i + z[i];\n        }\n    }\n    return z;\n}\n\n}\
    \ // namespace eez::daily\n#line 10 \"daily/string/TandemPrefixDeletionPlan.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct TandemPrefixPlan { std::vector<std::size_t>\
    \ shortest, longest; };\n// Erase the first copy of any nonempty XX prefix. Cannot\
    \ erase the last byte.\ninline std::optional<TandemPrefixPlan> tandem_prefix_deletion_plan(\n\
    \        std::string_view p, std::string_view q, std::size_t max_length=8192)\
    \ {\n    if (!p.ends_with(q) || (q.empty() && !p.empty())) return std::nullopt;\n\
    \    if (p==q) return TandemPrefixPlan{};\n    if (p.size()>max_length) throw\
    \ std::length_error(\"tandem prefix length limit\");\n    const auto end=p.size()-q.size(),\
    \ inf=p.size();\n    std::vector<std::size_t> lo(end+1,inf), hi(end+1), a(end+1),\
    \ b(end+1);\n    lo[end]=0;\n    for(auto i=end;i--;) {\n        const auto s=p.substr(i);\n\
    \        const auto z=z_algorithm(s);\n        for(std::size_t d=1;d<=std::min(end-i,s.size()/2);++d)\
    \ {\n            if(z[d]<d || lo[i+d]==inf) continue;\n            if(1+lo[i+d]<lo[i])\
    \ { lo[i]=1+lo[i+d]; a[i]=d; }\n            if(1+hi[i+d]>hi[i]) { hi[i]=1+hi[i+d];\
    \ b[i]=d; }\n        }\n    }\n    if(lo[0]==inf) return std::nullopt;\n    TandemPrefixPlan\
    \ out;\n    for(std::size_t i=0;i<end;i+=a[i]) out.shortest.push_back(a[i]);\n\
    \    for(std::size_t i=0;i<end;i+=b[i]) out.longest.push_back(b[i]);\n    return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/TandemPrefixDeletionPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/TandemPrefixDeletionPlan.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <optional>\n#include <stdexcept>\n\
    #include <string_view>\n#include <vector>\n#include \"ZAlgorithm.hpp\"\n\nnamespace\
    \ eez::daily {\n\nstruct TandemPrefixPlan { std::vector<std::size_t> shortest,\
    \ longest; };\n// Erase the first copy of any nonempty XX prefix. Cannot erase\
    \ the last byte.\ninline std::optional<TandemPrefixPlan> tandem_prefix_deletion_plan(\n\
    \        std::string_view p, std::string_view q, std::size_t max_length=8192)\
    \ {\n    if (!p.ends_with(q) || (q.empty() && !p.empty())) return std::nullopt;\n\
    \    if (p==q) return TandemPrefixPlan{};\n    if (p.size()>max_length) throw\
    \ std::length_error(\"tandem prefix length limit\");\n    const auto end=p.size()-q.size(),\
    \ inf=p.size();\n    std::vector<std::size_t> lo(end+1,inf), hi(end+1), a(end+1),\
    \ b(end+1);\n    lo[end]=0;\n    for(auto i=end;i--;) {\n        const auto s=p.substr(i);\n\
    \        const auto z=z_algorithm(s);\n        for(std::size_t d=1;d<=std::min(end-i,s.size()/2);++d)\
    \ {\n            if(z[d]<d || lo[i+d]==inf) continue;\n            if(1+lo[i+d]<lo[i])\
    \ { lo[i]=1+lo[i+d]; a[i]=d; }\n            if(1+hi[i+d]>hi[i]) { hi[i]=1+hi[i+d];\
    \ b[i]=d; }\n        }\n    }\n    if(lo[0]==inf) return std::nullopt;\n    TandemPrefixPlan\
    \ out;\n    for(std::size_t i=0;i<end;i+=a[i]) out.shortest.push_back(a[i]);\n\
    \    for(std::size_t i=0;i<end;i+=b[i]) out.longest.push_back(b[i]);\n    return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/ZAlgorithm.hpp
  isVerificationFile: false
  path: daily/string/TandemPrefixDeletionPlan.hpp
  requiredBy:
  - tests/fixed_string_operations_01.cpp
  timestamp: '2026-12-25 01:44:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/TandemPrefixDeletionPlan.hpp
layout: document
title: "\u63A5\u982D\u8F9E\u304C 2 \u56DE\u7D9A\u304F\u3068\u304D\u3060\u3051\u524D\
  \u534A\u3092\u6D88\u3059"
---

## 問題

現在の列が空でない $X$ で $XX$ と始まっていれば最初の $X$ を消せる。$P$ から $Q$ になる手順のうち最短と最長を求める。

## API

`tandem_prefix_deletion_plan(P,Q,max_length=8192)`（名前空間 `eez::daily`）。`optional<TandemPrefixPlan>` の `shortest` と `longest` は各手の文字数。到達不能は `nullopt`、探索する入力が上限を超える場合は `length_error`。最後に残った列を丸ごと消す操作はない。

## 判定と計算量

状態は今先頭に残る $P$ 上の添字 $i$ のみ。各接尾辞の Z 配列で長さ $d$ のブロックの隣接一致を $Z[d]\ge d$ で判定し、$i\to i+d$ の辺で最短・最長の手数を更新する。終了位置は $Q$ と等しい接尾辞の先頭で一意。

$N=\lvert P\rvert, M=\lvert Q\rvert$。時間 $O(N^2+M)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/string/TandemPrefixDeletionPlan.hpp"
#include <array>
#include <cassert>
int main() {
    auto w=eez::daily::tandem_prefix_deletion_plan("aaaa","aa");
    assert(w && w->shortest.size()==1 && w->longest.size()==2);
}
~~~
