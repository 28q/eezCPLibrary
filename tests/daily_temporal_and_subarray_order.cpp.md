---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/LongestIncreasingSubsequence.hpp
    title: "\u6700\u9577\u5897\u52A0\u90E8\u5206\u5217\uFF08LIS\uFF09\u306E\u9577\u3055\
      \u3068\u5FA9\u5143"
  - icon: ':warning:'
    path: daily/algorithm/LongestMonotoneSubsequenceCount.hpp
    title: "\u6700\u9577\u5358\u8ABF\u90E8\u5206\u5217\u306E\u9577\u3055\u3068\u500B\
      \u6570"
  - icon: ':warning:'
    path: daily/algorithm/MoWithUpdates.hpp
    title: "\u70B9\u4EE3\u5165\u3042\u308A\u306E\u533A\u9593\u7167\u4F1A\u3092\u51E6\
      \u7406\u3059\u308B Mo \u306E\u30A2\u30EB\u30B4\u30EA\u30BA\u30E0"
  - icon: ':warning:'
    path: daily/algorithm/SubarrayFoldRuns.hpp
    title: "\u90E8\u5206\u914D\u5217\u306E GCD\u30FB\u30D3\u30C3\u30C8\u6F14\u7B97\
      \u306A\u3069\u3092\u7B49\u5024\u533A\u9593\u306B\u5727\u7E2E"
  - icon: ':warning:'
    path: daily/algorithm/TopKSubarraySums.hpp
    title: "\u548C\u304C\u5927\u304D\u3044\u9806\u306B K \u500B\u306E\u90E8\u5206\u914D\
      \u5217\u3068\u7AEF\u70B9"
  - icon: ':warning:'
    path: daily/algorithm/detail/SignedPrefixSum.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u7D2F\u7A4D\u548C\u306E\u5185\u90E8\u88DC\u52A9"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RangeExtremumIndex.hpp
    title: "\u9759\u7684\u306A\u533A\u9593\u306E\u6700\u5C0F\u30FB\u6700\u5927\u4F4D\
      \u7F6E"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/LongestMonotoneSubsequenceCount.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LongestMonotoneSubsequenceCount.hpp.html\n\
    #line 2 \"daily/algorithm/LongestIncreasingSubsequence.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LongestIncreasingSubsequence.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nenum class LisOrder { strict, nondecreasing };\nstruct\
    \ LisResult {\n    std::vector<std::size_t> indices, ending_length;\n};\nnamespace\
    \ lis_detail {\ntemplate<class Seq, class Less, class Visit>\nstd::vector<std::size_t>\
    \ tails(const Seq& a, LisOrder order, Less less, Visit visit) {\n    std::vector<std::size_t>\
    \ t;\n    for (std::size_t i=0; i<a.size(); ++i) {\n        auto before = [&](auto\
    \ x, auto y) { return less(a[x],a[y]); };\n        auto it = order == LisOrder::strict\
    \ ? std::lower_bound(t.begin(),t.end(),i,before)\n                           \
    \                 : std::upper_bound(t.begin(),t.end(),i,before);\n        auto\
    \ k = static_cast<std::size_t>(it-t.begin());\n        visit(i,k,k ? t[k-1] :\
    \ a.size());\n        if (it == t.end()) t.push_back(i); else *it = i;\n    }\n\
    \    return t;\n}\n} // namespace lis_detail\n\ntemplate<class Seq, class Less\
    \ = std::less<>>\nstd::size_t lis_length(const Seq& a, LisOrder order = LisOrder::strict,\
    \ Less less = {}) {\n    return lis_detail::tails(a,order,less,[](auto,auto,auto){}).size();\n\
    }\ntemplate<class Seq, class Less = std::less<>>\nLisResult longest_increasing_subsequence(const\
    \ Seq& a, LisOrder order = LisOrder::strict, Less less = {}) {\n    LisResult\
    \ out;\n    out.ending_length.resize(a.size());\n    std::vector<std::size_t>\
    \ prev(a.size());\n    auto t = lis_detail::tails(a,order,less,[&](auto i, auto\
    \ k, auto p){\n        out.ending_length[i] = k+1;\n        prev[i] = p;\n   \
    \ });\n    if (!t.empty()) {\n        for (auto i=t.back(); i!=a.size(); i=prev[i])\
    \ out.indices.push_back(i);\n        std::reverse(out.indices.begin(),out.indices.end());\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n#line 6 \"daily/algorithm/LongestMonotoneSubsequenceCount.hpp\"\
    \n#include <cstdint>\n#line 8 \"daily/algorithm/LongestMonotoneSubsequenceCount.hpp\"\
    \n#include <numeric>\n#line 10 \"daily/algorithm/LongestMonotoneSubsequenceCount.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class Count>\nstruct MonotoneLengthCount\
    \ {\n    std::size_t length=0;\n    Count count{};\n    bool operator==(const\
    \ MonotoneLengthCount&) const=default;\n};\ntemplate<class Count>\nstruct MonotoneSubsequenceCounts\
    \ {\n    MonotoneLengthCount<Count> best;\n    std::vector<MonotoneLengthCount<Count>>\
    \ ending;\n};\n\n// Counts position-distinct longest subsequences, including one\
    \ empty\n// subsequence only when the input is empty.\ntemplate<class Count=std::uint64_t,class\
    \ Seq,class Less=std::less<>>\nMonotoneSubsequenceCounts<Count> count_longest_monotone_subsequences(\n\
    \    const Seq& a,LisOrder order=LisOrder::strict,Less less=Less{},Count one=Count{1})\
    \ {\n    using Entry=MonotoneLengthCount<Count>;\n    auto merge=[](const Entry&\
    \ x,const Entry& y) -> Entry {\n        if (x.length!=y.length) return x.length>y.length?x:y;\n\
    \        return {x.length,Count(x.count+y.count)};\n    };\n    const auto n=static_cast<std::size_t>(a.size());\n\
    \    MonotoneSubsequenceCounts<Count> result;\n    if (!n) { result.best.count=one;\
    \ return result; }\n    std::vector<std::size_t> indices(n),rank(n);\n    std::iota(indices.begin(),indices.end(),std::size_t{});\n\
    \    std::sort(indices.begin(),indices.end(),[&](auto i,auto j) { return less(a[i],a[j]);\
    \ });\n    std::size_t classes=1;\n    for (std::size_t i=0;i<n;++i) {\n     \
    \   if (i && less(a[indices[i-1]],a[indices[i]])) ++classes;\n        rank[indices[i]]=classes;\n\
    \    }\n    std::vector<Entry> bit(classes+1);\n    result.ending.reserve(n);\n\
    \    for (std::size_t i=0;i<n;++i) {\n        auto p=rank[i];\n        auto q=p-static_cast<unsigned>(order==LisOrder::strict);\n\
    \        Entry best;\n        for (;q;q-=q&(0-q)) best=merge(best,bit[q]);\n \
    \       Entry add{best.length+1,best.length?best.count:one};\n        result.ending.push_back(add);\n\
    \        result.best=merge(result.best,add);\n        for (;p<=classes;p+=p&(0-p))\
    \ bit[p]=merge(bit[p],add);\n    }\n    return result;\n}\n\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/MoWithUpdates.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MoWithUpdates.hpp.html\n\
    #line 4 \"daily/algorithm/MoWithUpdates.hpp\"\n#include <cmath>\n#line 7 \"daily/algorithm/MoWithUpdates.hpp\"\
    \n#include <span>\n#include <stdexcept>\n#include <utility>\n#line 11 \"daily/algorithm/MoWithUpdates.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct TimedRange {\n    int l,r;\n    std::size_t\
    \ time; // use the first 'time' assignments\n};\ntemplate<class T>\nstruct MoPointAssignment\
    \ { int index; T value; };\n\n// State initially represents the empty range. Adds/removes\
    \ get actions in\n// their boundary order; replace is called only for an active\
    \ index.\ntemplate<class T,class State>\nvoid run_mo_with_updates(std::span<const\
    \ T> initial,std::span<const MoPointAssignment<T>> changes,\n                \
    \         std::span<const TimedRange> queries,State& state,int block_size=0) {\n\
    \    if (!std::in_range<int>(initial.size())) throw std::length_error(\"Mo array\
    \ length\");\n    const int n=static_cast<int>(initial.size());\n    if (block_size<0)\
    \ throw std::invalid_argument(\"Mo block size\");\n    if (!block_size) block_size=std::max(1,static_cast<int>(std::pow(n,2.0/3)));\n\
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
    \ eez::daily\n#line 2 \"daily/algorithm/SubarrayFoldRuns.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayFoldRuns.hpp.html\n\
    #line 5 \"daily/algorithm/SubarrayFoldRuns.hpp\"\n#include <limits>\n#line 10\
    \ \"daily/algorithm/SubarrayFoldRuns.hpp\"\n\nnamespace eez::daily {\n\n// Each\
    \ Run covers consecutive starting indices of suffixes ending at\n// the current\
    \ right boundary. Op is applied in left-to-right order.\ntemplate<class T,class\
    \ Op,class Equal=std::equal_to<T>>\nclass SubarrayFoldRuns {\npublic:\n    struct\
    \ Run { std::size_t first,last; T value; };\nprivate:\n    [[no_unique_address]]\
    \ Op op_;\n    [[no_unique_address]] Equal equal_;\n    std::size_t n_=0;\n  \
    \  std::vector<Run> runs_,scratch_;\npublic:\n    explicit SubarrayFoldRuns(Op\
    \ op,Equal equal=Equal{}):op_(std::move(op)),equal_(std::move(equal)) {}\n   \
    \ std::size_t size() const { return n_; }\n    std::span<const Run> runs() const\
    \ & { return runs_; }\n    std::span<const Run> runs() const &&=delete;\n    void\
    \ append(T value) {\n        if (n_==std::numeric_limits<std::size_t>::max())\
    \ throw std::length_error(\"subarray fold length\");\n        scratch_.clear();\n\
    \        auto push=[&](std::size_t l,std::size_t r,T x) {\n            if (!scratch_.empty()\
    \ && equal_(scratch_.back().value,x)) scratch_.back().last=r;\n            else\
    \ scratch_.push_back({l,r,std::move(x)});\n        };\n        for (const auto&\
    \ run:runs_) push(run.first,run.last,op_(run.value,value));\n        push(n_,n_+1,std::move(value));\n\
    \        runs_.swap(scratch_);\n        ++n_;\n    }\n    void clear() {\n   \
    \     n_=0;\n        runs_.clear();\n        scratch_.clear();\n    }\n};\n\n\
    } // namespace eez::daily\n#line 2 \"daily/algorithm/TopKSubarraySums.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TopKSubarraySums.hpp.html\n\
    #line 2 \"daily/algorithm/detail/SignedPrefixSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/SignedPrefixSum.hpp.html\n\
    #line 8 \"daily/algorithm/detail/SignedPrefixSum.hpp\"\n\nnamespace eez::daily::signed_prefix_detail\
    \ {\nusing I = std::int64_t;\nconstexpr I lo = std::numeric_limits<I>::min(),\
    \ hi = std::numeric_limits<I>::max();\n\ninline I checked_add(I x, I y) {\n  \
    \  if ((y > 0 && x > hi - y) || (y < 0 && x < lo - y))\n        throw std::overflow_error(\"\
    signed prefix sum\");\n    return x + y;\n}\n\n// Compares x-y to k without forming\
    \ a potentially overflowing difference.\ninline bool difference_less(I x, I y,\
    \ I k) {\n    if (y > 0 && x < lo + y) return true;\n    if (y < 0 && x > hi +\
    \ y) return false;\n    return x - y < k;\n}\ninline bool difference_greater(I\
    \ x, I y, I k) {\n    if (y > 0 && x < lo + y) return false;\n    if (y < 0 &&\
    \ x > hi + y) return true;\n    return x - y > k;\n}\ninline I checked_difference(I\
    \ x, I y) {\n    if ((y > 0 && x < lo + y) || (y < 0 && x > hi + y))\n       \
    \ throw std::overflow_error(\"signed subarray sum\");\n    return x - y;\n}\n\
    inline std::vector<I> prefix(std::span<const I> a) {\n    std::vector<I> p{0};\n\
    \    for (auto x : a) p.push_back(checked_add(p.back(), x));\n    return p;\n\
    }\n} // namespace eez::daily::signed_prefix_detail\n#line 2 \"daily/data-structure/RangeExtremumIndex.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeExtremumIndex.hpp.html\n\
    // Owning O(1) static arg-extremum with stable ties.\n\n#line 6 \"daily/data-structure/RangeExtremumIndex.hpp\"\
    \n#include <bit>\n#line 10 \"daily/data-structure/RangeExtremumIndex.hpp\"\n#include\
    \ <optional>\n#line 13 \"daily/data-structure/RangeExtremumIndex.hpp\"\n#include\
    \ <type_traits>\n#line 16 \"daily/data-structure/RangeExtremumIndex.hpp\"\n\n\
    namespace eez::daily {\n\nenum class ExtremumTie { earliest, latest };\n\ntemplate<class\
    \ T, class Compare = std::less<T>, ExtremumTie Tie = ExtremumTie::earliest>\n\
    class RangeExtremumIndex {\n    static_assert(!std::is_same_v<T, bool>, \"use\
    \ a byte type instead of vector<bool>\");\n    static constexpr int block = 64;\n\
    \    std::vector<T> values_;\n    [[no_unique_address]] Compare compare_;\n  \
    \  std::vector<std::uint64_t> masks_;\n    std::vector<std::vector<int>> top_;\n\
    \n    // If equivalent, wins from the first/second range give the requested stable\
    \ tie,\n    // even when two sparse intervals overlap: the common part selects\
    \ identically.\n    int pick(int a, int b) const {\n        if constexpr (Tie\
    \ == ExtremumTie::earliest)\n            return compare_(values_[b],values_[a])\
    \ ? b : a;\n        else\n            return compare_(values_[a],values_[b]) ?\
    \ a : b;\n    }\n    int partial(int l, int r) const {\n        const auto mask\
    \ = masks_[r] & (~std::uint64_t(0) << (l % block));\n        return r-r%block+std::countr_zero(mask);\n\
    \    }\n\npublic:\n    explicit RangeExtremumIndex(std::vector<T> values = {},\
    \ Compare compare = Compare{})\n        : values_(std::move(values)), compare_(std::move(compare))\
    \ {\n        if (values_.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"range extremum index too large\");\n  \
    \      const int n = size();\n        masks_.resize(n);\n        if (n == 0) return;\n\
    \        std::vector<int> bottom;\n        bottom.reserve((n-1)/block+1);\n  \
    \      for (int l = 0; l < n;) {\n            const int end = l + std::min(block,n-l);\n\
    \            std::uint64_t stack = 0;\n            for (int i=l;i<end;++i) {\n\
    \                while (stack) {\n                    const int j = std::bit_width(stack)-1;\n\
    \                    if (pick(l+j,i) == l+j) break;\n                    stack\
    \ ^= std::uint64_t(1) << j;\n                }\n                stack |= std::uint64_t(1)\
    \ << (i-l);\n                masks_[i] = stack;\n            }\n            bottom.push_back(partial(l,end-1));\n\
    \            l=end;\n        }\n        const int blocks = int(bottom.size());\n\
    \        top_.push_back(std::move(bottom));\n        for (int h=1;h<=blocks/2;h*=2)\
    \ {\n            const auto& prev = top_.back();\n            std::vector<int>\
    \ row(blocks-2*h+1);\n            for (int i=0;i<int(row.size());++i) row[i]=pick(prev[i],prev[i+h]);\n\
    \            top_.push_back(std::move(row));\n        }\n    }\n\n    int size()\
    \ const { return int(values_.size()); }\n    std::span<const T> values() const\
    \ { return values_; }\n\n    [[nodiscard]] std::optional<int> arg_extremum(int\
    \ l, int r) const {\n        return search(l,r,[](int i){return i;},[&](int a,int\
    \ b){return pick(a,b);});\n    }\n\n    [[nodiscard]] const T* extremum(int l,\
    \ int r) const {\n        return search(l,r,[&](int i){return &values_[i];},[&](const\
    \ T* a,const T* b) {\n            if constexpr (Tie == ExtremumTie::earliest)\n\
    \                return compare_(*b,*a) ? b : a;\n            else\n         \
    \       return compare_(*a,*b) ? a : b;\n        }).value_or(nullptr);\n    }\n\
    \nprivate:\n    template<class Lift,class Choose>\n    auto search(int l,int r,Lift\
    \ lift,Choose choose) const -> std::optional<decltype(lift(0))> {\n        if\
    \ (l < 0 || l > r || r > size()) throw std::out_of_range(\"invalid extremum range\"\
    );\n        if (l == r) return std::nullopt;\n        --r;\n        const int\
    \ a=l/block, b=r/block;\n        if (a == b) return lift(partial(l,r));\n    \
    \    auto first=lift(partial(l,(a+1)*block-1)), last=lift(partial(b*block,r));\n\
    \        if (a+1 < b) {\n            const int k=std::bit_width(unsigned(b-a-1))-1;\n\
    \            const auto mid=choose(lift(top_[k][a+1]),lift(top_[k][b-(1<<k)]));\n\
    \            first=choose(first,mid);\n        }\n        return choose(first,last);\n\
    \    }\n};\n} // namespace eez::daily\n#line 14 \"daily/algorithm/TopKSubarraySums.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct SubarraySumWitness {\n    std::int64_t sum;\n\
    \    int l,r;\n    bool operator==(const SubarraySumWitness&) const=default;\n\
    };\n\n// Descending sum, ascending (l,r) on ties, nonempty intervals only.\ninline\
    \ std::vector<SubarraySumWitness> top_k_subarray_sums(\n    std::span<const std::int64_t>\
    \ a,std::size_t k,\n    int min_length=1,int max_length=std::numeric_limits<int>::max())\
    \ {\n    if (min_length<=0 || max_length<min_length) throw std::invalid_argument(\"\
    subarray length bounds\");\n    if (a.size()>=static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"array too large\");\n    const int n=static_cast<int>(a.size());\n\
    \    if (n<min_length || !k) return {};\n    const RangeExtremumIndex<std::int64_t,std::greater<std::int64_t>>\
    \ rmq(signed_prefix_detail::prefix(a));\n    const auto prefix=rmq.values();\n\
    \    struct Candidate { SubarraySumWitness best; int lo,hi; };\n    auto pick=[&](int\
    \ l,int lo,int hi) {\n        const int r=*rmq.arg_extremum(lo,hi);\n        return\
    \ Candidate{SubarraySumWitness{signed_prefix_detail::checked_difference(prefix[r],prefix[l]),l,r},lo,hi};\n\
    \    };\n    auto later=[](const Candidate& a,const Candidate& b) {\n        if\
    \ (a.best.sum!=b.best.sum) return a.best.sum<b.best.sum;\n        if (a.best.l!=b.best.l)\
    \ return a.best.l>b.best.l;\n        return a.best.r>b.best.r;\n    };\n    std::vector<Candidate>\
    \ heap;\n    heap.reserve(n-min_length+1);\n    for (int l=0;l<=n-min_length;++l)\n\
    \        heap.push_back(pick(l,l+min_length,l+std::min(n-l,max_length)+1));\n\
    \    std::make_heap(heap.begin(),heap.end(),later);\n    auto push=[&](int l,int\
    \ lo,int hi) {\n        if (lo>=hi) return;\n        heap.push_back(pick(l,lo,hi));\n\
    \        std::push_heap(heap.begin(),heap.end(),later);\n    };\n    std::vector<SubarraySumWitness>\
    \ result;\n    while (result.size()<k && !heap.empty()) {\n        std::pop_heap(heap.begin(),heap.end(),later);\n\
    \        const auto [best,lo,hi]=heap.back();\n        heap.pop_back();\n    \
    \    result.push_back(best);\n        if (result.size()==k) break;\n        push(best.l,lo,best.r);\n\
    \        push(best.l,best.r+1,hi);\n    }\n    return result;\n}\n\n} // namespace\
    \ eez::daily\n#line 6 \"tests/daily_temporal_and_subarray_order.cpp\"\n#include\
    \ <cassert>\n#line 8 \"tests/daily_temporal_and_subarray_order.cpp\"\n#include\
    \ <deque>\n#line 11 \"tests/daily_temporal_and_subarray_order.cpp\"\n#include\
    \ <random>\n#include <string>\n#line 14 \"tests/daily_temporal_and_subarray_order.cpp\"\
    \n\nusing namespace eez::daily;\nstd::mt19937_64 rng(914592);\nint pick(int n)\
    \ { return static_cast<int>(rng()%n); }\nstruct MoTrace {\n    std::deque<std::pair<int,int>>\
    \ active;\n    const std::vector<std::vector<std::pair<int,int>>>& reference;\n\
    \    std::vector<int> seen;\n    explicit MoTrace(const std::vector<std::vector<std::pair<int,int>>>&\
    \ a):reference(a),seen(a.size()) {}\n    void add_left(int i,int x) {\n      \
    \  if (!active.empty()) assert(active.front().first==i+1);\n        active.emplace_front(i,x);\n\
    \    }\n    void add_right(int i,int x) {\n        if (!active.empty()) assert(active.back().first==i-1);\n\
    \        active.emplace_back(i,x);\n    }\n    void remove_left(int i,int x) {\n\
    \        assert((active.front()==std::pair{i,x})); active.pop_front();\n    }\n\
    \    void remove_right(int i,int x) {\n        assert((active.back()==std::pair{i,x}));\
    \ active.pop_back();\n    }\n    void replace(int i,int from,int to) {\n     \
    \   auto k=i-active.front().first;\n        assert(k>=0 && k<static_cast<int>(active.size()));\n\
    \        assert((active[k]==std::pair{i,from}));\n        active[k].second=to;\n\
    \    }\n    void answer(std::size_t i) {\n        assert(!seen[i]++);\n      \
    \  assert(std::equal(active.begin(),active.end(),reference[i].begin(),reference[i].end()));\n\
    \    }\n};\nvoid mo() {\n    for(int trial=0;trial<380;++trial) {\n        int\
    \ n=pick(150),u=n?pick(180):0,q=pick(240);\n        std::vector<int> a(n);\n \
    \       for (int& x:a) x=pick(16)-8;\n        std::vector<MoPointAssignment<int>>\
    \ changes;\n        std::vector<std::vector<int>> states{a};\n        for(int\
    \ j=0;j<u;++j) {\n            int i=pick(n),x=pick(16)-8;\n            changes.push_back({i,x});\n\
    \            states.push_back(states.back());\n            states.back()[i]=x;\n\
    \        }\n        std::vector<TimedRange> queries;\n        std::vector<std::vector<std::pair<int,int>>>\
    \ ref;\n        for(int j=0;j<q;++j) {\n            int l=pick(n+1),r=pick(n+1),t=pick(u+1);\n\
    \            if (l>r) std::swap(l,r);\n            queries.push_back({l,r,static_cast<std::size_t>(t)});\n\
    \            ref.emplace_back();\n            for(int i=l;i<r;++i) ref.back().emplace_back(i,states[t][i]);\n\
    \        }\n        MoTrace checker(ref);\n        run_mo_with_updates<int>(a,changes,queries,checker,trial%4?0:1+pick(250));\n\
    \        assert(checker.active.empty() && std::accumulate(checker.seen.begin(),checker.seen.end(),0)==q);\n\
    \    }\n}\nvoid runs() {\n    auto gcd=[](int a,int b) { return std::gcd(a,b);\
    \ };\n    auto bor=[](int a,int b) { return a|b; };\n    auto check=[]<class F>(F\
    \ f) {\n        for(int t=0;t<330;++t) {\n            SubarrayFoldRuns<int,F>\
    \ ds(f);\n            std::vector<int> a;\n            for(int q=0;q<240;++q)\
    \ {\n                if (q%113==0) { ds.clear(); a.clear(); }\n              \
    \  a.push_back(pick(4096));\n                ds.append(a.back());\n          \
    \      int n=static_cast<int>(a.size());\n                assert(ds.size()==a.size());\n\
    \                std::vector<int> ref(n);\n                ref.back()=a.back();\n\
    \                // GCD and OR are associative so reuse suffix values.\n     \
    \           for(int i=n-2;i>=0;--i) ref[i]=f(a[i],ref[i+1]);\n               \
    \ std::size_t boundary=0;\n                int old=-1;\n                for(const\
    \ auto& [l,r,x]:ds.runs()) {\n                    assert(l==boundary && l<r &&\
    \ r<=a.size() && old!=x);\n                    for(auto i=l;i<r;++i) assert(x==ref[i]);\n\
    \                    boundary=r; old=x;\n                }\n                assert(boundary==a.size());\n\
    \            }\n        }\n    };\n    check(gcd); check(bor);\n    SubarrayFoldRuns<std::string,std::plus<std::string>>\
    \ concat(std::plus<std::string>{});\n    concat.append(\"left\"); concat.append(\"\
    -\"); concat.append(\"right\");\n    assert(concat.runs()[0].value==\"left-right\"\
    \ && concat.runs()[1].value==\"-right\");\n}\nvoid topk() {\n    for(int trial=0;trial<3000;++trial)\
    \ {\n        int n=pick(45),lmin=1+pick(n+3),lmax=lmin+pick(n+3);\n        std::vector<std::int64_t>\
    \ a(n);\n        for(auto& x:a) x=trial%5?pick(20)-10:0;\n        std::vector<SubarraySumWitness>\
    \ ref;\n        for(int l=0;l<n;++l) {\n            std::int64_t sum=0;\n    \
    \        for(int r=l+1;r<=n;++r) {\n                sum+=a[r-1];\n           \
    \     if (lmin<=r-l && r-l<=lmax) ref.push_back({sum,l,r});\n            }\n \
    \       }\n        std::sort(ref.begin(),ref.end(),[](auto a,auto b) {\n     \
    \       return a.sum!=b.sum?a.sum>b.sum:a.l!=b.l?a.l<b.l:a.r<b.r;\n        });\n\
    \        auto k=static_cast<std::size_t>(pick(800));\n        ref.resize(std::min(k,ref.size()));\n\
    \        assert(top_k_subarray_sums(a,k,lmin,lmax)==ref);\n    }\n    constexpr\
    \ auto lo=std::numeric_limits<std::int64_t>::min();\n    constexpr auto hi=std::numeric_limits<std::int64_t>::max();\n\
    \    std::vector<std::int64_t> a{lo,hi,1};\n    assert((top_k_subarray_sums(a,3,1,1)==std::vector<SubarraySumWitness>{{hi,1,2},{1,2,3},{lo,0,1}}));\n\
    \    bool bad=false;\n    try { (void)top_k_subarray_sums(a,3); } catch (const\
    \ std::overflow_error&) { bad=true; }\n    assert(bad);\n    a={hi,1}; bad=false;\n\
    \    try { (void)top_k_subarray_sums(a,1); } catch (const std::overflow_error&)\
    \ { bad=true; }\n    assert(bad);\n    a.assign(200000,1);\n    auto out=top_k_subarray_sums(a,10000,3,45);\n\
    \    assert(out.size()==10000 && out.front().sum==45 && out.back().l==9999 &&\
    \ out.back().r==10044);\n}\nvoid counts() {\n    using C=MonotoneLengthCount<std::uint64_t>;\n\
    \    for(int trial=0;trial<1700;++trial) {\n        int n=pick(14);\n        std::vector<int>\
    \ a(n);\n        for(int& x:a) x=pick(11)-5;\n        for(int m=0;m<4;++m) {\n\
    \            const bool strict=m%2==0,desc=m>=2;\n            auto less=[&](int\
    \ x,int y) { return desc?x>y:x<y; };\n            auto ds=count_longest_monotone_subsequences(a,strict?LisOrder::strict:LisOrder::nondecreasing,less);\n\
    \            std::vector<C> ended(n);\n            C total{};\n            for(int\
    \ s=1;s<(1<<n);++s) {\n                int p=-1;\n                bool good=true;\n\
    \                std::size_t len=0;\n                for(int i=0;i<n;++i) if ((s>>i)&1)\
    \ {\n                    if(p>=0 && (strict?!less(a[p],a[i]):less(a[i],a[p])))\
    \ { good=false; break; }\n                    p=i; ++len;\n                }\n\
    \                if(!good) continue;\n                auto add=[&](C& x) {\n \
    \                   if(x.length<len) x={len,1};\n                    else if(x.length==len)\
    \ ++x.count;\n                };\n                add(ended[p]); add(total);\n\
    \            }\n            if(!n) total.count=1;\n            assert(ds.ending==ended\
    \ && ds.best==total);\n        }\n    }\n    std::vector<int> a;\n    for(int\
    \ i=0;i<12;++i) for(int j=0;j<8;++j) a.push_back(i);\n    auto wrapped=count_longest_monotone_subsequences<std::uint8_t>(a);\n\
    \    assert(wrapped.best.length==12 && wrapped.best.count==0);\n}\nint main()\
    \ { mo(); runs(); topk(); counts(); }\n"
  code: "#include \"../daily/algorithm/LongestMonotoneSubsequenceCount.hpp\"\n#include\
    \ \"../daily/algorithm/MoWithUpdates.hpp\"\n#include \"../daily/algorithm/SubarrayFoldRuns.hpp\"\
    \n#include \"../daily/algorithm/TopKSubarraySums.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <deque>\n#include <limits>\n\
    #include <numeric>\n#include <random>\n#include <string>\n#include <vector>\n\n\
    using namespace eez::daily;\nstd::mt19937_64 rng(914592);\nint pick(int n) { return\
    \ static_cast<int>(rng()%n); }\nstruct MoTrace {\n    std::deque<std::pair<int,int>>\
    \ active;\n    const std::vector<std::vector<std::pair<int,int>>>& reference;\n\
    \    std::vector<int> seen;\n    explicit MoTrace(const std::vector<std::vector<std::pair<int,int>>>&\
    \ a):reference(a),seen(a.size()) {}\n    void add_left(int i,int x) {\n      \
    \  if (!active.empty()) assert(active.front().first==i+1);\n        active.emplace_front(i,x);\n\
    \    }\n    void add_right(int i,int x) {\n        if (!active.empty()) assert(active.back().first==i-1);\n\
    \        active.emplace_back(i,x);\n    }\n    void remove_left(int i,int x) {\n\
    \        assert((active.front()==std::pair{i,x})); active.pop_front();\n    }\n\
    \    void remove_right(int i,int x) {\n        assert((active.back()==std::pair{i,x}));\
    \ active.pop_back();\n    }\n    void replace(int i,int from,int to) {\n     \
    \   auto k=i-active.front().first;\n        assert(k>=0 && k<static_cast<int>(active.size()));\n\
    \        assert((active[k]==std::pair{i,from}));\n        active[k].second=to;\n\
    \    }\n    void answer(std::size_t i) {\n        assert(!seen[i]++);\n      \
    \  assert(std::equal(active.begin(),active.end(),reference[i].begin(),reference[i].end()));\n\
    \    }\n};\nvoid mo() {\n    for(int trial=0;trial<380;++trial) {\n        int\
    \ n=pick(150),u=n?pick(180):0,q=pick(240);\n        std::vector<int> a(n);\n \
    \       for (int& x:a) x=pick(16)-8;\n        std::vector<MoPointAssignment<int>>\
    \ changes;\n        std::vector<std::vector<int>> states{a};\n        for(int\
    \ j=0;j<u;++j) {\n            int i=pick(n),x=pick(16)-8;\n            changes.push_back({i,x});\n\
    \            states.push_back(states.back());\n            states.back()[i]=x;\n\
    \        }\n        std::vector<TimedRange> queries;\n        std::vector<std::vector<std::pair<int,int>>>\
    \ ref;\n        for(int j=0;j<q;++j) {\n            int l=pick(n+1),r=pick(n+1),t=pick(u+1);\n\
    \            if (l>r) std::swap(l,r);\n            queries.push_back({l,r,static_cast<std::size_t>(t)});\n\
    \            ref.emplace_back();\n            for(int i=l;i<r;++i) ref.back().emplace_back(i,states[t][i]);\n\
    \        }\n        MoTrace checker(ref);\n        run_mo_with_updates<int>(a,changes,queries,checker,trial%4?0:1+pick(250));\n\
    \        assert(checker.active.empty() && std::accumulate(checker.seen.begin(),checker.seen.end(),0)==q);\n\
    \    }\n}\nvoid runs() {\n    auto gcd=[](int a,int b) { return std::gcd(a,b);\
    \ };\n    auto bor=[](int a,int b) { return a|b; };\n    auto check=[]<class F>(F\
    \ f) {\n        for(int t=0;t<330;++t) {\n            SubarrayFoldRuns<int,F>\
    \ ds(f);\n            std::vector<int> a;\n            for(int q=0;q<240;++q)\
    \ {\n                if (q%113==0) { ds.clear(); a.clear(); }\n              \
    \  a.push_back(pick(4096));\n                ds.append(a.back());\n          \
    \      int n=static_cast<int>(a.size());\n                assert(ds.size()==a.size());\n\
    \                std::vector<int> ref(n);\n                ref.back()=a.back();\n\
    \                // GCD and OR are associative so reuse suffix values.\n     \
    \           for(int i=n-2;i>=0;--i) ref[i]=f(a[i],ref[i+1]);\n               \
    \ std::size_t boundary=0;\n                int old=-1;\n                for(const\
    \ auto& [l,r,x]:ds.runs()) {\n                    assert(l==boundary && l<r &&\
    \ r<=a.size() && old!=x);\n                    for(auto i=l;i<r;++i) assert(x==ref[i]);\n\
    \                    boundary=r; old=x;\n                }\n                assert(boundary==a.size());\n\
    \            }\n        }\n    };\n    check(gcd); check(bor);\n    SubarrayFoldRuns<std::string,std::plus<std::string>>\
    \ concat(std::plus<std::string>{});\n    concat.append(\"left\"); concat.append(\"\
    -\"); concat.append(\"right\");\n    assert(concat.runs()[0].value==\"left-right\"\
    \ && concat.runs()[1].value==\"-right\");\n}\nvoid topk() {\n    for(int trial=0;trial<3000;++trial)\
    \ {\n        int n=pick(45),lmin=1+pick(n+3),lmax=lmin+pick(n+3);\n        std::vector<std::int64_t>\
    \ a(n);\n        for(auto& x:a) x=trial%5?pick(20)-10:0;\n        std::vector<SubarraySumWitness>\
    \ ref;\n        for(int l=0;l<n;++l) {\n            std::int64_t sum=0;\n    \
    \        for(int r=l+1;r<=n;++r) {\n                sum+=a[r-1];\n           \
    \     if (lmin<=r-l && r-l<=lmax) ref.push_back({sum,l,r});\n            }\n \
    \       }\n        std::sort(ref.begin(),ref.end(),[](auto a,auto b) {\n     \
    \       return a.sum!=b.sum?a.sum>b.sum:a.l!=b.l?a.l<b.l:a.r<b.r;\n        });\n\
    \        auto k=static_cast<std::size_t>(pick(800));\n        ref.resize(std::min(k,ref.size()));\n\
    \        assert(top_k_subarray_sums(a,k,lmin,lmax)==ref);\n    }\n    constexpr\
    \ auto lo=std::numeric_limits<std::int64_t>::min();\n    constexpr auto hi=std::numeric_limits<std::int64_t>::max();\n\
    \    std::vector<std::int64_t> a{lo,hi,1};\n    assert((top_k_subarray_sums(a,3,1,1)==std::vector<SubarraySumWitness>{{hi,1,2},{1,2,3},{lo,0,1}}));\n\
    \    bool bad=false;\n    try { (void)top_k_subarray_sums(a,3); } catch (const\
    \ std::overflow_error&) { bad=true; }\n    assert(bad);\n    a={hi,1}; bad=false;\n\
    \    try { (void)top_k_subarray_sums(a,1); } catch (const std::overflow_error&)\
    \ { bad=true; }\n    assert(bad);\n    a.assign(200000,1);\n    auto out=top_k_subarray_sums(a,10000,3,45);\n\
    \    assert(out.size()==10000 && out.front().sum==45 && out.back().l==9999 &&\
    \ out.back().r==10044);\n}\nvoid counts() {\n    using C=MonotoneLengthCount<std::uint64_t>;\n\
    \    for(int trial=0;trial<1700;++trial) {\n        int n=pick(14);\n        std::vector<int>\
    \ a(n);\n        for(int& x:a) x=pick(11)-5;\n        for(int m=0;m<4;++m) {\n\
    \            const bool strict=m%2==0,desc=m>=2;\n            auto less=[&](int\
    \ x,int y) { return desc?x>y:x<y; };\n            auto ds=count_longest_monotone_subsequences(a,strict?LisOrder::strict:LisOrder::nondecreasing,less);\n\
    \            std::vector<C> ended(n);\n            C total{};\n            for(int\
    \ s=1;s<(1<<n);++s) {\n                int p=-1;\n                bool good=true;\n\
    \                std::size_t len=0;\n                for(int i=0;i<n;++i) if ((s>>i)&1)\
    \ {\n                    if(p>=0 && (strict?!less(a[p],a[i]):less(a[i],a[p])))\
    \ { good=false; break; }\n                    p=i; ++len;\n                }\n\
    \                if(!good) continue;\n                auto add=[&](C& x) {\n \
    \                   if(x.length<len) x={len,1};\n                    else if(x.length==len)\
    \ ++x.count;\n                };\n                add(ended[p]); add(total);\n\
    \            }\n            if(!n) total.count=1;\n            assert(ds.ending==ended\
    \ && ds.best==total);\n        }\n    }\n    std::vector<int> a;\n    for(int\
    \ i=0;i<12;++i) for(int j=0;j<8;++j) a.push_back(i);\n    auto wrapped=count_longest_monotone_subsequences<std::uint8_t>(a);\n\
    \    assert(wrapped.best.length==12 && wrapped.best.count==0);\n}\nint main()\
    \ { mo(); runs(); topk(); counts(); }\n"
  dependsOn:
  - daily/algorithm/LongestMonotoneSubsequenceCount.hpp
  - daily/algorithm/LongestIncreasingSubsequence.hpp
  - daily/algorithm/MoWithUpdates.hpp
  - daily/algorithm/SubarrayFoldRuns.hpp
  - daily/algorithm/TopKSubarraySums.hpp
  - daily/algorithm/detail/SignedPrefixSum.hpp
  - daily/data-structure/RangeExtremumIndex.hpp
  isVerificationFile: false
  path: tests/daily_temporal_and_subarray_order.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_temporal_and_subarray_order.cpp
layout: document
redirect_from:
- /library/tests/daily_temporal_and_subarray_order.cpp
- /library/tests/daily_temporal_and_subarray_order.cpp.html
title: tests/daily_temporal_and_subarray_order.cpp
---
