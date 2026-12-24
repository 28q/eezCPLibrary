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
    - https://28q.github.io/eezCPLibrary/daily/string/OrderedDeletionSubsequence.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/OrderedDeletionSubsequence.hpp
  bundledCode: "#line 2 \"daily/string/OrderedDeletionSubsequence.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/OrderedDeletionSubsequence.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <span>\n#include <string_view>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct OrderedDeletionResult {std::size_t\
    \ cuts; std::vector<std::size_t> kept;};\n// Erase positions in the specified\
    \ order (original, 0-based, distinct); a prefix is optional.\n// Return the largest\
    \ number of erasures preserving Q as a subsequence, plus surviving indices.\n\
    inline std::optional<OrderedDeletionResult> ordered_deletion_subsequence(\n  \
    \      std::string_view p,std::string_view q,std::span<const std::size_t> order)\
    \ {\n    std::vector<std::size_t> when(p.size(),order.size());\n    for(std::size_t\
    \ t=0;t<order.size();++t) {\n        const auto i=order[t];\n        if(i>=p.size()\
    \ || when[i]!=order.size()) return std::nullopt;\n        when[i]=t;\n    }\n\
    \    auto scan=[&](std::size_t t,std::vector<std::size_t>* keep) {\n        std::size_t\
    \ j=0;\n        for(std::size_t i=0;i<p.size() && j<q.size();++i)\n          \
    \  if(when[i]>=t && p[i]==q[j]) {\n                if(keep) keep->push_back(i);\n\
    \                ++j;\n            }\n        return j==q.size();\n    };\n  \
    \  if(!scan(0,nullptr)) return std::nullopt;\n    std::size_t lo=0,hi=order.size();\n\
    \    while(lo<hi) {\n        auto d=hi-lo,mid=lo+d/2+d%2;\n        if(scan(mid,nullptr))\
    \ lo=mid; else hi=mid-1;\n    }\n    OrderedDeletionResult out{lo,{}};\n    scan(lo,&out.kept);\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/OrderedDeletionSubsequence.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/OrderedDeletionSubsequence.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <span>\n#include <string_view>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct OrderedDeletionResult {std::size_t\
    \ cuts; std::vector<std::size_t> kept;};\n// Erase positions in the specified\
    \ order (original, 0-based, distinct); a prefix is optional.\n// Return the largest\
    \ number of erasures preserving Q as a subsequence, plus surviving indices.\n\
    inline std::optional<OrderedDeletionResult> ordered_deletion_subsequence(\n  \
    \      std::string_view p,std::string_view q,std::span<const std::size_t> order)\
    \ {\n    std::vector<std::size_t> when(p.size(),order.size());\n    for(std::size_t\
    \ t=0;t<order.size();++t) {\n        const auto i=order[t];\n        if(i>=p.size()\
    \ || when[i]!=order.size()) return std::nullopt;\n        when[i]=t;\n    }\n\
    \    auto scan=[&](std::size_t t,std::vector<std::size_t>* keep) {\n        std::size_t\
    \ j=0;\n        for(std::size_t i=0;i<p.size() && j<q.size();++i)\n          \
    \  if(when[i]>=t && p[i]==q[j]) {\n                if(keep) keep->push_back(i);\n\
    \                ++j;\n            }\n        return j==q.size();\n    };\n  \
    \  if(!scan(0,nullptr)) return std::nullopt;\n    std::size_t lo=0,hi=order.size();\n\
    \    while(lo<hi) {\n        auto d=hi-lo,mid=lo+d/2+d%2;\n        if(scan(mid,nullptr))\
    \ lo=mid; else hi=mid-1;\n    }\n    OrderedDeletionResult out{lo,{}};\n    scan(lo,&out.kept);\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/OrderedDeletionSubsequence.hpp
  requiredBy:
  - tests/fixed_string_operations_01.cpp
  timestamp: '2026-12-25 01:44:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/OrderedDeletionSubsequence.hpp
layout: document
title: "\u6307\u5B9A\u9806\u306B\u6D88\u3057\u3066\u90E8\u5206\u5217\u304C\u6B8B\u308B\
  \u6700\u7D42\u6642\u70B9\u3092\u6C42\u3081\u308B"
---

## 問題

$P$ の互いに異なる位置を指定順に消す。$Q$ が残った列の部分列になる最大削除数を求める。

## API

`ordered_deletion_subsequence(P,Q,order)`（名前空間 `eez::daily`）。`order` は 0 始まりの元添字の `span<const size_t>`。`cuts` は使った先頭の要素数、`kept` は $Q$ の埋め込み。重複・範囲外または初めから部分列でない場合は `nullopt`。

## 判定と計算量

各位置に消される時刻を書けば、時刻を固定したとき左からの貪欲走査で部分列判定できる。時刻を進めて失った埋め込みは復活しないので、境界を二分探索し、最後に実際の位置を回収する。

$N=\lvert P\rvert, M=\lvert Q\rvert$。$R$ を指定位置数として時間 $O(N\log(R+2)+R)$、領域 $O(N+M)$。

## 使用例

~~~cpp
#include "daily/string/OrderedDeletionSubsequence.hpp"
#include <array>
#include <cassert>
int main() {
    std::array<std::size_t,3> order{3,1,0};
    auto w=eez::daily::ordered_deletion_subsequence("abcacb","ab",order);
    assert(w && w->cuts==2 && w->kept[0]==0);
}
~~~
