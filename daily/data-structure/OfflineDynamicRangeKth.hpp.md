---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_temporal_rank_ranges.cpp
    title: tests/daily_temporal_rank_ranges.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/OfflineDynamicRangeKth.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OfflineDynamicRangeKth.hpp
  bundledCode: "#line 2 \"daily/data-structure/OfflineDynamicRangeKth.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/OfflineDynamicRangeKth.hpp.html\n\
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
    \ eez::daily\n#line 4 \"daily/data-structure/OfflineDynamicRangeKth.hpp\"\n#include\
    \ <algorithm>\n#line 6 \"daily/data-structure/OfflineDynamicRangeKth.hpp\"\n#include\
    \ <cstdint>\n#include <functional>\n#include <limits>\n#include <span>\n#line\
    \ 11 \"daily/data-structure/OfflineDynamicRangeKth.hpp\"\n#include <type_traits>\n\
    #line 13 \"daily/data-structure/OfflineDynamicRangeKth.hpp\"\n#include <variant>\n\
    #line 15 \"daily/data-structure/OfflineDynamicRangeKth.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct RangeKthQuery {std::size_t l,r,k;};\ntemplate<class T> struct RangeKthSet\
    \ {std::size_t position;T key;};\ntemplate<class T> using RangeKthOperation=std::variant<RangeKthSet<T>,RangeKthQuery>;\n\
    \ntemplate<class T,class Less=std::less<T>>\nstd::vector<T> offline_dynamic_range_kth(const\
    \ std::vector<T>& initial,\n        std::span<const RangeKthOperation<std::type_identity_t<T>>>\
    \ operations, Less less={}) {\n    using S=std::size_t;\n    using I=std::int64_t;\n\
    \    struct Event {S left,right,k,id;int delta;}; // delta != 0: position, key,\
    \ _, _\n    if(initial.size()>static_cast<S>(std::numeric_limits<I>::max()))\n\
    \        throw std::length_error(\"offline_dynamic_range_kth size\");\n    std::vector<T>\
    \ keys=initial;\n    for(const auto& q:operations)if(auto p=std::get_if<RangeKthSet<T>>(&q))keys.push_back(p->key);\n\
    \    std::sort(keys.begin(),keys.end(),less);\n    keys.erase(std::unique(keys.begin(),keys.end(),[&](const\
    \ T& a,const T& b){\n        return !less(a,b)&&!less(b,a);\n    }),keys.end());\n\
    \    auto rank=[&](const T& key){return static_cast<S>(std::lower_bound(keys.begin(),keys.end(),key,less)-keys.begin());};\n\
    \    std::vector<S> current(initial.size()),answers;\n    std::vector<Event> events;\n\
    \    for(S i=0;i<initial.size();++i){current[i]=rank(initial[i]);events.push_back({i,current[i],0,0,1});}\n\
    \    for(const auto& q:operations){\n        if(auto p=std::get_if<RangeKthSet<T>>(&q)){\n\
    \            if(p->position>=initial.size())throw std::out_of_range(\"offline_dynamic_range_kth\
    \ point\");\n            S v=rank(p->key),old=current[p->position];\n        \
    \    if(old!=v){\n                events.push_back({p->position,old,0,0,-1});\n\
    \                events.push_back({p->position,v,0,0,1});\n                current[p->position]=v;\n\
    \            }\n        }else{\n            const auto [l,r,k]=std::get<RangeKthQuery>(q);\n\
    \            if(l>=r||r>initial.size()||k>=r-l)throw std::out_of_range(\"offline_dynamic_range_kth\
    \ query\");\n            events.push_back({l,r,k,answers.size(),0});answers.push_back(0);\n\
    \        }\n    }\n    if(answers.empty())return {};\n    FenwickTree<I> bit(initial.size());\n\
    \    auto go=[&](auto&& self,S l,S r,std::vector<Event> a,S query_count)->void{\n\
    \        if(!query_count)return;\n        if(r-l==1){\n            for(auto e:a)if(!e.delta)answers[e.id]=l;\n\
    \            return;\n        }\n        S m=l+(r-l)/2, count_left=0;\n      \
    \  std::vector<Event> low,high;\n        for(auto e:a){\n            if(e.delta){\n\
    \                if(e.right<m){bit.add(e.left,e.delta);low.push_back(e);}\n  \
    \              else high.push_back(e);\n            }else{\n                S\
    \ count=static_cast<S>(bit.sum(e.left,e.right));\n                if(e.k<count){low.push_back(e);++count_left;}\n\
    \                else{e.k-=count;high.push_back(e);}\n            }\n        }\n\
    \        for(auto e:low)if(e.delta)bit.add(e.left,-e.delta);\n        std::vector<Event>().swap(a);\n\
    \        self(self,l,m,std::move(low),count_left);\n        self(self,m,r,std::move(high),query_count-count_left);\n\
    \    };\n    go(go,0,keys.size(),std::move(events),answers.size());\n    std::vector<T>\
    \ result;result.reserve(answers.size());\n    for(auto i:answers)result.push_back(keys[i]);\n\
    \    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OfflineDynamicRangeKth.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/OfflineDynamicRangeKth.hpp.html\n\
    #include \"FenwickTree.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <functional>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <type_traits>\n#include <utility>\n#include <variant>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct RangeKthQuery {std::size_t\
    \ l,r,k;};\ntemplate<class T> struct RangeKthSet {std::size_t position;T key;};\n\
    template<class T> using RangeKthOperation=std::variant<RangeKthSet<T>,RangeKthQuery>;\n\
    \ntemplate<class T,class Less=std::less<T>>\nstd::vector<T> offline_dynamic_range_kth(const\
    \ std::vector<T>& initial,\n        std::span<const RangeKthOperation<std::type_identity_t<T>>>\
    \ operations, Less less={}) {\n    using S=std::size_t;\n    using I=std::int64_t;\n\
    \    struct Event {S left,right,k,id;int delta;}; // delta != 0: position, key,\
    \ _, _\n    if(initial.size()>static_cast<S>(std::numeric_limits<I>::max()))\n\
    \        throw std::length_error(\"offline_dynamic_range_kth size\");\n    std::vector<T>\
    \ keys=initial;\n    for(const auto& q:operations)if(auto p=std::get_if<RangeKthSet<T>>(&q))keys.push_back(p->key);\n\
    \    std::sort(keys.begin(),keys.end(),less);\n    keys.erase(std::unique(keys.begin(),keys.end(),[&](const\
    \ T& a,const T& b){\n        return !less(a,b)&&!less(b,a);\n    }),keys.end());\n\
    \    auto rank=[&](const T& key){return static_cast<S>(std::lower_bound(keys.begin(),keys.end(),key,less)-keys.begin());};\n\
    \    std::vector<S> current(initial.size()),answers;\n    std::vector<Event> events;\n\
    \    for(S i=0;i<initial.size();++i){current[i]=rank(initial[i]);events.push_back({i,current[i],0,0,1});}\n\
    \    for(const auto& q:operations){\n        if(auto p=std::get_if<RangeKthSet<T>>(&q)){\n\
    \            if(p->position>=initial.size())throw std::out_of_range(\"offline_dynamic_range_kth\
    \ point\");\n            S v=rank(p->key),old=current[p->position];\n        \
    \    if(old!=v){\n                events.push_back({p->position,old,0,0,-1});\n\
    \                events.push_back({p->position,v,0,0,1});\n                current[p->position]=v;\n\
    \            }\n        }else{\n            const auto [l,r,k]=std::get<RangeKthQuery>(q);\n\
    \            if(l>=r||r>initial.size()||k>=r-l)throw std::out_of_range(\"offline_dynamic_range_kth\
    \ query\");\n            events.push_back({l,r,k,answers.size(),0});answers.push_back(0);\n\
    \        }\n    }\n    if(answers.empty())return {};\n    FenwickTree<I> bit(initial.size());\n\
    \    auto go=[&](auto&& self,S l,S r,std::vector<Event> a,S query_count)->void{\n\
    \        if(!query_count)return;\n        if(r-l==1){\n            for(auto e:a)if(!e.delta)answers[e.id]=l;\n\
    \            return;\n        }\n        S m=l+(r-l)/2, count_left=0;\n      \
    \  std::vector<Event> low,high;\n        for(auto e:a){\n            if(e.delta){\n\
    \                if(e.right<m){bit.add(e.left,e.delta);low.push_back(e);}\n  \
    \              else high.push_back(e);\n            }else{\n                S\
    \ count=static_cast<S>(bit.sum(e.left,e.right));\n                if(e.k<count){low.push_back(e);++count_left;}\n\
    \                else{e.k-=count;high.push_back(e);}\n            }\n        }\n\
    \        for(auto e:low)if(e.delta)bit.add(e.left,-e.delta);\n        std::vector<Event>().swap(a);\n\
    \        self(self,l,m,std::move(low),count_left);\n        self(self,m,r,std::move(high),query_count-count_left);\n\
    \    };\n    go(go,0,keys.size(),std::move(events),answers.size());\n    std::vector<T>\
    \ result;result.reserve(answers.size());\n    for(auto i:answers)result.push_back(keys[i]);\n\
    \    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/data-structure/OfflineDynamicRangeKth.hpp
  requiredBy:
  - tests/daily_temporal_rank_ranges.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/OfflineDynamicRangeKth.hpp
