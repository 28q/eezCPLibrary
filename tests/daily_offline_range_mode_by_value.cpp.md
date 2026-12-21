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
    path: daily/algorithm/OfflineRangeModeByValue.hpp
    title: "\u70B9\u5909\u66F4\u5C65\u6B74\u3068\u5024\u57DF\u3092\u6307\u5B9A\u3059\
      \u308B\u533A\u9593\u6700\u983B\u5024"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \    }\n    return ans;\n}\n\n} // namespace eez::daily\n#line 6 \"tests/daily_offline_range_mode_by_value.cpp\"\
    \n#include <map>\n#include <random>\n#line 9 \"tests/daily_offline_range_mode_by_value.cpp\"\
    \n\nusing namespace eez::daily;\n\ntemplate<class Less>\nvoid verify(const std::vector<int>&\
    \ a,const std::vector<MoPointAssignment<int>>& updates,\n            const std::vector<RangeModeByValueQuery<int>>&\
    \ queries,Less less) {\n    const auto got = offline_range_mode_by_value<int>(a,updates,queries,less);\n\
    \    assert(got.size() == queries.size());\n    for (std::size_t i = 0; i < queries.size();\
    \ ++i) {\n        const auto& q = queries[i];\n        auto b = a;\n        for\
    \ (std::size_t t = 0; t < q.range.time; ++t) b[updates[t].index] = updates[t].value;\n\
    \        std::map<int,int,Less> data(less);\n        for (int j = q.range.l; j\
    \ < q.range.r; ++j) {\n            const auto x = b[j];\n            if ((!q.low\
    \ || !less(x,*q.low)) && (!q.high || !less(*q.high,x))) ++data[x];\n        }\n\
    \        int mode = 0;\n        for (const auto& [x,f] : data) { (void)x; mode\
    \ = std::max(mode,f); }\n        std::vector<int> ties;\n        for (const auto&\
    \ [x,f] : data) if (f == mode) ties.push_back(x);\n        const auto& ans = got[i];\n\
    \        assert(ans.frequency == mode && ans.tied == static_cast<int>(ties.size()));\n\
    \        if (mode) {\n            assert(ans.first == ties.front());\n       \
    \     assert(ans.last == ties.back());\n        } else assert(!ans.first && !ans.last);\n\
    \        if (q.kth < ties.size()) assert(ans.kth == ties[q.kth]);\n        else\
    \ assert(!ans.kth);\n    }\n}\n\nint main() {\n    std::mt19937 gen(7748562);\n\
    \    for (int trial = 0; trial < 1700; ++trial) {\n        const int n = trial%36,\
    \ m = !n || trial%4 == 0 ? 0 : gen()%48;\n        std::vector<int> a(n);\n   \
    \     for (auto& x : a) x = static_cast<int>(gen()%23)-11;\n        std::vector<MoPointAssignment<int>>\
    \ updates;\n        for (int i = 0; i < m; ++i)\n            updates.push_back({static_cast<int>(gen()%n),static_cast<int>(gen()%37)-18});\n\
    \        std::vector<RangeModeByValueQuery<int>> qs;\n        for (int i = 0;\
    \ i < 70; ++i) {\n            int l = gen()%(n+1), r = gen()%(n+1);\n        \
    \    if (i%7 == 0) l = 0, r = n;\n            if (l > r) std::swap(l,r);\n   \
    \         RangeModeByValueQuery<int> q{{l,r,gen()%(m+1)},std::nullopt,std::nullopt,gen()%18};\n\
    \            if (i%2) q.low = static_cast<int>(gen()%45)-22;\n            if (i%3)\
    \ q.high = static_cast<int>(gen()%45)-22;\n            if (q.low && q.high &&\
    \ (*q.low > *q.high) != (trial%2 == 1) && i%5)\n                std::swap(q.low,q.high);\n\
    \            qs.push_back(q);\n        }\n        if (trial%2) verify(a,updates,qs,std::greater<int>{});\n\
    \        else verify(a,updates,qs,std::less<int>{});\n    }\n    struct Key {\
    \ unsigned group, payload; };\n    const auto less = [](const Key& a,const Key&\
    \ b) { return a.group < b.group; };\n    const std::vector<Key> equiv{{3,50},{3,75},{4,4},{4,7},{8,1}};\n\
    \    const std::vector<MoPointAssignment<Key>> mods{{0,{4,60}}};\n    const std::vector<RangeModeByValueQuery<Key>>\
    \ query{\n        {{0,5,0},Key{3,1000},Key{4,0},1}, {{0,5,1},std::nullopt,std::nullopt,0},\n\
    \        {{2,4,0},Key{7,1},std::nullopt,0}};\n    const auto equiv_result = offline_range_mode_by_value<Key>(equiv,mods,query,less);\n\
    \    assert(equiv_result[0].frequency == 2 && equiv_result[0].tied == 2);\n  \
    \  assert(equiv_result[0].first->payload == 50 && equiv_result[0].last->payload\
    \ == 4);\n    assert(equiv_result[0].kth->payload == 4 && equiv_result[1].frequency\
    \ == 3);\n    assert(!equiv_result[2].first && !equiv_result[2].kth);\n\n    std::vector<int>\
    \ reversed;\n    for (int i = 99999; i >= 0; --i) reversed.push_back(i);\n   \
    \ const std::vector<RangeModeByValueQuery<int>> large{\n        {{0,100000,0},1241,89345,293},\n\
    \        {{1000,99900,0},std::nullopt,std::nullopt,0},\n        {{100,110,0},std::numeric_limits<int>::max(),std::nullopt,0}};\n\
    \    auto ans = offline_range_mode_by_value<int>(reversed,{},large);\n    assert(ans[0].frequency\
    \ == 1 && ans[0].tied == 88105 && ans[0].kth == 1534);\n    assert(ans[0].first\
    \ == 1241 && ans[0].last == 89345);\n    assert(ans[1].first == 100 && ans[1].last\
    \ == 98999);\n    assert(!ans[2].first);\n\n    try {\n        (void)offline_range_mode_by_value<int>({},std::vector<MoPointAssignment<int>>{{0,0}},{});\n\
    \        assert(false);\n    } catch (const std::out_of_range&) {}\n    try {\n\
    \        (void)offline_range_mode_by_value<int>({}, {}, std::vector<RangeModeByValueQuery<int>>{\n\
    \            {{0,0,1},std::nullopt,std::nullopt,0}});\n        assert(false);\n\
    \    } catch (const std::out_of_range&) {}\n}\n"
  code: "#include \"../daily/algorithm/OfflineRangeModeByValue.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <functional>\n#include <limits>\n#include <map>\n\
    #include <random>\n#include <vector>\n\nusing namespace eez::daily;\n\ntemplate<class\
    \ Less>\nvoid verify(const std::vector<int>& a,const std::vector<MoPointAssignment<int>>&\
    \ updates,\n            const std::vector<RangeModeByValueQuery<int>>& queries,Less\
    \ less) {\n    const auto got = offline_range_mode_by_value<int>(a,updates,queries,less);\n\
    \    assert(got.size() == queries.size());\n    for (std::size_t i = 0; i < queries.size();\
    \ ++i) {\n        const auto& q = queries[i];\n        auto b = a;\n        for\
    \ (std::size_t t = 0; t < q.range.time; ++t) b[updates[t].index] = updates[t].value;\n\
    \        std::map<int,int,Less> data(less);\n        for (int j = q.range.l; j\
    \ < q.range.r; ++j) {\n            const auto x = b[j];\n            if ((!q.low\
    \ || !less(x,*q.low)) && (!q.high || !less(*q.high,x))) ++data[x];\n        }\n\
    \        int mode = 0;\n        for (const auto& [x,f] : data) { (void)x; mode\
    \ = std::max(mode,f); }\n        std::vector<int> ties;\n        for (const auto&\
    \ [x,f] : data) if (f == mode) ties.push_back(x);\n        const auto& ans = got[i];\n\
    \        assert(ans.frequency == mode && ans.tied == static_cast<int>(ties.size()));\n\
    \        if (mode) {\n            assert(ans.first == ties.front());\n       \
    \     assert(ans.last == ties.back());\n        } else assert(!ans.first && !ans.last);\n\
    \        if (q.kth < ties.size()) assert(ans.kth == ties[q.kth]);\n        else\
    \ assert(!ans.kth);\n    }\n}\n\nint main() {\n    std::mt19937 gen(7748562);\n\
    \    for (int trial = 0; trial < 1700; ++trial) {\n        const int n = trial%36,\
    \ m = !n || trial%4 == 0 ? 0 : gen()%48;\n        std::vector<int> a(n);\n   \
    \     for (auto& x : a) x = static_cast<int>(gen()%23)-11;\n        std::vector<MoPointAssignment<int>>\
    \ updates;\n        for (int i = 0; i < m; ++i)\n            updates.push_back({static_cast<int>(gen()%n),static_cast<int>(gen()%37)-18});\n\
    \        std::vector<RangeModeByValueQuery<int>> qs;\n        for (int i = 0;\
    \ i < 70; ++i) {\n            int l = gen()%(n+1), r = gen()%(n+1);\n        \
    \    if (i%7 == 0) l = 0, r = n;\n            if (l > r) std::swap(l,r);\n   \
    \         RangeModeByValueQuery<int> q{{l,r,gen()%(m+1)},std::nullopt,std::nullopt,gen()%18};\n\
    \            if (i%2) q.low = static_cast<int>(gen()%45)-22;\n            if (i%3)\
    \ q.high = static_cast<int>(gen()%45)-22;\n            if (q.low && q.high &&\
    \ (*q.low > *q.high) != (trial%2 == 1) && i%5)\n                std::swap(q.low,q.high);\n\
    \            qs.push_back(q);\n        }\n        if (trial%2) verify(a,updates,qs,std::greater<int>{});\n\
    \        else verify(a,updates,qs,std::less<int>{});\n    }\n    struct Key {\
    \ unsigned group, payload; };\n    const auto less = [](const Key& a,const Key&\
    \ b) { return a.group < b.group; };\n    const std::vector<Key> equiv{{3,50},{3,75},{4,4},{4,7},{8,1}};\n\
    \    const std::vector<MoPointAssignment<Key>> mods{{0,{4,60}}};\n    const std::vector<RangeModeByValueQuery<Key>>\
    \ query{\n        {{0,5,0},Key{3,1000},Key{4,0},1}, {{0,5,1},std::nullopt,std::nullopt,0},\n\
    \        {{2,4,0},Key{7,1},std::nullopt,0}};\n    const auto equiv_result = offline_range_mode_by_value<Key>(equiv,mods,query,less);\n\
    \    assert(equiv_result[0].frequency == 2 && equiv_result[0].tied == 2);\n  \
    \  assert(equiv_result[0].first->payload == 50 && equiv_result[0].last->payload\
    \ == 4);\n    assert(equiv_result[0].kth->payload == 4 && equiv_result[1].frequency\
    \ == 3);\n    assert(!equiv_result[2].first && !equiv_result[2].kth);\n\n    std::vector<int>\
    \ reversed;\n    for (int i = 99999; i >= 0; --i) reversed.push_back(i);\n   \
    \ const std::vector<RangeModeByValueQuery<int>> large{\n        {{0,100000,0},1241,89345,293},\n\
    \        {{1000,99900,0},std::nullopt,std::nullopt,0},\n        {{100,110,0},std::numeric_limits<int>::max(),std::nullopt,0}};\n\
    \    auto ans = offline_range_mode_by_value<int>(reversed,{},large);\n    assert(ans[0].frequency\
    \ == 1 && ans[0].tied == 88105 && ans[0].kth == 1534);\n    assert(ans[0].first\
    \ == 1241 && ans[0].last == 89345);\n    assert(ans[1].first == 100 && ans[1].last\
    \ == 98999);\n    assert(!ans[2].first);\n\n    try {\n        (void)offline_range_mode_by_value<int>({},std::vector<MoPointAssignment<int>>{{0,0}},{});\n\
    \        assert(false);\n    } catch (const std::out_of_range&) {}\n    try {\n\
    \        (void)offline_range_mode_by_value<int>({}, {}, std::vector<RangeModeByValueQuery<int>>{\n\
    \            {{0,0,1},std::nullopt,std::nullopt,0}});\n        assert(false);\n\
    \    } catch (const std::out_of_range&) {}\n}\n"
  dependsOn:
  - daily/algorithm/OfflineRangeModeByValue.hpp
  - daily/algorithm/MoOrder.hpp
  - daily/algorithm/MoWithUpdates.hpp
  isVerificationFile: false
  path: tests/daily_offline_range_mode_by_value.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_offline_range_mode_by_value.cpp
layout: document
redirect_from:
- /library/tests/daily_offline_range_mode_by_value.cpp
- /library/tests/daily_offline_range_mode_by_value.cpp.html
title: tests/daily_offline_range_mode_by_value.cpp
---
