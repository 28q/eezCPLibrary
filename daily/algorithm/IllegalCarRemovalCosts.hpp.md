---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_10.cpp
    title: tests/sequence_transforms/range_10.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IllegalCarRemovalCosts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IllegalCarRemovalCosts.hpp
  bundledCode: "#line 2 \"daily/algorithm/IllegalCarRemovalCosts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IllegalCarRemovalCosts.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct IllegalRemovalPlan {\n    std::int64_t cost;\n\
    \    std::size_t prefix, suffix;\n    std::vector<std::size_t> inside;\n};\n//\
    \ Remove a first / last item at fixed prices or any marked interior item at its\
    \ price.\ninline std::optional<IllegalRemovalPlan> illegal_car_removal_costs(std::span<const\
    \ int> marked,\n                                                             \
    \      int front, int back,\n                                                \
    \                   std::span<const int> inner) {\n    if (front < 0 || back <\
    \ 0 || marked.size() != inner.size())\n        return std::nullopt;\n    if (marked.size()\
    \ > std::size_t(std::numeric_limits<int>::max()))\n        throw std::length_error(\"\
    car length\");\n    const int n = int(marked.size());\n    std::int64_t sum =\
    \ 0, best_left = 0, left_total = 0, right_total = 0;\n    for (int i = 0; i <\
    \ n; ++i) {\n        if ((marked[i] != 0 && marked[i] != 1) || inner[i] < 0)\n\
    \            return std::nullopt;\n        right_total += marked[i] ? std::min(back,\
    \ inner[i]) : back;\n    }\n    std::int64_t answer = right_total;\n    int l\
    \ = 0, win_l = 0, win_r = 0;\n    for (int r = 1; r <= n; ++r) {\n        const\
    \ int m = marked[r - 1];\n        sum += m ? inner[r - 1] : 0;\n        left_total\
    \ += m ? std::min(front, inner[r - 1]) : front;\n        right_total -= m ? std::min(back,\
    \ inner[r - 1]) : back;\n        const auto term = left_total - sum;\n       \
    \ if (term < best_left) {\n            best_left = term;\n            l = r;\n\
    \        }\n        const auto c = best_left + sum + right_total;\n        if\
    \ (c < answer) {\n            answer = c;\n            win_l = l;\n          \
    \  win_r = r;\n        }\n    }\n    IllegalRemovalPlan out{answer, std::size_t(win_l),\
    \ std::size_t(n - win_r), {}};\n    // First remove every ID in inside at its\
    \ individual price, then trim all\n    // surviving items of the original prefix/suffix\
    \ spans from those ends.\n    for (int i = 0; i < n; ++i)\n        if (marked[i])\
    \ {\n            if ((i < win_l && inner[i] < front) || (i >= win_r && inner[i]\
    \ < back) ||\n                (win_l <= i && i < win_r))\n                out.inside.push_back(std::size_t(i));\n\
    \        }\n    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IllegalCarRemovalCosts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IllegalCarRemovalCosts.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct IllegalRemovalPlan {\n    std::int64_t cost;\n\
    \    std::size_t prefix, suffix;\n    std::vector<std::size_t> inside;\n};\n//\
    \ Remove a first / last item at fixed prices or any marked interior item at its\
    \ price.\ninline std::optional<IllegalRemovalPlan> illegal_car_removal_costs(std::span<const\
    \ int> marked,\n                                                             \
    \      int front, int back,\n                                                \
    \                   std::span<const int> inner) {\n    if (front < 0 || back <\
    \ 0 || marked.size() != inner.size())\n        return std::nullopt;\n    if (marked.size()\
    \ > std::size_t(std::numeric_limits<int>::max()))\n        throw std::length_error(\"\
    car length\");\n    const int n = int(marked.size());\n    std::int64_t sum =\
    \ 0, best_left = 0, left_total = 0, right_total = 0;\n    for (int i = 0; i <\
    \ n; ++i) {\n        if ((marked[i] != 0 && marked[i] != 1) || inner[i] < 0)\n\
    \            return std::nullopt;\n        right_total += marked[i] ? std::min(back,\
    \ inner[i]) : back;\n    }\n    std::int64_t answer = right_total;\n    int l\
    \ = 0, win_l = 0, win_r = 0;\n    for (int r = 1; r <= n; ++r) {\n        const\
    \ int m = marked[r - 1];\n        sum += m ? inner[r - 1] : 0;\n        left_total\
    \ += m ? std::min(front, inner[r - 1]) : front;\n        right_total -= m ? std::min(back,\
    \ inner[r - 1]) : back;\n        const auto term = left_total - sum;\n       \
    \ if (term < best_left) {\n            best_left = term;\n            l = r;\n\
    \        }\n        const auto c = best_left + sum + right_total;\n        if\
    \ (c < answer) {\n            answer = c;\n            win_l = l;\n          \
    \  win_r = r;\n        }\n    }\n    IllegalRemovalPlan out{answer, std::size_t(win_l),\
    \ std::size_t(n - win_r), {}};\n    // First remove every ID in inside at its\
    \ individual price, then trim all\n    // surviving items of the original prefix/suffix\
    \ spans from those ends.\n    for (int i = 0; i < n; ++i)\n        if (marked[i])\
    \ {\n            if ((i < win_l && inner[i] < front) || (i >= win_r && inner[i]\
    \ < back) ||\n                (win_l <= i && i < win_r))\n                out.inside.push_back(std::size_t(i));\n\
    \        }\n    return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IllegalCarRemovalCosts.hpp
  requiredBy:
  - tests/sequence_transforms/range_10.cpp
  timestamp: '2026-12-25 02:39:24+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IllegalCarRemovalCosts.hpp
layout: document
title: "\u4E21\u7AEF\u524A\u9664\u3068\u500B\u5225\u9664\u53BB\u3092\u4F7F\u3044\u5206\
  \u3051\u3066\u5168\u3066\u306E\u5370\u3092\u53D6\u308A\u9664\u304F"
---

二値列を両端から各定額で取り除くか、内部の 1 を位置別単価で取り除き、印 1 を全てなくす。 最小費用、左右から刈る元の範囲の長さ、個別費用で先に消す元添字。

## API

`eez::daily::illegal_car_removal_costs(marked,front,back,inner)`

費用は非負。inside にある元添字を個別料金で先に消し、元の接頭辞 prefix・接尾辞 suffix のうち残った点をそれぞれ端から消す。個別除去は位置に関係なく使える。不正値・長さ不一致は std::nullopt。

**計算量：** 左端右端と内部除去の費用を累積して $O(N)$ 時間、出力込み $O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/IllegalCarRemovalCosts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,0,1},c{3,3,3};
    auto a=illegal_car_removal_costs(p,1,1,c);
    assert(a && a->cost==2);
}
~~~

## 成立する理由

両端から処理する部分を接頭辞と接尾辞にまとめられる。内側消去が先行しても、その点が後で両端の消去範囲に入る場合は「端に露出した点をその個別価格で消す」方が安いことがある。したがって各端側の印には端価格と個別価格の安い方を使い、中央では全ての印を個別に処理する。中央の右端ごとに最適左端の費用を接頭最小値として更新する。
