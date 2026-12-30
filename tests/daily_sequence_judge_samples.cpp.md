---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AdjacentTripleRotation.hpp
    title: "\u9023\u7D9A 3 \u8981\u7D20\u306E\u53F3\u56DE\u8EE2\u3060\u3051\u3067\u5217\
      \u3092\u4E00\u81F4\u3055\u305B\u308B"
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  - icon: ':warning:'
    path: daily/algorithm/LongestCommonSubsequence.hpp
    title: "\u6700\u9577\u5171\u901A\u90E8\u5206\u5217\uFF08LCS\uFF09\u306E\u9577\u3055\
      \u3068\u5FA9\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/LongestIncreasingSubsequence.hpp
    title: "\u6700\u9577\u5897\u52A0\u90E8\u5206\u5217\uFF08LIS\uFF09\u306E\u9577\u3055\
      \u3068\u5FA9\u5143"
  - icon: ':warning:'
    path: daily/algorithm/MoveToEndTransform.hpp
    title: "1 \u8981\u7D20\u3092\u5217\u306E\u5148\u982D\u30FB\u672B\u5C3E\u306B\u79FB\
      \u3059\u6700\u5C0F\u56DE\u6570"
  - icon: ':warning:'
    path: daily/algorithm/SingleElementRelocation.hpp
    title: "1 \u8981\u7D20\u3092\u4EFB\u610F\u306E\u4F4D\u7F6E\u3078\u518D\u633F\u5165\
      \u3059\u308B\u6700\u5C0F\u56DE\u6570"
  - icon: ':warning:'
    path: daily/algorithm/SingleRailwayStack.hpp
    title: "1 \u672C\u306E\u30B9\u30BF\u30C3\u30AF\u3092\u901A\u3057\u305F\u5217\u306E\
      \u4E26\u3079\u66FF\u3048\uFF08\u91CD\u8907\u30FB\u6700\u5C0F\u5BB9\u91CF\u30FB\
      \u6570\u3048\u4E0A\u3052\uFF09"
  - icon: ':warning:'
    path: daily/algorithm/SwapRearrangement.hpp
    title: "\u4EFB\u610F\u4EA4\u63DB\u30FB\u7121\u5411\u8FBA\u4E0A\u306E\u4EA4\u63DB\
      \u306B\u3088\u308B\u5217\u306E\u4E26\u3079\u66FF\u3048"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/tree/OfflineLCA.hpp
    title: "\u30AA\u30D5\u30E9\u30A4\u30F3 LCA\uFF08\u6700\u8FD1\u5171\u901A\u7956\
      \u5148\uFF09\u306E\u4E00\u62EC\u8A08\u7B97"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://atcoder.jp/contests/arc136/tasks/arc136_b
    - https://cses.fi/problemset/task/1162/
    - https://onlinejudge.org/external/5/514.pdf
  bundledCode: "#line 1 \"tests/daily_sequence_judge_samples.cpp\"\n// Original local\
    \ adapters; public fixture sources:\n// https://atcoder.jp/contests/arc136/tasks/arc136_b\n\
    // https://onlinejudge.org/external/5/514.pdf\n// https://cses.fi/problemset/task/1162/\n\
    #line 2 \"daily/algorithm/AdjacentTripleRotation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentTripleRotation.hpp.html\n\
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
    \ eez::daily\n#line 4 \"daily/algorithm/AdjacentTripleRotation.hpp\"\n#include\
    \ <algorithm>\n#line 6 \"daily/algorithm/AdjacentTripleRotation.hpp\"\n#include\
    \ <cstdint>\n#include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n\
    #line 14 \"daily/algorithm/AdjacentTripleRotation.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// In this phase, bring the token currently at \"from\" to \"to\" (from\
    \ > to).\n// The (from-to)/2 starts are from-2, from-4, ...; for odd distance\
    \ append to twice.\nstruct AdjacentTriplePhase { int from, to; };\nstruct AdjacentTripleRotationPlan\
    \ {\n    std::uint64_t operation_count = 0;  // count of THIS witness, not generally\
    \ minimum\n    std::vector<AdjacentTriplePhase> phases;\n\n    template<class\
    \ Visit>\n    void for_each_move(Visit visit) const {\n        for (auto [from,to]\
    \ : phases) {\n            while (from - to >= 2) { from -= 2; visit(from); }\n\
    \            if (from != to) { visit(to); visit(to); }\n        }\n    }\n};\n\
    \nnamespace adjacent_triple_detail {\n// Assign distinct source-position tokens\
    \ to target positions. If the stable\n// assignment is odd, two equal-valued tokens\
    \ can swap destinations at no cost.\ntemplate<class Seq>\nstd::optional<std::vector<int>>\
    \ assignment(const Seq& p, const Seq& q) {\n    if (p.size() != q.size()) return\
    \ std::nullopt;\n    if (p.size() > std::size_t(std::numeric_limits<std::int32_t>::max()))\n\
    \        throw std::length_error(\"AdjacentTripleRotation: length exceeds INT32_MAX\"\
    );\n    const auto n = static_cast<int>(p.size());\n    struct Occurrences { std::vector<int>\
    \ ids; std::size_t used = 0; };\n    std::map<typename Seq::value_type,Occurrences>\
    \ source;\n    for (int i = 0; i < n; ++i) source[p[std::size_t(i)]].ids.push_back(i);\n\
    \    std::vector<int> target(n);\n    int first = n, last = -1;\n    for (int\
    \ i = 0; i < n; ++i) {\n        auto it = source.find(q[std::size_t(i)]);\n  \
    \      if (it == source.end() || it->second.used == it->second.ids.size()) return\
    \ std::nullopt;\n        auto& occ = it->second;\n        target[i] = occ.ids[occ.used++];\n\
    \        if (target[i] != i) { first = std::min(first, i); last = i; }\n    }\n\
    \    std::vector<bool> seen(n);\n    bool odd = false;\n    for (int i = 0; i\
    \ < n; ++i) if (!seen[i]) {\n        for (int j = target[i]; j != i; j = target[j])\
    \ {\n            seen[j] = true;\n            odd = !odd;\n        }\n       \
    \ seen[i] = true;\n    }\n    if (odd) {\n        // Prefer a pair near the changed\
    \ block instead of disturbing a long\n        // matching prefix just because\
    \ that value also occurs near index 0.\n        int twin1 = -1, twin2 = -1;\n\
    \        std::pair<int,int> best{n,n};\n        for (const auto& entry : source)\
    \ {\n            const auto& ids = entry.second.ids;\n            for (std::size_t\
    \ j = 1; j < ids.size(); ++j) {\n                const int a = ids[j-1], b = ids[j];\n\
    \                const std::pair score{std::max(last, b) - std::min(first, a),\
    \ b-a};\n                if (score < best) { best = score; twin1 = a; twin2 =\
    \ b; }\n            }\n        }\n        if (twin1 < 0) return std::nullopt;\n\
    \        std::iter_swap(std::find(target.begin(), target.end(), twin1),\n    \
    \                   std::find(target.begin(), target.end(), twin2));\n    }\n\
    \    return target;\n}\n}  // namespace adjacent_triple_detail\n\ntemplate<class\
    \ Seq>\nbool adjacent_triple_rotation_reachable(const Seq& p, const Seq& q) {\n\
    \    return adjacent_triple_detail::assignment(p, q).has_value();\n}\n\n// Each\
    \ emitted i means one RIGHT rotation: (a[i],a[i+1],a[i+2]) -> (c,a,b).\n// The\
    \ compressed plan has O(N) phases even when its witness has Theta(N^2) moves.\n\
    template<class Seq>\nstd::optional<AdjacentTripleRotationPlan> adjacent_triple_rotation_plan(const\
    \ Seq& p, const Seq& q) {\n    auto target = adjacent_triple_detail::assignment(p,\
    \ q);\n    if (!target) return std::nullopt;\n    const auto n = static_cast<int>(target->size());\n\
    \    AdjacentTripleRotationPlan result;\n    std::vector<int> slot(n);\n    std::iota(slot.begin(),\
    \ slot.end(), 0);\n    auto token = slot;\n    FenwickTree<int> active(std::vector<int>(std::size_t(n),\
    \ 1));\n    for (int i = 0; i < n - 2; ++i) {\n        const int pos = slot[(*target)[i]];\n\
    \        const int d = active.prefix_sum(pos);\n        if (d) {\n           \
    \ result.phases.push_back({i + d, i});\n            result.operation_count +=\
    \ std::uint64_t(d / 2) + 2U * (d % 2);\n        }\n        active.add(pos, -1);\n\
    \        if (d % 2) {\n            // The last two right rotations send [a, target,\
    \ b] to [target, b, a].\n            // Removing target from the active order\
    \ therefore swaps its first two survivors.\n            auto a = active.lower_bound(1),\
    \ b = active.lower_bound(2);\n            std::swap(slot[token[a]], slot[token[b]]);\n\
    \            std::swap(token[a], token[b]);\n        }\n    }\n    // The two\
    \ untouched positions agree because all our moves preserve parity.\n    return\
    \ result;\n}\n\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/SingleRailwayStack.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRailwayStack.hpp.html\n\
    #line 6 \"daily/algorithm/SingleRailwayStack.hpp\"\n#include <functional>\n#line\
    \ 11 \"daily/algorithm/SingleRailwayStack.hpp\"\n\nnamespace eez::daily {\n\n\
    // Read P left-to-right into ONE stack, pop it to emit Q. Schedules distinguish\n\
    // push/pop decisions, not arbitrary labelings of equal occurrences.\nclass SingleRailwayStack\
    \ {\n    using S=std::size_t;\n    using U=std::uint32_t;\n    using V=std::vector<S>;\n\
    public:\n    static constexpr S max_duplicate_length=160;\n    enum class State\
    \ { feasible, infeasible, unknown };\n    enum class Action { push, pop };\n \
    \   struct Step { Action action; S source_id; };\n    struct Result {\n      \
    \  State state=State::unknown;\n        std::optional<S> min_peak;\n        std::optional<U>\
    \ count_mod;\n        S witness_peak=0;\n        std::vector<Step> witness; //\
    \ empty for unknown or impossible\n        std::optional<bool> fits_capacity(S\
    \ capacity) const {\n            if (state==State::infeasible) return false;\n\
    \            if (min_peak) return *min_peak<=capacity;\n            if (state==State::feasible\
    \ && capacity>=witness_peak) return true;\n            if (state==State::feasible\
    \ && !capacity && !witness.empty()) return false;\n            return std::nullopt;\n\
    \        }\n    };\n\nprivate:\n    static Result no() {Result r;r.state=State::infeasible;r.count_mod=0;return\
    \ r;}\n    static void modulus(U mod) {\n        if (!mod) throw std::invalid_argument(\"\
    SingleRailwayStack: positive modulus required\");\n    }\n    struct Cell {U ways=0;std::uint8_t\
    \ peak=255,cut=0;};\n    static Result duplicate_dp(const V& p,const V& q,U mod)\
    \ {\n        const S n=p.size();\n        // (length,i,j): P[i,i+len), Q[j,j+len);\
    \ i>=j in this recurrence.\n        // Flat triangular slices; the universal empty\
    \ interval has one schedule.\n        std::vector<S> base(n+1); S total=0;\n \
    \       for (S len=1;len<=n;++len) {\n            base[len]=total;const S m=n-len+1;total+=m*(m+1)/2;\n\
    \        }\n        std::vector<Cell> dp(total);\n        const Cell empty{U(1%mod),0,0};\n\
    \        auto idx=[&](S len,S i,S j){return base[len]+i*(i+1)/2+j;};\n       \
    \ auto get=[&](S len,S i,S j)->const Cell&{return len?dp[idx(len,i,j)]:empty;};\n\
    \        for(S len=1;len<=n;++len) for(S i=0;i+len<=n;++i) for(S j=0;j<=i;++j)\
    \ {\n            Cell& c=dp[idx(len,i,j)];\n            for(S k=0;k<len;++k) if(p[i]==q[j+k])\
    \ {\n                const auto& a=get(k,i+1,j); if(a.peak==255)continue;\n  \
    \              const auto& b=get(len-k-1,i+k+1,j+k+1);if(b.peak==255)continue;\n\
    \                const int h=std::max(1+int(a.peak),int(b.peak));\n          \
    \      if(h<c.peak){c.peak=std::uint8_t(h);c.cut=std::uint8_t(k);}\n         \
    \       c.ways=U((std::uint64_t(a.ways)*b.ways+c.ways)%mod);\n            }\n\
    \        }\n        const auto& root=get(n,0,0);\n        if(root.peak==255)return\
    \ no();\n        Result r;r.state=State::feasible;r.min_peak=r.witness_peak=root.peak;r.count_mod=root.ways;\n\
    \        auto emit=[&](auto&& self,S len,S i,S j)->void {\n            if(!len)return;\n\
    \            S k=get(len,i,j).cut;\n            r.witness.push_back({Action::push,i});\n\
    \            self(self,k,i+1,j);\n            r.witness.push_back({Action::pop,i});\n\
    \            self(self,len-k-1,i+k+1,j+k+1);\n        };\n        emit(emit,n,0,0);return\
    \ r;\n    }\n\n    static Result greedy_duplicates(const V& p,const V& q) {\n\
    \        Result r;V stack;S j=0;\n        for(S i=0;i<p.size();++i) {\n      \
    \      stack.push_back(i);r.witness.push_back({Action::push,i});\n           \
    \ r.witness_peak=std::max(r.witness_peak,stack.size());\n            while(!stack.empty()\
    \ && p[stack.back()]==q[j]) {\n                r.witness.push_back({Action::pop,stack.back()});stack.pop_back();++j;\n\
    \            }\n        }\n        // Greedy failure is not a proof with equal\
    \ labels.\n        if(j!=q.size())return {};\n        r.state=State::feasible;\n\
    \        if(p==q)r.min_peak=p.empty()?0:1;\n        return r; // valid upper bound,\
    \ schedule multiplicity not computed\n    }\npublic:\n    // Input is [0,n) in\
    \ increasing order. q contains the desired original IDs.\n    static Result from_permutation(const\
    \ V& q,U mod=998244353) {\n        modulus(mod);Result r;V stack;S next=0;\n \
    \       for (S want:q) {\n            if(want>=q.size())return no();\n       \
    \     while(next<=want) {stack.push_back(next);r.witness.push_back({Action::push,next++});}\n\
    \            r.witness_peak=std::max(r.witness_peak,stack.size());\n         \
    \   if(stack.empty() || stack.back()!=want)return no();\n            stack.pop_back();r.witness.push_back({Action::pop,want});\n\
    \        }\n        r.state=State::feasible;r.min_peak=r.witness_peak;r.count_mod=1%mod;return\
    \ r;\n    }\n\n    // Above the duplicate cap, a successful greedy simulation\
    \ is still a\n    // certificate of feasibility; its failure returns unknown,\
    \ not infeasible.\n    template<class Seq,class Compare=std::less<>>\n    static\
    \ Result solve(const Seq& p,const Seq& q,U mod=998244353,S duplicate_limit=96,Compare\
    \ cmp={}) {\n        modulus(mod);const S n=p.size();\n        if(q.size()!=n)return\
    \ no();\n        std::map<typename Seq::value_type,S,Compare> id(cmp);\n     \
    \   V a,b,need;\n        for(const auto& x:p) {\n            auto [it,fresh]=id.try_emplace(x,id.size());\n\
    \            if(fresh) need.push_back(0);\n            a.push_back(it->second);++need[it->second];\n\
    \        }\n        for(const auto& x:q) {\n            auto it=id.find(x);\n\
    \            if(it==id.end() || !need[it->second])return no();\n            b.push_back(it->second);--need[it->second];\n\
    \        }\n        if(id.size()==n)return from_permutation(b,mod); // first-seen\
    \ IDs = source IDs\n        if(n<=std::min(duplicate_limit,max_duplicate_length))return\
    \ duplicate_dp(a,b,mod);\n        return greedy_duplicates(a,b);\n    }\n};\n\
    } // namespace eez::daily\n#line 2 \"daily/algorithm/InversionCount.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/InversionCount.hpp.html\n\
    #line 8 \"daily/algorithm/InversionCount.hpp\"\n\nnamespace eez::daily {\n\nstruct\
    \ InversionProfile {\n    std::uint64_t total = 0;\n    std::vector<std::size_t>\
    \ greater_before, smaller_after;\n};\nnamespace inversion_detail {\ntemplate<bool\
    \ profile, class Seq, class Less>\nInversionProfile solve(const Seq& a, Less less)\
    \ {\n    const std::size_t n = a.size();\n    std::vector<std::size_t> id(n),\
    \ tmp(n);\n    std::iota(id.begin(), id.end(), std::size_t{0});\n    InversionProfile\
    \ out;\n    if constexpr (profile) { out.greater_before.resize(n); out.smaller_after.resize(n);\
    \ }\n    auto sort = [&](auto&& self, std::size_t l, std::size_t r) -> void {\n\
    \        if (r-l < 2) return;\n        auto m = l+(r-l)/2;\n        self(self,l,m);\
    \ self(self,m,r);\n        auto i=l, j=m;\n        for (auto k=l; k<r; ++k) {\n\
    \            if (j<r && (i==m || less(a[id[j]],a[id[i]]))) {\n               \
    \ out.total += m-i;\n                if constexpr (profile) out.greater_before[id[j]]\
    \ += m-i;\n                tmp[k] = id[j++];\n            } else {\n         \
    \       if constexpr (profile) out.smaller_after[id[i]] += j-m;\n            \
    \    tmp[k] = id[i++];\n            }\n        }\n        for (auto k=l; k<r;\
    \ ++k) id[k]=tmp[k];\n    };\n    sort(sort,0,n);\n    return out;\n}\n} // namespace\
    \ inversion_detail\n\ntemplate<class Seq, class Less = std::less<>>\nstd::uint64_t\
    \ inversion_count(const Seq& a, Less less = {}) {\n    return inversion_detail::solve<false>(a,less).total;\n\
    }\ntemplate<class Seq, class Less = std::less<>>\nInversionProfile inversion_profile(const\
    \ Seq& a, Less less = {}) {\n    return inversion_detail::solve<true>(a,less);\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MoveToEndTransform.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MoveToEndTransform.hpp.html\n\
    #line 10 \"daily/algorithm/MoveToEndTransform.hpp\"\n\nnamespace eez::daily {\n\
    \n// An operation removes one occurrence, then inserts it at the front/back.\n\
    // Values equivalent under Compare are interchangeable; witnesses identify\n//\
    \ physical occurrences by both original index and current (pre-move) index.\n\
    class MoveToEndTransform {\n    using S = std::size_t;\n    using Segment = std::pair<S,S>;\n\
    \    std::vector<S> p_, q_;\n    std::vector<std::vector<S>> pos_; // target positions\
    \ for each symbol\n    bool ok_ = false, equal_ = false;\n\n    Segment front_segment()\
    \ const {\n        S j = q_.size();\n        for (S i = p_.size(); i && j; --i)\n\
    \            if (p_[i-1] == q_[j-1]) --j;\n        return {j,q_.size()};\n   \
    \ }\n    Segment back_segment() const {\n        S j = 0;\n        for (S x :\
    \ p_)\n            if (j < q_.size() && q_[j] == x) ++j;\n        return {0,j};\n\
    \    }\n    // d[r] = maximum length of a suffix of q[0,r) that is a subsequence\
    \ of p.\n    // Descend through matches, so one source occurrence is never used\
    \ twice.\n    std::vector<S> lengths() const {\n        std::vector<S> d(q_.size()+1,\
    \ 0);\n        for (S x : p_) {\n            const auto& v = pos_[x];\n      \
    \      for (auto it = v.rbegin(); it != v.rend(); ++it) {\n                const\
    \ S j = *it;\n                d[j+1] = std::max(d[j+1], d[j]+1);\n           \
    \ }\n        }\n        return d;\n    }\n    Segment either_segment() const {\n\
    \        if (equal_) return {0,q_.size()};\n        const auto d = lengths();\n\
    \        const S r = static_cast<S>(std::max_element(d.begin(),d.end())-d.begin());\n\
    \        return {r-d[r],r};\n    }\npublic:\n    enum class End { front, back\
    \ };\n    struct Move { S original_index, current_index; End to; };\n    struct\
    \ Plan {\n        S kept_first, kept_last; // half-open target block of unmoved\
    \ occurrences\n        std::vector<Move> moves; // in execution order\n    };\n\
    \n    // Seq: vector, string, span, ...; indices [0,size()), copyable ordered\
    \ keys.\n    template<class Seq, class Compare = std::less<>>\n    MoveToEndTransform(const\
    \ Seq& p, const Seq& q, Compare cmp = {}) {\n        const S n = p.size();\n \
    \       if (n != q.size()) return;\n        std::map<typename Seq::value_type,S,Compare>\
    \ id(cmp);\n        p_.reserve(n); q_.reserve(n);\n        std::vector<S> freq;\n\
    \        for (const auto& x : p) {\n            auto [it, fresh] = id.try_emplace(x,id.size());\n\
    \            if (fresh) freq.push_back(0);\n            p_.push_back(it->second);\n\
    \            ++freq[it->second];\n        }\n        pos_.resize(id.size());\n\
    \        for (const auto& x : q) {\n            auto it = id.find(x);\n      \
    \      if (it == id.end() || !freq[it->second]) return;\n            const S k\
    \ = it->second;\n            --freq[k]; pos_[k].push_back(q_.size()); q_.push_back(k);\n\
    \        }\n        ok_ = true; equal_ = (p_ == q_);\n    }\n    bool reachable()\
    \ const { return ok_; }\n\n    std::optional<S> front_count() const {\n      \
    \  if (!ok_) return std::nullopt;\n        return front_segment().first;\n   \
    \ }\n    std::optional<S> back_count() const {\n        if (!ok_) return std::nullopt;\n\
    \        return q_.size()-back_segment().second;\n    }\n    std::optional<S>\
    \ either_count() const {\n        if (!ok_) return std::nullopt;\n        auto\
    \ [l,r] = either_segment();\n        return q_.size()-(r-l);\n    }\n\nprivate:\n\
    \    // A move to the front in reverse target-prefix order, then moves to the\n\
    \    // back in suffix order. Fenwick stores only as-yet-unmoved source tokens.\n\
    \    std::optional<Plan> make_plan(Segment block) const {\n        if (!ok_) return\
    \ std::nullopt;\n        const S n = p_.size(); const auto [l,r] = block;\n  \
    \      Plan out{l,r,{}};\n        if (r-l == n) return equal_ ? std::optional<Plan>(std::move(out))\
    \ : std::nullopt;\n        std::vector<std::vector<S>> spare(pos_.size());\n \
    \       S j = l;\n        for (S i = 0; i < n; ++i) {\n            if (j < r &&\
    \ p_[i] == q_[j]) ++j;\n            else spare[p_[i]].push_back(i);\n        }\n\
    \        if (j != r) return std::nullopt;\n        out.moves.reserve(n-(r-l));\n\
    \        std::vector<S> bit(n+1);\n        for (S i = 1; i <= n; ++i) bit[i] =\
    \ i & (S(0)-i);\n        S front = 0;\n        auto emit = [&](S dst, End to)\
    \ {\n            auto& v = spare[q_[dst]]; const S src = v.back(); v.pop_back();\n\
    \            S current = front;\n            for (S i = src; i; i &= i-1) current\
    \ += bit[i];\n            // A budget witness need not move an element already\
    \ at that end.\n            if (!((to == End::front && current == 0) ||\n    \
    \              (to == End::back && current == n-1)))\n                out.moves.push_back({src,current,to});\n\
    \            for (S i = src+1; i <= n;) {\n                --bit[i];\n       \
    \         const S step = i & (S(0)-i);\n                if (step > n-i) break;\n\
    \                i += step;\n            }\n            if (to == End::front)\
    \ ++front;\n        };\n        for (S k = l; k; --k) emit(k-1, End::front);\n\
    \        for (S k = r; k < n; ++k) emit(k, End::back);\n        return out;\n\
    \    }\npublic:\n    std::optional<Plan> front_plan() const {\n        if (!ok_)\
    \ return std::nullopt;\n        return make_plan(front_segment());\n    }\n  \
    \  std::optional<Plan> back_plan() const {\n        if (!ok_) return std::nullopt;\n\
    \        return make_plan(back_segment());\n    }\n    std::optional<Plan> either_plan()\
    \ const {\n        if (!ok_) return std::nullopt;\n        return make_plan(either_segment());\n\
    \    }\n    // At most front_limit front moves and back_limit back moves. Only\
    \ the\n    // target block between the budgets is forced to remain a subsequence.\n\
    \    bool reachable_with_limits(S front_limit, S back_limit) const {\n       \
    \ if (!ok_) return false;\n        const S n = q_.size(), l = std::min(n,front_limit);\n\
    \        const S r = n-std::min(n,back_limit);\n        if (l >= r) return true;\n\
    \        S j = l;\n        for (S x : p_) if (x == q_[j] && ++j == r) return true;\n\
    \        return false;\n    }\n    // One witness respecting both budgets. Does\
    \ not promise minimum length.\n    std::optional<Plan> with_limits(S front_limit,\
    \ S back_limit) const {\n        if (!ok_) return std::nullopt;\n        const\
    \ S n = q_.size(), l = std::min(n,front_limit);\n        if (equal_) return make_plan({0,n});\n\
    \        const S r = std::max(l,n-std::min(n,back_limit));\n        return make_plan({l,r});\n\
    \    }\n    // All undominated feasible (front count, back count) pairs, in order\n\
    \    // of increasing front count (and strictly decreasing back count).\n    std::vector<Segment>\
    \ pareto_counts() const {\n        if (!ok_) return {};\n        if (equal_) return\
    \ {{0,0}};\n        const auto d = lengths(); const S n = q_.size();\n       \
    \ std::vector<Segment> out;\n        for (S r = 0; r <= n; ++r) {\n          \
    \  const S l = r-d[r];\n            if (!out.empty() && out.back().first == l)\
    \ out.back().second = n-r;\n            else out.emplace_back(l,n-r);\n      \
    \  }\n        return out;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"\
    daily/algorithm/SingleElementRelocation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleElementRelocation.hpp.html\n\
    #line 2 \"daily/algorithm/LongestCommonSubsequence.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LongestCommonSubsequence.hpp.html\n\
    #line 8 \"daily/algorithm/LongestCommonSubsequence.hpp\"\n\nnamespace eez::daily\
    \ {\n\nnamespace lcs_detail {\nusing Indices = std::vector<std::pair<std::size_t,std::size_t>>;\n\
    // Prefix lengths against the shorter sequence; backward scans compute suffixes.\n\
    template<class Match>\nstd::vector<std::size_t> row(std::size_t l, std::size_t\
    \ r, std::size_t p, std::size_t q,\n                             bool backward,\
    \ Match& match) {\n    std::vector<std::size_t> d(q-p+1);\n    for (std::size_t\
    \ i=0; i<r-l; ++i) {\n        std::size_t diag=0;\n        for (std::size_t j=0;\
    \ j<q-p; ++j) {\n            auto old=d[j+1];\n            d[j+1] = match(backward?r-1-i:l+i,\
    \ backward?q-1-j:p+j) ? diag+1 : std::max(d[j],old);\n            diag=old;\n\
    \        }\n    }\n    return d;\n}\ntemplate<class Match>\nIndices witness(std::size_t\
    \ n, std::size_t m, Match match, bool swap_axes) {\n    Indices out;\n    auto\
    \ add=[&](auto i, auto j){ if (swap_axes) out.emplace_back(j,i); else out.emplace_back(i,j);\
    \ };\n    auto rec=[&](auto&& self, std::size_t l, std::size_t r, std::size_t\
    \ p, std::size_t q)->void {\n        if (l==r || p==q) return;\n        if (r-l==1)\
    \ { for (auto j=p;j<q;++j) if (match(l,j)) { add(l,j); break; } return; }\n  \
    \      if (q-p==1) { for (auto i=l;i<r;++i) if (match(i,p)) { add(i,p); break;\
    \ } return; }\n        const auto mid=l+(r-l)/2;\n        std::size_t split=0;\n\
    \        {\n            auto left=row(l,mid,p,q,false,match), right=row(mid,r,p,q,true,match);\n\
    \            for (std::size_t j=1;j<=q-p;++j)\n                if (left[j]+right[q-p-j]\
    \ > left[split]+right[q-p-split]) split=j;\n        }\n        self(self,l,mid,p,p+split);\
    \ self(self,mid,r,p+split,q);\n    };\n    rec(rec,0,n,0,m);\n    return out;\n\
    }\n} // namespace lcs_detail\n\ntemplate<class A, class B, class Eq=std::equal_to<>>\n\
    std::size_t lcs_length(const A& a, const B& b, Eq eq={}) {\n    const std::size_t\
    \ n=a.size(), m=b.size();\n    if (n==0 || m==0) return 0;\n    bool swap_axes=n<m;\n\
    \    auto match=[&](auto i,auto j){return swap_axes ? eq(a[j],b[i]) : eq(a[i],b[j]);};\n\
    \    return lcs_detail::row(0,std::max(n,m),0,std::min(n,m),false,match).back();\n\
    }\ntemplate<class A, class B, class Eq=std::equal_to<>>\nstd::vector<std::pair<std::size_t,std::size_t>>\
    \ lcs_indices(const A& a, const B& b, Eq eq={}) {\n    const std::size_t n=a.size(),\
    \ m=b.size();\n    bool swap_axes=n<m;\n    auto match=[&](auto i,auto j){return\
    \ swap_axes ? eq(a[j],b[i]) : eq(a[i],b[j]);};\n    return lcs_detail::witness(std::max(n,m),std::min(n,m),match,swap_axes);\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/algorithm/LongestIncreasingSubsequence.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/LongestIncreasingSubsequence.hpp.html\n\
    #line 7 \"daily/algorithm/LongestIncreasingSubsequence.hpp\"\n\nnamespace eez::daily\
    \ {\n\nenum class LisOrder { strict, nondecreasing };\nstruct LisResult {\n  \
    \  std::vector<std::size_t> indices, ending_length;\n};\nnamespace lis_detail\
    \ {\ntemplate<class Seq, class Less, class Visit>\nstd::vector<std::size_t> tails(const\
    \ Seq& a, LisOrder order, Less less, Visit visit) {\n    std::vector<std::size_t>\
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
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n#line 13 \"daily/algorithm/SingleElementRelocation.hpp\"\
    \n\nnamespace eez::daily {\n\n// One operation: remove a single occurrence and\
    \ reinsert it at any position.\n// from is before removal; to is the insertion\
    \ index after removal.\nclass SingleElementRelocation {\n    using S = std::size_t;\n\
    \    using Matches = std::vector<std::pair<S,S>>;\n    S n_, lo_ = 0, hi_, kinds_\
    \ = 0;\n    std::vector<S> p_, q_, match_j_, match_i_; // sparse match pairs in\
    \ source order\n    bool ok_ = false;\n\n    Matches middle_kept() const {\n \
    \       if (match_j_.empty()) return lcs_indices(p_,q_);\n        Matches a;\n\
    \        for (S k : longest_increasing_subsequence(match_j_).indices)\n      \
    \      a.emplace_back(match_i_.empty()?k:match_i_[k],match_j_[k]);\n        return\
    \ a;\n    }\npublic:\n    struct Move { S original_index, from, to; };\n    struct\
    \ Plan {\n        Matches kept; // (original index, target index) for unmoved\
    \ occurrences\n        std::vector<Move> moves;\n    };\n\n    template<class\
    \ Seq, class Compare = std::less<>>\n    SingleElementRelocation(const Seq& p,\
    \ const Seq& q, Compare cmp = {}) : n_(p.size()), hi_(n_) {\n        if (n_ !=\
    \ q.size()) return;\n        auto eq = [&](S i) { return !cmp(p[i],q[i]) && !cmp(q[i],p[i]);\
    \ };\n        while (lo_<hi_ && eq(lo_)) ++lo_;\n        while (lo_<hi_ && eq(hi_-1))\
    \ --hi_;\n        const S m=hi_-lo_;\n        if (m==0) { ok_=true; return; }\n\
    \        std::map<typename Seq::value_type,S,Compare> id(cmp);\n        std::vector<S>\
    \ need;\n        for (S i=lo_;i<hi_;++i) {\n            auto [it,fresh]=id.try_emplace(p[i],id.size());\n\
    \            if (fresh) need.push_back(0);\n            S x=it->second; ++need[x];\
    \ p_.push_back(x);\n        }\n        kinds_=id.size();\n        // Only expand\
    \ sparse match sets. Keep worst-case memory linear.\n        const S cap=m>std::numeric_limits<S>::max()/4\
    \ ? std::numeric_limits<S>::max() : 4*m;\n        S pairs=0;\n        bool sparse=true;\n\
    \        for (S f : need) {\n            if (f>(cap-pairs)/f) { sparse=false;\
    \ break; }\n            pairs+=f*f;\n        }\n        for (S i=lo_;i<hi_;++i)\
    \ {\n            auto it=id.find(q[i]);\n            if (it==id.end() || !need[it->second])\
    \ return;\n            --need[it->second]; q_.push_back(it->second);\n       \
    \ }\n        if (kinds_==m) {\n            std::vector<S> pos(m);\n          \
    \  for (S j=0;j<m;++j) pos[q_[j]]=j;\n            match_j_.reserve(m);\n     \
    \       for (S x : p_) match_j_.push_back(pos[x]);\n        } else if (sparse)\
    \ {\n            std::vector<std::vector<S>> pos(kinds_);\n            for (S\
    \ j=0;j<m;++j) pos[q_[j]].push_back(j);\n            match_i_.reserve(pairs);\
    \ match_j_.reserve(pairs);\n            for (S i=0;i<m;++i) {\n              \
    \  const auto& v=pos[p_[i]];\n                // Descending target indices prevent\
    \ an LIS from matching\n                // several target occurrences with one\
    \ source occurrence.\n                for (auto it=v.rbegin();it!=v.rend();++it)\
    \ {\n                    match_i_.push_back(i); match_j_.push_back(*it);\n   \
    \             }\n            }\n        }\n        ok_=true;\n    }\n\n    bool\
    \ reachable() const { return ok_; }\n    std::optional<S> min_moves() const {\n\
    \        if (!ok_) return std::nullopt;\n        return p_.size() - (match_j_.empty()\
    \ ? lcs_length(p_,q_) : lis_length(match_j_));\n    }\n\n    std::optional<Plan>\
    \ plan() const {\n        if (!ok_) return std::nullopt;\n        Plan w;\n  \
    \      const S m=p_.size();\n        auto a=middle_kept();\n        w.kept.reserve(n_-(m-a.size()));\n\
    \        for (S i=0;i<lo_;++i) w.kept.emplace_back(i,i);\n        for (auto [i,j]\
    \ : a) w.kept.emplace_back(i+lo_,j+lo_);\n        for (S i=hi_;i<n_;++i) w.kept.emplace_back(i,i);\n\
    \        if (!m) return w;\n\n        // Merge original slots with as-yet-empty\
    \ target slots. Positions in a\n        // matched pair share a slot. Both coordinate\
    \ sequences are increasing.\n        std::vector<S> src(m), dst(m), who(m,m);\n\
    \        std::vector<char> fixed(m);\n        S i=0,j=0,slots=0;\n        for\
    \ (auto [x,y] : a) {\n            while (i<x) src[i++]=slots++;\n            while\
    \ (j<y) dst[j++]=slots++;\n            fixed[x]=true; who[y]=x;\n            src[i++]=dst[j++]=slots++;\n\
    \        }\n        while (i<m) src[i++]=slots++;\n        while (j<m) dst[j++]=slots++;\n\
    \        std::vector<std::vector<S>> spare(kinds_);\n        std::vector<std::ptrdiff_t>\
    \ occupied(slots);\n        for (S x=0;x<m;++x) {\n            occupied[src[x]]=1;\n\
    \            if (!fixed[x]) spare[p_[x]].push_back(x);\n        }\n        FenwickTree<std::ptrdiff_t>\
    \ live(std::move(occupied));\n        w.moves.reserve(m-a.size());\n        for\
    \ (S y=0;y<m;++y) if (who[y]==m) {\n            auto& pool=spare[q_[y]]; S x=pool.back();\
    \ pool.pop_back();\n            S from=static_cast<S>(live.prefix_sum(src[x]));\n\
    \            live.add(src[x],-1);\n            S to=static_cast<S>(live.prefix_sum(dst[y]));\n\
    \            live.add(dst[y],1);\n            w.moves.push_back({lo_+x,lo_+from,lo_+to});\n\
    \        }\n        return w;\n    }\n};\n\n} // namespace eez::daily\n#line 2\
    \ \"daily/algorithm/SwapRearrangement.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SwapRearrangement.hpp.html\n\
    #line 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #line 9 \"daily/data-structure/UnionFind.hpp\"\n\nstruct UnionFind {\n    explicit\
    \ UnionFind(std::uint32_t n) : parent_(checked(n), -1), components_(n) {}\n\n\
    \    std::int32_t leader(std::int32_t x) noexcept {\n        while (parent_[x]\
    \ >= 0) {\n            const auto p = parent_[x];\n            if (parent_[p]\
    \ >= 0) parent_[x] = parent_[p];\n            x = p;\n        }\n        return\
    \ x;\n    }\n    bool same(std::int32_t x, std::int32_t y) noexcept { return leader(x)\
    \ == leader(y); }\n    bool merge(std::int32_t x, std::int32_t y) noexcept {\n\
    \        x = leader(x); y = leader(y);\n        if (x == y) return false;\n  \
    \      if (parent_[x] > parent_[y]) std::swap(x, y);\n        parent_[x] += parent_[y];\n\
    \        parent_[y] = x;\n        --components_;\n        return true;\n    }\n\
    \    std::int32_t size(std::int32_t x) noexcept { return -parent_[leader(x)];\
    \ }\n    std::uint32_t component_count() const noexcept { return components_;\
    \ }\n\n    std::vector<std::vector<std::int32_t>> groups() {\n        std::vector<std::vector<std::int32_t>>\
    \ result;\n        result.reserve(components_);\n        std::vector<std::int32_t>\
    \ id(parent_.size(), -1);\n        for (std::int32_t v = 0; std::size_t(v) < parent_.size();\
    \ ++v) {\n            const auto r = leader(v);\n            if (id[r] < 0) {\n\
    \                id[r] = static_cast<std::int32_t>(result.size());\n         \
    \       result.emplace_back().reserve(-parent_[r]);\n            }\n         \
    \   result[id[r]].push_back(v);\n        }\n        return result;\n    }\n\n\
    private:\n    static std::size_t checked(std::uint32_t n) {\n        if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n\
    \            throw std::length_error(\"UnionFind size\");\n        return n;\n\
    \    }\n    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n\
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 2 \"daily/tree/OfflineLCA.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/OfflineLCA.hpp.html\n#line\
    \ 5 \"daily/tree/OfflineLCA.hpp\"\n#include <span>\n#line 9 \"daily/tree/OfflineLCA.hpp\"\
    \n\nnamespace eez::daily {\n\n// Parent -1 denotes a root. Answers are in input\
    \ query order.\ninline std::vector<int> offline_lca(std::span<const int> parent,\n\
    \                                    std::span<const std::pair<int,int>> queries)\
    \ {\n    using Id = std::size_t;\n    if (parent.size() > static_cast<Id>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"too many vertices\");\n    const int n = static_cast<int>(parent.size());\n\
    \    std::vector<std::vector<int>> children(n);\n    for (int v=0; v<n; ++v) {\n\
    \        const int p=parent[v];\n        if (p < -1 || p >= n) throw std::out_of_range(\"\
    parent vertex\");\n        if (p >= 0) children[p].push_back(v);\n    }\n    std::vector<std::vector<std::pair<int,Id>>>\
    \ at(n);\n    for (Id i=0; i<queries.size(); ++i) {\n        const auto [u,v]=queries[i];\n\
    \        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"LCA query vertex\"\
    );\n        at[u].emplace_back(v,i);\n        at[v].emplace_back(u,i);\n    }\n\
    \    std::vector<int> ans(queries.size(),-1), dsu(n), size(n,1), ancestor(n),\
    \ root(n,-1);\n    std::vector<bool> done(n);\n    auto find=[&](int u) {\n  \
    \      while (u!=dsu[u]) { dsu[u]=dsu[dsu[u]]; u=dsu[u]; }\n        return u;\n\
    \    };\n    struct Frame { int vertex; Id next; };\n    std::vector<Frame> stack;\n\
    \    int seen=0;\n    auto enter=[&](int v,int r) { dsu[v]=ancestor[v]=v; root[v]=r;\
    \ ++seen; stack.push_back({v,0}); };\n    for (int r=0; r<n; ++r) if (parent[r]==-1)\
    \ {\n        enter(r,r);\n        while (!stack.empty()) {\n            auto&\
    \ [v,i]=stack.back();\n            if (i<children[v].size()) { enter(children[v][i++],r);\
    \ continue; }\n            done[v]=true;\n            for (auto [w,id]:at[v])\
    \ if (root[w]==r && done[w]) ans[id]=ancestor[find(w)];\n            const int\
    \ u=v;\n            stack.pop_back();\n            if (!stack.empty()) {\n   \
    \             const int p=stack.back().vertex;\n                int a=find(p),b=find(u);\n\
    \                if (size[a]<size[b]) std::swap(a,b);\n                dsu[b]=a;\
    \ size[a]+=size[b]; ancestor[a]=p;\n            }\n        }\n    }\n    if (seen!=n)\
    \ throw std::invalid_argument(\"parent array contains a cycle\");\n    return\
    \ ans;\n}\n}  // namespace eez::daily\n#line 15 \"daily/algorithm/SwapRearrangement.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct ArbitrarySwapPlan {\n    std::vector<std::pair<int,int>>\
    \ swaps;\n    int lower_bound = 0;\n    bool minimum() const { return swaps.size()\
    \ == static_cast<std::size_t>(lower_bound); }\n};\n\nnamespace swap_rearrangement_detail\
    \ {\ninline int size(std::size_t n) {\n    if (n > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many positions\");\n    return static_cast<int>(n);\n\
    }\n\n// Vertices of the mismatch multigraph are (component,value). Its directed\n\
    // edges are positions, from the initial to the requested value.\ntemplate<class\
    \ Seq, class Component>\nstd::optional<ArbitrarySwapPlan> plan(int n, const Seq&\
    \ from, const Seq& to, Component component) {\n    using Key = std::pair<int,typename\
    \ Seq::value_type>;\n    std::map<Key,int> ids;\n    std::map<std::pair<int,int>,std::vector<int>>\
    \ buckets;\n    std::vector<int> incoming, outgoing, dest(n,-1);\n    auto id\
    \ = [&](Key x) {\n        auto [it,fresh] = ids.try_emplace(std::move(x),0);\n\
    \        if (fresh) {\n            it->second = size(incoming.size());\n     \
    \       incoming.push_back(0); outgoing.push_back(0);\n        }\n        return\
    \ it->second;\n    };\n    int wrong = 0;\n    for (int i=0; i<n; ++i) if (from[i]\
    \ != to[i]) {\n        const int c = component(i);\n        int x = id({c,from[i]}),\
    \ y = id({c,to[i]});\n        ++outgoing[x]; ++incoming[y]; ++wrong;\n       \
    \ dest[i] = y; buckets[{x,y}].push_back(i);\n    }\n    if (incoming != outgoing)\
    \ return std::nullopt;\n    ArbitrarySwapPlan ans;\n    if (!wrong) return ans;\n\
    \    const bool unique = *std::max_element(outgoing.begin(),outgoing.end()) ==\
    \ 1;\n    for (auto& [xy, positions] : buckets) if (xy.first < xy.second) {\n\
    \        auto it = buckets.find({xy.second,xy.first});\n        if (it == buckets.end())\
    \ continue;\n        auto& reverse = it->second;\n        while (!positions.empty()\
    \ && !reverse.empty()) {\n            ans.swaps.emplace_back(positions.back(),reverse.back());\n\
    \            positions.pop_back(); reverse.pop_back();\n        }\n    }\n   \
    \ // At most 'pairs' disjoint 2-cycles; all other cycles have length >= 3.\n \
    \   const int pairs = static_cast<int>(ans.swaps.size());\n    ans.lower_bound\
    \ = wrong - pairs - (wrong - 2*pairs)/3;\n    std::vector<std::vector<int>> adj(outgoing.size());\n\
    \    for (auto& [xy, positions] : buckets) {\n        auto& a = adj[xy.first];\n\
    \        a.insert(a.end(),positions.begin(),positions.end());\n    }\n    // Split\
    \ each closed walk into simple cycles as soon as a vertex repeats.\n    std::vector<int>\
    \ where(adj.size(),-1), stack, edge;\n    for (std::size_t s=0; s<adj.size();\
    \ ++s) if (!adj[s].empty()) {\n        stack = {static_cast<int>(s)}; where[s]\
    \ = 0;\n        while (!adj[stack.back()].empty()) {\n            auto& a = adj[stack.back()];\n\
    \            int e = a.back(); a.pop_back(); edge.push_back(e);\n            const\
    \ int y = dest[e], start = where[y];\n            if (start < 0) {\n         \
    \       where[y] = static_cast<int>(stack.size()); stack.push_back(y);\n     \
    \       } else {\n                for (std::size_t j = static_cast<std::size_t>(start)+1;\
    \ j<edge.size(); ++j) {\n                    ans.swaps.emplace_back(edge[j-1],edge[j]);\
    \ where[stack[j]] = -1;\n                }\n                stack.resize(static_cast<std::size_t>(start)+1);\
    \ edge.resize(start);\n            }\n        }\n        where[s] = -1;\n    }\n\
    \    if (unique) ans.lower_bound = static_cast<int>(ans.swaps.size());\n    return\
    \ ans;\n}\n} // namespace swap_rearrangement_detail\n\n// Arbitrary pairs of positions.\
    \ A returned schedule is always executable;\n// shortest if minimum() is true,\
    \ including <= 3 distinct mismatching values.\ntemplate<class Seq>\nstd::optional<ArbitrarySwapPlan>\
    \ arbitrary_swap_plan(const Seq& from, const Seq& to) {\n    if (from.size() !=\
    \ to.size()) return std::nullopt;\n    return swap_rearrangement_detail::plan(swap_rearrangement_detail::size(from.size()),\n\
    \                                           from,to,[](int) { return 0; });\n\
    }\n\n// Each operation swaps the endpoints of a supplied undirected edge.\n//\
    \ Keep only O(N) tree-path transpositions; expand them on demand.\nclass EdgeSwapPlan\
    \ {\n    struct Move { int u,v,ancestor; };\n    std::vector<int> parent_;\n \
    \   std::vector<Move> moves_;\n    std::uint64_t count_ = 0, lower_ = 0;\n   \
    \ EdgeSwapPlan() = default;\npublic:\n    std::uint64_t count() const { return\
    \ count_; }\n    std::uint64_t lower_bound() const { return lower_; }\n    bool\
    \ minimum() const { return count_ == lower_; }\n\n    template<class Seq>\n  \
    \  static std::optional<EdgeSwapPlan> build(const Seq& from, const Seq& to,\n\
    \                                              std::span<const std::pair<int,int>>\
    \ edges) {\n        if (from.size() != to.size()) return std::nullopt;\n     \
    \   const int n = swap_rearrangement_detail::size(from.size());\n        UnionFind\
    \ uf(static_cast<std::uint32_t>(n));\n        std::vector<std::vector<int>> tree(n);\n\
    \        for (auto [u,v] : edges) {\n            if (u<0 || u>=n || v<0 || v>=n)\
    \ throw std::out_of_range(\"edge swap vertex\");\n            if (uf.merge(u,v))\
    \ { tree[u].push_back(v); tree[v].push_back(u); }\n        }\n        auto a =\
    \ swap_rearrangement_detail::plan(n,from,to,[&](int i){ return uf.leader(i); });\n\
    \        if (!a) return std::nullopt;\n        EdgeSwapPlan out;\n        out.lower_\
    \ = static_cast<std::uint64_t>(a->lower_bound);\n        if (a->swaps.empty())\
    \ return out;\n        out.parent_.assign(n,-2);\n        std::vector<int> depth(n),\
    \ queue;\n        for (int s=0; s<n; ++s) if (out.parent_[s] == -2) {\n      \
    \      queue = {s}; out.parent_[s] = -1;\n            for (std::size_t i=0; i<queue.size();\
    \ ++i) {\n                const int u = queue[i];\n                for (int v\
    \ : tree[u]) if (v != out.parent_[u]) {\n                    out.parent_[v] =\
    \ u; depth[v] = depth[u]+1; queue.push_back(v);\n                }\n         \
    \   }\n        }\n        const auto lca = offline_lca(out.parent_,a->swaps);\n\
    \        for (std::size_t i=0; i<a->swaps.size(); ++i) {\n            auto [u,v]\
    \ = a->swaps[i];\n            const int w = lca[i];\n            auto d = std::uint64_t(depth[u]-depth[w])\
    \ + std::uint64_t(depth[v]-depth[w]);\n            out.count_ += 2*d-1;\n    \
    \        out.moves_.push_back({u,v,w});\n        }\n        return out;\n    }\n\
    \n    template<class Emit>\n    void for_each_swap(Emit emit) const {\n      \
    \  std::vector<int> path, tail;\n        for (auto [u,v,w] : moves_) {\n     \
    \       path.clear(); tail.clear();\n            for (; u != w; u = parent_[u])\
    \ path.push_back(u);\n            path.push_back(w);\n            for (; v !=\
    \ w; v = parent_[v]) tail.push_back(v);\n            path.insert(path.end(),tail.rbegin(),tail.rend());\n\
    \            for (std::size_t i=1; i<path.size(); ++i) emit(path[i-1],path[i]);\n\
    \            for (std::size_t i=path.size()-2; i>0; --i) emit(path[i-1],path[i]);\n\
    \        }\n    }\n};\n\n} // namespace eez::daily\n#line 11 \"tests/daily_sequence_judge_samples.cpp\"\
    \n#include <cassert>\n#line 14 \"tests/daily_sequence_judge_samples.cpp\"\n#include\
    \ <iostream>\n#include <sstream>\n#include <string_view>\n#line 18 \"tests/daily_sequence_judge_samples.cpp\"\
    \n\nstatic void arc136b(std::istream& in,std::ostream& out) {\n    std::size_t\
    \ n;\n    if (!(in>>n)) return;\n    std::vector<int> a(n),b(n);\n    for(auto&\
    \ x:a)in>>x;\n    for(auto& x:b)in>>x;\n    out<<(eez::daily::adjacent_triple_rotation_reachable(a,b)?\"\
    Yes\":\"No\")<<'\\n';\n}\nstatic void uva514(std::istream& in,std::ostream& out)\
    \ {\n    using Stack=eez::daily::SingleRailwayStack;\n    std::size_t n,first;\n\
    \    while(in>>n && n!=0) {\n        while(in>>first && first!=0) {\n        \
    \    std::vector<std::size_t> q(n);\n            q[0]=first-1;\n            for(std::size_t\
    \ i=1;i<n;++i){in>>q[i];--q[i];}\n            out<<(Stack::from_permutation(q).state==Stack::State::feasible?\"\
    Yes\":\"No\")<<'\\n';\n        }\n        out<<'\\n';\n    }\n}\nstatic void cses1162(std::istream&\
    \ in,std::ostream& out) {\n    std::size_t n;if(!(in>>n))return;\n    std::vector<int>\
    \ p(n),q(n);for(auto& x:p)in>>x;\n    std::iota(q.begin(),q.end(),1);\n    using\
    \ namespace eez::daily;\n    auto sw=arbitrary_swap_plan(p,q);\n    assert(sw\
    \ && sw->minimum());\n    out<<inversion_count(p)<<' '<<sw->swaps.size()<<' '\n\
    \       <<SingleElementRelocation(p,q).min_moves().value()<<' '\n       <<MoveToEndTransform(p,q).front_count().value()<<'\\\
    n';\n}\nint main(int argc,char** argv){\n    if(argc==2){\n        const std::string_view\
    \ which=argv[1];\n        if(which==\"arc136b\"){arc136b(std::cin,std::cout);return\
    \ 0;}\n        if(which==\"cses1162\"){cses1162(std::cin,std::cout);return 0;}\n\
    \        if(which==\"uva514\"){uva514(std::cin,std::cout);return 0;}\n       \
    \ return 2;\n    }\n    auto check=[](auto run,const char* input,const char* output){\n\
    \        std::istringstream in(input);std::ostringstream out;\n        run(in,out);assert(out.str()==output);\n\
    \    };\n    check(cses1162,\"8\\n7 8 2 6 5 1 3 4\\n\",\"20 6 5 6\\n\");\n   \
    \ check(arc136b,\"4\\n3 1 4 5\\n4 1 5 3\\n\",\"Yes\\n\");\n    check(arc136b,\"\
    3\\n1 2 2\\n2 1 2\\n\",\"Yes\\n\");\n    check(arc136b,\"3\\n1 2 3\\n2 3 4\\n\"\
    ,\"No\\n\");\n    check(uva514,\"5\\n1 2 3 4 5\\n5 4 1 2 3\\n0\\n6\\n6 5 4 3 2\
    \ 1\\n0\\n0\\n\",\"Yes\\nNo\\n\\nYes\\n\\n\");\n    // Empty block still receives\
    \ a blank line; final N=0 does not.\n    check(uva514,\"3\\n0\\n0\\n\",\"\\n\"\
    );check(uva514,\"0\\n\",\"\");\n    std::cout<<\"CSES 1162 (20 6 5 6), ARC136\
    \ B (3/3), UVa 514 (3/3 orders with official block formatting)\\n\";\n}\n"
  code: "// Original local adapters; public fixture sources:\n// https://atcoder.jp/contests/arc136/tasks/arc136_b\n\
    // https://onlinejudge.org/external/5/514.pdf\n// https://cses.fi/problemset/task/1162/\n\
    #include \"../daily/algorithm/AdjacentTripleRotation.hpp\"\n#include \"../daily/algorithm/SingleRailwayStack.hpp\"\
    \n#include \"../daily/algorithm/InversionCount.hpp\"\n#include \"../daily/algorithm/MoveToEndTransform.hpp\"\
    \n#include \"../daily/algorithm/SingleElementRelocation.hpp\"\n#include \"../daily/algorithm/SwapRearrangement.hpp\"\
    \n#include <cassert>\n#include <numeric>\n#include <cstddef>\n#include <iostream>\n\
    #include <sstream>\n#include <string_view>\n#include <vector>\n\nstatic void arc136b(std::istream&\
    \ in,std::ostream& out) {\n    std::size_t n;\n    if (!(in>>n)) return;\n   \
    \ std::vector<int> a(n),b(n);\n    for(auto& x:a)in>>x;\n    for(auto& x:b)in>>x;\n\
    \    out<<(eez::daily::adjacent_triple_rotation_reachable(a,b)?\"Yes\":\"No\"\
    )<<'\\n';\n}\nstatic void uva514(std::istream& in,std::ostream& out) {\n    using\
    \ Stack=eez::daily::SingleRailwayStack;\n    std::size_t n,first;\n    while(in>>n\
    \ && n!=0) {\n        while(in>>first && first!=0) {\n            std::vector<std::size_t>\
    \ q(n);\n            q[0]=first-1;\n            for(std::size_t i=1;i<n;++i){in>>q[i];--q[i];}\n\
    \            out<<(Stack::from_permutation(q).state==Stack::State::feasible?\"\
    Yes\":\"No\")<<'\\n';\n        }\n        out<<'\\n';\n    }\n}\nstatic void cses1162(std::istream&\
    \ in,std::ostream& out) {\n    std::size_t n;if(!(in>>n))return;\n    std::vector<int>\
    \ p(n),q(n);for(auto& x:p)in>>x;\n    std::iota(q.begin(),q.end(),1);\n    using\
    \ namespace eez::daily;\n    auto sw=arbitrary_swap_plan(p,q);\n    assert(sw\
    \ && sw->minimum());\n    out<<inversion_count(p)<<' '<<sw->swaps.size()<<' '\n\
    \       <<SingleElementRelocation(p,q).min_moves().value()<<' '\n       <<MoveToEndTransform(p,q).front_count().value()<<'\\\
    n';\n}\nint main(int argc,char** argv){\n    if(argc==2){\n        const std::string_view\
    \ which=argv[1];\n        if(which==\"arc136b\"){arc136b(std::cin,std::cout);return\
    \ 0;}\n        if(which==\"cses1162\"){cses1162(std::cin,std::cout);return 0;}\n\
    \        if(which==\"uva514\"){uva514(std::cin,std::cout);return 0;}\n       \
    \ return 2;\n    }\n    auto check=[](auto run,const char* input,const char* output){\n\
    \        std::istringstream in(input);std::ostringstream out;\n        run(in,out);assert(out.str()==output);\n\
    \    };\n    check(cses1162,\"8\\n7 8 2 6 5 1 3 4\\n\",\"20 6 5 6\\n\");\n   \
    \ check(arc136b,\"4\\n3 1 4 5\\n4 1 5 3\\n\",\"Yes\\n\");\n    check(arc136b,\"\
    3\\n1 2 2\\n2 1 2\\n\",\"Yes\\n\");\n    check(arc136b,\"3\\n1 2 3\\n2 3 4\\n\"\
    ,\"No\\n\");\n    check(uva514,\"5\\n1 2 3 4 5\\n5 4 1 2 3\\n0\\n6\\n6 5 4 3 2\
    \ 1\\n0\\n0\\n\",\"Yes\\nNo\\n\\nYes\\n\\n\");\n    // Empty block still receives\
    \ a blank line; final N=0 does not.\n    check(uva514,\"3\\n0\\n0\\n\",\"\\n\"\
    );check(uva514,\"0\\n\",\"\");\n    std::cout<<\"CSES 1162 (20 6 5 6), ARC136\
    \ B (3/3), UVa 514 (3/3 orders with official block formatting)\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/AdjacentTripleRotation.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/SingleRailwayStack.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/algorithm/MoveToEndTransform.hpp
  - daily/algorithm/SingleElementRelocation.hpp
  - daily/algorithm/LongestCommonSubsequence.hpp
  - daily/algorithm/LongestIncreasingSubsequence.hpp
  - daily/algorithm/SwapRearrangement.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/tree/OfflineLCA.hpp
  isVerificationFile: false
  path: tests/daily_sequence_judge_samples.cpp
  requiredBy: []
  timestamp: '2026-12-24 01:26:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_sequence_judge_samples.cpp
layout: document
redirect_from:
- /library/tests/daily_sequence_judge_samples.cpp
- /library/tests/daily_sequence_judge_samples.cpp.html
title: tests/daily_sequence_judge_samples.cpp
---
