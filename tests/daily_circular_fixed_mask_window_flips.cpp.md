---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CircularFixedMaskWindowFlips.hpp
    title: "\u5186\u74B0\u306E\u56FA\u5B9A\u9577\u533A\u9593\u3092\u540C\u3058\u30DE\
      \u30B9\u30AF\u3067 XOR \u3059\u308B\u6700\u5C0F\u56DE\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/CircularFixedMaskWindowFlips.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CircularFixedMaskWindowFlips.hpp.html\n\
    #include <algorithm>\n#include <concepts>\n#include <cstddef>\n#include <cstdint>\n\
    #include <numeric>\n#include <optional>\n#include <ranges>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace circular_fixed_mask_detail {\n// Fix the start\
    \ at residue r to 0 and follow offsets +k until coming back.\n// Return whether\
    \ the final edge is consistent with the seed.\ntemplate<class Bit, class Visit>\n\
    bool walk(std::size_t n, std::size_t k, std::size_t r, Bit bit, Visit visit) {\n\
    \    bool x = false;\n    auto i = r;\n    do {\n        visit(i, x);\n      \
    \  i = i < n - k ? i + k : i - (n - k); // (i+k)%n without overflow\n        x\
    \ ^= bit(i) != bit(i ? i-1 : n-1);\n    } while (i != r);\n    return !x;\n}\n\
    \ntemplate<bool Witness, class P, class Q, class Emit>\nstd::optional<std::size_t>\
    \ solve(const P& p, const Q& q, std::uint64_t mask,\n                        \
    \         std::size_t k, Emit emit) {\n    using A = std::ranges::range_value_t<P>;\n\
    \    using B = std::ranges::range_value_t<Q>;\n    static_assert(std::integral<A>\
    \ && std::integral<B> && sizeof(A)<=8 && sizeof(B)<=8);\n    const std::size_t\
    \ n = p.size();\n    if (n != q.size()) return std::nullopt;\n    bool changed\
    \ = false;\n    for (std::size_t i = 0; i < n; ++i) {\n        const auto delta\
    \ = std::uint64_t(p[i]) ^ std::uint64_t(q[i]);\n        if (delta != 0 && delta\
    \ != mask) return std::nullopt;\n        changed |= delta != 0;\n    }\n    if\
    \ (!changed) return 0; // covers empty, mask=0, k=0 and k>n (no legal move)\n\
    \    if (!k || k > n) return std::nullopt;\n    const auto bit = [&](std::size_t\
    \ i) { return std::uint64_t(p[i]) != std::uint64_t(q[i]); };\n    const auto g\
    \ = std::gcd(n, k), len = n/g;\n    const bool toggles = (k/g)%2 != 0;\n    bool\
    \ cover = false;\n    std::size_t count = 0, cheapest = 0, penalty = len;\n  \
    \  for (std::size_t r = 0; r < g; ++r) {\n        std::size_t ones = 0;\n    \
    \    if (!walk(n, k, r, bit, [&](std::size_t i, bool x) {\n                ones\
    \ += x;\n                // Exactly the k starts covering position zero.\n   \
    \             if (x && (i == 0 || i > n-k)) cover = !cover;\n            })) return\
    \ std::nullopt;\n        const auto zeros = len - ones;\n        if (toggles &&\
    \ ones > zeros) cover = !cover;\n        const auto lo = std::min(ones, zeros),\
    \ gap = std::max(ones, zeros) - lo;\n        count += lo;\n        if (gap < penalty)\
    \ { penalty = gap; cheapest = r; }\n    }\n    const bool repair = cover != bit(0);\n\
    \    if (repair && !toggles) return std::nullopt;\n    if (repair) count += penalty;\n\
    \    if constexpr (Witness) {\n        for (std::size_t r = 0; r < g; ++r) {\n\
    \            std::size_t ones = 0;\n            walk(n, k, r, bit, [&](std::size_t,\
    \ bool x){ ones += x; });\n            const bool invert = (ones > len - ones)\
    \ != (repair && r == cheapest);\n            walk(n, k, r, bit, [&](std::size_t\
    \ i, bool x){ if (x != invert) emit(i); });\n        }\n    }\n    return count;\n\
    }\n} // namespace circular_fixed_mask_detail\n\n// Each operation XORs the SAME\
    \ mask over k consecutive cyclic cells. A plan is\n// a minimum set of 0-based\
    \ start indices, in unspecified order (moves commute).\ntemplate<class P, class\
    \ Q>\nstd::optional<std::size_t> circular_fixed_mask_window_count(\n        const\
    \ P& p, const Q& q, std::uint64_t mask, std::size_t k) {\n    return circular_fixed_mask_detail::solve<false>(p,\
    \ q, mask, k, [](std::size_t){});\n}\ntemplate<class P, class Q>\nstd::optional<std::vector<std::size_t>>\
    \ circular_fixed_mask_window_plan(\n        const P& p, const Q& q, std::uint64_t\
    \ mask, std::size_t k) {\n    std::vector<std::size_t> starts;\n    if (!circular_fixed_mask_detail::solve<true>(p,\
    \ q, mask, k,\n            [&](std::size_t i){ starts.push_back(i); })) return\
    \ std::nullopt;\n    return starts;\n}\n} // namespace eez::daily\n#line 2 \"\
    tests/daily_circular_fixed_mask_window_flips.cpp\"\n\n#line 4 \"tests/daily_circular_fixed_mask_window_flips.cpp\"\
    \n#include <cassert>\n#line 6 \"tests/daily_circular_fixed_mask_window_flips.cpp\"\
    \n#include <iostream>\n#include <limits>\n#line 9 \"tests/daily_circular_fixed_mask_window_flips.cpp\"\
    \n#include <queue>\n#include <random>\n#line 12 \"tests/daily_circular_fixed_mask_window_flips.cpp\"\
    \n\nnamespace {\nnamespace d = eez::daily;\nusing U=std::uint64_t;\nusing V=std::vector<U>;\n\
    std::size_t queries=0,witnesses=0,actions=0;\n\nvoid exhaustive(int n,int k) {\n\
    \    const auto states=1U<<n;\n    std::vector<unsigned> op;\n    if(k<=n)for(int\
    \ i=0;i<n;++i) {\n        unsigned o=0;\n        for(int j=0;j<k;++j)o|=1U<<((i+j)%n);\n\
    \        op.push_back(o);\n    }\n    std::vector<int> dist(states,-1);dist[0]=0;\n\
    \    std::queue<unsigned> bfs;bfs.push(0);\n    while(!bfs.empty()) {\n      \
    \  auto v=bfs.front();bfs.pop();\n        for(auto o:op) if(dist[v^o]<0) {\n \
    \           dist[v^o]=dist[v]+1;bfs.push(v^o);\n        }\n    }\n    constexpr\
    \ U mask=0xabba0000ffff0001ULL;\n    const auto sz=static_cast<std::size_t>(n);\n\
    \    const auto width=static_cast<std::size_t>(k);\n    V p(sz),q(sz); for(unsigned\
    \ i=0;i<sz;++i)p[i]=U(i)*437+13;\n    for(unsigned state=0;state<states;++state)\
    \ {\n        ++queries;\n        for(std::size_t i=0;i<sz;++i)q[i]=p[i]^(((state>>i)&1)?mask:0);\n\
    \        auto c=d::circular_fixed_mask_window_count(p,q,mask,width);\n       \
    \ auto h=d::circular_fixed_mask_window_plan(p,q,mask,width);\n        assert(bool(c)==(dist[state]>=0)&&bool(h)==bool(c));\n\
    \        if(!h)continue;\n        assert(*c==static_cast<std::size_t>(dist[state])&&h->size()==*c);\n\
    \        std::vector<bool> chosen(sz);V current=p;\n        for(auto i:*h) {\n\
    \            assert(i<sz&&!chosen[i]);chosen[i]=true;\n            for(std::size_t\
    \ j=0;j<width;++j)current[(i+j)%sz]^=mask;\n        }\n        assert(current==q);\n\
    \        ++witnesses;actions+=*c;\n    }\n}\nV apply(const V& p, std::size_t k,\
    \ U h,const std::vector<std::size_t>& starts) {\n    // Independent O(N+S) interval\
    \ replay; not the solver's cycle recurrence.\n    auto result=p;\n    const auto\
    \ n=p.size();\n    std::vector<bool> diff(n+1);\n    auto flip=[&](std::size_t\
    \ l,std::size_t r) {\n        diff[l]=!diff[l];diff[r]=!diff[r];\n    };\n   \
    \ for(auto i:starts) {\n        assert(i<n && k<=n);\n        if(k<=n-i)flip(i,i+k);\n\
    \        else { flip(i,n);flip(0,k-(n-i)); }\n    }\n    bool state=false;\n \
    \   for(std::size_t i=0;i<n;++i) {\n        state^=diff[i];if(state)result[i]^=h;\n\
    \    }\n    return result;\n}\nvoid big(std::size_t n,std::size_t k) {\n    constexpr\
    \ auto mask=std::numeric_limits<U>::max()-6;\n    V p(n); std::mt19937 gen(73322);\n\
    \    for(auto& a:p)a=gen();\n    std::vector<std::size_t> starts;\n    // Dense\
    \ witness exercises complementary solutions.\n    for(std::size_t i=0;i<n;++i)if(gen()%3)starts.push_back(i);\n\
    \    auto q=apply(p,k,mask,starts);\n    auto actual=d::circular_fixed_mask_window_plan(p,q,mask,k).value();\n\
    \    auto c=d::circular_fixed_mask_window_count(p,q,mask,k);\n    assert(c &&\
    \ *c==actual.size()&&actual.size()<=starts.size()&&apply(p,k,mask,actual)==q);\n\
    \    if(std::gcd(n,k)==1) {\n        assert(actual.size()==(k%2?starts.size():std::min(starts.size(),n-starts.size())));\n\
    \    }\n    if(k==n)assert(actual.size()==starts.size()%2);\n    if(k%2==0) {\n\
    \        q[n-1]^=mask; // an even-length window never changes overall bit parity\n\
    \        assert(!d::circular_fixed_mask_window_count(p,q,mask,k));\n    }\n}\n\
    }\nint main() {\n    for(int n=0;n<=13;++n)for(int k=0;k<=n+1;++k)exhaustive(n,k);\n\
    \    assert(!d::circular_fixed_mask_window_count(V{},V{1},1,1));\n    assert(!d::circular_fixed_mask_window_plan(V{0},V{2},3,1));\n\
    \    assert(!d::circular_fixed_mask_window_count(V{1,2},V{2,2},0,1));\n    assert(d::circular_fixed_mask_window_count(V{1,2},V{1,2},0,1)==0);\n\
    \    assert(d::circular_fixed_mask_window_count(V{},V{},0,9)==0);\n    assert(d::circular_fixed_mask_window_count(std::vector<bool>{0,0},std::vector<bool>{1,1},1,2)==1);\n\
    \    assert(d::circular_fixed_mask_window_count(std::vector<std::int8_t>{-1,-2},std::vector<int>{-3,-4},2,2)==1);\n\
    \    for(std::size_t k : {1U,75000U,100000U,199999U,200000U})big(200000,k);\n\
    \    for(std::size_t k : {2U,100000U,200000U})big(200001,k);\n    std::cout<<queries<<\"\
    \ BFS queries, \"<<witnesses<<\" shortest witnesses, \"\n             <<actions<<\"\
    \ literal moves; 8 large cyclic replay sets passed\\n\";\n}\n"
  code: "#include \"../daily/algorithm/CircularFixedMaskWindowFlips.hpp\"\n\n#include\
    \ <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <iostream>\n#include\
    \ <limits>\n#include <numeric>\n#include <queue>\n#include <random>\n#include\
    \ <vector>\n\nnamespace {\nnamespace d = eez::daily;\nusing U=std::uint64_t;\n\
    using V=std::vector<U>;\nstd::size_t queries=0,witnesses=0,actions=0;\n\nvoid\
    \ exhaustive(int n,int k) {\n    const auto states=1U<<n;\n    std::vector<unsigned>\
    \ op;\n    if(k<=n)for(int i=0;i<n;++i) {\n        unsigned o=0;\n        for(int\
    \ j=0;j<k;++j)o|=1U<<((i+j)%n);\n        op.push_back(o);\n    }\n    std::vector<int>\
    \ dist(states,-1);dist[0]=0;\n    std::queue<unsigned> bfs;bfs.push(0);\n    while(!bfs.empty())\
    \ {\n        auto v=bfs.front();bfs.pop();\n        for(auto o:op) if(dist[v^o]<0)\
    \ {\n            dist[v^o]=dist[v]+1;bfs.push(v^o);\n        }\n    }\n    constexpr\
    \ U mask=0xabba0000ffff0001ULL;\n    const auto sz=static_cast<std::size_t>(n);\n\
    \    const auto width=static_cast<std::size_t>(k);\n    V p(sz),q(sz); for(unsigned\
    \ i=0;i<sz;++i)p[i]=U(i)*437+13;\n    for(unsigned state=0;state<states;++state)\
    \ {\n        ++queries;\n        for(std::size_t i=0;i<sz;++i)q[i]=p[i]^(((state>>i)&1)?mask:0);\n\
    \        auto c=d::circular_fixed_mask_window_count(p,q,mask,width);\n       \
    \ auto h=d::circular_fixed_mask_window_plan(p,q,mask,width);\n        assert(bool(c)==(dist[state]>=0)&&bool(h)==bool(c));\n\
    \        if(!h)continue;\n        assert(*c==static_cast<std::size_t>(dist[state])&&h->size()==*c);\n\
    \        std::vector<bool> chosen(sz);V current=p;\n        for(auto i:*h) {\n\
    \            assert(i<sz&&!chosen[i]);chosen[i]=true;\n            for(std::size_t\
    \ j=0;j<width;++j)current[(i+j)%sz]^=mask;\n        }\n        assert(current==q);\n\
    \        ++witnesses;actions+=*c;\n    }\n}\nV apply(const V& p, std::size_t k,\
    \ U h,const std::vector<std::size_t>& starts) {\n    // Independent O(N+S) interval\
    \ replay; not the solver's cycle recurrence.\n    auto result=p;\n    const auto\
    \ n=p.size();\n    std::vector<bool> diff(n+1);\n    auto flip=[&](std::size_t\
    \ l,std::size_t r) {\n        diff[l]=!diff[l];diff[r]=!diff[r];\n    };\n   \
    \ for(auto i:starts) {\n        assert(i<n && k<=n);\n        if(k<=n-i)flip(i,i+k);\n\
    \        else { flip(i,n);flip(0,k-(n-i)); }\n    }\n    bool state=false;\n \
    \   for(std::size_t i=0;i<n;++i) {\n        state^=diff[i];if(state)result[i]^=h;\n\
    \    }\n    return result;\n}\nvoid big(std::size_t n,std::size_t k) {\n    constexpr\
    \ auto mask=std::numeric_limits<U>::max()-6;\n    V p(n); std::mt19937 gen(73322);\n\
    \    for(auto& a:p)a=gen();\n    std::vector<std::size_t> starts;\n    // Dense\
    \ witness exercises complementary solutions.\n    for(std::size_t i=0;i<n;++i)if(gen()%3)starts.push_back(i);\n\
    \    auto q=apply(p,k,mask,starts);\n    auto actual=d::circular_fixed_mask_window_plan(p,q,mask,k).value();\n\
    \    auto c=d::circular_fixed_mask_window_count(p,q,mask,k);\n    assert(c &&\
    \ *c==actual.size()&&actual.size()<=starts.size()&&apply(p,k,mask,actual)==q);\n\
    \    if(std::gcd(n,k)==1) {\n        assert(actual.size()==(k%2?starts.size():std::min(starts.size(),n-starts.size())));\n\
    \    }\n    if(k==n)assert(actual.size()==starts.size()%2);\n    if(k%2==0) {\n\
    \        q[n-1]^=mask; // an even-length window never changes overall bit parity\n\
    \        assert(!d::circular_fixed_mask_window_count(p,q,mask,k));\n    }\n}\n\
    }\nint main() {\n    for(int n=0;n<=13;++n)for(int k=0;k<=n+1;++k)exhaustive(n,k);\n\
    \    assert(!d::circular_fixed_mask_window_count(V{},V{1},1,1));\n    assert(!d::circular_fixed_mask_window_plan(V{0},V{2},3,1));\n\
    \    assert(!d::circular_fixed_mask_window_count(V{1,2},V{2,2},0,1));\n    assert(d::circular_fixed_mask_window_count(V{1,2},V{1,2},0,1)==0);\n\
    \    assert(d::circular_fixed_mask_window_count(V{},V{},0,9)==0);\n    assert(d::circular_fixed_mask_window_count(std::vector<bool>{0,0},std::vector<bool>{1,1},1,2)==1);\n\
    \    assert(d::circular_fixed_mask_window_count(std::vector<std::int8_t>{-1,-2},std::vector<int>{-3,-4},2,2)==1);\n\
    \    for(std::size_t k : {1U,75000U,100000U,199999U,200000U})big(200000,k);\n\
    \    for(std::size_t k : {2U,100000U,200000U})big(200001,k);\n    std::cout<<queries<<\"\
    \ BFS queries, \"<<witnesses<<\" shortest witnesses, \"\n             <<actions<<\"\
    \ literal moves; 8 large cyclic replay sets passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/CircularFixedMaskWindowFlips.hpp
  isVerificationFile: false
  path: tests/daily_circular_fixed_mask_window_flips.cpp
  requiredBy: []
  timestamp: '2026-12-24 01:17:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_circular_fixed_mask_window_flips.cpp
layout: document
redirect_from:
- /library/tests/daily_circular_fixed_mask_window_flips.cpp
- /library/tests/daily_circular_fixed_mask_window_flips.cpp.html
title: tests/daily_circular_fixed_mask_window_flips.cpp
---
