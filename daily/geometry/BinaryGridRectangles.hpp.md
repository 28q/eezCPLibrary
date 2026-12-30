---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/MonotoneNeighbors.hpp
    title: "\u5DE6\u53F3\u306E\u6700\u8FD1\u508D\u3068\u30D2\u30B9\u30C8\u30B0\u30E9\
      \u30E0\u306E\u6700\u5927\u9577\u65B9\u5F62"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_grid_and_lattice.cpp
    title: tests/daily_grid_and_lattice.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/BinaryGridRectangles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/BinaryGridRectangles.hpp
  bundledCode: "#line 2 \"daily/geometry/BinaryGridRectangles.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/BinaryGridRectangles.hpp.html\n\
    #line 2 \"daily/algorithm/MonotoneNeighbors.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneNeighbors.hpp.html\n\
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
    \ eez::daily\n#line 9 \"daily/geometry/BinaryGridRectangles.hpp\"\n\nnamespace\
    \ eez::daily {\n\nstruct BinaryGridRectangleStats {\n    std::uint64_t count =\
    \ 0, max_area = 0;\n    std::size_t top = 0, bottom = 0, left = 0, right = 0;\n\
    };\n\ninline BinaryGridRectangleStats binary_grid_rectangles(\n    const std::vector<std::vector<bool>>&\
    \ cells) {\n    using U = std::uint64_t;\n    constexpr U max = std::numeric_limits<U>::max();\n\
    \    const auto w = cells.empty() ? 0 : cells[0].size();\n    std::vector<U> heights(w);\n\
    \    struct Run { U height, width; };\n    std::vector<Run> stack;\n    stack.reserve(w);\n\
    \    BinaryGridRectangleStats ans;\n    for (std::size_t i = 0; i < cells.size();\
    \ ++i) {\n        if (cells[i].size() != w) throw std::invalid_argument(\"ragged\
    \ binary grid\");\n        stack.clear();\n        U endings = 0;\n        for\
    \ (std::size_t j = 0; j < w; ++j) {\n            const U h = heights[j] = cells[i][j]\
    \ ? heights[j] + 1 : 0;\n            U width = 1;\n            while (!stack.empty()\
    \ && stack.back().height >= h) {\n                auto [old_height, old_width]\
    \ = stack.back();\n                stack.pop_back();\n                endings\
    \ -= old_height * old_width;\n                width += old_width;\n          \
    \  }\n            if (h && width > (max-endings)/h)\n                throw std::overflow_error(\"\
    binary grid rectangle count overflow\");\n            endings += h*width;\n  \
    \          if (ans.count > max-endings)\n                throw std::overflow_error(\"\
    binary grid rectangle count overflow\");\n            ans.count += endings;\n\
    \            stack.push_back({h, width});\n        }\n        auto r = largest_histogram_rectangle(heights);\n\
    \        if (r.area > ans.max_area) {\n            ans.max_area = r.area;\n  \
    \          ans.top = i+1-r.height;\n            ans.bottom = i+1;\n          \
    \  ans.left = r.left;\n            ans.right = r.right;\n        }\n    }\n  \
    \  return ans;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/BinaryGridRectangles.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/BinaryGridRectangles.hpp.html\n\
    #include \"../algorithm/MonotoneNeighbors.hpp\"\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nstruct BinaryGridRectangleStats {\n    std::uint64_t count =\
    \ 0, max_area = 0;\n    std::size_t top = 0, bottom = 0, left = 0, right = 0;\n\
    };\n\ninline BinaryGridRectangleStats binary_grid_rectangles(\n    const std::vector<std::vector<bool>>&\
    \ cells) {\n    using U = std::uint64_t;\n    constexpr U max = std::numeric_limits<U>::max();\n\
    \    const auto w = cells.empty() ? 0 : cells[0].size();\n    std::vector<U> heights(w);\n\
    \    struct Run { U height, width; };\n    std::vector<Run> stack;\n    stack.reserve(w);\n\
    \    BinaryGridRectangleStats ans;\n    for (std::size_t i = 0; i < cells.size();\
    \ ++i) {\n        if (cells[i].size() != w) throw std::invalid_argument(\"ragged\
    \ binary grid\");\n        stack.clear();\n        U endings = 0;\n        for\
    \ (std::size_t j = 0; j < w; ++j) {\n            const U h = heights[j] = cells[i][j]\
    \ ? heights[j] + 1 : 0;\n            U width = 1;\n            while (!stack.empty()\
    \ && stack.back().height >= h) {\n                auto [old_height, old_width]\
    \ = stack.back();\n                stack.pop_back();\n                endings\
    \ -= old_height * old_width;\n                width += old_width;\n          \
    \  }\n            if (h && width > (max-endings)/h)\n                throw std::overflow_error(\"\
    binary grid rectangle count overflow\");\n            endings += h*width;\n  \
    \          if (ans.count > max-endings)\n                throw std::overflow_error(\"\
    binary grid rectangle count overflow\");\n            ans.count += endings;\n\
    \            stack.push_back({h, width});\n        }\n        auto r = largest_histogram_rectangle(heights);\n\
    \        if (r.area > ans.max_area) {\n            ans.max_area = r.area;\n  \
    \          ans.top = i+1-r.height;\n            ans.bottom = i+1;\n          \
    \  ans.left = r.left;\n            ans.right = r.right;\n        }\n    }\n  \
    \  return ans;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/MonotoneNeighbors.hpp
  isVerificationFile: false
  path: daily/geometry/BinaryGridRectangles.hpp
  requiredBy:
  - tests/daily_grid_and_lattice.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/BinaryGridRectangles.hpp
layout: document
title: "\u4E8C\u5024\u683C\u5B50\u306E\u5168\u8981\u7D20 1 \u306E\u9577\u65B9\u5F62\
  \u306E\u500B\u6570\u30FB\u6700\u5927\u9762\u7A4D"
---

真偽値の長方形グリッドに対して、全マスが真の非空長方形の総数と、最大面積を持つそのような長方形を求める。

## API

- `eez::daily::binary_grid_rectangles(cells)`：`count` が総数、`max_area` がマス数で測った最大面積。どちらも `uint64_t`。
  復元した長方形は0始まりで、行の半開区間 `[top,bottom)` と列の半開区間 `[left,right)` の直積。
  最大面積が複数ならその一つで、特定の座標順は保証しない。真のマスがなければ、空の入力や列幅0を含め、すべての値が0。

`cells` は `vector<vector<bool>>`。行長が異なれば `invalid_argument`。総数が `UINT64_MAX` を超えれば `overflow_error`。

時間 $O(HW)$、追加領域 $O(W)$。列幅 $0$ でも行の検査に $O(H)$。
各行を下端とする高さ配列を順次更新し、単調スタックで部分区間の最小値の総和と最大面積を求める。

## 使用例

~~~cpp
#include "daily/geometry/BinaryGridRectangles.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::vector<bool>> a{ {true, true}, {true, false}};
    const auto result = binary_grid_rectangles(a);
    assert(result.count == 5 && result.max_area == 2);
    assert((result.bottom-result.top)*(result.right-result.left) == 2);
}
~~~
