---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_cyclic_and_interval_dp.cpp
    title: tests/daily_cyclic_and_interval_dp.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/IntervalPointQuotaCover.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/IntervalPointQuotaCover.hpp
  bundledCode: "#line 2 \"daily/optimization/IntervalPointQuotaCover.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/IntervalPointQuotaCover.hpp.html\n\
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
    \ eez::daily\n#line 4 \"daily/optimization/IntervalPointQuotaCover.hpp\"\n#include\
    \ <algorithm>\n#line 6 \"daily/optimization/IntervalPointQuotaCover.hpp\"\n#include\
    \ <cassert>\n#line 8 \"daily/optimization/IntervalPointQuotaCover.hpp\"\n#include\
    \ <cstdint>\n#include <optional>\n#include <span>\n#line 14 \"daily/optimization/IntervalPointQuotaCover.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct IntervalPointQuota { std::int64_t left,right;std::uint64_t\
    \ minimum; };\nstruct IntervalPointCover {\n    std::uint64_t count;\n    std::vector<std::pair<std::int64_t,std::int64_t>>\
    \ ranges;\n};\n\ninline std::optional<IntervalPointCover> interval_point_quota_cover(std::span<const\
    \ IntervalPointQuota> quotas) {\n    using I=std::int64_t;using U=std::uint64_t;\n\
    \    std::vector<IntervalPointQuota> tasks;\n    std::vector<I> positions;\n \
    \   for(auto x:quotas){\n        if(x.left>x.right)throw std::invalid_argument(\"\
    reversed point quota interval\");\n        if(x.minimum>U(x.right)-U(x.left))return\
    \ std::nullopt;\n        if(x.minimum){\n            tasks.push_back(x);positions.push_back(x.left);positions.push_back(x.right);\n\
    \        }\n    }\n    if(tasks.empty())return IntervalPointCover{0,{}};\n   \
    \ std::sort(tasks.begin(),tasks.end(),[](auto x,auto y){return x.right<y.right;});\n\
    \    std::sort(positions.begin(),positions.end());\n    positions.erase(std::unique(positions.begin(),positions.end()),positions.end());\n\
    \    const auto n=positions.size()-1;\n    FenwickTree<U> selected(n);\n    std::vector<U>\
    \ amounts(n);\n    std::vector<std::size_t> previous(n+1);\n    for(std::size_t\
    \ i=0;i<=n;++i)previous[i]=i;\n    const auto find=[&](std::size_t p){\n     \
    \   while(previous[p]!=p){previous[p]=previous[previous[p]];p=previous[p];}\n\
    \        return p;\n    };\n    IntervalPointCover ans{0,{}};\n    for(auto x:tasks){\n\
    \        auto l=std::size_t(std::lower_bound(positions.begin(),positions.end(),x.left)-positions.begin());\n\
    \        auto r=std::size_t(std::lower_bound(positions.begin(),positions.end(),x.right)-positions.begin());\n\
    \        const auto present=selected.sum(l,r);\n        if(present>=x.minimum)continue;\n\
    \        auto need=x.minimum-present;\n        for(auto p=find(r);need;p=find(p)){\n\
    \            assert(p>l);\n            const auto j=p-1;\n            const auto\
    \ length=U(positions[j+1])-U(positions[j]);\n            const auto take=std::min(need,length-amounts[j]);\n\
    \            need-=take;amounts[j]+=take;ans.count+=take;\n            selected.add(j,take);\n\
    \            if(amounts[j]==length)previous[p]=find(p-1);\n        }\n    }\n\
    \    for(std::size_t i=0;i<n;++i)if(amounts[i]){\n        const auto left=std::bit_cast<I>(U(positions[i+1])-amounts[i]),right=positions[i+1];\n\
    \        if(!ans.ranges.empty()&&ans.ranges.back().second==left)ans.ranges.back().second=right;\n\
    \        else ans.ranges.emplace_back(left,right);\n    }\n    return ans;\n}\n\
    \n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/IntervalPointQuotaCover.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/IntervalPointQuotaCover.hpp.html\n\
    #include \"../data-structure/FenwickTree.hpp\"\n#include <algorithm>\n#include\
    \ <bit>\n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nstruct IntervalPointQuota { std::int64_t\
    \ left,right;std::uint64_t minimum; };\nstruct IntervalPointCover {\n    std::uint64_t\
    \ count;\n    std::vector<std::pair<std::int64_t,std::int64_t>> ranges;\n};\n\n\
    inline std::optional<IntervalPointCover> interval_point_quota_cover(std::span<const\
    \ IntervalPointQuota> quotas) {\n    using I=std::int64_t;using U=std::uint64_t;\n\
    \    std::vector<IntervalPointQuota> tasks;\n    std::vector<I> positions;\n \
    \   for(auto x:quotas){\n        if(x.left>x.right)throw std::invalid_argument(\"\
    reversed point quota interval\");\n        if(x.minimum>U(x.right)-U(x.left))return\
    \ std::nullopt;\n        if(x.minimum){\n            tasks.push_back(x);positions.push_back(x.left);positions.push_back(x.right);\n\
    \        }\n    }\n    if(tasks.empty())return IntervalPointCover{0,{}};\n   \
    \ std::sort(tasks.begin(),tasks.end(),[](auto x,auto y){return x.right<y.right;});\n\
    \    std::sort(positions.begin(),positions.end());\n    positions.erase(std::unique(positions.begin(),positions.end()),positions.end());\n\
    \    const auto n=positions.size()-1;\n    FenwickTree<U> selected(n);\n    std::vector<U>\
    \ amounts(n);\n    std::vector<std::size_t> previous(n+1);\n    for(std::size_t\
    \ i=0;i<=n;++i)previous[i]=i;\n    const auto find=[&](std::size_t p){\n     \
    \   while(previous[p]!=p){previous[p]=previous[previous[p]];p=previous[p];}\n\
    \        return p;\n    };\n    IntervalPointCover ans{0,{}};\n    for(auto x:tasks){\n\
    \        auto l=std::size_t(std::lower_bound(positions.begin(),positions.end(),x.left)-positions.begin());\n\
    \        auto r=std::size_t(std::lower_bound(positions.begin(),positions.end(),x.right)-positions.begin());\n\
    \        const auto present=selected.sum(l,r);\n        if(present>=x.minimum)continue;\n\
    \        auto need=x.minimum-present;\n        for(auto p=find(r);need;p=find(p)){\n\
    \            assert(p>l);\n            const auto j=p-1;\n            const auto\
    \ length=U(positions[j+1])-U(positions[j]);\n            const auto take=std::min(need,length-amounts[j]);\n\
    \            need-=take;amounts[j]+=take;ans.count+=take;\n            selected.add(j,take);\n\
    \            if(amounts[j]==length)previous[p]=find(p-1);\n        }\n    }\n\
    \    for(std::size_t i=0;i<n;++i)if(amounts[i]){\n        const auto left=std::bit_cast<I>(U(positions[i+1])-amounts[i]),right=positions[i+1];\n\
    \        if(!ans.ranges.empty()&&ans.ranges.back().second==left)ans.ranges.back().second=right;\n\
    \        else ans.ranges.emplace_back(left,right);\n    }\n    return ans;\n}\n\
    \n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/optimization/IntervalPointQuotaCover.hpp
  requiredBy:
  - tests/daily_cyclic_and_interval_dp.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/IntervalPointQuotaCover.hpp
layout: document
title: "\u533A\u9593\u3054\u3068\u306E\u6700\u4F4E\u70B9\u6570\u3092\u6E80\u305F\u3059\
  \u6700\u5C0F\u6574\u6570\u70B9\u96C6\u5408"
---

整数端点の半開区間と各区間で必要な最低点数に対して、全条件を満たす相異なる整数点の集合の最小点数と、その集合を求める。

## API

- `eez::daily::interval_point_quota_cover(quotas)`：`IntervalPointQuota{left,right,minimum}` で区間 $[l,r)$ に少なくとも `minimum` 点を要求する。同じ点は複数の区間で数えられる。
- 結果の `count` は最小点数。`ranges` は選んだ集合を表す、左端昇順で互いに重ならない半開区間の列。連続する区間は結合済みなので、各点を列挙せずに取得できる。
- 端点は `int64_t` 全域、個数は `uint64_t`。$l=r$ は空区間。$l>r$ は `invalid_argument`。
  ある区間の要求数が区間内の全整数点数より大きければ `nullopt` を返し、残りの条件は検査しない。
  条件が空、または全要求数が0の場合は空集合を返す（逆転した区間は不可）。

## 計算量

右端が早い条件から、必要な分だけ未選択の右端側の点を追加する。
条件数 $N>0$ に対し時間 $O(N\log N)$、空間 $O(N)$。選択する点が多くても出力区間数は $O(N)$。

~~~cpp
#include "daily/optimization/IntervalPointQuotaCover.hpp"
#include <array>
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::array quotas{IntervalPointQuota{-3, 1, 2}, IntervalPointQuota{-1, 3, 2}};
    const auto answer = interval_point_quota_cover(quotas);
    assert(answer && answer->count == 2 && answer->ranges.size() == 1);
    assert(answer->ranges[0].first == -1 && answer->ranges[0].second == 1);
}
~~~
