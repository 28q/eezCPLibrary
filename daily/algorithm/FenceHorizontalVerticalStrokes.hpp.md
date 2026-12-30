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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FenceHorizontalVerticalStrokes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FenceHorizontalVerticalStrokes.hpp
  bundledCode: "#line 2 \"daily/algorithm/FenceHorizontalVerticalStrokes.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/FenceHorizontalVerticalStrokes.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct FenceStrokeBatch {\n    enum Kind {horizontal,vertical}\
    \ kind;\n    std::size_t left,right; std::int64_t times;\n};\nstruct FenceStrokeAnswer\
    \ { std::size_t moves; std::vector<FenceStrokeBatch> batches; };\n// Horizontal:\
    \ add 1 to all deficits on a nonempty interval without overshoot.\n// Vertical:\
    \ finish one position to Q in one move.\ninline std::optional<FenceStrokeAnswer>\
    \ fence_horizontal_vertical_strokes(\n        std::span<const int> p,std::span<const\
    \ int> q) {\n    const std::size_t n=p.size();\n    if (n!=q.size()) return std::nullopt;\n\
    \    if (n>std::size_t(std::numeric_limits<int>::max())) throw std::length_error(\"\
    sequence too long\");\n    FenceStrokeAnswer ans{0,{}};\n    if (!n) return ans;\n\
    \    std::vector<std::int64_t> h(n);\n    std::vector<std::size_t> l(n,n),r(n,n),parent(n,n),lo(n),hi(n),dp(n),stack,order;\n\
    \    for(std::size_t i=0;i<n;++i) {\n        h[i]=std::int64_t(q[i])-p[i];if(h[i]<0)\
    \ return std::nullopt;\n        std::size_t last=n;\n        while(!stack.empty()\
    \ && h[stack.back()]>h[i]) {last=stack.back();stack.pop_back();}\n        if(!stack.empty())\
    \ {r[stack.back()]=i;parent[i]=stack.back();}\n        if(last!=n) {l[i]=last;parent[last]=i;}\n\
    \        stack.push_back(i);\n    }\n    const auto root=stack.front(); stack.clear();\
    \ stack.push_back(root);\n    while(!stack.empty()) {\n        const auto v=stack.back();stack.pop_back();order.push_back(v);\n\
    \        if(l[v]!=n) stack.push_back(l[v]);\n        if(r[v]!=n) stack.push_back(r[v]);\n\
    \    }\n    std::vector<bool> vertical(n);\n    for(std::size_t j=order.size();j--;)\
    \ {\n        const auto v=order[j];lo[v]=l[v]==n?v:lo[l[v]];hi[v]=r[v]==n?v+1:hi[r[v]];\n\
    \        const auto base=parent[v]==n?0:h[parent[v]];\n        auto cost=h[v]-base+std::int64_t(l[v]==n?0:dp[l[v]])+std::int64_t(r[v]==n?0:dp[r[v]]);\n\
    \        // On a tie prefer horizontal if the minimum is already at the base.\n\
    \        vertical[v]=std::int64_t(hi[v]-lo[v])<cost;\n        dp[v]=vertical[v]?hi[v]-lo[v]:std::size_t(cost);\n\
    \    }\n    ans.moves=dp[root];stack.push_back(root);\n    while(!stack.empty())\
    \ {\n        const auto v=stack.back();stack.pop_back();\n        if(vertical[v])\
    \ {\n            for(std::size_t i=lo[v];i<hi[v];++i) ans.batches.push_back({FenceStrokeBatch::vertical,i,i+1,1});\n\
    \        } else {\n            const auto d=h[v]-(parent[v]==n?0:h[parent[v]]);\n\
    \            if(d) ans.batches.push_back({FenceStrokeBatch::horizontal,lo[v],hi[v],d});\n\
    \            if(r[v]!=n) stack.push_back(r[v]);\n            if(l[v]!=n) stack.push_back(l[v]);\n\
    \        }\n    }\n    return ans;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FenceHorizontalVerticalStrokes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FenceHorizontalVerticalStrokes.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct FenceStrokeBatch {\n    enum Kind {horizontal,vertical}\
    \ kind;\n    std::size_t left,right; std::int64_t times;\n};\nstruct FenceStrokeAnswer\
    \ { std::size_t moves; std::vector<FenceStrokeBatch> batches; };\n// Horizontal:\
    \ add 1 to all deficits on a nonempty interval without overshoot.\n// Vertical:\
    \ finish one position to Q in one move.\ninline std::optional<FenceStrokeAnswer>\
    \ fence_horizontal_vertical_strokes(\n        std::span<const int> p,std::span<const\
    \ int> q) {\n    const std::size_t n=p.size();\n    if (n!=q.size()) return std::nullopt;\n\
    \    if (n>std::size_t(std::numeric_limits<int>::max())) throw std::length_error(\"\
    sequence too long\");\n    FenceStrokeAnswer ans{0,{}};\n    if (!n) return ans;\n\
    \    std::vector<std::int64_t> h(n);\n    std::vector<std::size_t> l(n,n),r(n,n),parent(n,n),lo(n),hi(n),dp(n),stack,order;\n\
    \    for(std::size_t i=0;i<n;++i) {\n        h[i]=std::int64_t(q[i])-p[i];if(h[i]<0)\
    \ return std::nullopt;\n        std::size_t last=n;\n        while(!stack.empty()\
    \ && h[stack.back()]>h[i]) {last=stack.back();stack.pop_back();}\n        if(!stack.empty())\
    \ {r[stack.back()]=i;parent[i]=stack.back();}\n        if(last!=n) {l[i]=last;parent[last]=i;}\n\
    \        stack.push_back(i);\n    }\n    const auto root=stack.front(); stack.clear();\
    \ stack.push_back(root);\n    while(!stack.empty()) {\n        const auto v=stack.back();stack.pop_back();order.push_back(v);\n\
    \        if(l[v]!=n) stack.push_back(l[v]);\n        if(r[v]!=n) stack.push_back(r[v]);\n\
    \    }\n    std::vector<bool> vertical(n);\n    for(std::size_t j=order.size();j--;)\
    \ {\n        const auto v=order[j];lo[v]=l[v]==n?v:lo[l[v]];hi[v]=r[v]==n?v+1:hi[r[v]];\n\
    \        const auto base=parent[v]==n?0:h[parent[v]];\n        auto cost=h[v]-base+std::int64_t(l[v]==n?0:dp[l[v]])+std::int64_t(r[v]==n?0:dp[r[v]]);\n\
    \        // On a tie prefer horizontal if the minimum is already at the base.\n\
    \        vertical[v]=std::int64_t(hi[v]-lo[v])<cost;\n        dp[v]=vertical[v]?hi[v]-lo[v]:std::size_t(cost);\n\
    \    }\n    ans.moves=dp[root];stack.push_back(root);\n    while(!stack.empty())\
    \ {\n        const auto v=stack.back();stack.pop_back();\n        if(vertical[v])\
    \ {\n            for(std::size_t i=lo[v];i<hi[v];++i) ans.batches.push_back({FenceStrokeBatch::vertical,i,i+1,1});\n\
    \        } else {\n            const auto d=h[v]-(parent[v]==n?0:h[parent[v]]);\n\
    \            if(d) ans.batches.push_back({FenceStrokeBatch::horizontal,lo[v],hi[v],d});\n\
    \            if(r[v]!=n) stack.push_back(r[v]);\n            if(l[v]!=n) stack.push_back(l[v]);\n\
    \        }\n    }\n    return ans;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FenceHorizontalVerticalStrokes.hpp
  requiredBy:
  - tests/sequence_transforms/range_01.cpp
  timestamp: '2026-12-25 01:47:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FenceHorizontalVerticalStrokes.hpp
