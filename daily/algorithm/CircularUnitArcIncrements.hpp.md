---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_03.cpp
    title: tests/sequence_transforms/range_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CircularUnitArcIncrements.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularUnitArcIncrements.hpp
  bundledCode: "#line 2 \"daily/algorithm/CircularUnitArcIncrements.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CircularUnitArcIncrements.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct CircularUnitArc {std::size_t\
    \ start,length;std::int64_t times;};\nstruct CircularUnitArcAnswer {std::int64_t\
    \ moves;std::vector<CircularUnitArc> arcs;};\n// A move increments one contiguous\
    \ nonempty circular arc, visiting no site twice.\ninline std::optional<CircularUnitArcAnswer>\
    \ circular_unit_arc_increments(\n        std::span<const int> p,std::span<const\
    \ int> q){\n    const auto n=p.size();if(q.size()!=n)return std::nullopt;\n  \
    \  if(n>std::size_t(std::numeric_limits<int>::max()))throw std::length_error(\"\
    sequence too long\");\n    CircularUnitArcAnswer ans{0,{}};if(!n)return ans;\n\
    \    std::vector<std::pair<std::size_t,std::int64_t>> starts,ends;\n    const\
    \ auto last=std::int64_t(q.back())-p.back();auto prev=last;\n    std::int64_t\
    \ rises=0,peak=0;\n    for(std::size_t i=0;i<n;++i){\n        const auto h=std::int64_t(q[i])-p[i];if(h<0)return\
    \ std::nullopt;\n        peak=std::max(peak,h);const auto diff=h-prev;prev=h;\n\
    \        if(diff>0){rises+=diff;starts.emplace_back(i,diff);}\n        if(diff<0)ends.emplace_back(i,-diff);\n\
    \    }\n    ans.moves=std::max(peak,rises);const auto full=ans.moves-rises;\n\
    \    if(full)ans.arcs.push_back({0,n,full});\n    if(!rises)return ans;\n    //\
    \ Before site zero, the FIFO of currently open arcs has last-full tokens.\n  \
    \  auto skip=(rises-(last-full))%rises;\n    std::size_t j=0;while(skip>=starts[j].second){skip-=starts[j].second;++j;}\n\
    \    auto remaining=starts[j].second-skip;\n    for(auto [end,c]:ends){\n    \
    \    while(c){\n            const auto take=std::min(c,remaining);const auto begin=starts[j].first;\n\
    \            const auto length=end>begin?end-begin:n-(begin-end);\n          \
    \  ans.arcs.push_back({begin,length,take});c-=take;remaining-=take;\n        \
    \    if(!remaining){if(++j==starts.size())j=0;remaining=starts[j].second;}\n \
    \       }\n    }\n    return ans;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularUnitArcIncrements.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CircularUnitArcIncrements.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct CircularUnitArc {std::size_t\
    \ start,length;std::int64_t times;};\nstruct CircularUnitArcAnswer {std::int64_t\
    \ moves;std::vector<CircularUnitArc> arcs;};\n// A move increments one contiguous\
    \ nonempty circular arc, visiting no site twice.\ninline std::optional<CircularUnitArcAnswer>\
    \ circular_unit_arc_increments(\n        std::span<const int> p,std::span<const\
    \ int> q){\n    const auto n=p.size();if(q.size()!=n)return std::nullopt;\n  \
    \  if(n>std::size_t(std::numeric_limits<int>::max()))throw std::length_error(\"\
    sequence too long\");\n    CircularUnitArcAnswer ans{0,{}};if(!n)return ans;\n\
    \    std::vector<std::pair<std::size_t,std::int64_t>> starts,ends;\n    const\
    \ auto last=std::int64_t(q.back())-p.back();auto prev=last;\n    std::int64_t\
    \ rises=0,peak=0;\n    for(std::size_t i=0;i<n;++i){\n        const auto h=std::int64_t(q[i])-p[i];if(h<0)return\
    \ std::nullopt;\n        peak=std::max(peak,h);const auto diff=h-prev;prev=h;\n\
    \        if(diff>0){rises+=diff;starts.emplace_back(i,diff);}\n        if(diff<0)ends.emplace_back(i,-diff);\n\
    \    }\n    ans.moves=std::max(peak,rises);const auto full=ans.moves-rises;\n\
    \    if(full)ans.arcs.push_back({0,n,full});\n    if(!rises)return ans;\n    //\
    \ Before site zero, the FIFO of currently open arcs has last-full tokens.\n  \
    \  auto skip=(rises-(last-full))%rises;\n    std::size_t j=0;while(skip>=starts[j].second){skip-=starts[j].second;++j;}\n\
    \    auto remaining=starts[j].second-skip;\n    for(auto [end,c]:ends){\n    \
    \    while(c){\n            const auto take=std::min(c,remaining);const auto begin=starts[j].first;\n\
    \            const auto length=end>begin?end-begin:n-(begin-end);\n          \
    \  ans.arcs.push_back({begin,length,take});c-=take;remaining-=take;\n        \
    \    if(!remaining){if(++j==starts.size())j=0;remaining=starts[j].second;}\n \
    \       }\n    }\n    return ans;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CircularUnitArcIncrements.hpp
  requiredBy:
  - tests/sequence_transforms/range_03.cpp
  timestamp: '2026-12-25 02:14:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CircularUnitArcIncrements.hpp
layout: document
title: "\u5186\u74B0\u4E0A\u306E\u4EFB\u610F\u306E\u9023\u7D9A\u5F27\u306B 1 \u3092\
  \u52A0\u3048\u308B"
---

円形の整数列 P に、一周を越えない連続弧への 1 加算を繰り返し、指定した列 Q にする。 最小回数と反復数付きの円弧。

## API

`eez::daily::circular_unit_arc_increments(p,q)`

各弧は (start,length,times)。長さ N は全周。長さ違い・負の不足量は `std::nullopt`。 N が INT_MAX を超えると `std::length_error`。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/CircularUnitArcIncrements.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p(4), q{2,1,2,1};
    auto a=circular_unit_arc_increments(p,q);
    assert(a && a->moves==2);
}
~~~

## 成立する理由

不足量の最大値を $H$、円環の隣接差の正の部分の総和を $S$ とする。一手が覆う各点は一回、弧の開始も高々一つなので $M=\max(H,S)$ が下界。最初に $M-S$ 回全周を加える（最大と最小の差は $S$ 以下なので可能）。残りの高さは常に $0$ 以上 $S$ 以下。増加境界で弧を開き、減少境界で古い弧から閉じる。列の切れ目には末尾の残高ぶんの弧をすでに開いた状態で置き、境界の使用量を一周させる。この FIFO の開始・終了を本数単位でまとめると、各弧は一周以内で計 $S$ 本、全体で $M$ 手になる。
