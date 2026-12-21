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
    path: daily/algorithm/OfflineRangeFrequencyProfile.hpp
    title: "\u70B9\u7F6E\u63DB\u4ED8\u304D\u533A\u9593\u306E\u51FA\u73FE\u983B\u5EA6\
      \u5206\u5E03"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \    }\n    return ans;\n}\n\n}  // namespace eez::daily\n#line 2 \"tests/daily_offline_range_frequency_profile.cpp\"\
    \n\n#line 8 \"tests/daily_offline_range_frequency_profile.cpp\"\n#include <map>\n\
    #include <random>\n#line 11 \"tests/daily_offline_range_frequency_profile.cpp\"\
    \n\nusing namespace eez::daily;\nusing V = std::int64_t;\n\ntemplate<class Less>\n\
    static void check(const std::vector<V>& a, const std::vector<MoPointAssignment<V>>&\
    \ updates,\n                  const std::vector<RangeFrequencyQuery>& queries,\
    \ Less less) {\n    const auto ans = offline_range_frequency_profile<V>(a,updates,queries,less);\n\
    \    assert(ans.size() == queries.size());\n    for (std::size_t j = 0; j < queries.size();\
    \ ++j) {\n        const auto q = queries[j];\n        auto data = a;\n       \
    \ for (std::size_t t = 0; t < q.range.time; ++t) data[updates[t].index] = updates[t].value;\n\
    \        std::map<V,std::size_t,Less> table(less);\n        for (int i = q.range.l;\
    \ i < q.range.r; ++i) ++table[data[i]];\n        std::vector<std::size_t> fs;\n\
    \        for (auto it = table.begin(); it != table.end(); ++it) fs.push_back(it->second);\n\
    \        std::sort(fs.begin(),fs.end(),std::greater<>{});\n        RangeFrequencyProfile\
    \ want{};\n        want.distinct = fs.size();\n        if (!fs.empty()) want.mode_frequency\
    \ = fs.front();\n        for (std::size_t k = 0; k < fs.size(); ++k) {\n     \
    \       const auto f = fs[k];\n            if (f == 1) ++want.singleton;\n   \
    \         if (f >= q.min_frequency && f <= q.max_frequency) ++want.in_band;\n\
    \            if (f >= k+1) want.h_index = k+1;\n            want.equal_pairs +=\
    \ f*(f-1)/2;\n        }\n        if (q.kth_rank && *q.kth_rank < fs.size()) want.kth_frequency\
    \ = fs[*q.kth_rank];\n        assert(ans[j] == want);\n    }\n}\n\nint main()\
    \ {\n    const auto positive = [](V a,V b) { return (a>0)<(b>0); };\n    const\
    \ auto max = std::numeric_limits<std::size_t>::max();\n    check({}, {}, {{{0,0,0},1,max,0}},\
    \ std::less<>{});\n    check({-1,0,1,0,1}, {}, {{{0,5,0},1,2,1},{{1,5,0},2,max,0},{{1,1,0},1,1,max}},positive);\n\
    \    bool bad = false;\n    const auto invalid = [&](std::vector<RangeFrequencyQuery>\
    \ invalid_queries) {\n        return offline_range_frequency_profile<V>({}, {},\
    \ invalid_queries);\n    };\n    try { invalid({{{0,0,0},0,1}}); } catch (const\
    \ std::invalid_argument&) { bad = true; }\n    assert(bad);\n    bad = false;\n\
    \    try { invalid({{{0,0,0},3,2}}); } catch (const std::invalid_argument&) {\
    \ bad = true; }\n    assert(bad);\n    bad = false;\n    try { invalid({{{0,0,1},1,1}});\
    \ } catch (const std::out_of_range&) { bad = true; }\n    assert(bad);\n    bad\
    \ = false;\n    try {\n        const std::vector<MoPointAssignment<V>> edits{{0,7}};\n\
    \        (void)offline_range_frequency_profile<V>({},edits,{});\n    } catch (const\
    \ std::out_of_range&) { bad = true; }\n    assert(bad);\n    std::mt19937_64 rng(18002);\n\
    \    const V vals[] = {std::numeric_limits<V>::min(),-2,-1,0,0,0,1,2,std::numeric_limits<V>::max()};\n\
    \    for (int trial = 0; trial < 1900; ++trial) {\n        const auto n = int(rng()%71);\n\
    \        std::vector<V> a(n);\n        for (auto& v : a) v = vals[rng()%9];\n\
    \        std::vector<MoPointAssignment<V>> u;\n        if (n && trial%4 != 0)\n\
    \            for (int i = int(rng()%95); i != 0; --i) u.push_back({int(rng()%n),vals[rng()%9]});\n\
    \        std::vector<RangeFrequencyQuery> qs;\n        for (int i = 0; i < 140;\
    \ ++i) {\n            auto l = int(rng()%(n+1)), r = int(rng()%(n+1));\n     \
    \       if (r < l) std::swap(l,r);\n            const auto lo = 1+rng()%18, hi\
    \ = i%3 ? lo+rng()%16 : max;\n            const auto kth = i%5 ? std::optional<std::size_t>(rng()%14)\
    \ : std::nullopt;\n            qs.push_back({{l,r,rng()%(u.size()+1)},lo,hi,kth});\n\
    \        }\n        if (trial%6) check(a,u,qs,std::less<>{});\n        else check(a,u,qs,positive);\n\
    \    }\n    constexpr int n = 200000;\n    std::vector<V> a(n,4);\n    const std::vector<MoPointAssignment<V>>\
    \ u{{0,7},{1,7},{n-1,7}};\n    std::vector<RangeFrequencyQuery> q;\n    for (std::size_t\
    \ t = 0; t <= 3; ++t) q.push_back({{0,n,t},1,max,0});\n    const auto ans = offline_range_frequency_profile<V>(a,u,q);\n\
    \    for (std::uint64_t t = 0; t <= 3; ++t) {\n        assert(ans[t].kth_frequency\
    \ == n-t && ans[t].mode_frequency == n-t);\n        assert(ans[t].distinct ==\
    \ 1+(t!=0));\n        assert(ans[t].equal_pairs == (n-t)*(n-t-1)/2 + (t ? t*(t-1)/2\
    \ : 0));\n    }\n}\n"
  code: "#include \"../daily/algorithm/OfflineRangeFrequencyProfile.hpp\"\n\n#include\
    \ <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <map>\n#include <random>\n#include <vector>\n\nusing\
    \ namespace eez::daily;\nusing V = std::int64_t;\n\ntemplate<class Less>\nstatic\
    \ void check(const std::vector<V>& a, const std::vector<MoPointAssignment<V>>&\
    \ updates,\n                  const std::vector<RangeFrequencyQuery>& queries,\
    \ Less less) {\n    const auto ans = offline_range_frequency_profile<V>(a,updates,queries,less);\n\
    \    assert(ans.size() == queries.size());\n    for (std::size_t j = 0; j < queries.size();\
    \ ++j) {\n        const auto q = queries[j];\n        auto data = a;\n       \
    \ for (std::size_t t = 0; t < q.range.time; ++t) data[updates[t].index] = updates[t].value;\n\
    \        std::map<V,std::size_t,Less> table(less);\n        for (int i = q.range.l;\
    \ i < q.range.r; ++i) ++table[data[i]];\n        std::vector<std::size_t> fs;\n\
    \        for (auto it = table.begin(); it != table.end(); ++it) fs.push_back(it->second);\n\
    \        std::sort(fs.begin(),fs.end(),std::greater<>{});\n        RangeFrequencyProfile\
    \ want{};\n        want.distinct = fs.size();\n        if (!fs.empty()) want.mode_frequency\
    \ = fs.front();\n        for (std::size_t k = 0; k < fs.size(); ++k) {\n     \
    \       const auto f = fs[k];\n            if (f == 1) ++want.singleton;\n   \
    \         if (f >= q.min_frequency && f <= q.max_frequency) ++want.in_band;\n\
    \            if (f >= k+1) want.h_index = k+1;\n            want.equal_pairs +=\
    \ f*(f-1)/2;\n        }\n        if (q.kth_rank && *q.kth_rank < fs.size()) want.kth_frequency\
    \ = fs[*q.kth_rank];\n        assert(ans[j] == want);\n    }\n}\n\nint main()\
    \ {\n    const auto positive = [](V a,V b) { return (a>0)<(b>0); };\n    const\
    \ auto max = std::numeric_limits<std::size_t>::max();\n    check({}, {}, {{{0,0,0},1,max,0}},\
    \ std::less<>{});\n    check({-1,0,1,0,1}, {}, {{{0,5,0},1,2,1},{{1,5,0},2,max,0},{{1,1,0},1,1,max}},positive);\n\
    \    bool bad = false;\n    const auto invalid = [&](std::vector<RangeFrequencyQuery>\
    \ invalid_queries) {\n        return offline_range_frequency_profile<V>({}, {},\
    \ invalid_queries);\n    };\n    try { invalid({{{0,0,0},0,1}}); } catch (const\
    \ std::invalid_argument&) { bad = true; }\n    assert(bad);\n    bad = false;\n\
    \    try { invalid({{{0,0,0},3,2}}); } catch (const std::invalid_argument&) {\
    \ bad = true; }\n    assert(bad);\n    bad = false;\n    try { invalid({{{0,0,1},1,1}});\
    \ } catch (const std::out_of_range&) { bad = true; }\n    assert(bad);\n    bad\
    \ = false;\n    try {\n        const std::vector<MoPointAssignment<V>> edits{{0,7}};\n\
    \        (void)offline_range_frequency_profile<V>({},edits,{});\n    } catch (const\
    \ std::out_of_range&) { bad = true; }\n    assert(bad);\n    std::mt19937_64 rng(18002);\n\
    \    const V vals[] = {std::numeric_limits<V>::min(),-2,-1,0,0,0,1,2,std::numeric_limits<V>::max()};\n\
    \    for (int trial = 0; trial < 1900; ++trial) {\n        const auto n = int(rng()%71);\n\
    \        std::vector<V> a(n);\n        for (auto& v : a) v = vals[rng()%9];\n\
    \        std::vector<MoPointAssignment<V>> u;\n        if (n && trial%4 != 0)\n\
    \            for (int i = int(rng()%95); i != 0; --i) u.push_back({int(rng()%n),vals[rng()%9]});\n\
    \        std::vector<RangeFrequencyQuery> qs;\n        for (int i = 0; i < 140;\
    \ ++i) {\n            auto l = int(rng()%(n+1)), r = int(rng()%(n+1));\n     \
    \       if (r < l) std::swap(l,r);\n            const auto lo = 1+rng()%18, hi\
    \ = i%3 ? lo+rng()%16 : max;\n            const auto kth = i%5 ? std::optional<std::size_t>(rng()%14)\
    \ : std::nullopt;\n            qs.push_back({{l,r,rng()%(u.size()+1)},lo,hi,kth});\n\
    \        }\n        if (trial%6) check(a,u,qs,std::less<>{});\n        else check(a,u,qs,positive);\n\
    \    }\n    constexpr int n = 200000;\n    std::vector<V> a(n,4);\n    const std::vector<MoPointAssignment<V>>\
    \ u{{0,7},{1,7},{n-1,7}};\n    std::vector<RangeFrequencyQuery> q;\n    for (std::size_t\
    \ t = 0; t <= 3; ++t) q.push_back({{0,n,t},1,max,0});\n    const auto ans = offline_range_frequency_profile<V>(a,u,q);\n\
    \    for (std::uint64_t t = 0; t <= 3; ++t) {\n        assert(ans[t].kth_frequency\
    \ == n-t && ans[t].mode_frequency == n-t);\n        assert(ans[t].distinct ==\
    \ 1+(t!=0));\n        assert(ans[t].equal_pairs == (n-t)*(n-t-1)/2 + (t ? t*(t-1)/2\
    \ : 0));\n    }\n}\n"
  dependsOn:
  - daily/algorithm/OfflineRangeFrequencyProfile.hpp
  - daily/algorithm/MoOrder.hpp
  - daily/algorithm/MoWithUpdates.hpp
  isVerificationFile: false
  path: tests/daily_offline_range_frequency_profile.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_offline_range_frequency_profile.cpp
layout: document
redirect_from:
- /library/tests/daily_offline_range_frequency_profile.cpp
- /library/tests/daily_offline_range_frequency_profile.cpp.html
title: tests/daily_offline_range_frequency_profile.cpp
---
