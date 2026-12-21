---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_sequence.cpp
    title: tests/daily_sequence.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SlidingWindowExtrema.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SlidingWindowExtrema.hpp
  bundledCode: "#line 2 \"daily/algorithm/SlidingWindowExtrema.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SlidingWindowExtrema.hpp.html\n\
    #include <cstddef>\n#include <deque>\n#include <functional>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nenum class WindowTie { first, last\
    \ };\n\n// One index for each full window. less<> selects minima, greater<> maxima.\n\
    template<class Seq, class Better = std::less<>>\nstd::vector<std::size_t> sliding_argbest(const\
    \ Seq& a, std::size_t width,\n                                          Better\
    \ better = {}, WindowTie tie = WindowTie::first) {\n    if (!width) throw std::invalid_argument(\"\
    window width must be positive\");\n    std::vector<std::size_t> out;\n    if (width\
    \ > a.size()) return out;\n    out.reserve(a.size()-width+1);\n    std::deque<std::size_t>\
    \ q;\n    for (std::size_t i=0; i<a.size(); ++i) {\n        if (i>=width && q.front()==i-width)\
    \ q.pop_front();\n        while (!q.empty() && (tie == WindowTie::first ? better(a[i],a[q.back()])\n\
    \                                                       : !better(a[q.back()],a[i])))\
    \ q.pop_back();\n        q.push_back(i);\n        if (i>=width-1) out.push_back(q.front());\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SlidingWindowExtrema.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SlidingWindowExtrema.hpp.html\n\
    #include <cstddef>\n#include <deque>\n#include <functional>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nenum class WindowTie { first, last\
    \ };\n\n// One index for each full window. less<> selects minima, greater<> maxima.\n\
    template<class Seq, class Better = std::less<>>\nstd::vector<std::size_t> sliding_argbest(const\
    \ Seq& a, std::size_t width,\n                                          Better\
    \ better = {}, WindowTie tie = WindowTie::first) {\n    if (!width) throw std::invalid_argument(\"\
    window width must be positive\");\n    std::vector<std::size_t> out;\n    if (width\
    \ > a.size()) return out;\n    out.reserve(a.size()-width+1);\n    std::deque<std::size_t>\
    \ q;\n    for (std::size_t i=0; i<a.size(); ++i) {\n        if (i>=width && q.front()==i-width)\
    \ q.pop_front();\n        while (!q.empty() && (tie == WindowTie::first ? better(a[i],a[q.back()])\n\
    \                                                       : !better(a[q.back()],a[i])))\
    \ q.pop_back();\n        q.push_back(i);\n        if (i>=width-1) out.push_back(q.front());\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SlidingWindowExtrema.hpp
  requiredBy:
  - tests/daily_sequence.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SlidingWindowExtrema.hpp
layout: document
title: "\u56FA\u5B9A\u5E45\u306E\u5168\u533A\u9593\u306E\u6700\u5C0F\u30FB\u6700\u5927\
  \u4F4D\u7F6E"
---

数列と正の幅 $W$ に対して、長さ $W$ の各連続区間で最小値または最大値を取る添字を求める。

## API

名前空間は `eez::daily`。

- `sliding_argbest(a, width, better={}, tie=WindowTie::first)`：出力の $l$ 番目は窓 $[l,l+W)$ を代表する**元の列の添字**。
- 既定は最小値かつ同値なら最左。`std::greater<>{}` で最大値、`WindowTie::last` で同値の最右を選ぶ。
- 幅が列長を超える場合は空。幅 $0$ は `std::invalid_argument`。値そのものは戻った添字で入力を引きます。比較関数は狭義弱順序であることが必要です。比較が両方向とも偽となる要素を同着とするので、要素自体が等しくなくても同着になり得ます。

~~~cpp
#include "daily/algorithm/SlidingWindowExtrema.hpp"
#include <cassert>
#include <string>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> a{4,1,1,3,0};
    assert((sliding_argbest(a,3)==std::vector<std::size_t>{1,1,4}));
    auto r=sliding_argbest(a,3,std::less<>{},WindowTie::last);
    assert((r==std::vector<std::size_t>{2,2,4}));
}
~~~

## 計算量

候補を単調な deque で管理し、期限切れの先頭と、後続要素に負ける末尾を除く。各要素は一度ずつ挿入・削除される。時間 $O(N)$、出力を除く作業領域 $O(W)$。$W>N$ のときは列を走査せず定数時間です。

## 検証

長さ 0〜8 の 3 値列を全列挙し、全窓幅・大小・左優先と右優先の結果を直接走査と照合した。