layout: document
title: "\u70B9\u4EE3\u5165\u3092\u542B\u3080\u30AA\u30D5\u30E9\u30A4\u30F3\u533A\u9593\
  \u7B2Ck\u8981\u7D20"
---

数列への点代入と、半開区間の $k$ 番目に小さい要素を求める操作を時系列で与える。各照会時点の答えを求める。

## API

たとえば、成績が更新される列のうち、指定された学籍番号区間の中央値を各時点で求める。

- `RangeKthSet<T>{i,key}`：位置への代入。`RangeKthQuery{l,r,k}`：区間 $[l,r)$ の $0$ 始まりの第 $k$ 要素。
- `offline_dynamic_range_kth(a,operations,less)`：初期列は `vector<T>`、操作列は二種類の型を持つ `RangeKthOperation<T>` の `span`。
  比較関数を省略すれば既定の昇順。指定する比較は狭義弱順序であること。
- 比較上同値な要素は出現数分だけ数え、答えには同値類の代表を返します。代表は初期値と全代入値から選ぶので、その時点の照会区間にある表現とは限りません。答えの順序は照会入力順。

全操作が先に必要で、前の答えを見てから後の操作を組み立てる用途には使えません。
区間は非空で、$k<r-l$。不正な代入位置・区間・順位があれば `std::out_of_range`。

## 計算量

$N$ は列長、$E$ は列長と総操作数の和、$V$ は初期値・代入値の異なる値の数。
全体 $O(E\log N\log V+E\log E)$ 時間・$O(E)$ 領域（対数は最低 1）。
照会がなければ値の圧縮と全代入の検査までを行い、$O(E\log E)$ 時間です。列・操作ともに空なら定数時間・領域。
