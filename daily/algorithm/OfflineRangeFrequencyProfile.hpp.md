---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/MoOrder.hpp
    title: "Mo \u306E\u30A2\u30EB\u30B4\u30EA\u30BA\u30E0\uFF08\u5DE6\u53F3\u306E\u8FFD\
      \u52A0\u30FB\u524A\u9664\uFF09"
  - icon: ':warning:'
    path: daily/algorithm/MoWithUpdates.hpp
    title: "\u70B9\u4EE3\u5165\u3042\u308A\u306E\u533A\u9593\u7167\u4F1A\u3092\u51E6\
      \u7406\u3059\u308B Mo \u306E\u30A2\u30EB\u30B4\u30EA\u30BA\u30E0"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_offline_range_frequency_profile.cpp
    title: tests/daily_offline_range_frequency_profile.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineRangeFrequencyProfile.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OfflineRangeFrequencyProfile.hpp
  bundledCode: "#line 2 \"daily/algorithm/OfflineRangeFrequencyProfile.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineRangeFrequencyProfile.hpp.html\n\
    #line 2 \"daily/algorithm/MoOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MoOrder.hpp.html\n\
    #include <algorithm>\n#include <cassert>\n#include <cmath>\n#include <cstddef>\n\
    #include <numeric>\n#include <span>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\n\ninline std::vector<std::size_t> mo_order(int n, std::span<const\
    \ std::pair<int,int>> ranges) {\n    assert(n >= 0);\n    std::vector<std::size_t>\
    \ order(ranges.size());\n    if (order.empty()) return order;\n    for (auto [l,\
    \ r] : ranges) {\n        assert(0 <= l && l <= r && r <= n);\n        (void)l;\
    \ (void)r;\n    }\n    std::iota(order.begin(), order.end(), std::size_t{0});\n\
    \    const int width = std::max(1, int(n / std::sqrt(static_cast<long double>(ranges.size()))));\n\
    \    std::sort(order.begin(), order.end(), [&](auto a, auto b) {\n        const\
    \ auto [l, r] = ranges[a];\n        const auto [x, y] = ranges[b];\n        const\
    \ int block = l / width;\n        if (block != x / width) return block < x / width;\n\
    \        return block % 2 ? r > y : r < y;\n    });\n    return order;\n}\n\n\
    template<class State>\nvoid run_mo(int n, std::span<const std::pair<int,int>>\
    \ ranges, State& state) {\n    int l = 0, r = 0;\n    for (auto i : mo_order(n,\
    \ ranges)) {\n        const auto [ql, qr] = ranges[i];\n        while (l > ql)\
    \ state.add_left(--l);\n        while (r < qr) state.add_right(r++);\n       \
    \ while (l < ql) state.remove_left(l++);\n        while (r > qr) state.remove_right(--r);\n\
    \        state.answer(i);\n    }\n    while (l < r) state.remove_left(l++);\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MoWithUpdates.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MoWithUpdates.hpp.html\n\
    #line 8 \"daily/algorithm/MoWithUpdates.hpp\"\n#include <stdexcept>\n#line 11\
    \ \"daily/algorithm/MoWithUpdates.hpp\"\n\nnamespace eez::daily {\n\nstruct TimedRange\
    \ {\n    int l,r;\n    std::size_t time; // use the first 'time' assignments\n\
    };\ntemplate<class T>\nstruct MoPointAssignment { int index; T value; };\n\n//\
    \ State initially represents the empty range. Adds/removes get actions in\n//\
    \ their boundary order; replace is called only for an active index.\ntemplate<class\
    \ T,class State>\nvoid run_mo_with_updates(std::span<const T> initial,std::span<const\
    \ MoPointAssignment<T>> changes,\n                         std::span<const TimedRange>\
    \ queries,State& state,int block_size=0) {\n    if (!std::in_range<int>(initial.size()))\
    \ throw std::length_error(\"Mo array length\");\n    const int n=static_cast<int>(initial.size());\n\
    \    if (block_size<0) throw std::invalid_argument(\"Mo block size\");\n    if\
    \ (!block_size) block_size=std::max(1,static_cast<int>(std::pow(n,2.0/3)));\n\
    \    for (const auto& [i,value]:changes) {\n        if (i<0 || i>=n) throw std::out_of_range(\"\
    Mo update index\");\n    }\n    for (auto [l,r,t]:queries)\n        if (l<0 ||\
    \ l>r || r>n || t>changes.size()) throw std::out_of_range(\"Mo query\");\n   \
    \ if (queries.empty()) return;\n    std::vector<T> current(initial.begin(),initial.end()),\
    \ old;\n    old.reserve(changes.size());\n    for (const auto& [i,value]:changes)\
    \ {\n        old.push_back(current[i]);\n        current[i]=value;\n    }\n  \
    \  std::copy(initial.begin(),initial.end(),current.begin());\n    std::vector<std::size_t>\
    \ order(queries.size());\n    std::iota(order.begin(),order.end(),std::size_t{});\n\
    \    std::sort(order.begin(),order.end(),[&](auto i,auto j) {\n        const auto\
    \ [l,r,t]=queries[i];\n        const auto [a,b,s]=queries[j];\n        const int\
    \ x=l/block_size,y=r/block_size,u=a/block_size,v=b/block_size;\n        if (x!=u)\
    \ return x<u;\n        if (y!=v) return x%2?y>v:y<v;\n        return (x%2)!=(y%2)?t>s:t<s;\n\
    \    });\n    int l=0,r=0;\n    std::size_t t=0;\n    auto change=[&](std::size_t\
    \ i,bool forward) {\n        const auto& u=changes[i];\n        const T from=current[u.index],to=forward?u.value:old[i];\n\
    \        if (l<=u.index && u.index<r) state.replace(u.index,from,to);\n      \
    \  current[u.index]=to;\n    };\n    for (auto i:order) {\n        const auto\
    \ [a,b,s]=queries[i];\n        while (t<s) change(t++,true);\n        while (t>s)\
    \ change(--t,false);\n        while (a<l) { --l; state.add_left(l,T(current[l]));\
    \ }\n        while (r<b) { state.add_right(r,T(current[r])); ++r; }\n        while\
    \ (l<a) { state.remove_left(l,T(current[l])); ++l; }\n        while (b<r) { --r;\
    \ state.remove_right(r,T(current[r])); }\n        state.answer(i);\n    }\n  \
    \  while (l<r) { --r; state.remove_right(r,T(current[r])); }\n}\n\n} // namespace\
    \ eez::daily\n#line 7 \"daily/algorithm/OfflineRangeFrequencyProfile.hpp\"\n#include\
    \ <cstdint>\n#include <functional>\n#include <limits>\n#line 11 \"daily/algorithm/OfflineRangeFrequencyProfile.hpp\"\
    \n#include <optional>\n#line 16 \"daily/algorithm/OfflineRangeFrequencyProfile.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct RangeFrequencyQuery {\n    TimedRange range;\
    \  // [l,r) after the first time assignments.\n    std::size_t min_frequency =\
    \ 1;\n    std::size_t max_frequency = std::numeric_limits<std::size_t>::max();\n\
    \    std::optional<std::size_t> kth_rank = std::nullopt;  // 0 = largest positive\
    \ frequency.\n};\nstruct RangeFrequencyProfile {\n    std::size_t distinct, singleton,\
    \ in_band, mode_frequency, h_index;\n    std::uint64_t equal_pairs;\n    std::optional<std::size_t>\
    \ kth_frequency;\n    friend bool operator==(const RangeFrequencyProfile&, const\
    \ RangeFrequencyProfile&) = default;\n};\n\ntemplate<class T, class Less = std::less<>>\n\
    std::vector<RangeFrequencyProfile> offline_range_frequency_profile(\n    std::span<const\
    \ T> initial, std::span<const MoPointAssignment<T>> changes,\n    std::span<const\
    \ RangeFrequencyQuery> queries, Less less = {}) {\n    if (initial.size() > std::numeric_limits<std::int32_t>::max()\
    \ ||\n        !std::in_range<int>(initial.size())) throw std::length_error(\"\
    frequency profile array\");\n    const auto n = int(initial.size());\n    for\
    \ (auto q : queries) {\n        const auto [l,r,t] = q.range;\n        if (l <\
    \ 0 || l > r || r > n || t > changes.size())\n            throw std::out_of_range(\"\
    frequency profile query\");\n        if (!q.min_frequency || q.min_frequency >\
    \ q.max_frequency)\n            throw std::invalid_argument(\"frequency profile\
    \ band\");\n    }\n    for (const auto& c : changes)\n        if (c.index < 0\
    \ || c.index >= n) throw std::out_of_range(\"frequency profile change\");\n  \
    \  if (queries.empty()) return {};\n    std::vector<T> keys(initial.begin(),initial.end());\n\
    \    for (const auto& c : changes) keys.push_back(c.value);\n    std::sort(keys.begin(),keys.end(),less);\n\
    \    keys.erase(std::unique(keys.begin(),keys.end(),[&](const T& x,const T& y)\
    \ {\n        return !less(x,y) && !less(y,x);\n    }),keys.end());\n    const\
    \ auto code = [&](const T& x) {\n        return std::size_t(std::lower_bound(keys.begin(),keys.end(),x,less)-keys.begin());\n\
    \    };\n    std::vector<std::size_t> a;\n    a.reserve(initial.size());\n   \
    \ for (const auto& x : initial) a.push_back(code(x));\n    std::vector<RangeFrequencyProfile>\
    \ ans(queries.size());\n    struct State {\n        const std::vector<std::size_t>&\
    \ initial;\n        std::span<const RangeFrequencyQuery> queries;\n        std::vector<RangeFrequencyProfile>&\
    \ result;\n        std::vector<std::size_t> freq, at_least;\n        std::size_t\
    \ mode = 0, h = 0;\n        std::uint64_t pairs = 0;\n\n        void add(std::size_t\
    \ id) {\n            auto& f = freq[id];\n            pairs += f;\n          \
    \  ++at_least[++f];  // Only the threshold being crossed changes.\n          \
    \  mode = std::max(mode,f);\n            if (h < mode && at_least[h+1] > h) ++h;\n\
    \        }\n        void remove(std::size_t id) {\n            auto& f = freq[id];\n\
    \            --at_least[f--];\n            pairs -= f;\n            if (!at_least[mode])\
    \ --mode;\n            if (h && at_least[h] < h) --h;\n        }\n        void\
    \ add_left(int i, std::size_t v) { (void)i; add(v); }\n        void add_right(int\
    \ i, std::size_t v) { add_left(i,v); }\n        void remove_left(int i, std::size_t\
    \ v) { (void)i; remove(v); }\n        void remove_right(int i, std::size_t v)\
    \ { remove_left(i,v); }\n        void add_left(int i) { add(initial[i]); }\n \
    \       void add_right(int i) { add_left(i); }\n        void remove_left(int i)\
    \ { remove(initial[i]); }\n        void remove_right(int i) { remove_left(i);\
    \ }\n        void replace(int, std::size_t from, std::size_t to) {\n         \
    \   if (from != to) { remove(from); add(to); }\n        }\n        std::size_t\
    \ above(std::size_t f) const { return f <= mode ? at_least[f] : 0; }\n       \
    \ void answer(std::size_t i) {\n            const auto q = queries[i];\n     \
    \       const auto distinct = above(1);\n            const auto band = above(q.min_frequency)\
    \ -\n                (q.max_frequency < mode ? above(q.max_frequency+1) : 0);\n\
    \            std::optional<std::size_t> kth;\n            if (q.kth_rank && *q.kth_rank\
    \ < distinct) {\n                std::size_t l = 1, r = mode;\n              \
    \  while (l < r) {\n                    const auto m = std::midpoint(r,l);\n \
    \                   if (at_least[m] > *q.kth_rank) l = m;\n                  \
    \  else r = m-1;\n                }\n                kth = l;\n            }\n\
    \            result[i] = {distinct, distinct-above(2), band, mode, h, pairs, kth};\n\
    \        }\n    } state{a,queries,ans,std::vector<std::size_t>(keys.size()),\n\
    \            std::vector<std::size_t>(initial.size()+1)};\n    if (changes.empty())\
    \ {\n        std::vector<std::pair<int,int>> ranges;\n        ranges.reserve(queries.size());\n\
    \        for (const auto& q : queries) ranges.emplace_back(q.range.l,q.range.r);\n\
    \        run_mo(n,ranges,state);\n    } else {\n        std::vector<TimedRange>\
    \ ranges;\n        ranges.reserve(queries.size());\n        for (const auto& q\
    \ : queries) ranges.push_back(q.range);\n        std::vector<MoPointAssignment<std::size_t>>\
    \ edits;\n        edits.reserve(changes.size());\n        for (const auto& c :\
    \ changes) edits.push_back({c.index,code(c.value)});\n        run_mo_with_updates<std::size_t>(a,edits,ranges,state);\n\
    \    }\n    return ans;\n}\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OfflineRangeFrequencyProfile.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineRangeFrequencyProfile.hpp.html\n\
    #include \"MoOrder.hpp\"\n#include \"MoWithUpdates.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct RangeFrequencyQuery\
    \ {\n    TimedRange range;  // [l,r) after the first time assignments.\n    std::size_t\
    \ min_frequency = 1;\n    std::size_t max_frequency = std::numeric_limits<std::size_t>::max();\n\
    \    std::optional<std::size_t> kth_rank = std::nullopt;  // 0 = largest positive\
    \ frequency.\n};\nstruct RangeFrequencyProfile {\n    std::size_t distinct, singleton,\
    \ in_band, mode_frequency, h_index;\n    std::uint64_t equal_pairs;\n    std::optional<std::size_t>\
    \ kth_frequency;\n    friend bool operator==(const RangeFrequencyProfile&, const\
    \ RangeFrequencyProfile&) = default;\n};\n\ntemplate<class T, class Less = std::less<>>\n\
    std::vector<RangeFrequencyProfile> offline_range_frequency_profile(\n    std::span<const\
    \ T> initial, std::span<const MoPointAssignment<T>> changes,\n    std::span<const\
    \ RangeFrequencyQuery> queries, Less less = {}) {\n    if (initial.size() > std::numeric_limits<std::int32_t>::max()\
    \ ||\n        !std::in_range<int>(initial.size())) throw std::length_error(\"\
    frequency profile array\");\n    const auto n = int(initial.size());\n    for\
    \ (auto q : queries) {\n        const auto [l,r,t] = q.range;\n        if (l <\
    \ 0 || l > r || r > n || t > changes.size())\n            throw std::out_of_range(\"\
    frequency profile query\");\n        if (!q.min_frequency || q.min_frequency >\
    \ q.max_frequency)\n            throw std::invalid_argument(\"frequency profile\
    \ band\");\n    }\n    for (const auto& c : changes)\n        if (c.index < 0\
    \ || c.index >= n) throw std::out_of_range(\"frequency profile change\");\n  \
    \  if (queries.empty()) return {};\n    std::vector<T> keys(initial.begin(),initial.end());\n\
    \    for (const auto& c : changes) keys.push_back(c.value);\n    std::sort(keys.begin(),keys.end(),less);\n\
    \    keys.erase(std::unique(keys.begin(),keys.end(),[&](const T& x,const T& y)\
    \ {\n        return !less(x,y) && !less(y,x);\n    }),keys.end());\n    const\
    \ auto code = [&](const T& x) {\n        return std::size_t(std::lower_bound(keys.begin(),keys.end(),x,less)-keys.begin());\n\
    \    };\n    std::vector<std::size_t> a;\n    a.reserve(initial.size());\n   \
    \ for (const auto& x : initial) a.push_back(code(x));\n    std::vector<RangeFrequencyProfile>\
    \ ans(queries.size());\n    struct State {\n        const std::vector<std::size_t>&\
    \ initial;\n        std::span<const RangeFrequencyQuery> queries;\n        std::vector<RangeFrequencyProfile>&\
    \ result;\n        std::vector<std::size_t> freq, at_least;\n        std::size_t\
    \ mode = 0, h = 0;\n        std::uint64_t pairs = 0;\n\n        void add(std::size_t\
    \ id) {\n            auto& f = freq[id];\n            pairs += f;\n          \
    \  ++at_least[++f];  // Only the threshold being crossed changes.\n          \
    \  mode = std::max(mode,f);\n            if (h < mode && at_least[h+1] > h) ++h;\n\
    \        }\n        void remove(std::size_t id) {\n            auto& f = freq[id];\n\
    \            --at_least[f--];\n            pairs -= f;\n            if (!at_least[mode])\
    \ --mode;\n            if (h && at_least[h] < h) --h;\n        }\n        void\
    \ add_left(int i, std::size_t v) { (void)i; add(v); }\n        void add_right(int\
    \ i, std::size_t v) { add_left(i,v); }\n        void remove_left(int i, std::size_t\
    \ v) { (void)i; remove(v); }\n        void remove_right(int i, std::size_t v)\
    \ { remove_left(i,v); }\n        void add_left(int i) { add(initial[i]); }\n \
    \       void add_right(int i) { add_left(i); }\n        void remove_left(int i)\
    \ { remove(initial[i]); }\n        void remove_right(int i) { remove_left(i);\
    \ }\n        void replace(int, std::size_t from, std::size_t to) {\n         \
    \   if (from != to) { remove(from); add(to); }\n        }\n        std::size_t\
    \ above(std::size_t f) const { return f <= mode ? at_least[f] : 0; }\n       \
    \ void answer(std::size_t i) {\n            const auto q = queries[i];\n     \
    \       const auto distinct = above(1);\n            const auto band = above(q.min_frequency)\
    \ -\n                (q.max_frequency < mode ? above(q.max_frequency+1) : 0);\n\
    \            std::optional<std::size_t> kth;\n            if (q.kth_rank && *q.kth_rank\
    \ < distinct) {\n                std::size_t l = 1, r = mode;\n              \
    \  while (l < r) {\n                    const auto m = std::midpoint(r,l);\n \
    \                   if (at_least[m] > *q.kth_rank) l = m;\n                  \
    \  else r = m-1;\n                }\n                kth = l;\n            }\n\
    \            result[i] = {distinct, distinct-above(2), band, mode, h, pairs, kth};\n\
    \        }\n    } state{a,queries,ans,std::vector<std::size_t>(keys.size()),\n\
    \            std::vector<std::size_t>(initial.size()+1)};\n    if (changes.empty())\
    \ {\n        std::vector<std::pair<int,int>> ranges;\n        ranges.reserve(queries.size());\n\
    \        for (const auto& q : queries) ranges.emplace_back(q.range.l,q.range.r);\n\
    \        run_mo(n,ranges,state);\n    } else {\n        std::vector<TimedRange>\
    \ ranges;\n        ranges.reserve(queries.size());\n        for (const auto& q\
    \ : queries) ranges.push_back(q.range);\n        std::vector<MoPointAssignment<std::size_t>>\
    \ edits;\n        edits.reserve(changes.size());\n        for (const auto& c :\
    \ changes) edits.push_back({c.index,code(c.value)});\n        run_mo_with_updates<std::size_t>(a,edits,ranges,state);\n\
    \    }\n    return ans;\n}\n\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/MoOrder.hpp
  - daily/algorithm/MoWithUpdates.hpp
  isVerificationFile: false
  path: daily/algorithm/OfflineRangeFrequencyProfile.hpp
  requiredBy:
  - tests/daily_offline_range_frequency_profile.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OfflineRangeFrequencyProfile.hpp
