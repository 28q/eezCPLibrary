---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':warning:'
    path: daily/geometry/ManhattanDistancePairs.hpp
    title: "\u30DE\u30F3\u30CF\u30C3\u30BF\u30F3\u8DDD\u96E2\u304C\u95BE\u5024\u4EE5\
      \u4E0B\u306E\u70B9\u5BFE\u6570\u3068\u9806\u4F4D\u9078\u629E"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/ManhattanDistancePairs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ManhattanDistancePairs.hpp.html\n\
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
    \ eez::daily\n#line 4 \"daily/geometry/ManhattanDistancePairs.hpp\"\n#include\
    \ <algorithm>\n#line 6 \"daily/geometry/ManhattanDistancePairs.hpp\"\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n#line 13\
    \ \"daily/geometry/ManhattanDistancePairs.hpp\"\n\nnamespace eez::daily {\n\n\
    class ManhattanDistancePairs {\npublic:\n    using I=std::int64_t;\n    using\
    \ U=std::uint64_t;\n    struct Point { I x,y; };\nprivate:\n    struct Entry {\
    \ I x; std::size_t y; };\n    std::vector<Entry> by_x_;\n    std::vector<I> ys_;\n\
    \    U total_=0,diameter_=0;\n\n    static U gap(I hi,I lo) { return U(hi)-U(lo);\
    \ }\n    U scan(U radius,U cutoff) const {\n        if (radius>=diameter_) return\
    \ total_;\n        std::vector<std::pair<std::size_t,std::size_t>> ranges(ys_.size());\n\
    \        for (std::size_t i=0,l=0,r=0;i<ys_.size();++i) {\n            while (gap(ys_[i],ys_[l])>radius)\
    \ ++l;\n            while (r<ys_.size() && (r<=i || gap(ys_[r],ys_[i])<=radius))\
    \ ++r;\n            ranges[i]={l,r};\n        }\n        FenwickTree<I> active(ys_.size());\n\
    \        U ans=0;\n        for (std::size_t l=0,r=0;r<by_x_.size();++r) {\n  \
    \          while (gap(by_x_[r].x,by_x_[l].x)>radius) active.add(by_x_[l++].y,-1);\n\
    \            const auto j=by_x_[r].y;\n            const auto [lo,hi]=ranges[j];\n\
    \            ans+=U(active.sum(lo,hi));\n            if (ans>=cutoff) return ans;\n\
    \            active.add(j,1);\n        }\n        return ans;\n    }\npublic:\n\
    \    explicit ManhattanDistancePairs(std::span<const Point> points) {\n      \
    \  static_assert(std::numeric_limits<std::size_t>::digits<=64);\n        const\
    \ U n=points.size();\n        if (n>1) {\n            const U a=n%2?n:n/2,b=n%2?(n-1)/2:n-1;\n\
    \            if (a>std::numeric_limits<U>::max()/b)\n                throw std::length_error(\"\
    too many Manhattan distance pairs\");\n            total_=a*b;\n        }\n  \
    \      ys_.reserve(points.size());\n        by_x_.reserve(points.size());\n  \
    \      for (auto [x,y]:points) {\n            constexpr I bound=(I{1}<<62)-1;\n\
    \            if (x < -bound || x > bound || y < -bound || y > bound)\n       \
    \         throw std::out_of_range(\"Manhattan distance coordinate out of range\"\
    );\n            ys_.push_back(x-y);\n        }\n        if (points.empty()) return;\n\
    \        std::sort(ys_.begin(),ys_.end());\n        ys_.erase(std::unique(ys_.begin(),ys_.end()),ys_.end());\n\
    \        for (auto [x,y]:points) {\n            const auto j=std::lower_bound(ys_.begin(),ys_.end(),x-y)-ys_.begin();\n\
    \            by_x_.push_back({x+y,std::size_t(j)});\n        }\n        std::sort(by_x_.begin(),by_x_.end(),[](Entry\
    \ x,Entry y){return x.x<y.x;});\n        diameter_=std::max(gap(by_x_.back().x,by_x_.front().x),gap(ys_.back(),ys_.front()));\n\
    \    }\n    U pairs() const { return total_; }\n    U count_at_most(U radius)\
    \ const { return scan(radius,total_); }\n\n    std::optional<U> kth(U k) const\
    \ {\n        if (k>=total_) return std::nullopt;\n        U lo=0,hi=diameter_;\n\
    \        while (lo<hi) {\n            const U mid=lo+(hi-lo)/2;\n            if\
    \ (scan(mid,k+1)>k) hi=mid;\n            else lo=mid+1;\n        }\n        return\
    \ lo;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_manhattan_distance_pairs.cpp\"\
    \n#include <cassert>\n#include <random>\nusing M=eez::daily::ManhattanDistancePairs;\n\
    using I=M::I;\nusing U=M::U;\n\nU dist(M::Point a,M::Point b) {\n    auto diff=[](I\
    \ x,I y){return x>=y?U(x)-U(y):U(y)-U(x);};\n    return diff(a.x,b.x)+diff(a.y,b.y);\n\
    }\nvoid check(const std::vector<M::Point>& p) {\n    const M index(p);\n    std::vector<U>\
    \ d;\n    for (std::size_t i=0;i<p.size();++i)\n        for (auto j=i+1;j<p.size();++j)\
    \ d.push_back(dist(p[i],p[j]));\n    std::sort(d.begin(),d.end());\n    assert(index.pairs()==d.size());\n\
    \    assert(index.count_at_most(std::numeric_limits<U>::max())==d.size());\n \
    \   assert(!index.kth(d.size()));\n    for (std::size_t k=0;k<d.size();++k) {\n\
    \        const auto x=d[k];\n        if (k%3==0 || k+1==d.size()) assert(index.kth(k)==x);\n\
    \        assert(index.count_at_most(x)==U(std::upper_bound(d.begin(),d.end(),x)-d.begin()));\n\
    \        if (x) assert(index.count_at_most(x-1)==U(std::lower_bound(d.begin(),d.end(),x)-d.begin()));\n\
    \    }\n}\nint main() {\n    std::mt19937 rng(12893);\n    for (int t=0;t<5200;++t)\
    \ {\n        std::vector<M::Point> p(rng()%19);\n        for (auto& x:p) x={int(rng()%17)-8,int(rng()%17)-8};\n\
    \        check(p);\n    }\n    constexpr I b=(I{1}<<62)-1;\n    check({ {-b,-b},{b,b},{-b,b},{b,-b},{-b,-b},{0,0},{1,1}\
    \ });\n    bool bad=false;\n    try {\n        const M::Point outside[]={{b+1,0}};\n\
    \        M rejected(outside);\n    } catch (const std::out_of_range&) { bad=true;\
    \ }\n    assert(bad);\n    constexpr U n=100000,r=1899;\n    std::vector<M::Point>\
    \ line(n);\n    for (U i=0;i<n;++i) line[i]={I(i),0};\n    const M dense(line);\n\
    \    auto total=[&](U d){return d*n-d*(d+1)/2;};\n    assert(dense.count_at_most(r)==total(r));\n\
    \    assert(dense.kth(total(r)-1)==r);\n    assert(dense.kth(total(r))==r+1);\n\
    }\n"
  code: "#include \"../daily/geometry/ManhattanDistancePairs.hpp\"\n#include <cassert>\n\
    #include <random>\nusing M=eez::daily::ManhattanDistancePairs;\nusing I=M::I;\n\
    using U=M::U;\n\nU dist(M::Point a,M::Point b) {\n    auto diff=[](I x,I y){return\
    \ x>=y?U(x)-U(y):U(y)-U(x);};\n    return diff(a.x,b.x)+diff(a.y,b.y);\n}\nvoid\
    \ check(const std::vector<M::Point>& p) {\n    const M index(p);\n    std::vector<U>\
    \ d;\n    for (std::size_t i=0;i<p.size();++i)\n        for (auto j=i+1;j<p.size();++j)\
    \ d.push_back(dist(p[i],p[j]));\n    std::sort(d.begin(),d.end());\n    assert(index.pairs()==d.size());\n\
    \    assert(index.count_at_most(std::numeric_limits<U>::max())==d.size());\n \
    \   assert(!index.kth(d.size()));\n    for (std::size_t k=0;k<d.size();++k) {\n\
    \        const auto x=d[k];\n        if (k%3==0 || k+1==d.size()) assert(index.kth(k)==x);\n\
    \        assert(index.count_at_most(x)==U(std::upper_bound(d.begin(),d.end(),x)-d.begin()));\n\
    \        if (x) assert(index.count_at_most(x-1)==U(std::lower_bound(d.begin(),d.end(),x)-d.begin()));\n\
    \    }\n}\nint main() {\n    std::mt19937 rng(12893);\n    for (int t=0;t<5200;++t)\
    \ {\n        std::vector<M::Point> p(rng()%19);\n        for (auto& x:p) x={int(rng()%17)-8,int(rng()%17)-8};\n\
    \        check(p);\n    }\n    constexpr I b=(I{1}<<62)-1;\n    check({ {-b,-b},{b,b},{-b,b},{b,-b},{-b,-b},{0,0},{1,1}\
    \ });\n    bool bad=false;\n    try {\n        const M::Point outside[]={{b+1,0}};\n\
    \        M rejected(outside);\n    } catch (const std::out_of_range&) { bad=true;\
    \ }\n    assert(bad);\n    constexpr U n=100000,r=1899;\n    std::vector<M::Point>\
    \ line(n);\n    for (U i=0;i<n;++i) line[i]={I(i),0};\n    const M dense(line);\n\
    \    auto total=[&](U d){return d*n-d*(d+1)/2;};\n    assert(dense.count_at_most(r)==total(r));\n\
    \    assert(dense.kth(total(r)-1)==r);\n    assert(dense.kth(total(r))==r+1);\n\
    }\n"
  dependsOn:
  - daily/geometry/ManhattanDistancePairs.hpp
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: tests/daily_manhattan_distance_pairs.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_manhattan_distance_pairs.cpp
layout: document
redirect_from:
- /library/tests/daily_manhattan_distance_pairs.cpp
- /library/tests/daily_manhattan_distance_pairs.cpp.html
title: tests/daily_manhattan_distance_pairs.cpp
---
