---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/geometry/BinaryGridRectangles.hpp
    title: "\u4E8C\u5024\u683C\u5B50\u306E\u5168\u8981\u7D20 1 \u306E\u9577\u65B9\u5F62\
      \u306E\u500B\u6570\u30FB\u6700\u5927\u9762\u7A4D"
  - icon: ':warning:'
    path: tests/daily_grid_and_lattice.cpp
    title: tests/daily_grid_and_lattice.cpp
  - icon: ':warning:'
    path: tests/daily_sequence.cpp
    title: tests/daily_sequence.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneNeighbors.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneNeighbors.hpp
  bundledCode: "#line 2 \"daily/algorithm/MonotoneNeighbors.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneNeighbors.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <stdexcept>\n#include <type_traits>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nenum class NeighborSide { left, right };\nenum class NeighborOrder { strict,\
    \ or_equal };\n\n// Missing neighbors use a.size(). better selects smaller or\
    \ larger elements.\ntemplate<class Seq, class Better = std::less<>>\nstd::vector<std::size_t>\
    \ nearest_better(const Seq& a, NeighborSide side,\n    NeighborOrder order = NeighborOrder::strict,\
    \ Better better = {}) {\n    const auto n = a.size();\n    std::vector<std::size_t>\
    \ ans(n,n), st;\n    for (std::size_t t=0; t<n; ++t) {\n        auto i = side\
    \ == NeighborSide::left ? t : n-1-t;\n        while (!st.empty() && (order==NeighborOrder::strict\
    \ ? !better(a[st.back()],a[i])\n                                             \
    \                : better(a[i],a[st.back()]))) st.pop_back();\n        if (!st.empty())\
    \ ans[i]=st.back();\n        st.push_back(i);\n    }\n    return ans;\n}\n\nstruct\
    \ HistogramRectangle {\n    std::size_t left=0, right=0;  // half-open [left,right)\n\
    \    std::uint64_t height=0, area=0;\n};\ntemplate<class Seq>\nHistogramRectangle\
    \ largest_histogram_rectangle(const Seq& h) {\n    using T = std::remove_cvref_t<decltype(h[0])>;\n\
    \    static_assert(std::is_integral_v<T> && sizeof(T)<=8);\n    HistogramRectangle\
    \ ans;\n    std::vector<std::size_t> st;\n    auto flush = [&](std::size_t r)\
    \ {\n        const auto height = static_cast<std::uint64_t>(h[st.back()]);\n \
    \       st.pop_back();\n        const auto l = st.empty() ? 0 : st.back()+1;\n\
    \        const auto width = r-l;\n        if (height > std::numeric_limits<std::uint64_t>::max()/width)\n\
    \            throw std::overflow_error(\"histogram area exceeds uint64_t\");\n\
    \        if (height*width>ans.area) ans={l,r,height,height*width};\n    };\n \
    \   for (std::size_t i=0; i<h.size(); ++i) {\n        if constexpr (std::is_signed_v<T>)\
    \ if (h[i]<0) throw std::invalid_argument(\"negative height\");\n        while\
    \ (!st.empty() && h[st.back()]>=h[i]) flush(i);\n        st.push_back(i);\n  \
    \  }\n    while (!st.empty()) flush(h.size());\n    return ans;\n}\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneNeighbors.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneNeighbors.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <stdexcept>\n#include <type_traits>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nenum class NeighborSide { left, right };\nenum class NeighborOrder { strict,\
    \ or_equal };\n\n// Missing neighbors use a.size(). better selects smaller or\
    \ larger elements.\ntemplate<class Seq, class Better = std::less<>>\nstd::vector<std::size_t>\
    \ nearest_better(const Seq& a, NeighborSide side,\n    NeighborOrder order = NeighborOrder::strict,\
    \ Better better = {}) {\n    const auto n = a.size();\n    std::vector<std::size_t>\
    \ ans(n,n), st;\n    for (std::size_t t=0; t<n; ++t) {\n        auto i = side\
    \ == NeighborSide::left ? t : n-1-t;\n        while (!st.empty() && (order==NeighborOrder::strict\
    \ ? !better(a[st.back()],a[i])\n                                             \
    \                : better(a[i],a[st.back()]))) st.pop_back();\n        if (!st.empty())\
    \ ans[i]=st.back();\n        st.push_back(i);\n    }\n    return ans;\n}\n\nstruct\
    \ HistogramRectangle {\n    std::size_t left=0, right=0;  // half-open [left,right)\n\
    \    std::uint64_t height=0, area=0;\n};\ntemplate<class Seq>\nHistogramRectangle\
    \ largest_histogram_rectangle(const Seq& h) {\n    using T = std::remove_cvref_t<decltype(h[0])>;\n\
    \    static_assert(std::is_integral_v<T> && sizeof(T)<=8);\n    HistogramRectangle\
    \ ans;\n    std::vector<std::size_t> st;\n    auto flush = [&](std::size_t r)\
    \ {\n        const auto height = static_cast<std::uint64_t>(h[st.back()]);\n \
    \       st.pop_back();\n        const auto l = st.empty() ? 0 : st.back()+1;\n\
    \        const auto width = r-l;\n        if (height > std::numeric_limits<std::uint64_t>::max()/width)\n\
    \            throw std::overflow_error(\"histogram area exceeds uint64_t\");\n\
    \        if (height*width>ans.area) ans={l,r,height,height*width};\n    };\n \
    \   for (std::size_t i=0; i<h.size(); ++i) {\n        if constexpr (std::is_signed_v<T>)\
    \ if (h[i]<0) throw std::invalid_argument(\"negative height\");\n        while\
    \ (!st.empty() && h[st.back()]>=h[i]) flush(i);\n        st.push_back(i);\n  \
    \  }\n    while (!st.empty()) flush(h.size());\n    return ans;\n}\n\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MonotoneNeighbors.hpp
  requiredBy:
  - tests/daily_grid_and_lattice.cpp
  - tests/daily_sequence.cpp
  - daily/geometry/BinaryGridRectangles.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MonotoneNeighbors.hpp
