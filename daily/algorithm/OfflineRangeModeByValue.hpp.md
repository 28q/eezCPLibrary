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
    path: tests/daily_offline_range_mode_by_value.cpp
    title: tests/daily_offline_range_mode_by_value.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineRangeModeByValue.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OfflineRangeModeByValue.hpp
  bundledCode: "#line 2 \"daily/algorithm/OfflineRangeModeByValue.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineRangeModeByValue.hpp.html\n\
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
    \ eez::daily\n#line 6 \"daily/algorithm/OfflineRangeModeByValue.hpp\"\n#include\
    \ <array>\n#line 8 \"daily/algorithm/OfflineRangeModeByValue.hpp\"\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#line 15 \"daily/algorithm/OfflineRangeModeByValue.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class T>\nstruct RangeModeByValueQuery\
    \ {\n    TimedRange range;\n    std::optional<T> low, high;            // Unbounded\
    \ sides are nullopt.\n    std::size_t kth = 0;                  // Zero-based\
    \ among tied keys in comparator order.\n};\n\ntemplate<class T>\nstruct RangeModeByValueResult\
    \ {\n    int frequency = 0, tied = 0;\n    std::optional<T> first, last, kth;\n\
    };\n\nnamespace detail {\nclass RangeModeByValueTree {\n    struct Peak {\n  \
    \      int frequency = 0, tied = 0;\n        friend bool operator==(Peak,Peak)\
    \ = default;\n    };\n\n    static Peak join(Peak a, Peak b) {\n        if (a.frequency\
    \ != b.frequency) return a.frequency > b.frequency ? a : b;\n        return {a.frequency,a.tied+b.tied};\n\
    \    }\n\n    std::size_t base_ = 1;\n    std::vector<Peak> tree_;\n\n    std::size_t\
    \ select(std::size_t p, int maximum, int rank) const {\n        while (p < base_)\
    \ {\n            p *= 2;\n            const auto left = tree_[p].frequency ==\
    \ maximum ? tree_[p].tied : 0;\n            if (rank >= left) { rank -= left;\
    \ ++p; }\n        }\n        return p-base_;\n    }\npublic:\n    explicit RangeModeByValueTree(std::size_t\
    \ keys) {\n        while (base_ < keys) {\n            if (base_ > tree_.max_size()/4)\
    \ throw std::length_error(\"range mode tree size\");\n            base_ *= 2;\n\
    \        }\n        tree_.resize(2*base_);\n    }\n\n    void update(std::size_t\
    \ key, int difference) {\n        auto p = base_+key;\n        const int f = tree_[p].frequency+difference;\n\
    \        tree_[p] = {f,f != 0};\n        for (p /= 2; p; p /= 2) {\n         \
    \   const auto next = join(tree_[2*p],tree_[2*p+1]);\n            if (next ==\
    \ tree_[p]) break;\n            tree_[p] = next;\n        }\n    }\n\n    template<class\
    \ T>\n    RangeModeByValueResult<T> result(std::size_t l,std::size_t r,std::size_t\
    \ k,\n                                   const std::vector<T>& keys) const {\n\
    \        if (l >= r) return {};\n        constexpr auto bits = std::numeric_limits<std::size_t>::digits;\n\
    \        std::array<std::size_t,bits> left, right;\n        std::size_t nl = 0,\
    \ nr = 0;\n        Peak maximum;\n        for (l += base_, r += base_; l < r;\
    \ l /= 2, r /= 2) {\n            if (l%2) {\n                maximum = join(maximum,tree_[l]);\n\
    \                left[nl++] = l++;\n            }\n            if (r%2) {\n  \
    \              maximum = join(maximum,tree_[--r]);\n                right[nr++]\
    \ = r;\n            }\n        }\n        if (!maximum.frequency) return {};\n\
    \        const auto ranked = [&](int rank) {\n            for (std::size_t i =\
    \ 0; i < nl+nr; ++i) {\n                const auto p = i < nl ? left[i] : right[nl+nr-1-i];\n\
    \                if (tree_[p].frequency != maximum.frequency) continue;\n    \
    \            if (rank < tree_[p].tied) return select(p,maximum.frequency,rank);\n\
    \                rank -= tree_[p].tied;\n            }\n            throw std::logic_error(\"\
    range mode rank invariant\");\n        };\n        RangeModeByValueResult<T> answer{maximum.frequency,maximum.tied,\n\
    \            keys[ranked(0)],keys[ranked(maximum.tied-1)],std::nullopt};\n   \
    \     if (k < static_cast<std::size_t>(maximum.tied)) answer.kth = keys[ranked(static_cast<int>(k))];\n\
    \        return answer;\n    }\n};\n} // namespace detail\n\ntemplate<class T,class\
    \ Less = std::less<>>\nstd::vector<RangeModeByValueResult<T>> offline_range_mode_by_value(\n\
    \    std::span<const T> initial,std::span<const MoPointAssignment<T>> changes,\n\
    \    std::span<const RangeModeByValueQuery<T>> queries,Less less = {}) {\n   \
    \ if (!std::in_range<int>(initial.size())) throw std::length_error(\"range mode\
    \ array length\");\n    const auto n = static_cast<int>(initial.size());\n   \
    \ for (const auto& change : changes)\n        if (change.index < 0 || change.index\
    \ >= n) throw std::out_of_range(\"range mode assignment\");\n    for (const auto&\
    \ q : queries)\n        if (q.range.l < 0 || q.range.l > q.range.r || q.range.r\
    \ > n || q.range.time > changes.size())\n            throw std::out_of_range(\"\
    range mode query\");\n    if (queries.empty()) return {};\n    std::vector<T>\
    \ keys(initial.begin(),initial.end());\n    for (const auto& c : changes) keys.push_back(c.value);\n\
    \    // Keep the first supplied representative of equivalent keys.\n    std::stable_sort(keys.begin(),keys.end(),less);\n\
    \    keys.erase(std::unique(keys.begin(),keys.end(),[&](const T& a,const T& b)\
    \ {\n        return !less(a,b) && !less(b,a);\n    }),keys.end());\n    const\
    \ auto lower = [&](const T& x) {\n        return static_cast<std::size_t>(std::lower_bound(keys.begin(),keys.end(),x,less)-keys.begin());\n\
    \    };\n    const auto upper = [&](const T& x) {\n        return static_cast<std::size_t>(std::upper_bound(keys.begin(),keys.end(),x,less)-keys.begin());\n\
    \    };\n    std::vector<std::size_t> a;\n    a.reserve(initial.size());\n   \
    \ for (const auto& x : initial) a.push_back(lower(x));\n    std::vector<std::pair<std::size_t,std::size_t>>\
    \ bands;\n    bands.reserve(queries.size());\n    for (const auto& q : queries)\
    \ {\n        if (q.low && q.high && less(*q.high,*q.low)) bands.emplace_back(0,0);\n\
    \        else bands.emplace_back(q.low ? lower(*q.low) : 0,q.high ? upper(*q.high)\
    \ : keys.size());\n    }\n\n    std::vector<RangeModeByValueResult<T>> ans(queries.size());\n\
    \    struct State {\n        const std::vector<T>& keys;\n        const std::vector<std::size_t>&\
    \ a;\n        const std::vector<std::pair<std::size_t,std::size_t>>& bands;\n\
    \        std::span<const RangeModeByValueQuery<T>> queries;\n        std::vector<RangeModeByValueResult<T>>&\
    \ ans;\n        detail::RangeModeByValueTree tree;\n        void add_left(int\
    \ i) { tree.update(a[i],1); }\n        void add_right(int i) { add_left(i); }\n\
    \        void remove_left(int i) { tree.update(a[i],-1); }\n        void remove_right(int\
    \ i) { remove_left(i); }\n        void add_left(int,std::size_t v) { tree.update(v,1);\
    \ }\n        void add_right(int i,std::size_t v) { add_left(i,v); }\n        void\
    \ remove_left(int,std::size_t v) { tree.update(v,-1); }\n        void remove_right(int\
    \ i,std::size_t v) { remove_left(i,v); }\n        void replace(int,std::size_t\
    \ from,std::size_t to) {\n            if (from != to) { tree.update(from,-1);\
    \ tree.update(to,1); }\n        }\n        void answer(std::size_t i) {\n    \
    \        const auto [l,r] = bands[i];\n            ans[i] = tree.template result<T>(l,r,queries[i].kth,keys);\n\
    \        }\n    } state{keys,a,bands,queries,ans,detail::RangeModeByValueTree(keys.size())};\n\
    \    if (changes.empty()) {\n        std::vector<std::pair<int,int>> ranges;\n\
    \        ranges.reserve(queries.size());\n        for (const auto& q : queries)\
    \ ranges.emplace_back(q.range.l,q.range.r);\n        run_mo(n,ranges,state);\n\
    \    } else {\n        std::vector<TimedRange> ranges;\n        ranges.reserve(queries.size());\n\
    \        for (const auto& q : queries) ranges.push_back(q.range);\n        std::vector<MoPointAssignment<std::size_t>>\
    \ edits;\n        edits.reserve(changes.size());\n        for (const auto& c :\
    \ changes) edits.push_back({c.index,lower(c.value)});\n        run_mo_with_updates<std::size_t>(a,edits,ranges,state);\n\
    \    }\n    return ans;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OfflineRangeModeByValue.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineRangeModeByValue.hpp.html\n\
    #include \"MoOrder.hpp\"\n#include \"MoWithUpdates.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cstddef>\n#include <functional>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class T>\nstruct RangeModeByValueQuery\
    \ {\n    TimedRange range;\n    std::optional<T> low, high;            // Unbounded\
    \ sides are nullopt.\n    std::size_t kth = 0;                  // Zero-based\
    \ among tied keys in comparator order.\n};\n\ntemplate<class T>\nstruct RangeModeByValueResult\
    \ {\n    int frequency = 0, tied = 0;\n    std::optional<T> first, last, kth;\n\
    };\n\nnamespace detail {\nclass RangeModeByValueTree {\n    struct Peak {\n  \
    \      int frequency = 0, tied = 0;\n        friend bool operator==(Peak,Peak)\
    \ = default;\n    };\n\n    static Peak join(Peak a, Peak b) {\n        if (a.frequency\
    \ != b.frequency) return a.frequency > b.frequency ? a : b;\n        return {a.frequency,a.tied+b.tied};\n\
    \    }\n\n    std::size_t base_ = 1;\n    std::vector<Peak> tree_;\n\n    std::size_t\
    \ select(std::size_t p, int maximum, int rank) const {\n        while (p < base_)\
    \ {\n            p *= 2;\n            const auto left = tree_[p].frequency ==\
    \ maximum ? tree_[p].tied : 0;\n            if (rank >= left) { rank -= left;\
    \ ++p; }\n        }\n        return p-base_;\n    }\npublic:\n    explicit RangeModeByValueTree(std::size_t\
    \ keys) {\n        while (base_ < keys) {\n            if (base_ > tree_.max_size()/4)\
    \ throw std::length_error(\"range mode tree size\");\n            base_ *= 2;\n\
    \        }\n        tree_.resize(2*base_);\n    }\n\n    void update(std::size_t\
    \ key, int difference) {\n        auto p = base_+key;\n        const int f = tree_[p].frequency+difference;\n\
    \        tree_[p] = {f,f != 0};\n        for (p /= 2; p; p /= 2) {\n         \
    \   const auto next = join(tree_[2*p],tree_[2*p+1]);\n            if (next ==\
    \ tree_[p]) break;\n            tree_[p] = next;\n        }\n    }\n\n    template<class\
    \ T>\n    RangeModeByValueResult<T> result(std::size_t l,std::size_t r,std::size_t\
    \ k,\n                                   const std::vector<T>& keys) const {\n\
    \        if (l >= r) return {};\n        constexpr auto bits = std::numeric_limits<std::size_t>::digits;\n\
    \        std::array<std::size_t,bits> left, right;\n        std::size_t nl = 0,\
    \ nr = 0;\n        Peak maximum;\n        for (l += base_, r += base_; l < r;\
    \ l /= 2, r /= 2) {\n            if (l%2) {\n                maximum = join(maximum,tree_[l]);\n\
    \                left[nl++] = l++;\n            }\n            if (r%2) {\n  \
    \              maximum = join(maximum,tree_[--r]);\n                right[nr++]\
    \ = r;\n            }\n        }\n        if (!maximum.frequency) return {};\n\
    \        const auto ranked = [&](int rank) {\n            for (std::size_t i =\
    \ 0; i < nl+nr; ++i) {\n                const auto p = i < nl ? left[i] : right[nl+nr-1-i];\n\
    \                if (tree_[p].frequency != maximum.frequency) continue;\n    \
    \            if (rank < tree_[p].tied) return select(p,maximum.frequency,rank);\n\
    \                rank -= tree_[p].tied;\n            }\n            throw std::logic_error(\"\
    range mode rank invariant\");\n        };\n        RangeModeByValueResult<T> answer{maximum.frequency,maximum.tied,\n\
    \            keys[ranked(0)],keys[ranked(maximum.tied-1)],std::nullopt};\n   \
    \     if (k < static_cast<std::size_t>(maximum.tied)) answer.kth = keys[ranked(static_cast<int>(k))];\n\
    \        return answer;\n    }\n};\n} // namespace detail\n\ntemplate<class T,class\
    \ Less = std::less<>>\nstd::vector<RangeModeByValueResult<T>> offline_range_mode_by_value(\n\
    \    std::span<const T> initial,std::span<const MoPointAssignment<T>> changes,\n\
    \    std::span<const RangeModeByValueQuery<T>> queries,Less less = {}) {\n   \
    \ if (!std::in_range<int>(initial.size())) throw std::length_error(\"range mode\
    \ array length\");\n    const auto n = static_cast<int>(initial.size());\n   \
    \ for (const auto& change : changes)\n        if (change.index < 0 || change.index\
    \ >= n) throw std::out_of_range(\"range mode assignment\");\n    for (const auto&\
    \ q : queries)\n        if (q.range.l < 0 || q.range.l > q.range.r || q.range.r\
    \ > n || q.range.time > changes.size())\n            throw std::out_of_range(\"\
    range mode query\");\n    if (queries.empty()) return {};\n    std::vector<T>\
    \ keys(initial.begin(),initial.end());\n    for (const auto& c : changes) keys.push_back(c.value);\n\
    \    // Keep the first supplied representative of equivalent keys.\n    std::stable_sort(keys.begin(),keys.end(),less);\n\
    \    keys.erase(std::unique(keys.begin(),keys.end(),[&](const T& a,const T& b)\
    \ {\n        return !less(a,b) && !less(b,a);\n    }),keys.end());\n    const\
    \ auto lower = [&](const T& x) {\n        return static_cast<std::size_t>(std::lower_bound(keys.begin(),keys.end(),x,less)-keys.begin());\n\
    \    };\n    const auto upper = [&](const T& x) {\n        return static_cast<std::size_t>(std::upper_bound(keys.begin(),keys.end(),x,less)-keys.begin());\n\
    \    };\n    std::vector<std::size_t> a;\n    a.reserve(initial.size());\n   \
    \ for (const auto& x : initial) a.push_back(lower(x));\n    std::vector<std::pair<std::size_t,std::size_t>>\
    \ bands;\n    bands.reserve(queries.size());\n    for (const auto& q : queries)\
    \ {\n        if (q.low && q.high && less(*q.high,*q.low)) bands.emplace_back(0,0);\n\
    \        else bands.emplace_back(q.low ? lower(*q.low) : 0,q.high ? upper(*q.high)\
    \ : keys.size());\n    }\n\n    std::vector<RangeModeByValueResult<T>> ans(queries.size());\n\
    \    struct State {\n        const std::vector<T>& keys;\n        const std::vector<std::size_t>&\
    \ a;\n        const std::vector<std::pair<std::size_t,std::size_t>>& bands;\n\
    \        std::span<const RangeModeByValueQuery<T>> queries;\n        std::vector<RangeModeByValueResult<T>>&\
    \ ans;\n        detail::RangeModeByValueTree tree;\n        void add_left(int\
    \ i) { tree.update(a[i],1); }\n        void add_right(int i) { add_left(i); }\n\
    \        void remove_left(int i) { tree.update(a[i],-1); }\n        void remove_right(int\
    \ i) { remove_left(i); }\n        void add_left(int,std::size_t v) { tree.update(v,1);\
    \ }\n        void add_right(int i,std::size_t v) { add_left(i,v); }\n        void\
    \ remove_left(int,std::size_t v) { tree.update(v,-1); }\n        void remove_right(int\
    \ i,std::size_t v) { remove_left(i,v); }\n        void replace(int,std::size_t\
    \ from,std::size_t to) {\n            if (from != to) { tree.update(from,-1);\
    \ tree.update(to,1); }\n        }\n        void answer(std::size_t i) {\n    \
    \        const auto [l,r] = bands[i];\n            ans[i] = tree.template result<T>(l,r,queries[i].kth,keys);\n\
    \        }\n    } state{keys,a,bands,queries,ans,detail::RangeModeByValueTree(keys.size())};\n\
    \    if (changes.empty()) {\n        std::vector<std::pair<int,int>> ranges;\n\
    \        ranges.reserve(queries.size());\n        for (const auto& q : queries)\
    \ ranges.emplace_back(q.range.l,q.range.r);\n        run_mo(n,ranges,state);\n\
    \    } else {\n        std::vector<TimedRange> ranges;\n        ranges.reserve(queries.size());\n\
    \        for (const auto& q : queries) ranges.push_back(q.range);\n        std::vector<MoPointAssignment<std::size_t>>\
    \ edits;\n        edits.reserve(changes.size());\n        for (const auto& c :\
    \ changes) edits.push_back({c.index,lower(c.value)});\n        run_mo_with_updates<std::size_t>(a,edits,ranges,state);\n\
    \    }\n    return ans;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/MoOrder.hpp
  - daily/algorithm/MoWithUpdates.hpp
  isVerificationFile: false
  path: daily/algorithm/OfflineRangeModeByValue.hpp
  requiredBy:
  - tests/daily_offline_range_mode_by_value.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OfflineRangeModeByValue.hpp
layout: document
title: "\u70B9\u5909\u66F4\u5C65\u6B74\u3068\u5024\u57DF\u3092\u6307\u5B9A\u3059\u308B\
  \u533A\u9593\u6700\u983B\u5024"
---

初期列、一点置換の列、照会がまとめて与えられる。
各照会では、何個の置換を適用した時点を見るか、どの添字範囲・値域を対象とするかが指定される。
対象に含まれる値の最大出現回数と、その回数を取る値を求める。

同率の値が複数あれば、その種類数、比較順の先頭と末尾、指定順位の値を返す。
出現しない値は最頻値の候補に含めない。

## API

- `offline_range_mode_by_value<T>(initial,changes,queries,less)`：照会入力順の結果列を返す。
- `MoPointAssignment<T>{index,value}`：第 `index` 要素を `value` に置換する。
- `RangeModeByValueQuery<T>{range,low,high,kth}`： `range={l,r,time}` は、
  先頭から `time` 個の置換を適用した後の半開添字区間 $[l,r)$。
- `low` と `high` は比較順での閉値域の境界。 `nullopt` はその側に境界なし。
  上下逆の値域は空として扱う。
- `RangeModeByValueResult<T>` の `frequency` が最大出現回数、 `tied` が同率最頻の値の種類数。
- `first`、 `last` は同率の先頭・末尾。 `kth` は同率内で $0$ 始まりの指定順位。
  対象が空なら回数・種類数は $0$、値はすべて `nullopt`。順位だけ範囲外なら `kth` のみ `nullopt`。

比較器は狭義弱順序とする。
比較器で同値の値は同じキーとし、返す値は初期列と置換列から最初に与えられた代表。
全照会と置換を先に渡すオフライン処理であり、直前の答えで次の入力が決まる場合には使えない。

## 計算量

初期要素と置換の合計を $P$、照会数を $Q$、異なるキー数を $D$ とする。
Mo 順に範囲を動かす際の位置移動と、適用・取消を行う置換の総数を $V$ とする。

- ソート・圧縮・順序決定は最悪 $$O(P\log^2 P+Q\log Q+Q\log D)$$。整列対象が $1$ 件以下ならその整列は定数時間、$D\le1$ なら照会の値域の変換は全体で $$O(Q)$$。
- 各位置移動、適用・取消、照会は $$O(\log D)$$、合計 $$O((V+Q)\log D)$$。$D\le1$ では各操作は定数時間。
- 領域 $O(P+Q)$。

値順セグメント木の各節点で、最大出現数とそれを持つキー数を保持する。
値域に入る節点だけを見て同率キーを数え、その個数を使って $k$ 番目のキーまで降りる。
置換や値域制限がなく、最頻値を高速に反復照会する場合は専用の `RangeModeIndex` も使える。

## Verify

[Library Checker - Static Range Mode Query](https://judge.yosupo.jp/problem/static_range_mode_query)
は、置換・値域制限なしで、最頻値を一つ求める場合にあたる。
