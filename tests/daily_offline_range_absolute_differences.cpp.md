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
  - icon: ':warning:'
    path: daily/algorithm/OfflineRangeAbsoluteDifferences.hpp
    title: "\u70B9\u7F6E\u63DB\u4ED8\u304D\u533A\u9593\u306E\u5168\u30DA\u30A2\u7D76\
      \u5BFE\u5DEE\u30FB\u4E2D\u592E\u5024"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \ result;\n}\n\n}  // namespace eez::daily\n#line 2 \"tests/daily_offline_range_absolute_differences.cpp\"\
    \n\n#line 7 \"tests/daily_offline_range_absolute_differences.cpp\"\n#include <random>\n\
    #line 9 \"tests/daily_offline_range_absolute_differences.cpp\"\n\nusing I = std::int64_t;\n\
    using U = std::uint64_t;\nusing namespace eez::daily;\nconstexpr I low = std::numeric_limits<I>::min(),\
    \ high = std::numeric_limits<I>::max();\nstruct Big {\n    std::array<std::uint32_t,4>\
    \ a{};\n    void add(U x) {\n        for (std::size_t i = 0; i < a.size(); ++i)\
    \ {\n            const U v = U(a[i])+std::uint32_t(x);\n            a[i] = std::uint32_t(v);\n\
    \            x = (x>>32)+(v>>32);\n        }\n        assert(x == 0);\n    }\n\
    \    RangeAbsoluteCost get() const {\n        return {(U(a[3])<<32)|a[2],(U(a[1])<<32)|a[0]};\n\
    \    }\n};\nstatic U distance(I a,I b) { return a<b ? U(b)-U(a) : U(a)-U(b); }\n\
    \nstatic RangeAbsoluteDifferences direct(std::vector<I> a,const std::vector<MoPointAssignment<I>>&\
    \ e,TimedRange q) {\n    for (std::size_t t = 0; t < q.time; ++t) a[e[t].index]\
    \ = e[t].value;\n    const auto n = q.r-q.l;\n    if (!n) return {};\n    std::vector<I>\
    \ b(a.begin()+q.l,a.begin()+q.r);\n    std::sort(b.begin(),b.end());\n    const\
    \ auto median = b[(n-1)/2];\n    Big pairs,cost;\n    for (int i = 0; i < n; ++i)\
    \ {\n        cost.add(distance(b[i],median));\n        for (int j = 0; j < i;\
    \ ++j) pairs.add(distance(b[i],b[j]));\n    }\n    return {pairs.get(),cost.get(),median,b[n/2]};\n\
    }\nstatic void check(const std::vector<I>& a,const std::vector<MoPointAssignment<I>>&\
    \ e,\n                  const std::vector<TimedRange>& q) {\n    const auto got\
    \ = offline_range_absolute_differences(a,e,q);\n    assert(got.size() == q.size());\n\
    \    for (std::size_t i = 0; i < q.size(); ++i) assert(got[i] == direct(a,e,q[i]));\n\
    }\nint main() {\n    check({}, {}, {{0,0,0}});\n    bool bad = false;\n    const\
    \ std::vector<TimedRange> invalid{{0,0,1}};\n    try { (void)offline_range_absolute_differences({},\
    \ {}, invalid); }\n    catch (const std::out_of_range&) { bad = true; }\n    assert(bad);\n\
    \    const I vals[]{low,low+1,-2,-1,0,0,1,2,high-1,high};\n    for (int code =\
    \ 0; code < 729; ++code) {\n        std::vector<I> a(6);\n        int v = code;\n\
    \        for (auto& x : a) { x = v%3 == 0 ? low : v%3 == 1 ? 0 : high; v /= 3;\
    \ }\n        std::vector<TimedRange> q;\n        const std::vector<MoPointAssignment<I>>\
    \ e{{1,-1},{5,low+1},{4,high},{0,high}};\n        for (std::size_t t = 0; t <=\
    \ e.size(); ++t)\n            for (int l = 0; l <= 6; ++l)\n                for\
    \ (int r = l; r <= 6; ++r) q.push_back({l,r,t});\n        check(a,e,q);\n    }\n\
    \    std::mt19937 rng(6219952);\n    for (int t = 0; t < 850; ++t) {\n       \
    \ const int n = 1+rng()%72;\n        std::vector<I> a(n);\n        for (auto&\
    \ x : a) x = vals[rng()%10];\n        std::vector<MoPointAssignment<I>> e;\n \
    \       if (t%4 != 0) for (int i = 0; i < 100; ++i) e.push_back({int(rng()%n),vals[rng()%10]});\n\
    \        std::vector<TimedRange> q;\n        for (int i = 0; i < 130; ++i) {\n\
    \            int l = rng()%(n+1),r = rng()%(n+1);\n            if (l > r) std::swap(l,r);\n\
    \            q.push_back({l,r,rng()%(e.size()+1)});\n        }\n        check(a,e,q);\n\
    \    }\n    const std::vector<I> small1{5,1,2};\n    auto one = offline_range_absolute_differences(small1,{},std::vector<TimedRange>{{0,3,0}});\n\
    \    assert(one[0].pair_sum.decimal() == \"8\");\n    const std::vector<I> abc2{31,41,59,26,53};\n\
    \    assert(offline_range_absolute_differences(abc2,{},std::vector<TimedRange>{{0,5,0}})[0].pair_sum.lo\
    \ == 176);\n    const std::vector<I> small2{2,4,3,5,8,1,2,1};\n    std::vector<TimedRange>\
    \ q2;\n    for (int i = 0; i < 6; ++i) q2.push_back({i,i+3,0});\n    const auto\
    \ got2 = offline_range_absolute_differences(small2,{},q2);\n    const std::vector<U>\
    \ cost2{2,2,5,7,7,1};\n    for (std::size_t i = 0; i < cost2.size(); ++i) assert(got2[i].minimum_l1.lo\
    \ == cost2[i]);\n\n    constexpr int n = 200000;\n    std::vector<I> a(n,low);\n\
    \    std::fill(a.begin()+n/2,a.end(),high);\n    const std::vector<TimedRange>\
    \ q{{0,n,0},{0,n,1}};\n    const auto got = offline_range_absolute_differences(a,std::vector<MoPointAssignment<I>>{{0,high}},q);\n\
    \    assert(got[0].lower_median == low && got[0].upper_median == high);\n    assert(got[1].lower_median\
    \ == high && got[1].upper_median == high);\n    assert(got[0].pair_sum.decimal()\
    \ == \"184467440737095516150000000000\");\n    assert(got[0].minimum_l1.decimal()\
    \ == \"1844674407370955161500000\");\n}\n"
  code: "#include \"../daily/algorithm/OfflineRangeAbsoluteDifferences.hpp\"\n\n#include\
    \ <algorithm>\n#include <array>\n#include <cassert>\n#include <limits>\n#include\
    \ <random>\n#include <vector>\n\nusing I = std::int64_t;\nusing U = std::uint64_t;\n\
    using namespace eez::daily;\nconstexpr I low = std::numeric_limits<I>::min(),\
    \ high = std::numeric_limits<I>::max();\nstruct Big {\n    std::array<std::uint32_t,4>\
    \ a{};\n    void add(U x) {\n        for (std::size_t i = 0; i < a.size(); ++i)\
    \ {\n            const U v = U(a[i])+std::uint32_t(x);\n            a[i] = std::uint32_t(v);\n\
    \            x = (x>>32)+(v>>32);\n        }\n        assert(x == 0);\n    }\n\
    \    RangeAbsoluteCost get() const {\n        return {(U(a[3])<<32)|a[2],(U(a[1])<<32)|a[0]};\n\
    \    }\n};\nstatic U distance(I a,I b) { return a<b ? U(b)-U(a) : U(a)-U(b); }\n\
    \nstatic RangeAbsoluteDifferences direct(std::vector<I> a,const std::vector<MoPointAssignment<I>>&\
    \ e,TimedRange q) {\n    for (std::size_t t = 0; t < q.time; ++t) a[e[t].index]\
    \ = e[t].value;\n    const auto n = q.r-q.l;\n    if (!n) return {};\n    std::vector<I>\
    \ b(a.begin()+q.l,a.begin()+q.r);\n    std::sort(b.begin(),b.end());\n    const\
    \ auto median = b[(n-1)/2];\n    Big pairs,cost;\n    for (int i = 0; i < n; ++i)\
    \ {\n        cost.add(distance(b[i],median));\n        for (int j = 0; j < i;\
    \ ++j) pairs.add(distance(b[i],b[j]));\n    }\n    return {pairs.get(),cost.get(),median,b[n/2]};\n\
    }\nstatic void check(const std::vector<I>& a,const std::vector<MoPointAssignment<I>>&\
    \ e,\n                  const std::vector<TimedRange>& q) {\n    const auto got\
    \ = offline_range_absolute_differences(a,e,q);\n    assert(got.size() == q.size());\n\
    \    for (std::size_t i = 0; i < q.size(); ++i) assert(got[i] == direct(a,e,q[i]));\n\
    }\nint main() {\n    check({}, {}, {{0,0,0}});\n    bool bad = false;\n    const\
    \ std::vector<TimedRange> invalid{{0,0,1}};\n    try { (void)offline_range_absolute_differences({},\
    \ {}, invalid); }\n    catch (const std::out_of_range&) { bad = true; }\n    assert(bad);\n\
    \    const I vals[]{low,low+1,-2,-1,0,0,1,2,high-1,high};\n    for (int code =\
    \ 0; code < 729; ++code) {\n        std::vector<I> a(6);\n        int v = code;\n\
    \        for (auto& x : a) { x = v%3 == 0 ? low : v%3 == 1 ? 0 : high; v /= 3;\
    \ }\n        std::vector<TimedRange> q;\n        const std::vector<MoPointAssignment<I>>\
    \ e{{1,-1},{5,low+1},{4,high},{0,high}};\n        for (std::size_t t = 0; t <=\
    \ e.size(); ++t)\n            for (int l = 0; l <= 6; ++l)\n                for\
    \ (int r = l; r <= 6; ++r) q.push_back({l,r,t});\n        check(a,e,q);\n    }\n\
    \    std::mt19937 rng(6219952);\n    for (int t = 0; t < 850; ++t) {\n       \
    \ const int n = 1+rng()%72;\n        std::vector<I> a(n);\n        for (auto&\
    \ x : a) x = vals[rng()%10];\n        std::vector<MoPointAssignment<I>> e;\n \
    \       if (t%4 != 0) for (int i = 0; i < 100; ++i) e.push_back({int(rng()%n),vals[rng()%10]});\n\
    \        std::vector<TimedRange> q;\n        for (int i = 0; i < 130; ++i) {\n\
    \            int l = rng()%(n+1),r = rng()%(n+1);\n            if (l > r) std::swap(l,r);\n\
    \            q.push_back({l,r,rng()%(e.size()+1)});\n        }\n        check(a,e,q);\n\
    \    }\n    const std::vector<I> small1{5,1,2};\n    auto one = offline_range_absolute_differences(small1,{},std::vector<TimedRange>{{0,3,0}});\n\
    \    assert(one[0].pair_sum.decimal() == \"8\");\n    const std::vector<I> abc2{31,41,59,26,53};\n\
    \    assert(offline_range_absolute_differences(abc2,{},std::vector<TimedRange>{{0,5,0}})[0].pair_sum.lo\
    \ == 176);\n    const std::vector<I> small2{2,4,3,5,8,1,2,1};\n    std::vector<TimedRange>\
    \ q2;\n    for (int i = 0; i < 6; ++i) q2.push_back({i,i+3,0});\n    const auto\
    \ got2 = offline_range_absolute_differences(small2,{},q2);\n    const std::vector<U>\
    \ cost2{2,2,5,7,7,1};\n    for (std::size_t i = 0; i < cost2.size(); ++i) assert(got2[i].minimum_l1.lo\
    \ == cost2[i]);\n\n    constexpr int n = 200000;\n    std::vector<I> a(n,low);\n\
    \    std::fill(a.begin()+n/2,a.end(),high);\n    const std::vector<TimedRange>\
    \ q{{0,n,0},{0,n,1}};\n    const auto got = offline_range_absolute_differences(a,std::vector<MoPointAssignment<I>>{{0,high}},q);\n\
    \    assert(got[0].lower_median == low && got[0].upper_median == high);\n    assert(got[1].lower_median\
    \ == high && got[1].upper_median == high);\n    assert(got[0].pair_sum.decimal()\
    \ == \"184467440737095516150000000000\");\n    assert(got[0].minimum_l1.decimal()\
    \ == \"1844674407370955161500000\");\n}\n"
  dependsOn:
  - daily/algorithm/OfflineRangeAbsoluteDifferences.hpp
  - daily/algorithm/MoOrder.hpp
  - daily/algorithm/MoWithUpdates.hpp
  isVerificationFile: false
  path: tests/daily_offline_range_absolute_differences.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_offline_range_absolute_differences.cpp
layout: document
redirect_from:
- /library/tests/daily_offline_range_absolute_differences.cpp
- /library/tests/daily_offline_range_absolute_differences.cpp.html
title: tests/daily_offline_range_absolute_differences.cpp
---