layout: document
title: "\u5DE6\u53F3\u306E\u6700\u8FD1\u508D\u3068\u30D2\u30B9\u30C8\u30B0\u30E9\u30E0\
  \u306E\u6700\u5927\u9577\u65B9\u5F62"
---

数列に対して、各位置より小さい要素のうち左または右の最近傍を求める。
また、幅 $1$ の柱を並べたヒストグラムに対して、内接する最大面積の長方形を求める。

## API

名前空間は `eez::daily`。

- `nearest_better(a, side, order=NeighborOrder::strict, better={})`：既定は各位置より真に小さい最も近い位置。`NeighborSide::left` / `right` で方向を選ぶ。`size_t` の添字を入力と同じ順で返す。存在しなければ $N$。`or_equal` でも位置自身は候補にしない。
- `NeighborOrder::or_equal` は同値も候補に含める（`better` がどちら向きにも偽となる値を同値とする）。大きい側を探すときは `std::greater<>{}`。比較は狭義弱順序とします。
- `largest_histogram_rectangle(h)`：幅 $1$ の非負整数の柱について、長方形の半開区間 `[left,right)`、高さ `height`、面積 `area` を返す。最適解が複数なら一つ。空の入力を含め、最大面積が $0$ なら区間・高さ・面積はすべて $0$。
- 列は `size()` と $0$ 始まり添字で読み出せること。高さは 64 ビット以下の整数、出力の高さと面積は `uint64_t`。負なら `std::invalid_argument`、最大面積が `uint64_t` の上限を超えると `std::overflow_error`。

~~~cpp
#include "daily/algorithm/MonotoneNeighbors.hpp"
#include <cassert>
#include <string>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> h{2,1,5,6,2,3};
    auto r=largest_histogram_rectangle(h);
    assert(r.left==2 && r.right==4 && r.height==5 && r.area==10);
    auto p=nearest_better(h,NeighborSide::left);
    assert(p[1]==h.size() && p[3]==2);
}
~~~

## 計算量

単調スタックでは各添字を一度ずつ積み、最大一度だけ捨てる。長方形では高さが下がる位置で候補の右端を確定する。各関数の時間・空間はいずれも $O(N)$。

## 検証

長さ 0〜8 の 3 値列を全列挙。左右・大小・同値の全組合せを直接探索と、最大長方形を全区間列挙と照合した。空、負の高さ、64 ビット面積の境界も確認した。