layout: document
title: "\u70B9\u7F6E\u63DB\u4ED8\u304D\u533A\u9593\u306E\u51FA\u73FE\u983B\u5EA6\u5206\
  \u5E03"
---

長さ $N$ の列とその後の点置換列が与えられる。
各照会では、先頭から $t$ 個の置換を適用した後の区間 $[l,r)$ に対して値ごとの出現回数を考える。

種類数、ちょうど一度現れる値の種類数、出現回数が指定範囲に入る値の種類数などを一括で求める。
区間に現れない値は数えない。

## API

- `offline_range_frequency_profile<T>(initial,changes,queries,less)`：全照会の結果を元の順で返す。比較は既定で `std::less<>`。比較上の同値を同じ種類とする。
- `MoPointAssignment<T>{index,value}`：指定位置の値を置き換える。
- `RangeFrequencyQuery{range,min_frequency,max_frequency,kth_rank}`： `range` は `TimedRange{l,r,t}`。頻度範囲は両端を含み、既定は正の頻度すべて。 `kth_rank` は省略可能で、出現回数が大きい順の $0$ 始まり順位。
- `RangeFrequencyProfile`： `distinct`、`singleton`、`in_band` はそれぞれ全種類、頻度 $1$ の種類、指定範囲内の種類の数。
- `mode_frequency` は最頻値の出現回数。 `h_index` は「出現回数が $h$ 以上の種類が少なくとも $h$ 個ある」最大の $h$。
- `equal_pairs` は値が等しい二位置の非順序対の数。 `kth_frequency` は指定順位の頻度。順位の指定がない場合や範囲外の場合は `nullopt`。

