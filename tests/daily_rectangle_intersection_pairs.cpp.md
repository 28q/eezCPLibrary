---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':warning:'
    path: daily/geometry/RectangleIntersectionPairs.hpp
    title: "\u4EA4\u308F\u308B\u9577\u65B9\u5F62\u306E\u7D44\u306E\u5217\u6319"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/RectangleIntersectionPairs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/RectangleIntersectionPairs.hpp.html\n\
    #line 2 \"daily/data-structure/SegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTree.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nnamespace segment_tree_detail\
    \ {\ninline std::size_t leaves(std::size_t n) {\n    constexpr auto limit = std::bit_floor(std::numeric_limits<std::size_t>::max()\
    \ / 2);\n    if (n > limit) throw std::length_error(\"segment tree size\");\n\
    \    return std::bit_ceil(n ? n : std::size_t(1));\n}\n}\n\ntemplate<class S,\
    \ class Op>\nclass SegmentTree {\n    using I = std::size_t;\n    I n_, base_;\n\
    \    S identity_;\n    [[no_unique_address]] Op op_;\n    std::vector<S> tree_;\n\
    \n    void pull(I k) { tree_[k] = op_(tree_[2 * k], tree_[2 * k + 1]); }\n   \
    \ void check(I l, I r) const {\n        if (l > r || r > n_) throw std::out_of_range(\"\
    segment tree range\");\n    }\n\npublic:\n    SegmentTree(I n, S identity, Op\
    \ op)\n        : n_(n), base_(segment_tree_detail::leaves(n)), identity_(std::move(identity)),\n\
    \          op_(std::move(op)), tree_(2 * base_, identity_) {}\n    SegmentTree(std::vector<S>\
    \ a, S identity, Op op)\n        : SegmentTree(a.size(), std::move(identity),\
    \ std::move(op)) {\n        for (I i = 0; i < n_; ++i) tree_[base_ + i] = std::move(a[i]);\n\
    \        for (I k = base_; --k;) pull(k);\n    }\n\n    I size() const noexcept\
    \ { return n_; }\n    S get(I i) const {\n        if (i >= n_) throw std::out_of_range(\"\
    segment tree index\");\n        return tree_[base_ + i];\n    }\n    void set(I\
    \ i, S value) {\n        if (i >= n_) throw std::out_of_range(\"segment tree index\"\
    );\n        tree_[i += base_] = std::move(value);\n        while (i >>= 1) pull(i);\n\
    \    }\n    S fold(I l, I r) const {\n        check(l, r);\n        S left = identity_,\
    \ right = identity_;\n        for (l += base_, r += base_; l < r; l >>= 1, r >>=\
    \ 1) {\n            if (l & 1) left = op_(left, tree_[l++]);\n            if (r\
    \ & 1) right = op_(tree_[--r], right);\n        }\n        return op_(left, right);\n\
    \    }\n    S all_fold() const { return tree_[1]; }\n\n    // The predicate accepts\
    \ the identity and is monotone as the range grows.\n    template<class Pred>\n\
    \    I max_right(I l, Pred ok) const {\n        check(l, n_);\n        if (!ok(identity_))\
    \ throw std::invalid_argument(\"segment tree predicate\");\n        if (l == n_)\
    \ return n_;\n        S acc = identity_;\n        l += base_;\n        do {\n\
    \            while (!(l & 1)) l >>= 1;\n            S value = op_(acc, tree_[l]);\n\
    \            if (!ok(value)) {\n                while (l < base_) {\n        \
    \            l *= 2;\n                    value = op_(acc, tree_[l]);\n      \
    \              if (ok(value)) { acc = std::move(value); ++l; }\n             \
    \   }\n                return l - base_;\n            }\n            acc = std::move(value);\n\
    \            ++l;\n        } while (!std::has_single_bit(l));\n        return\
    \ n_;\n    }\n    template<class Pred>\n    I min_left(I r, Pred ok) const {\n\
    \        check(0, r);\n        if (!ok(identity_)) throw std::invalid_argument(\"\
    segment tree predicate\");\n        if (!r) return 0;\n        S acc = identity_;\n\
    \        r += base_;\n        do {\n            --r;\n            while (r > 1\
    \ && (r & 1)) r >>= 1;\n            S value = op_(tree_[r], acc);\n          \
    \  if (!ok(value)) {\n                while (r < base_) {\n                  \
    \  r = 2 * r + 1;\n                    value = op_(tree_[r], acc);\n         \
    \           if (ok(value)) { acc = std::move(value); --r; }\n                }\n\
    \                return r + 1 - base_;\n            }\n            acc = std::move(value);\n\
    \        } while (!std::has_single_bit(r));\n        return 0;\n    }\n};\n\n\
    } // namespace eez::daily\n#line 4 \"daily/geometry/RectangleIntersectionPairs.hpp\"\
    \n#include <algorithm>\n#line 6 \"daily/geometry/RectangleIntersectionPairs.hpp\"\
    \n#include <cstdint>\n#include <functional>\n#include <queue>\n#include <span>\n\
    #line 11 \"daily/geometry/RectangleIntersectionPairs.hpp\"\n#include <type_traits>\n\
    #line 14 \"daily/geometry/RectangleIntersectionPairs.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct IntersectionRectangle { std::int64_t xl,xr,yl,yr; };\nenum class\
    \ RectangleIntersectionMode { closed, positive_area };\n\n// emit(i,j) with i<j.\
    \ Stop with a false return from emit; void always continues.\ntemplate<class Emit>\n\
    bool enumerate_rectangle_intersections(std::span<const IntersectionRectangle>\
    \ boxes,Emit&& emit,\n        RectangleIntersectionMode mode=RectangleIntersectionMode::closed)\
    \ {\n    using Z=std::size_t;\n    using I=std::int64_t;\n    const bool strict=mode==RectangleIntersectionMode::positive_area;\n\
    \    std::vector<Z> by_x,by_y,pos(boxes.size());\n    by_x.reserve(boxes.size());\n\
    \    for (Z i=0;i<boxes.size();++i) {\n        auto b=boxes[i];\n        if (b.xl>b.xr\
    \ || b.yl>b.yr) throw std::invalid_argument(\"inverted rectangle\");\n       \
    \ if (!strict || (b.xl!=b.xr && b.yl!=b.yr)) by_x.push_back(i);\n    }\n    by_y=by_x;\n\
    \    std::sort(by_x.begin(),by_x.end(),[&](Z a,Z b) { return boxes[a].xl<boxes[b].xl;\
    \ });\n    std::sort(by_y.begin(),by_y.end(),[&](Z a,Z b) { return boxes[a].yl<boxes[b].yl;\
    \ });\n    for (Z i=0;i<by_y.size();++i) pos[by_y[i]]=i;\n\n    struct End { bool\
    \ active=false; I value=0; };\n    auto max=[](End a,End b) {\n        return\
    \ !a.active || (b.active && b.value>a.value)?b:a;\n    };\n    SegmentTree<End,decltype(max)>\
    \ active(by_y.size(),End{},max);\n    using Event=std::pair<I,Z>; // x-right,\
    \ y-rank\n    std::priority_queue<Event,std::vector<Event>,std::greater<>> expires;\n\
    \    auto beyond=[strict](I lo,I hi) { return strict?lo>=hi:lo>hi; };\n    for\
    \ (auto i:by_x) {\n        const auto b=boxes[i];\n        while (!expires.empty()\
    \ && beyond(b.xl,expires.top().first)) {\n            active.set(expires.top().second,End{});\n\
    \            expires.pop();\n        }\n        auto below=[&](End end) { return\
    \ !end.active || beyond(b.yl,end.value); };\n        for (Z y=0;;++y) {\n    \
    \        y=active.max_right(y,below);\n            if (y==by_y.size()) break;\n\
    \            const Z j=by_y[y];\n            if (beyond(boxes[j].yl,b.yr)) break;\n\
    \            const auto a=std::min(i,j), c=std::max(i,j);\n            if constexpr\
    \ (std::is_void_v<std::invoke_result_t<Emit&,Z,Z>>) std::invoke(emit,a,c);\n \
    \           else if (!std::invoke(emit,a,c)) return false;\n        }\n      \
    \  active.set(pos[i],End{true,b.yr});\n        expires.emplace(b.xr,pos[i]);\n\
    \    }\n    return true;\n}\n\n} // namespace eez::daily\n#line 2 \"tests/daily_rectangle_intersection_pairs.cpp\"\
    \n#include <cassert>\n#line 4 \"tests/daily_rectangle_intersection_pairs.cpp\"\
    \n#include <random>\n#line 6 \"tests/daily_rectangle_intersection_pairs.cpp\"\n\
    \nusing namespace eez::daily;\nusing P=std::pair<std::size_t,std::size_t>;\nvoid\
    \ check(const std::vector<IntersectionRectangle>& r,bool strict) {\n    std::vector<P>\
    \ want, got;\n    for (std::size_t i=0;i<r.size();++i) for (auto j=i+1;j<r.size();++j)\
    \ {\n        auto xl=std::max(r[i].xl,r[j].xl), xr=std::min(r[i].xr,r[j].xr);\n\
    \        auto yl=std::max(r[i].yl,r[j].yl), yr=std::min(r[i].yr,r[j].yr);\n  \
    \      if (strict ? (xl<xr && yl<yr) : (xl<=xr && yl<=yr)) want.emplace_back(i,j);\n\
    \    }\n    const auto mode=strict?RectangleIntersectionMode::positive_area:RectangleIntersectionMode::closed;\n\
    \    assert(enumerate_rectangle_intersections(r,[&](auto i,auto j){got.emplace_back(i,j);},mode));\n\
    \    std::sort(got.begin(),got.end());\n    assert(got==want);\n    if (!want.empty())\
    \ {\n        int calls=0;\n        assert(!enumerate_rectangle_intersections(r,[&](auto\
    \ i,auto j) {\n            assert(std::binary_search(want.begin(),want.end(),P(i,j)));\n\
    \            ++calls;\n            return false;\n        },mode));\n        assert(calls==1);\n\
    \    }\n}\nint main() {\n    std::mt19937 rng(641);\n    for (int t=0;t<4600;++t)\
    \ {\n        std::vector<IntersectionRectangle> boxes(rng()%40);\n        for\
    \ (auto& b:boxes) {\n            int x=int(rng()%15)-7,y=int(rng()%15)-7;\n  \
    \          b={x,x+int(rng()%7),y,y+int(rng()%7)};\n        }\n        check(boxes,false);\
    \ check(boxes,true);\n    }\n    const auto lo=std::numeric_limits<std::int64_t>::min(),hi=std::numeric_limits<std::int64_t>::max();\n\
    \    const std::vector<IntersectionRectangle> extreme={\n        {lo,lo,lo,lo},{lo,hi,lo,hi},{lo,hi,lo,hi},{hi,hi,hi,hi},{lo,lo,hi,hi},\n\
    \        {lo,hi,lo,lo},{lo,hi,hi,hi},{hi,hi,lo,hi},{lo,hi,-1,1}};\n    check(extreme,false);\
    \ check(extreme,true);\n    std::vector<IntersectionRectangle> disjoint(200000);\n\
    \    for (int i=0;i<200000;++i) disjoint[i]={0,1,i*2,i*2+1};\n    assert(enumerate_rectangle_intersections(disjoint,[](auto,auto){assert(false);}));\n\
    \    const std::vector<IntersectionRectangle> dense(200000,{0,1,0,1});\n    int\
    \ seen=0;\n    assert(!enumerate_rectangle_intersections(dense,[&](auto,auto){return\
    \ ++seen<2000;}));\n    assert(seen==2000);\n    const std::vector<IntersectionRectangle>\
    \ bad={{1,0,0,1}};\n    try { enumerate_rectangle_intersections(bad,[](auto,auto){});\
    \ assert(false); }\n    catch (const std::invalid_argument&) {}\n}\n"
  code: "#include \"../daily/geometry/RectangleIntersectionPairs.hpp\"\n#include <cassert>\n\
    #include <limits>\n#include <random>\n#include <vector>\n\nusing namespace eez::daily;\n\
    using P=std::pair<std::size_t,std::size_t>;\nvoid check(const std::vector<IntersectionRectangle>&\
    \ r,bool strict) {\n    std::vector<P> want, got;\n    for (std::size_t i=0;i<r.size();++i)\
    \ for (auto j=i+1;j<r.size();++j) {\n        auto xl=std::max(r[i].xl,r[j].xl),\
    \ xr=std::min(r[i].xr,r[j].xr);\n        auto yl=std::max(r[i].yl,r[j].yl), yr=std::min(r[i].yr,r[j].yr);\n\
    \        if (strict ? (xl<xr && yl<yr) : (xl<=xr && yl<=yr)) want.emplace_back(i,j);\n\
    \    }\n    const auto mode=strict?RectangleIntersectionMode::positive_area:RectangleIntersectionMode::closed;\n\
    \    assert(enumerate_rectangle_intersections(r,[&](auto i,auto j){got.emplace_back(i,j);},mode));\n\
    \    std::sort(got.begin(),got.end());\n    assert(got==want);\n    if (!want.empty())\
    \ {\n        int calls=0;\n        assert(!enumerate_rectangle_intersections(r,[&](auto\
    \ i,auto j) {\n            assert(std::binary_search(want.begin(),want.end(),P(i,j)));\n\
    \            ++calls;\n            return false;\n        },mode));\n        assert(calls==1);\n\
    \    }\n}\nint main() {\n    std::mt19937 rng(641);\n    for (int t=0;t<4600;++t)\
    \ {\n        std::vector<IntersectionRectangle> boxes(rng()%40);\n        for\
    \ (auto& b:boxes) {\n            int x=int(rng()%15)-7,y=int(rng()%15)-7;\n  \
    \          b={x,x+int(rng()%7),y,y+int(rng()%7)};\n        }\n        check(boxes,false);\
    \ check(boxes,true);\n    }\n    const auto lo=std::numeric_limits<std::int64_t>::min(),hi=std::numeric_limits<std::int64_t>::max();\n\
    \    const std::vector<IntersectionRectangle> extreme={\n        {lo,lo,lo,lo},{lo,hi,lo,hi},{lo,hi,lo,hi},{hi,hi,hi,hi},{lo,lo,hi,hi},\n\
    \        {lo,hi,lo,lo},{lo,hi,hi,hi},{hi,hi,lo,hi},{lo,hi,-1,1}};\n    check(extreme,false);\
    \ check(extreme,true);\n    std::vector<IntersectionRectangle> disjoint(200000);\n\
    \    for (int i=0;i<200000;++i) disjoint[i]={0,1,i*2,i*2+1};\n    assert(enumerate_rectangle_intersections(disjoint,[](auto,auto){assert(false);}));\n\
    \    const std::vector<IntersectionRectangle> dense(200000,{0,1,0,1});\n    int\
    \ seen=0;\n    assert(!enumerate_rectangle_intersections(dense,[&](auto,auto){return\
    \ ++seen<2000;}));\n    assert(seen==2000);\n    const std::vector<IntersectionRectangle>\
    \ bad={{1,0,0,1}};\n    try { enumerate_rectangle_intersections(bad,[](auto,auto){});\
    \ assert(false); }\n    catch (const std::invalid_argument&) {}\n}\n"
  dependsOn:
  - daily/geometry/RectangleIntersectionPairs.hpp
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: tests/daily_rectangle_intersection_pairs.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_rectangle_intersection_pairs.cpp
layout: document
redirect_from:
- /library/tests/daily_rectangle_intersection_pairs.cpp
- /library/tests/daily_rectangle_intersection_pairs.cpp.html
title: tests/daily_rectangle_intersection_pairs.cpp
---
