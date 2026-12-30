---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_01.cpp
    title: tests/sequence_transforms/range_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedPointRepainting.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedPointRepainting.hpp
  bundledCode: "#line 2 \"daily/algorithm/OrderedPointRepainting.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedPointRepainting.hpp.html\n\
    #include <cstddef>\n#include <map>\n#include <optional>\n#include <span>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n// Each supplied color must be used once,\
    \ in chronological order.\ninline std::optional<std::vector<std::size_t>> ordered_point_repainting(\n\
    \        std::span<const int> p, std::span<const int> q, std::span<const int>\
    \ colors) {\n    if (p.size() != q.size()) return std::nullopt;\n    std::map<int,std::vector<std::size_t>>\
    \ missing;\n    std::map<int,std::size_t> representative;\n    std::size_t todo=0;\n\
    \    for (std::size_t i=0; i<p.size(); ++i) {\n        representative[q[i]]=i;\n\
    \        if (p[i]!=q[i]) { missing[q[i]].push_back(i); ++todo; }\n    }\n    std::vector<std::size_t>\
    \ at(colors.size());\n    std::optional<std::size_t> anchor;\n    for (std::size_t\
    \ j=colors.size(); j--;) {\n        const int c=colors[j];\n        auto it=missing.find(c);\n\
    \        if (it!=missing.end() && !it->second.empty()) {\n            anchor=it->second.back();\
    \ it->second.pop_back(); --todo;\n        } else if (auto f=representative.find(c);\
    \ f!=representative.end()) {\n            anchor=f->second;\n        }\n     \
    \   if (!anchor) return std::nullopt;\n        at[j]=*anchor;\n    }\n    return\
    \ todo?std::nullopt:std::optional{at};\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedPointRepainting.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedPointRepainting.hpp.html\n\
    #include <cstddef>\n#include <map>\n#include <optional>\n#include <span>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n// Each supplied color must be used once,\
    \ in chronological order.\ninline std::optional<std::vector<std::size_t>> ordered_point_repainting(\n\
    \        std::span<const int> p, std::span<const int> q, std::span<const int>\
    \ colors) {\n    if (p.size() != q.size()) return std::nullopt;\n    std::map<int,std::vector<std::size_t>>\
    \ missing;\n    std::map<int,std::size_t> representative;\n    std::size_t todo=0;\n\
    \    for (std::size_t i=0; i<p.size(); ++i) {\n        representative[q[i]]=i;\n\
    \        if (p[i]!=q[i]) { missing[q[i]].push_back(i); ++todo; }\n    }\n    std::vector<std::size_t>\
    \ at(colors.size());\n    std::optional<std::size_t> anchor;\n    for (std::size_t\
    \ j=colors.size(); j--;) {\n        const int c=colors[j];\n        auto it=missing.find(c);\n\
    \        if (it!=missing.end() && !it->second.empty()) {\n            anchor=it->second.back();\
    \ it->second.pop_back(); --todo;\n        } else if (auto f=representative.find(c);\
    \ f!=representative.end()) {\n            anchor=f->second;\n        }\n     \
    \   if (!anchor) return std::nullopt;\n        at[j]=*anchor;\n    }\n    return\
    \ todo?std::nullopt:std::optional{at};\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrderedPointRepainting.hpp
  requiredBy:
  - tests/sequence_transforms/range_01.cpp
  timestamp: '2026-12-25 01:47:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedPointRepainting.hpp
layout: document
title: "\u6307\u5B9A\u5024\u5217\u3092\u9806\u306B\u4E00\u70B9\u4EE3\u5165\u3059\u308B\
  \u76EE\u6A19\u5217\u3078\u306E\u5909\u63DB"
---

列 $P,Q$ と時系列に並んだ色列 $C$ に対し、毎手ちょうど 1 点をその時刻の色で上書きして $Q$ を得られるかを求める。

## API

`eez::daily::ordered_point_repainting(p,q,colors)`

色と位置は独立で、既にその色の位置を選び直してもよい。到達時は長さ $M$ の添字列を返す。長さが違う場合や到達不能なら `std::nullopt`。空列には一手も適用できない。

**計算量：** $O((N+M)\log(N+2))$ 時間、$O(N+M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedPointRepainting.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,1}, q{2,1}, c{3,2};
    auto a=ordered_point_repainting(p,q,c);
    assert(a && a->at(0)==0 && a->at(1)==0);
}
~~~

## 成立する理由

後ろから色を読む。まだ直す必要がある同色の位置があればそこを選ぶ。どれを選んでも他の同色位置と交換可能。なければ目標が同色の任意の位置、または後の手で必ず塗り直す位置を選ぶ。最後の手を置けず、または色を使い切って未修正位置が残る場合に限り失敗する。

元問題：[Codeforces 1481C: Fence Painting](https://codeforces.com/problemset/problem/1481/C)。公式 6 ケースは判定に加え、返した塗り先を順に再生して検証する。
