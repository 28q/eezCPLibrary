---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_plane_and_rook.cpp
    title: tests/daily_plane_and_rook.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/RectangleOverlapCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/RectangleOverlapCount.hpp
  bundledCode: "#line 2 \"daily/geometry/RectangleOverlapCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/RectangleOverlapCount.hpp.html\n\
    #line 2 \"daily/data-structure/FenwickTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class T>\nclass FenwickTree\
    \ {\n    std::vector<T> tree_;\n    static std::size_t lowbit(std::size_t n) {\
    \ return n & (std::size_t(0) - n); }\n\npublic:\n    using size_type = std::size_t;\n\
    \    explicit FenwickTree(size_type n) : tree_(n, T{}) {}\n    explicit FenwickTree(std::vector<T>\
    \ values) : tree_(std::move(values)) {\n        for (size_type i = 1; i <= size();\
    \ ++i) {\n            const auto step = lowbit(i);\n            if (step <= size()\
    \ - i) tree_[i + step - 1] += tree_[i - 1];\n        }\n    }\n    size_type size()\
    \ const noexcept { return tree_.size(); }\n    void add(size_type i, const T&\
    \ value) {\n        if (i >= size()) throw std::out_of_range(\"Fenwick index\"\
    );\n        for (++i;;) {\n            tree_[i - 1] += value;\n            const\
    \ auto step = lowbit(i);\n            if (step > size() - i) break;\n        \
    \    i += step;\n        }\n    }\n    T prefix_sum(size_type r) const {\n   \
    \     if (r > size()) throw std::out_of_range(\"Fenwick prefix\");\n        T\
    \ result{};\n        for (; r; r -= lowbit(r)) result += tree_[r - 1];\n     \
    \   return result;\n    }\n    T sum(size_type l, size_type r) const {\n     \
    \   if (l > r) throw std::out_of_range(\"Fenwick range\");\n        return prefix_sum(r)\
    \ - prefix_sum(l);\n    }\n    T get(size_type i) const {\n        if (i >= size())\
    \ throw std::out_of_range(\"Fenwick index\");\n        return sum(i, i + 1);\n\
    \    }\n    void set(size_type i, const T& value) { add(i, value - get(i)); }\n\
    \n    // First i with prefix_sum(i+1) >= target; size() if none.\n    // Point\
    \ values must all be nonnegative and prefix sums must not overflow.\n    size_type\
    \ lower_bound(const T& target) const {\n        if (!(T{} < target)) return 0;\n\
    \        size_type i = 0;\n        T sum{};\n        for (auto step = std::bit_floor(size());\
    \ step; step >>= 1) {\n            if (step > size() - i) continue;\n        \
    \    T next = sum + tree_[i + step - 1];\n            if (next < target) {\n \
    \               i += step;\n                sum = std::move(next);\n         \
    \   }\n        }\n        return i;\n    }\n};\n\ntemplate<class T>\nclass RangeFenwickTree\
    \ {\n    static std::vector<T> differences(const std::vector<T>& a, bool weighted)\
    \ {\n        std::vector<T> d = a;\n        for (std::size_t i = a.size(); i >\
    \ 1; --i) d[i - 1] = a[i - 1] - a[i - 2];\n        if (weighted)\n           \
    \ for (std::size_t i = 0; i < d.size(); ++i) d[i] = d[i] * T(i);\n        return\
    \ d;\n    }\n    FenwickTree<T> diff_, weighted_;\n    void endpoint(std::size_t\
    \ i, const T& value) {\n        if (i == size()) return;\n        diff_.add(i,\
    \ value);\n        weighted_.add(i, value * T(i));\n    }\n\npublic:\n    using\
    \ size_type = std::size_t;\n    explicit RangeFenwickTree(size_type n) : diff_(n),\
    \ weighted_(n) {}\n    explicit RangeFenwickTree(const std::vector<T>& a)\n  \
    \      : diff_(differences(a, false)), weighted_(differences(a, true)) {}\n  \
    \  size_type size() const noexcept { return diff_.size(); }\n    void add(size_type\
    \ l, size_type r, const T& value) {\n        if (l > r || r > size()) throw std::out_of_range(\"\
    RangeFenwick range\");\n        if (l == r) return;\n        endpoint(l, value);\n\
    \        if (r != size()) endpoint(r, T{} - value);\n    }\n    T prefix_sum(size_type\
    \ r) const { return diff_.prefix_sum(r) * T(r) - weighted_.prefix_sum(r); }\n\
    \    T sum(size_type l, size_type r) const {\n        if (l > r) throw std::out_of_range(\"\
    RangeFenwick range\");\n        return prefix_sum(r) - prefix_sum(l);\n    }\n\
    \    T get(size_type i) const {\n        if (i >= size()) throw std::out_of_range(\"\
    RangeFenwick index\");\n        return sum(i, i + 1);\n    }\n};\n\n} // namespace\
    \ eez::daily\n#line 4 \"daily/geometry/RectangleOverlapCount.hpp\"\n#include <algorithm>\n\
    #line 6 \"daily/geometry/RectangleOverlapCount.hpp\"\n#include <cstdint>\n#include\
    \ <limits>\n#include <span>\n#line 10 \"daily/geometry/RectangleOverlapCount.hpp\"\
    \n#include <tuple>\n#line 12 \"daily/geometry/RectangleOverlapCount.hpp\"\n\n\
    namespace eez::daily {\n\nstruct OverlapRectangle { std::int64_t xl,xr,yl,yr;\
    \ };\nstruct RectangleOverlapCounts {\n    std::uint64_t pairs;\n    std::vector<std::uint64_t>\
    \ by_rectangle;\n};\n\n// Half-open rectangles. Touching edges or vertices do\
    \ not count.\ninline RectangleOverlapCounts rectangle_overlap_count(std::span<const\
    \ OverlapRectangle> rectangles) {\n    using I=std::int64_t;\n    using U=std::uint64_t;\n\
    \    struct Event { I x; bool open; std::size_t id; };\n    std::vector<I> ys;\n\
    \    std::vector<Event> events;\n    for(std::size_t i=0;i<rectangles.size();++i){\n\
    \        auto [xl,xr,yl,yr]=rectangles[i];\n        if(xl>xr||yl>yr)throw std::invalid_argument(\"\
    reversed rectangle bounds\");\n        if(xl==xr||yl==yr)continue;\n        ys.push_back(yl);ys.push_back(yr);\n\
    \        events.push_back({xl,true,i});events.push_back({xr,false,i});\n    }\n\
    \    std::sort(ys.begin(),ys.end());\n    ys.erase(std::unique(ys.begin(),ys.end()),ys.end());\n\
    \    std::sort(events.begin(),events.end(),[](auto a,auto b){\n        return\
    \ std::tie(a.x,a.open,a.id)<std::tie(b.x,b.open,b.id);\n    });\n    struct Counts\
    \ {\n        FenwickTree<U> lower,upper;\n        explicit Counts(std::size_t\
    \ n):lower(n),upper(n){}\n        void add(std::size_t l,std::size_t r,U change){lower.add(l,change);upper.add(r,change);}\n\
    \        U overlap(std::size_t l,std::size_t r)const{return lower.prefix_sum(r)-upper.prefix_sum(l+1);}\n\
    \    };\n    Counts active(ys.size()), seen(ys.size());\n    RectangleOverlapCounts\
    \ out{0,std::vector<U>(rectangles.size())};\n    std::vector<U> at_open(rectangles.size());\n\
    \    for(auto [x,open,id]:events){\n        (void)x;\n        const auto l=std::lower_bound(ys.begin(),ys.end(),rectangles[id].yl)-ys.begin();\n\
    \        const auto r=std::lower_bound(ys.begin(),ys.end(),rectangles[id].yr)-ys.begin();\n\
    \        if(open){\n            auto v=active.overlap(l,r);\n            if(v>std::numeric_limits<U>::max()-out.pairs)\n\
    \                throw std::overflow_error(\"rectangle overlap count\");\n   \
    \         out.pairs+=v;out.by_rectangle[id]=v;\n            active.add(l,r,1);seen.add(l,r,1);\n\
    \            at_open[id]=seen.overlap(l,r);\n        }else{\n            out.by_rectangle[id]+=seen.overlap(l,r)-at_open[id];\n\
    \            active.add(l,r,U(0)-1);\n        }\n    }\n    return out;\n}\n\n\
    } // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/RectangleOverlapCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/RectangleOverlapCount.hpp.html\n\
    #include \"../data-structure/FenwickTree.hpp\"\n#include <algorithm>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nstruct OverlapRectangle { std::int64_t xl,xr,yl,yr; };\nstruct RectangleOverlapCounts\
    \ {\n    std::uint64_t pairs;\n    std::vector<std::uint64_t> by_rectangle;\n\
    };\n\n// Half-open rectangles. Touching edges or vertices do not count.\ninline\
    \ RectangleOverlapCounts rectangle_overlap_count(std::span<const OverlapRectangle>\
    \ rectangles) {\n    using I=std::int64_t;\n    using U=std::uint64_t;\n    struct\
    \ Event { I x; bool open; std::size_t id; };\n    std::vector<I> ys;\n    std::vector<Event>\
    \ events;\n    for(std::size_t i=0;i<rectangles.size();++i){\n        auto [xl,xr,yl,yr]=rectangles[i];\n\
    \        if(xl>xr||yl>yr)throw std::invalid_argument(\"reversed rectangle bounds\"\
    );\n        if(xl==xr||yl==yr)continue;\n        ys.push_back(yl);ys.push_back(yr);\n\
    \        events.push_back({xl,true,i});events.push_back({xr,false,i});\n    }\n\
    \    std::sort(ys.begin(),ys.end());\n    ys.erase(std::unique(ys.begin(),ys.end()),ys.end());\n\
    \    std::sort(events.begin(),events.end(),[](auto a,auto b){\n        return\
    \ std::tie(a.x,a.open,a.id)<std::tie(b.x,b.open,b.id);\n    });\n    struct Counts\
    \ {\n        FenwickTree<U> lower,upper;\n        explicit Counts(std::size_t\
    \ n):lower(n),upper(n){}\n        void add(std::size_t l,std::size_t r,U change){lower.add(l,change);upper.add(r,change);}\n\
    \        U overlap(std::size_t l,std::size_t r)const{return lower.prefix_sum(r)-upper.prefix_sum(l+1);}\n\
    \    };\n    Counts active(ys.size()), seen(ys.size());\n    RectangleOverlapCounts\
    \ out{0,std::vector<U>(rectangles.size())};\n    std::vector<U> at_open(rectangles.size());\n\
    \    for(auto [x,open,id]:events){\n        (void)x;\n        const auto l=std::lower_bound(ys.begin(),ys.end(),rectangles[id].yl)-ys.begin();\n\
    \        const auto r=std::lower_bound(ys.begin(),ys.end(),rectangles[id].yr)-ys.begin();\n\
    \        if(open){\n            auto v=active.overlap(l,r);\n            if(v>std::numeric_limits<U>::max()-out.pairs)\n\
    \                throw std::overflow_error(\"rectangle overlap count\");\n   \
    \         out.pairs+=v;out.by_rectangle[id]=v;\n            active.add(l,r,1);seen.add(l,r,1);\n\
    \            at_open[id]=seen.overlap(l,r);\n        }else{\n            out.by_rectangle[id]+=seen.overlap(l,r)-at_open[id];\n\
    \            active.add(l,r,U(0)-1);\n        }\n    }\n    return out;\n}\n\n\
    } // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/geometry/RectangleOverlapCount.hpp
  requiredBy:
  - tests/daily_plane_and_rook.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/RectangleOverlapCount.hpp
