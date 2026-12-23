---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/WeightedBinaryPairFlips.hpp
    title: "\u4EFB\u610F\u306E 2 \u30D3\u30C3\u30C8\u30FB\u96A3\u63A5 2 \u30D3\u30C3\
      \u30C8\u306E\u53CD\u8EE2\u3067\u5217\u3092\u4E00\u81F4\u3055\u305B\u308B\u6700\
      \u5C0F\u8CBB\u7528"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/WeightedBinaryPairFlips.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WeightedBinaryPairFlips.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nenum class BinaryPairFlipKind { arbitrary_pair,\
    \ adjacent_walk };\nstruct BinaryPairFlipBlock {\n    BinaryPairFlipKind kind;\n\
    \    std::size_t left, right; // endpoints inclusive, left < right\n};\nstruct\
    \ WeightedBinaryPairFlipPlan {\n    std::uint64_t cost;\n    std::size_t operations;\
    \ // actual number of elementary flips, not the optimized quantity\n    std::vector<BinaryPairFlipBlock>\
    \ blocks;\n};\nnamespace weighted_binary_pair_flip_detail {\nusing Cost = std::optional<std::uint64_t>;\
    \ // inside the DP, nullopt represents an exceeded price\ninline Cost extend(Cost\
    \ a, std::size_t d, std::uint64_t unit) {\n    if (!a || (unit != 0 && d > (std::numeric_limits<std::uint64_t>::max()\
    \ - *a) / unit))\n        return std::nullopt;\n    return *a + static_cast<std::uint64_t>(d)\
    \ * unit;\n}\ntemplate<class Trace>\ninline Cost solve(std::string_view p, std::string_view\
    \ q, std::uint64_t x, std::uint64_t y, Trace trace) {\n    if (p.size() != q.size())\
    \ return std::nullopt;\n    Cost prev = 0, prev2;\n    std::size_t m = 0, last\
    \ = 0;\n    for (std::size_t i = 0; i < p.size(); ++i) {\n        if ((p[i] !=\
    \ '0' && p[i] != '1') || (q[i] != '0' && q[i] != '1')) return std::nullopt;\n\
    \        if (p[i] == q[i]) continue;\n        ++m;\n        // Endpoints left\
    \ for arbitrary pairs have the same parity as m.\n        // Charge the pair only\
    \ on its second endpoint: no doubled prices.\n        auto unpaired = extend(prev,\
    \ m % 2 == 0, x);\n        auto walk = extend(prev2, i - last, y);\n        const\
    \ bool take_walk = walk && (!unpaired || *walk < *unpaired);\n        trace(i,\
    \ take_walk);\n        prev2 = prev;\n        prev = take_walk ? walk : unpaired;\n\
    \        last = i;\n    }\n    if (m % 2) return std::nullopt;\n    if (!prev)\
    \ throw std::overflow_error(\"minimum binary pair flip cost exceeds uint64_t\"\
    );\n    return prev;\n}\n} // namespace weighted_binary_pair_flip_detail\n\n//\
    \ Flip ANY two distinct bits in p at price x. Neighbors may alternatively be flipped\
    \ at price y.\ninline std::optional<std::uint64_t> weighted_binary_pair_flip_cost(\n\
    \        std::string_view p, std::string_view q, std::uint64_t x, std::uint64_t\
    \ y) {\n    return weighted_binary_pair_flip_detail::solve(p, q, x, y, [](std::size_t,\
    \ bool) {});\n}\n\ninline std::optional<WeightedBinaryPairFlipPlan> weighted_binary_pair_flip_plan(\n\
    \        std::string_view p, std::string_view q, std::uint64_t x, std::uint64_t\
    \ y) {\n    std::vector<std::size_t> pos;\n    std::vector<bool> use_walk;\n \
    \   const auto cost = weighted_binary_pair_flip_detail::solve(p,q,x,y,[&](std::size_t\
    \ i, bool walk) {\n        pos.push_back(i); use_walk.push_back(walk);\n    });\n\
    \    if (!cost) return std::nullopt;\n    WeightedBinaryPairFlipPlan plan{*cost,\
    \ 0, {}};\n    std::size_t waiting = p.size();\n    for (std::size_t k = pos.size();\
    \ k > 0;) {\n        if (use_walk[k-1]) {\n            const auto l = pos[k-2],\
    \ r = pos[k-1];\n            plan.blocks.push_back({BinaryPairFlipKind::adjacent_walk,l,r});\n\
    \            plan.operations += r - l;\n            k -= 2;\n        } else {\n\
    \            const auto i = pos[--k];\n            if (waiting == p.size()) waiting\
    \ = i;\n            else {\n                plan.blocks.push_back({BinaryPairFlipKind::arbitrary_pair,i,waiting});\n\
    \                ++plan.operations; waiting = p.size();\n            }\n     \
    \   }\n    }\n    return plan;\n}\n} // namespace eez::daily\n#line 2 \"tests/daily_weighted_binary_pair_flips.cpp\"\
    \n#include <cassert>\n#line 4 \"tests/daily_weighted_binary_pair_flips.cpp\"\n\
    #include <functional>\n#include <iostream>\n#line 7 \"tests/daily_weighted_binary_pair_flips.cpp\"\
    \n#include <queue>\n#include <string>\n#line 11 \"tests/daily_weighted_binary_pair_flips.cpp\"\
    \n\nusing Price=std::uint64_t;\nstatic void toggle(char& c) { c=c=='1'?'0':'1';\
    \ }\n\nint main() {\n    using namespace eez::daily;\n    std::uint64_t pairs=0;\n\
    \    for (int n=0;n<=7;++n) {\n        const int states=1<<n;\n        std::vector<std::string>\
    \ words(states,std::string(n,'0'));\n        for (int s=0;s<states;++s) for(int\
    \ i=0;i<n;++i) if((s>>i)&1) words[s][i]='1';\n        for (Price x : {0,1,3,9})\
    \ for (Price y : {0,1,2,7}) {\n            // The operation graph commutes with\
    \ XOR translation; one Dijkstra\n            // from zero gives a reference for\
    \ every source/target pair.\n            std::vector<int> d(states,100000);\n\
    \            using S=std::pair<int,int>;\n            std::priority_queue<S,std::vector<S>,std::greater<S>>\
    \ q;\n            d[0]=0; q.emplace(0,0);\n            while(!q.empty()){\n  \
    \              auto [dd,s]=q.top();q.pop(); if(dd!=d[s]) continue;\n         \
    \       for(int a=0;a<n;++a) for(int b=a+1;b<n;++b){\n                    const\
    \ int t=s^(1<<a)^(1<<b);\n                    auto relax=[&](Price cost){\n  \
    \                      const int cand=dd+static_cast<int>(cost);\n           \
    \             if(cand<d[t]){d[t]=cand;q.emplace(cand,t);}\n                  \
    \  };\n                    relax(x); if(b==a+1)relax(y); // adjacent may pay EITHER\
    \ price\n                }\n            }\n            for(int i=0;i<states;++i)\
    \ for(int j=0;j<states;++j){\n                const auto c=weighted_binary_pair_flip_cost(words[i],words[j],x,y);\n\
    \                const auto p=weighted_binary_pair_flip_plan(words[i],words[j],x,y);\n\
    \                assert(c.has_value()==(d[i^j]!=100000) && p.has_value()==c.has_value());\n\
    \                if(p){\n                    assert(*c==static_cast<Price>(d[i^j])\
    \ && *c==p->cost);\n                    std::string cur=words[i];Price spent=0;std::size_t\
    \ ops=0;\n                    for(auto b:p->blocks){\n                       \
    \ assert(b.left<b.right && b.right<cur.size());\n                        if(b.kind==BinaryPairFlipKind::arbitrary_pair){\n\
    \                            toggle(cur[b.left]);toggle(cur[b.right]);spent+=x;++ops;\n\
    \                        }else{\n                            for(std::size_t a=b.left;a<b.right;++a){toggle(cur[a]);toggle(cur[a+1]);spent+=y;++ops;}\n\
    \                        }\n                    }\n                    assert(spent==*c\
    \ && ops==p->operations && cur==words[j]);\n                }\n              \
    \  ++pairs;\n            }\n        }\n    }\n    assert(pairs==349520);\n   \
    \ assert(weighted_binary_pair_flip_cost(\"1100011000\",\"0101001010\",2,1)==4);\n\
    \    assert(!weighted_binary_pair_flip_cost(\"10110\",\"00011\",4,1));\n    assert(!weighted_binary_pair_flip_cost(\"\
    00\",\"0\",2,3));\n    assert(!weighted_binary_pair_flip_plan(\"xx\",\"xx\",2,3));\n\
    \    const auto adj=weighted_binary_pair_flip_plan(\"00\",\"11\",2,9);\n    assert(adj\
    \ && adj->cost==2 && adj->operations==1 && adj->blocks.at(0).kind==BinaryPairFlipKind::arbitrary_pair);\n\
    \    const Price max=std::numeric_limits<Price>::max();\n    assert(weighted_binary_pair_flip_cost(\"\
    000\",\"101\",max,max)==max); // overflowed walk is not optimum\n    assert(weighted_binary_pair_flip_cost(\"\
    0000\",\"1111\",max,0)==0);\n    assert(!weighted_binary_pair_flip_cost(\"00000\"\
    ,\"11111\",max,max)); // impossible, not overflow\n    bool overflow=false;\n\
    \    try { (void)weighted_binary_pair_flip_cost(\"0000\",\"1111\",max,max); }\n\
    \    catch (const std::overflow_error&) {overflow=true;}\n    assert(overflow);\n\
    \    const std::size_t n=200000;\n    auto a=std::string(n,'0'), b=a; b.front()='1';\
    \ b.back()='1';\n    const auto w=weighted_binary_pair_flip_plan(a,b,n+5,1);\n\
    \    assert(w && w->cost==n-1 && w->operations==n-1 && w->blocks.size()==1);\n\
    \    std::cout<<pairs<<\" weighted Dijkstra source/target checks; all finite plans\
    \ replayed\\n\";\n}\n"
  code: "#include \"../daily/string/WeightedBinaryPairFlips.hpp\"\n#include <cassert>\n\
    #include <cstdint>\n#include <functional>\n#include <iostream>\n#include <limits>\n\
    #include <queue>\n#include <string>\n#include <utility>\n#include <vector>\n\n\
    using Price=std::uint64_t;\nstatic void toggle(char& c) { c=c=='1'?'0':'1'; }\n\
    \nint main() {\n    using namespace eez::daily;\n    std::uint64_t pairs=0;\n\
    \    for (int n=0;n<=7;++n) {\n        const int states=1<<n;\n        std::vector<std::string>\
    \ words(states,std::string(n,'0'));\n        for (int s=0;s<states;++s) for(int\
    \ i=0;i<n;++i) if((s>>i)&1) words[s][i]='1';\n        for (Price x : {0,1,3,9})\
    \ for (Price y : {0,1,2,7}) {\n            // The operation graph commutes with\
    \ XOR translation; one Dijkstra\n            // from zero gives a reference for\
    \ every source/target pair.\n            std::vector<int> d(states,100000);\n\
    \            using S=std::pair<int,int>;\n            std::priority_queue<S,std::vector<S>,std::greater<S>>\
    \ q;\n            d[0]=0; q.emplace(0,0);\n            while(!q.empty()){\n  \
    \              auto [dd,s]=q.top();q.pop(); if(dd!=d[s]) continue;\n         \
    \       for(int a=0;a<n;++a) for(int b=a+1;b<n;++b){\n                    const\
    \ int t=s^(1<<a)^(1<<b);\n                    auto relax=[&](Price cost){\n  \
    \                      const int cand=dd+static_cast<int>(cost);\n           \
    \             if(cand<d[t]){d[t]=cand;q.emplace(cand,t);}\n                  \
    \  };\n                    relax(x); if(b==a+1)relax(y); // adjacent may pay EITHER\
    \ price\n                }\n            }\n            for(int i=0;i<states;++i)\
    \ for(int j=0;j<states;++j){\n                const auto c=weighted_binary_pair_flip_cost(words[i],words[j],x,y);\n\
    \                const auto p=weighted_binary_pair_flip_plan(words[i],words[j],x,y);\n\
    \                assert(c.has_value()==(d[i^j]!=100000) && p.has_value()==c.has_value());\n\
    \                if(p){\n                    assert(*c==static_cast<Price>(d[i^j])\
    \ && *c==p->cost);\n                    std::string cur=words[i];Price spent=0;std::size_t\
    \ ops=0;\n                    for(auto b:p->blocks){\n                       \
    \ assert(b.left<b.right && b.right<cur.size());\n                        if(b.kind==BinaryPairFlipKind::arbitrary_pair){\n\
    \                            toggle(cur[b.left]);toggle(cur[b.right]);spent+=x;++ops;\n\
    \                        }else{\n                            for(std::size_t a=b.left;a<b.right;++a){toggle(cur[a]);toggle(cur[a+1]);spent+=y;++ops;}\n\
    \                        }\n                    }\n                    assert(spent==*c\
    \ && ops==p->operations && cur==words[j]);\n                }\n              \
    \  ++pairs;\n            }\n        }\n    }\n    assert(pairs==349520);\n   \
    \ assert(weighted_binary_pair_flip_cost(\"1100011000\",\"0101001010\",2,1)==4);\n\
    \    assert(!weighted_binary_pair_flip_cost(\"10110\",\"00011\",4,1));\n    assert(!weighted_binary_pair_flip_cost(\"\
    00\",\"0\",2,3));\n    assert(!weighted_binary_pair_flip_plan(\"xx\",\"xx\",2,3));\n\
    \    const auto adj=weighted_binary_pair_flip_plan(\"00\",\"11\",2,9);\n    assert(adj\
    \ && adj->cost==2 && adj->operations==1 && adj->blocks.at(0).kind==BinaryPairFlipKind::arbitrary_pair);\n\
    \    const Price max=std::numeric_limits<Price>::max();\n    assert(weighted_binary_pair_flip_cost(\"\
    000\",\"101\",max,max)==max); // overflowed walk is not optimum\n    assert(weighted_binary_pair_flip_cost(\"\
    0000\",\"1111\",max,0)==0);\n    assert(!weighted_binary_pair_flip_cost(\"00000\"\
    ,\"11111\",max,max)); // impossible, not overflow\n    bool overflow=false;\n\
    \    try { (void)weighted_binary_pair_flip_cost(\"0000\",\"1111\",max,max); }\n\
    \    catch (const std::overflow_error&) {overflow=true;}\n    assert(overflow);\n\
    \    const std::size_t n=200000;\n    auto a=std::string(n,'0'), b=a; b.front()='1';\
    \ b.back()='1';\n    const auto w=weighted_binary_pair_flip_plan(a,b,n+5,1);\n\
    \    assert(w && w->cost==n-1 && w->operations==n-1 && w->blocks.size()==1);\n\
    \    std::cout<<pairs<<\" weighted Dijkstra source/target checks; all finite plans\
    \ replayed\\n\";\n}\n"
  dependsOn:
  - daily/string/WeightedBinaryPairFlips.hpp
  isVerificationFile: false
  path: tests/daily_weighted_binary_pair_flips.cpp
  requiredBy: []
  timestamp: '2026-12-24 01:28:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_weighted_binary_pair_flips.cpp
layout: document
redirect_from:
- /library/tests/daily_weighted_binary_pair_flips.cpp
- /library/tests/daily_weighted_binary_pair_flips.cpp.html
title: tests/daily_weighted_binary_pair_flips.cpp
---