layout: document
title: "\u533A\u9593\u52A0\u7B971\u3068\u4E00\u70B9\u306E\u76EE\u6A19\u5024\u4EE3\u5165\
  \u306B\u3088\u308B\u6700\u5C0F\u5909\u63DB\u56DE\u6570"
---

高さ列 $P,Q$ に対し、区間一段の積み増しか、単独一列を目標高まで仕上げる操作で一致させる最小手数を求める。

## API

`eez::daily::fence_horizontal_vertical_strokes(p,q)`

横は任意の区間で各要素に +1 し、目標を越えてはいけない。縦は一点を一手で目標高にする。batches は (kind,left,right,times)。長さ違い・既に目標を越えた位置があるときは `std::nullopt`。 $N>\mathrm{INT\_MAX}$ は `std::length_error`。

**計算量：** $O(N)$ 時間・空間。単調列でも再帰しない。

## 使用例

~~~cpp
#include "daily/algorithm/FenceHorizontalVerticalStrokes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,0,0,0}, q{2,2,1,2};
    auto a=fence_horizontal_vertical_strokes(p,q);
    assert(a && a->moves==3);
}
~~~

## 成立する理由

不足高を $h_i=Q_i-P_i$ とする。各列に使う横の回数を $x_i$ と固定すると、各高さ $k$ について $x_i\ge k$ の連続区間を一回ずつ塗ればよい。この横回数は最小である：左端と各境界の正の増分だけ新しい区間を始める必要がある。$x_i<h_i$ の列だけ最後に縦で仕上げる。

区間で全列を縦にする解は、区間長と同じ手数で済む。それ以外では横だけで仕上がる列が少なくとも一本ある。したがって区間の最小不足高 $m$ 以下の各段には横が少なくとも一本存在する。その段を区間全体に広げても、横の本数も縦が必要な列数も増えない。よってまず $m$ 段を通し、左右の残りを独立に解いてよい。この二択を最小 Cartesian 木で下から計算し、選んだ手を根から復元する。

元問題：[Codeforces 448C: Painting Fence](https://codeforces.com/problemset/problem/448/C)。初期高はすべて 0。公式の 3 例をローカルテストに含む。
