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
    path: tests/daily_offline_range_absolute_differences.cpp
    title: tests/daily_offline_range_absolute_differences.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineRangeAbsoluteDifferences.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OfflineRangeAbsoluteDifferences.hpp
  bundledCode: "#line 2 \"daily/algorithm/OfflineRangeAbsoluteDifferences.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineRangeAbsoluteDifferences.hpp.html\n\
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
    \ eez::daily\n#line 6 \"daily/algorithm/OfflineRangeAbsoluteDifferences.hpp\"\n\
    #include <array>\n#include <bit>\n#line 9 \"daily/algorithm/OfflineRangeAbsoluteDifferences.hpp\"\
    \n#include <cstdint>\n#include <limits>\n#include <optional>\n#line 14 \"daily/algorithm/OfflineRangeAbsoluteDifferences.hpp\"\
    \n#include <string>\n#line 17 \"daily/algorithm/OfflineRangeAbsoluteDifferences.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct RangeAbsoluteCost {\n    std::uint64_t hi\
    \ = 0,lo = 0;\n    friend bool operator==(const RangeAbsoluteCost&,const RangeAbsoluteCost&)\
    \ = default;\n    std::string decimal() const {\n        std::array<std::uint32_t,4>\
    \ a{std::uint32_t(lo),std::uint32_t(lo>>32),\n                               \
    \     std::uint32_t(hi),std::uint32_t(hi>>32)};\n        std::string out;\n  \
    \      bool nonzero;\n        do {\n            std::uint64_t carry = 0;\n   \
    \         nonzero = false;\n            for (auto i = a.size(); i--;) {\n    \
    \            const auto v = (carry<<32)|a[i];\n                a[i] = std::uint32_t(v/10);\n\
    \                carry = v%10;\n                nonzero |= (a[i] != 0);\n    \
    \        }\n            out.push_back(char('0'+carry));\n        } while (nonzero);\n\
    \        std::reverse(out.begin(),out.end());\n        return out;\n    }\n};\n\
    \nstruct RangeAbsoluteDifferences {\n    RangeAbsoluteCost pair_sum, minimum_l1;\n\
    \    std::optional<std::int64_t> lower_median,upper_median;\n    friend bool operator==(const\
    \ RangeAbsoluteDifferences&,const RangeAbsoluteDifferences&) = default;\n};\n\n\
    namespace range_absolute_detail {\nusing Key = std::int64_t;\nusing U = std::uint64_t;\n\
    using Cost = RangeAbsoluteCost;\ninline U encode(Key x) { return U(x)^(U{1}<<63);\
    \ }\n\ninline Cost add(Cost a,Cost b) {\n    const auto lo = a.lo+b.lo;\n    return\
    \ {a.hi+b.hi+(lo<a.lo),lo};\n}\ninline Cost sub(Cost a,Cost b) {\n    return {a.hi-b.hi-(a.lo<b.lo),a.lo-b.lo};\n\
    }\n// c is a window size, bounded by INT32_MAX.\ninline Cost mul(U x,U c) {\n\
    \    const auto a = U(std::uint32_t(x))*c,b = (x>>32)*c;\n    return add({0,a},{b>>32,b<<32});\n\
    }\nstruct Fenwick {\n    struct Moment { std::size_t count = 0; Cost sum; };\n\
    \    std::vector<Moment> bit;\n    explicit Fenwick(std::size_t n) : bit(n+1)\
    \ {}\n    static std::size_t lowbit(std::size_t x) { return x&(0-x); }\n    Moment\
    \ prefix(std::size_t i) const {\n        Moment m;\n        for (; i; i -= lowbit(i))\
    \ {\n            m.count += bit[i].count;\n            m.sum = add(m.sum,bit[i].sum);\n\
    \        }\n        return m;\n    }\n    void bump(std::size_t i,U value,bool\
    \ insert) {\n        for (++i; i < bit.size(); i += lowbit(i)) {\n           \
    \ if (insert) { ++bit[i].count; bit[i].sum = add(bit[i].sum,{0,value}); }\n  \
    \          else { --bit[i].count; bit[i].sum = sub(bit[i].sum,{0,value}); }\n\
    \        }\n    }\n    std::size_t kth(std::size_t k) const {\n        std::size_t\
    \ p = 0;\n        for (auto d = std::bit_floor(bit.size()-1); d; d /= 2) {\n \
    \           if (d >= bit.size()-p) continue;\n            const auto q = p+d;\n\
    \            if (bit[q].count <= k) { k -= bit[q].count; p = q; }\n        }\n\
    \        return p;\n    }\n};\n}  // namespace range_absolute_detail\n\ninline\
    \ std::vector<RangeAbsoluteDifferences> offline_range_absolute_differences(\n\
    \    std::span<const std::int64_t> initial,std::span<const MoPointAssignment<std::int64_t>>\
    \ edits,\n    std::span<const TimedRange> queries) {\n    using namespace range_absolute_detail;\n\
    \    if (initial.size() > std::numeric_limits<std::int32_t>::max() ||\n      \
    \  !std::in_range<int>(initial.size())) throw std::length_error(\"absolute range\
    \ size\");\n    const auto n = static_cast<int>(initial.size());\n    for (const\
    \ auto& e : edits)\n        if (e.index < 0 || e.index >= n) throw std::out_of_range(\"\
    absolute range edit\");\n    for (auto [l,r,t] : queries)\n        if (l < 0 ||\
    \ l > r || r > n || t > edits.size()) throw std::out_of_range(\"absolute range\
    \ query\");\n    if (queries.empty()) return {};\n    std::vector<Key> keys(initial.begin(),initial.end());\n\
    \    for (const auto& e : edits) keys.push_back(e.value);\n    std::sort(keys.begin(),keys.end());\n\
    \    keys.erase(std::unique(keys.begin(),keys.end()),keys.end());\n    const auto\
    \ code = [&](Key x) {\n        return std::size_t(std::lower_bound(keys.begin(),keys.end(),x)-keys.begin());\n\
    \    };\n    std::vector<std::size_t> a;\n    a.reserve(initial.size());\n   \
    \ for (auto x : initial) a.push_back(code(x));\n    std::vector<RangeAbsoluteDifferences>\
    \ result(queries.size());\n\n    struct State {\n        const std::vector<Key>&\
    \ keys;\n        const std::vector<std::size_t>& initial;\n        std::vector<RangeAbsoluteDifferences>&\
    \ out;\n        Fenwick tree;\n        std::size_t n = 0;\n        Cost sum,pairs;\n\
    \n        Cost distance(std::size_t id) const {\n            const auto x = encode(keys[id]);\n\
    \            const auto low = tree.prefix(id);\n            return add(sub(mul(x,low.count),low.sum),sub(sub(sum,low.sum),mul(x,n-low.count)));\n\
    \        }\n        void insert(std::size_t id) {\n            pairs = add(pairs,distance(id));\n\
    \            const auto x = encode(keys[id]);\n            tree.bump(id,x,true);\n\
    \            sum = add(sum,{0,x});\n            ++n;\n        }\n        void\
    \ erase(std::size_t id) {\n            pairs = sub(pairs,distance(id));\n    \
    \        const auto x = encode(keys[id]);\n            tree.bump(id,x,false);\n\
    \            sum = sub(sum,{0,x});\n            --n;\n        }\n        void\
    \ add_left(int i) { insert(initial[i]); }\n        void add_right(int i) { insert(initial[i]);\
    \ }\n        void remove_left(int i) { erase(initial[i]); }\n        void remove_right(int\
    \ i) { erase(initial[i]); }\n        void add_left(int,std::size_t id) { insert(id);\
    \ }\n        void add_right(int,std::size_t id) { insert(id); }\n        void\
    \ remove_left(int,std::size_t id) { erase(id); }\n        void remove_right(int,std::size_t\
    \ id) { erase(id); }\n        void replace(int,std::size_t old,std::size_t next)\
    \ {\n            if (next != old) { erase(old); insert(next); }\n        }\n \
    \       void answer(std::size_t q) {\n            if (!n) return;\n          \
    \  const auto k = tree.kth((n-1)/2);\n            out[q] = {pairs,distance(k),keys[k],keys[tree.kth(n/2)]};\n\
    \        }\n    } state{keys,a,result,Fenwick(keys.size()),0,{},{}};\n    if (edits.empty())\
    \ {\n        std::vector<std::pair<int,int>> ranges;\n        ranges.reserve(queries.size());\n\
    \        for (auto [l,r,t] : queries) { (void)t; ranges.emplace_back(l,r); }\n\
    \        run_mo(n,ranges,state);\n    } else {\n        std::vector<MoPointAssignment<std::size_t>>\
    \ e;\n        e.reserve(edits.size());\n        for (auto [i,x] : edits) e.push_back({i,code(x)});\n\
    \        run_mo_with_updates<std::size_t>(a,e,queries,state);\n    }\n    return\
    \ result;\n}\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OfflineRangeAbsoluteDifferences.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineRangeAbsoluteDifferences.hpp.html\n\
    #include \"MoOrder.hpp\"\n#include \"MoWithUpdates.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <string>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n\
    struct RangeAbsoluteCost {\n    std::uint64_t hi = 0,lo = 0;\n    friend bool\
    \ operator==(const RangeAbsoluteCost&,const RangeAbsoluteCost&) = default;\n \
    \   std::string decimal() const {\n        std::array<std::uint32_t,4> a{std::uint32_t(lo),std::uint32_t(lo>>32),\n\
    \                                    std::uint32_t(hi),std::uint32_t(hi>>32)};\n\
    \        std::string out;\n        bool nonzero;\n        do {\n            std::uint64_t\
    \ carry = 0;\n            nonzero = false;\n            for (auto i = a.size();\
    \ i--;) {\n                const auto v = (carry<<32)|a[i];\n                a[i]\
    \ = std::uint32_t(v/10);\n                carry = v%10;\n                nonzero\
    \ |= (a[i] != 0);\n            }\n            out.push_back(char('0'+carry));\n\
    \        } while (nonzero);\n        std::reverse(out.begin(),out.end());\n  \
    \      return out;\n    }\n};\n\nstruct RangeAbsoluteDifferences {\n    RangeAbsoluteCost\
    \ pair_sum, minimum_l1;\n    std::optional<std::int64_t> lower_median,upper_median;\n\
    \    friend bool operator==(const RangeAbsoluteDifferences&,const RangeAbsoluteDifferences&)\
    \ = default;\n};\n\nnamespace range_absolute_detail {\nusing Key = std::int64_t;\n\
    using U = std::uint64_t;\nusing Cost = RangeAbsoluteCost;\ninline U encode(Key\
    \ x) { return U(x)^(U{1}<<63); }\n\ninline Cost add(Cost a,Cost b) {\n    const\
    \ auto lo = a.lo+b.lo;\n    return {a.hi+b.hi+(lo<a.lo),lo};\n}\ninline Cost sub(Cost\
    \ a,Cost b) {\n    return {a.hi-b.hi-(a.lo<b.lo),a.lo-b.lo};\n}\n// c is a window\
    \ size, bounded by INT32_MAX.\ninline Cost mul(U x,U c) {\n    const auto a =\
    \ U(std::uint32_t(x))*c,b = (x>>32)*c;\n    return add({0,a},{b>>32,b<<32});\n\
    }\nstruct Fenwick {\n    struct Moment { std::size_t count = 0; Cost sum; };\n\
    \    std::vector<Moment> bit;\n    explicit Fenwick(std::size_t n) : bit(n+1)\
    \ {}\n    static std::size_t lowbit(std::size_t x) { return x&(0-x); }\n    Moment\
    \ prefix(std::size_t i) const {\n        Moment m;\n        for (; i; i -= lowbit(i))\
    \ {\n            m.count += bit[i].count;\n            m.sum = add(m.sum,bit[i].sum);\n\
    \        }\n        return m;\n    }\n    void bump(std::size_t i,U value,bool\
    \ insert) {\n        for (++i; i < bit.size(); i += lowbit(i)) {\n           \
    \ if (insert) { ++bit[i].count; bit[i].sum = add(bit[i].sum,{0,value}); }\n  \
    \          else { --bit[i].count; bit[i].sum = sub(bit[i].sum,{0,value}); }\n\
    \        }\n    }\n    std::size_t kth(std::size_t k) const {\n        std::size_t\
    \ p = 0;\n        for (auto d = std::bit_floor(bit.size()-1); d; d /= 2) {\n \
    \           if (d >= bit.size()-p) continue;\n            const auto q = p+d;\n\
    \            if (bit[q].count <= k) { k -= bit[q].count; p = q; }\n        }\n\
    \        return p;\n    }\n};\n}  // namespace range_absolute_detail\n\ninline\
    \ std::vector<RangeAbsoluteDifferences> offline_range_absolute_differences(\n\
    \    std::span<const std::int64_t> initial,std::span<const MoPointAssignment<std::int64_t>>\
    \ edits,\n    std::span<const TimedRange> queries) {\n    using namespace range_absolute_detail;\n\
    \    if (initial.size() > std::numeric_limits<std::int32_t>::max() ||\n      \
    \  !std::in_range<int>(initial.size())) throw std::length_error(\"absolute range\
    \ size\");\n    const auto n = static_cast<int>(initial.size());\n    for (const\
    \ auto& e : edits)\n        if (e.index < 0 || e.index >= n) throw std::out_of_range(\"\
    absolute range edit\");\n    for (auto [l,r,t] : queries)\n        if (l < 0 ||\
    \ l > r || r > n || t > edits.size()) throw std::out_of_range(\"absolute range\
    \ query\");\n    if (queries.empty()) return {};\n    std::vector<Key> keys(initial.begin(),initial.end());\n\
    \    for (const auto& e : edits) keys.push_back(e.value);\n    std::sort(keys.begin(),keys.end());\n\
    \    keys.erase(std::unique(keys.begin(),keys.end()),keys.end());\n    const auto\
    \ code = [&](Key x) {\n        return std::size_t(std::lower_bound(keys.begin(),keys.end(),x)-keys.begin());\n\
    \    };\n    std::vector<std::size_t> a;\n    a.reserve(initial.size());\n   \
    \ for (auto x : initial) a.push_back(code(x));\n    std::vector<RangeAbsoluteDifferences>\
    \ result(queries.size());\n\n    struct State {\n        const std::vector<Key>&\
    \ keys;\n        const std::vector<std::size_t>& initial;\n        std::vector<RangeAbsoluteDifferences>&\
    \ out;\n        Fenwick tree;\n        std::size_t n = 0;\n        Cost sum,pairs;\n\
    \n        Cost distance(std::size_t id) const {\n            const auto x = encode(keys[id]);\n\
    \            const auto low = tree.prefix(id);\n            return add(sub(mul(x,low.count),low.sum),sub(sub(sum,low.sum),mul(x,n-low.count)));\n\
    \        }\n        void insert(std::size_t id) {\n            pairs = add(pairs,distance(id));\n\
    \            const auto x = encode(keys[id]);\n            tree.bump(id,x,true);\n\
    \            sum = add(sum,{0,x});\n            ++n;\n        }\n        void\
    \ erase(std::size_t id) {\n            pairs = sub(pairs,distance(id));\n    \
    \        const auto x = encode(keys[id]);\n            tree.bump(id,x,false);\n\
    \            sum = sub(sum,{0,x});\n            --n;\n        }\n        void\
    \ add_left(int i) { insert(initial[i]); }\n        void add_right(int i) { insert(initial[i]);\
    \ }\n        void remove_left(int i) { erase(initial[i]); }\n        void remove_right(int\
    \ i) { erase(initial[i]); }\n        void add_left(int,std::size_t id) { insert(id);\
    \ }\n        void add_right(int,std::size_t id) { insert(id); }\n        void\
    \ remove_left(int,std::size_t id) { erase(id); }\n        void remove_right(int,std::size_t\
    \ id) { erase(id); }\n        void replace(int,std::size_t old,std::size_t next)\
    \ {\n            if (next != old) { erase(old); insert(next); }\n        }\n \
    \       void answer(std::size_t q) {\n            if (!n) return;\n          \
    \  const auto k = tree.kth((n-1)/2);\n            out[q] = {pairs,distance(k),keys[k],keys[tree.kth(n/2)]};\n\
    \        }\n    } state{keys,a,result,Fenwick(keys.size()),0,{},{}};\n    if (edits.empty())\
    \ {\n        std::vector<std::pair<int,int>> ranges;\n        ranges.reserve(queries.size());\n\
    \        for (auto [l,r,t] : queries) { (void)t; ranges.emplace_back(l,r); }\n\
    \        run_mo(n,ranges,state);\n    } else {\n        std::vector<MoPointAssignment<std::size_t>>\
    \ e;\n        e.reserve(edits.size());\n        for (auto [i,x] : edits) e.push_back({i,code(x)});\n\
    \        run_mo_with_updates<std::size_t>(a,e,queries,state);\n    }\n    return\
    \ result;\n}\n\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/MoOrder.hpp
  - daily/algorithm/MoWithUpdates.hpp
  isVerificationFile: false
  path: daily/algorithm/OfflineRangeAbsoluteDifferences.hpp
  requiredBy:
  - tests/daily_offline_range_absolute_differences.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OfflineRangeAbsoluteDifferences.hpp
layout: document
title: "\u70B9\u7F6E\u63DB\u4ED8\u304D\u533A\u9593\u306E\u5168\u30DA\u30A2\u7D76\u5BFE\
  \u5DEE\u30FB\u4E2D\u592E\u5024"
---

長さ $N$ の符号付き整数列と、点置換の列が与えられる。
各照会では、先頭から $t$ 件の置換を適用した後の区間 $[l,r)$ について、位置の組 $i<j$ の絶対差の総和を求める。

同じ区間の下側・上側中央値と、一つの整数にそろえるときの絶対差の最小総和も求める。

## API

- `offline_range_absolute_differences(initial,edits,queries)`：照会の結果を与えられた順に返す。
- `MoPointAssignment<int64_t>{index,value}`：位置への代入。
- `TimedRange{l,r,t}`：最初の $t$ 件の置換後の半開区間。
- `pair_sum`： $$\displaystyle\sum_{l\le i<j<r}\lvert A_i-A_j\rvert$$。
- `lower_median`、`upper_median`：下側・上側中央値。空区間なら `nullopt`。
- `minimum_l1`： $$\displaystyle\min_{x\in\mathbb Z}\sum_{i=l}^{r-1}\lvert A_i-x\rvert$$。
- `RangeAbsoluteCost`：各総和は $hi\cdot 2^{64}+lo$ を表す符号なし 128 ビット相当の `RangeAbsoluteCost{hi,lo}`。 `decimal()` で十進文字列にできる。

値は符号付き64ビットの全域を使える。 $N\le 2^{31}-1$。
空区間では二つの総和が $0$、中央値は両方 `nullopt`。添字は $0$ 始まり。添字・時刻の範囲外は `std::out_of_range`、長すぎる列は `std::length_error`。
オフライン処理なので、すべての点置換・照会をまとめて渡す。

## 計算量

置換数を $U$、照会数を $Q$、初期値・置換値を合わせた種類数を $K$ とする。
値の圧縮に $O((N+U)\log(N+U))$、照会の整列に $O(Q\log Q)$ を使う。 圧縮する要素数または整列する照会数が $1$ 以下なら、その作業は定数時間。
通常の領域は $O(N+U+Q)$。照会がなければ列長と置換位置だけを検査し、値の圧縮や Mo の準備は行わない（時間 $O(U)$、追加領域 $O(1)$）。 置換もなければ定数時間。

Mo の端点や、区間内で値が変わる時刻を一つ動かすたびに $O(\log(K+2))$。区間外や同じ値への置換に相当する時刻移動は定数時間。
照会結果の取り出しも $O(\log(K+2))$。空区間の結果取得は定数時間。
置換がなければ二次元の Mo 順、置換があれば時刻を含む三次元の Mo 順で処理する。
$N,U,Q$ が同程度で大きい場合、三次元の移動回数は $O(N^{5/3})$。

新しい値 $x$ と、既存の $x$ 未満の値との絶対差の和は、
$x$ と個数の積から値の総和を引いて求める。 $x$ 以上の側も同様。
個数と値の和を Fenwick 木で持てば、位置を出し入れするたびに全ペアの総和を差分更新できる。

## 対応する問題

- [ABC186 D](https://atcoder.jp/contests/abc186/tasks/abc186_d)：置換なしで全区間の `pair_sum` を一回求める。
- [CSES Sliding Window Cost](https://cses.fi/problemset/task/1077)：置換なしで固定幅の各区間の `minimum_l1` を求める。

これらの静的な場合だけなら、専用のソートやスライド処理の方が簡潔。