頻度順位は種類ごとに一つ数えるため、等しい頻度も重複する。
最頻値のキーそのものは返さない。
空区間の統計は $0$、順位の結果は `nullopt`。
$N\le 2^{31}-1$。範囲外の添字・時刻は `std::out_of_range`。頻度帯の下限が $0$、または上下限が逆順なら `std::invalid_argument`。

## 計算量

置換数を $U$、照会数を $Q$ とする。照会がない場合は置換位置の検査に $O(U)$ 時間だけを使い、圧縮や Mo の処理は行いません。 置換もなければ定数時間。
値の圧縮は $O((N+U)\log(N+U))$、照会の整列は $O(Q\log Q)$。領域は $O(N+U+Q)$。 圧縮する要素数または整列する照会数が $1$ 以下なら、その作業は定数時間。

Mo の端点移動一回、および置換一回の適用・取り消しは $O(1)$。
各照会の結果取得は、頻度順位を指定しないとき $O(1)$、指定するとき $O(\log N)$（$N\le1$ では定数）。
置換なしでは二次元の走査順を使う。置換ありでは時刻を含む三次元の走査順を使い、$N,U,Q$ が同程度で $N$ が大きい場合の端点・時刻移動は $O(N^{5/3})$。

## 仕組み

頻度の累積分布を「頻度が $f$ 以上の種類数」として持つ。
一位置の出入りで種類の頻度が一つ変わっても、通過したしきい値の値しか変わらない。
最頻度・H 指数も一つずつしか動かないため、各状態更新に木構造を使わず定数時間で処理できる。

[Library Checker: Static Range Count Distinct](https://judge.yosupo.jp/problem/static_range_count_distinct) は、置換なしで `distinct` だけを照会する場合に対応する。
種類数しか必要ない場合は、種類数専用のオフライン解法の方が速い場合がある。
