---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/SubarraySpreadOrder.hpp
    title: "\u6700\u5927\u5024\u3068\u6700\u5C0F\u5024\u306E\u5DEE\u3067\u533A\u9593\
      \u3092\u6570\u3048\u308B\u30FB\u9806\u4F4D\u4ED8\u3051\u3059\u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/SubarraySpreadOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SubarraySpreadOrder.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// A window's spread is max(window)-min(window),\
    \ compared as an unsigned integer.\nclass SubarraySpreadOrder {\npublic:\n   \
    \ using Value = std::int64_t;\n    using Count = std::uint64_t;\n    using Spread\
    \ = std::uint64_t;\n    struct Range {\n        std::size_t left, right;\n   \
    \     friend bool operator==(const Range&, const Range&) = default;\n    };\n\
    \    struct Witness {\n        Spread spread;\n        Range range;\n        friend\
    \ bool operator==(const Witness&, const Witness&) = default;\n    };\n\nprivate:\n\
    \    static constexpr auto unlimited = std::numeric_limits<std::size_t>::max();\n\
    \    std::vector<Value> a_;\n    Spread maximum_ = 0;\n\n    struct Queues {\n\
    \        std::vector<std::size_t> low,high;\n        explicit Queues(std::size_t\
    \ n) { low.reserve(n); high.reserve(n); }\n    };\n    static Spread distance(Value\
    \ low, Value high) { return Spread(high)-Spread(low); }\n    static void check_lengths(std::size_t\
    \ lo, std::size_t hi) {\n        if (!lo || lo > hi) throw std::invalid_argument(\"\
    subarray spread lengths\");\n    }\n    static Count row_count(std::size_t len,\
    \ std::size_t lo, std::size_t hi) {\n        return len < lo ? 0 : std::min(len,hi)-lo+1;\n\
    \    }\n\n    template<class Visit>\n    void scan(Spread bound, Queues& q, Visit\
    \ visit) const {\n        q.low.clear();\n        q.high.clear();\n        std::size_t\
    \ lh = 0, hh = 0, r = 0;\n        for (std::size_t l = 0; l < size(); ++l) {\n\
    \            while (r < size()) {\n                const auto x = a_[r];\n   \
    \             if (l < r && distance(std::min(x,a_[q.low[lh]]),\n             \
    \                         std::max(x,a_[q.high[hh]])) > bound) break;\n      \
    \          while (lh < q.low.size() && a_[q.low.back()] >= x) q.low.pop_back();\n\
    \                while (hh < q.high.size() && a_[q.high.back()] <= x) q.high.pop_back();\n\
    \                q.low.push_back(r);\n                q.high.push_back(r);\n \
    \               ++r;\n            }\n            if (!visit(l,r)) return;\n  \
    \          if (q.low[lh] == l) ++lh;\n            if (q.high[hh] == l) ++hh;\n\
    \        }\n    }\n    Count count(Spread bound, std::size_t lo, std::size_t hi,\
    \ Queues& q) const {\n        if (bound >= maximum_) return total(lo,hi);\n  \
    \      Count n = 0;\n        scan(bound,q,[&](auto l, auto r) { n += row_count(r-l,lo,hi);\
    \ return true; });\n        return n;\n    }\n    Count total(std::size_t lo,\
    \ std::size_t hi) const {\n        if (lo > size()) return 0;\n        hi = std::min(hi,size());\n\
    \        return Count(hi-lo+1)*(Count(size()-lo+1)+Count(size()-hi+1))/2;\n  \
    \  }\n\npublic:\n    explicit SubarraySpreadOrder(std::vector<Value> values) :\
    \ a_(std::move(values)) {\n        if (a_.size() > std::numeric_limits<std::uint32_t>::max())\n\
    \            throw std::length_error(\"subarray spread size\");\n        if (!a_.empty())\
    \ {\n            const auto [lo,hi] = std::minmax_element(a_.begin(),a_.end());\n\
    \            maximum_ = distance(*lo,*hi);\n        }\n    }\n    std::size_t\
    \ size() const { return a_.size(); }\n\n    Count count_at_most(Spread bound,\
    \ std::size_t min_len = 1, std::size_t max_len = unlimited) const {\n        check_lengths(min_len,max_len);\n\
    \        if (min_len > size()) return 0;\n        if (bound >= maximum_) return\
    \ total(min_len,max_len);\n        Queues q(size());\n        return count(bound,min_len,max_len,q);\n\
    \    }\n    Count count_band(Spread lo, Spread hi, std::size_t min_len = 1,\n\
    \                     std::size_t max_len = unlimited) const {\n        check_lengths(min_len,max_len);\n\
    \        if (lo > hi || lo > maximum_ || min_len > size()) return 0;\n       \
    \ if (!lo && hi >= maximum_) return total(min_len,max_len);\n        Queues q(size());\n\
    \        return count(hi,min_len,max_len,q) - (lo ? count(lo-1,min_len,max_len,q)\
    \ : 0);\n    }\n    std::optional<Range> longest_at_most(Spread bound, std::size_t\
    \ min_len = 1,\n                                         std::size_t max_len =\
    \ unlimited) const {\n        check_lengths(min_len,max_len);\n        if (min_len\
    \ > size()) return std::nullopt;\n        if (bound >= maximum_) return Range{0,std::min(size(),max_len)};\n\
    \        Queues q(size());\n        std::optional<Range> best;\n        scan(bound,q,[&](auto\
    \ l,auto r) {\n            const auto len = std::min(r-l,max_len);\n         \
    \   if (len >= min_len && (!best || len > best->right-best->left)) best = Range{l,l+len};\n\
    \            return true;\n        });\n        return best;\n    }\n    std::optional<Count>\
    \ rank_of(std::size_t l, std::size_t r, std::size_t min_len = 1,\n           \
    \                      std::size_t max_len = unlimited) const {\n        check_lengths(min_len,max_len);\n\
    \        if (l >= r || r > size()) throw std::out_of_range(\"subarray spread interval\"\
    );\n        if (r-l < min_len || r-l > max_len) return std::nullopt;\n       \
    \ const auto [mn,mx] = std::minmax_element(a_.begin()+l,a_.begin()+r);\n     \
    \   const auto w = distance(*mn,*mx);\n        Queues q(size());\n        std::vector<Count>\
    \ previous(l+1);\n        Count ans = 0;\n        if (w) scan(w-1,q,[&](auto i,auto\
    \ end) {\n            const auto n = row_count(end-i,min_len,max_len);\n     \
    \       if (i <= l) previous[i] = n;\n            ans += n;\n            return\
    \ true;\n        });\n        scan(w,q,[&](auto i,auto end) {\n            if\
    \ (i == l) return false;\n            ans += row_count(end-i,min_len,max_len)-previous[i];\n\
    \            return true;\n        });\n        return ans + (r-l-min_len)-previous[l];\n\
    \    }\n    std::optional<Witness> kth(Count k, std::size_t min_len = 1,\n   \
    \                            std::size_t max_len = unlimited) const {\n      \
    \  check_lengths(min_len,max_len);\n        if (k >= total(min_len,max_len)) return\
    \ std::nullopt;\n        Queues q(size());\n        Spread lo = 0, hi = maximum_;\n\
    \        while (lo < hi) {\n            const auto m = std::midpoint(lo,hi);\n\
    \            if (count(m,min_len,max_len,q) > k) hi = m;\n            else lo\
    \ = m+1;\n        }\n        std::vector<Count> previous(size());\n        if\
    \ (lo) scan(lo-1,q,[&](auto l,auto r) {\n            previous[l] = row_count(r-l,min_len,max_len);\n\
    \            k -= previous[l];\n            return true;\n        });\n      \
    \  std::optional<Witness> ans;\n        scan(lo,q,[&](auto l,auto r) {\n     \
    \       const auto n = row_count(r-l,min_len,max_len)-previous[l];\n         \
    \   if (k >= n) { k -= n; return true; }\n            ans = Witness{lo,{l,l+min_len+std::size_t(previous[l]+k)}};\n\
    \            return false;\n        });\n        return ans;\n    }\n};\n\n} \
    \ // namespace eez::daily\n#line 2 \"tests/daily_subarray_spread_order.cpp\"\n\
    \n#line 4 \"tests/daily_subarray_spread_order.cpp\"\n#include <cassert>\n#line\
    \ 6 \"tests/daily_subarray_spread_order.cpp\"\n#include <random>\n#include <tuple>\n\
    #line 9 \"tests/daily_subarray_spread_order.cpp\"\n\nusing Spread = eez::daily::SubarraySpreadOrder;\n\
    using V = Spread::Value;\nusing D = Spread::Spread;\nusing W = Spread::Witness;\n\
    using R = Spread::Range;\nstatic constexpr auto high = std::numeric_limits<V>::max(),\
    \ low = std::numeric_limits<V>::min();\nstatic constexpr auto max_u = std::numeric_limits<D>::max();\n\
    \nstatic void compare(const Spread& s,const std::vector<V>& a,std::size_t l1,std::size_t\
    \ l2,D x,D y,bool all) {\n    std::vector<W> expected;\n    std::optional<R> longest;\n\
    \    Spread::Count band = 0, below = 0;\n    for (std::size_t l = 0; l < a.size();\
    \ ++l) {\n        V mn=a[l], mx=a[l];\n        for (auto r = l+1; r <= a.size();\
    \ ++r) {\n            mn=std::min(mn,a[r-1]);\n            mx=std::max(mx,a[r-1]);\n\
    \            if (r-l < l1 || r-l > l2) continue;\n            const auto w = D(mx)-D(mn);\n\
    \            expected.push_back({w,{l,r}});\n            if (x <= w && w <= y)\
    \ ++band;\n            if (w <= y) {\n                ++below;\n             \
    \   if (!longest || r-l > longest->right-longest->left) longest = R{l,r};\n  \
    \          }\n        }\n    }\n    assert(s.count_band(x,y,l1,l2) == band);\n\
    \    assert(s.count_at_most(y,l1,l2) == below);\n    assert(s.longest_at_most(y,l1,l2)\
    \ == longest);\n    std::sort(expected.begin(),expected.end(),[](auto a,auto b){\n\
    \        return std::tie(a.spread,a.range.left,a.range.right) < std::tie(b.spread,b.range.left,b.range.right);\n\
    \    });\n    if (all) {\n        for (std::size_t k = 0; k < expected.size();\
    \ ++k) assert(s.kth(k,l1,l2) == expected[k]);\n    } else if (!expected.empty())\
    \ {\n        const auto k = expected.size()/2;\n        assert(s.kth(k,l1,l2)\
    \ == expected[k]);\n    }\n    if (!expected.empty()) {\n        const auto k\
    \ = expected.size()/2;\n        assert(s.rank_of(expected[k].range.left,expected[k].range.right,l1,l2)\
    \ == k);\n    }\n    assert(!s.kth(expected.size(),l1,l2));\n}\nint main() {\n\
    \    for (int k = 0; k < 2187; ++k) {\n        std::vector<V> a(7);\n        int\
    \ v = k;\n        for (auto& x : a) { x = v%3 - 1; v /= 3; }\n        const Spread\
    \ s(a);\n        for (std::size_t lo = 1; lo <= 8; ++lo)\n            for (auto\
    \ hi = lo; hi <= 8; ++hi)\n                compare(s,a,lo,hi,k%4,(k/4)%4,true);\n\
    \    }\n    std::mt19937_64 rng(91820);\n    const V special[] = {low,low+1,-2,0,0,0,1,2,high-1,high};\n\
    \    const D width[] = {0,1,2,3,D(high),D(high)+1,max_u-1,max_u};\n    for (int\
    \ t = 0; t < 2600; ++t) {\n        std::vector<V> a(rng()%31);\n        for (auto&\
    \ x : a) x = special[rng()%10];\n        const Spread s(a);\n        for (int\
    \ i = 0; i < 8; ++i) {\n            const auto len = 1+rng()%(a.size()+1);\n \
    \           compare(s,a,len,len+rng()%(a.size()+1),width[rng()%8],width[rng()%8],i%7==0);\n\
    \        }\n    }\n    const Spread empty({});\n    assert(empty.count_at_most(max_u)==0\
    \ && !empty.kth(0) && !empty.longest_at_most(0));\n    bool bad = false;\n   \
    \ try { (void)empty.kth(0,0,3); } catch (const std::invalid_argument&) { bad =\
    \ true; }\n    assert(bad);\n    assert(!Spread({1,2}).rank_of(0,1,2,2));\n  \
    \  assert((Spread({low,high}).kth(2) == W{max_u,{0,2}}));\n    assert((Spread({0,0,0}).kth(3)\
    \ == W{0,{1,2}}));\n    assert(Spread({5,4,2,4}).count_at_most(2) == 8);\n   \
    \ assert(Spread({1,2,3}).count_at_most(2) == 6);\n    assert((Spread({8,2,4,7}).longest_at_most(4)\
    \ == R{1,3}));\n    assert((Spread({10,1,2,4,7,2}).longest_at_most(5) == R{2,6}));\n\
    \    assert((Spread({4,2,2,2,4,4,2,2}).longest_at_most(0) == R{1,4}));\n\n   \
    \ constexpr std::size_t n = 200000;\n    std::vector<V> a(n);\n    for (std::size_t\
    \ i = 0; i < n; ++i) a[i] = i;\n    const Spread s(a);\n    const D all = D(n)*(n+1)/2;\n\
    \    assert(s.count_at_most(max_u) == all);\n    assert(s.count_band(80,83,1,200)\
    \ == 4*n-326);\n    assert((s.kth(all-1) == W{n-1,{0,n}}));\n    assert(s.rank_of(0,n)\
    \ == all-1);\n    assert((s.kth(n-1) == W{0,{n-1,n}}));\n}\n"
  code: "#include \"../daily/algorithm/SubarraySpreadOrder.hpp\"\n\n#include <algorithm>\n\
    #include <cassert>\n#include <limits>\n#include <random>\n#include <tuple>\n#include\
    \ <vector>\n\nusing Spread = eez::daily::SubarraySpreadOrder;\nusing V = Spread::Value;\n\
    using D = Spread::Spread;\nusing W = Spread::Witness;\nusing R = Spread::Range;\n\
    static constexpr auto high = std::numeric_limits<V>::max(), low = std::numeric_limits<V>::min();\n\
    static constexpr auto max_u = std::numeric_limits<D>::max();\n\nstatic void compare(const\
    \ Spread& s,const std::vector<V>& a,std::size_t l1,std::size_t l2,D x,D y,bool\
    \ all) {\n    std::vector<W> expected;\n    std::optional<R> longest;\n    Spread::Count\
    \ band = 0, below = 0;\n    for (std::size_t l = 0; l < a.size(); ++l) {\n   \
    \     V mn=a[l], mx=a[l];\n        for (auto r = l+1; r <= a.size(); ++r) {\n\
    \            mn=std::min(mn,a[r-1]);\n            mx=std::max(mx,a[r-1]);\n  \
    \          if (r-l < l1 || r-l > l2) continue;\n            const auto w = D(mx)-D(mn);\n\
    \            expected.push_back({w,{l,r}});\n            if (x <= w && w <= y)\
    \ ++band;\n            if (w <= y) {\n                ++below;\n             \
    \   if (!longest || r-l > longest->right-longest->left) longest = R{l,r};\n  \
    \          }\n        }\n    }\n    assert(s.count_band(x,y,l1,l2) == band);\n\
    \    assert(s.count_at_most(y,l1,l2) == below);\n    assert(s.longest_at_most(y,l1,l2)\
    \ == longest);\n    std::sort(expected.begin(),expected.end(),[](auto a,auto b){\n\
    \        return std::tie(a.spread,a.range.left,a.range.right) < std::tie(b.spread,b.range.left,b.range.right);\n\
    \    });\n    if (all) {\n        for (std::size_t k = 0; k < expected.size();\
    \ ++k) assert(s.kth(k,l1,l2) == expected[k]);\n    } else if (!expected.empty())\
    \ {\n        const auto k = expected.size()/2;\n        assert(s.kth(k,l1,l2)\
    \ == expected[k]);\n    }\n    if (!expected.empty()) {\n        const auto k\
    \ = expected.size()/2;\n        assert(s.rank_of(expected[k].range.left,expected[k].range.right,l1,l2)\
    \ == k);\n    }\n    assert(!s.kth(expected.size(),l1,l2));\n}\nint main() {\n\
    \    for (int k = 0; k < 2187; ++k) {\n        std::vector<V> a(7);\n        int\
    \ v = k;\n        for (auto& x : a) { x = v%3 - 1; v /= 3; }\n        const Spread\
    \ s(a);\n        for (std::size_t lo = 1; lo <= 8; ++lo)\n            for (auto\
    \ hi = lo; hi <= 8; ++hi)\n                compare(s,a,lo,hi,k%4,(k/4)%4,true);\n\
    \    }\n    std::mt19937_64 rng(91820);\n    const V special[] = {low,low+1,-2,0,0,0,1,2,high-1,high};\n\
    \    const D width[] = {0,1,2,3,D(high),D(high)+1,max_u-1,max_u};\n    for (int\
    \ t = 0; t < 2600; ++t) {\n        std::vector<V> a(rng()%31);\n        for (auto&\
    \ x : a) x = special[rng()%10];\n        const Spread s(a);\n        for (int\
    \ i = 0; i < 8; ++i) {\n            const auto len = 1+rng()%(a.size()+1);\n \
    \           compare(s,a,len,len+rng()%(a.size()+1),width[rng()%8],width[rng()%8],i%7==0);\n\
    \        }\n    }\n    const Spread empty({});\n    assert(empty.count_at_most(max_u)==0\
    \ && !empty.kth(0) && !empty.longest_at_most(0));\n    bool bad = false;\n   \
    \ try { (void)empty.kth(0,0,3); } catch (const std::invalid_argument&) { bad =\
    \ true; }\n    assert(bad);\n    assert(!Spread({1,2}).rank_of(0,1,2,2));\n  \
    \  assert((Spread({low,high}).kth(2) == W{max_u,{0,2}}));\n    assert((Spread({0,0,0}).kth(3)\
    \ == W{0,{1,2}}));\n    assert(Spread({5,4,2,4}).count_at_most(2) == 8);\n   \
    \ assert(Spread({1,2,3}).count_at_most(2) == 6);\n    assert((Spread({8,2,4,7}).longest_at_most(4)\
    \ == R{1,3}));\n    assert((Spread({10,1,2,4,7,2}).longest_at_most(5) == R{2,6}));\n\
    \    assert((Spread({4,2,2,2,4,4,2,2}).longest_at_most(0) == R{1,4}));\n\n   \
    \ constexpr std::size_t n = 200000;\n    std::vector<V> a(n);\n    for (std::size_t\
    \ i = 0; i < n; ++i) a[i] = i;\n    const Spread s(a);\n    const D all = D(n)*(n+1)/2;\n\
    \    assert(s.count_at_most(max_u) == all);\n    assert(s.count_band(80,83,1,200)\
    \ == 4*n-326);\n    assert((s.kth(all-1) == W{n-1,{0,n}}));\n    assert(s.rank_of(0,n)\
    \ == all-1);\n    assert((s.kth(n-1) == W{0,{n-1,n}}));\n}\n"
  dependsOn:
  - daily/algorithm/SubarraySpreadOrder.hpp
  isVerificationFile: false
  path: tests/daily_subarray_spread_order.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_subarray_spread_order.cpp
layout: document
redirect_from:
- /library/tests/daily_subarray_spread_order.cpp
- /library/tests/daily_subarray_spread_order.cpp.html
title: tests/daily_subarray_spread_order.cpp
---