layout: document
title: "\u8EF8\u5E73\u884C\u9577\u65B9\u5F62\u306E\u91CD\u306A\u308A\u7D44\u3068\u9577\
  \u65B9\u5F62\u3054\u3068\u306E\u76F8\u624B\u6570"
---

軸平行長方形の列に対して、正の面積で重なる組の総数と、各長方形が重なる相手の数を求める。

## API

- `rectangle_overlap_count(rectangles)`：`pairs` に順序を区別しない組数、`by_rectangle[i]` に長方形 $i$ と重なる他の番号の数を返す。どちらも符号なし64ビットで、総組数の超過は `std::overflow_error`。
- `OverlapRectangle{xl,xr,yl,yr}` は半開区間の直積。空の長方形は重なりなし。逆転区間は空扱いせず `std::invalid_argument`。
- 座標は符号付き64ビットの全範囲。辺・頂点だけが接するときは数えない。同一長方形も入力番号が違えば区別する。

座標を圧縮し、現在の区間とこれまでに現れた区間を走査線に沿って集計する。同じ $x$ では終了を開始より先に処理して辺の接触を除く。入力 $N$ 件の検査と結果領域は $O(N)$。正の面積の長方形が $P\ge2$ 個なら、追加の掃引・整列は時間 $O(P\log P)$。

## 適用例

「配置された長方形の衝突グラフを列挙せずに、辺数と各頂点の次数だけを求める」。
