---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/LeftNeighborCopyPlan.hpp
    title: "\u5DE6\u96A3\u306E\u5024\u3092\u30B3\u30D4\u30FC\u3057\u3066\u5217\u3092\
      \u4E00\u81F4\u3055\u305B\u308B\u6700\u5C0F\u56DE\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/LeftNeighborCopyPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LeftNeighborCopyPlan.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// One operation writes a[i] =\
    \ a[i-1] for 1 <= i < N. A sweep copies\n// left-to-right to destinations source+1,...,last,\
    \ at unit cost per write.\nstruct LeftNeighborCopyPlan {\n    struct Sweep { std::size_t\
    \ source, last; };\n    std::uint64_t count=0;\n    std::vector<Sweep> sweeps;\
    \ // execution order, sources strictly decreasing\n    template<class Visit>\n\
    \    void for_each_copy(Visit visit) const {\n        for(auto [source,last]:sweeps)\n\
    \            for(auto i=source;i<last;) visit(++i);\n    }\n};\n\nnamespace left_neighbor_copy_detail\
    \ {\ntemplate<class Seq,class Eq,class Emit>\nbool scan(const Seq& p,const Seq&\
    \ q,Eq& eq,Emit emit) {\n    using S=std::size_t;\n    const S n=p.size();if(n!=q.size())return\
    \ false;\n    S upper=n,active=n,right=0; // upper is an exclusive bound on candidate\
    \ origins\n    for(S w=n;w;--w) {\n        upper=std::min(upper,w);\n        while(upper\
    \ && !eq(p[upper-1],q[w-1])) --upper;\n        if(!upper)return false;\n     \
    \   const S src=upper-1;\n        if(src!=active) {\n            if(active<right)emit(active,right);\n\
    \            active=src;right=w-1;\n        }\n    }\n    if(active<right)emit(active,right);\n\
    \    return true;\n}\ntemplate<bool Keep,class Seq,class Eq>\nstd::optional<LeftNeighborCopyPlan>\
    \ solve(const Seq& p,const Seq& q,Eq& eq) {\n    LeftNeighborCopyPlan plan;\n\
    \    bool overflow=false;\n    const bool feasible=scan(p,q,eq,[&](std::size_t\
    \ s,std::size_t r) {\n        const auto d=r-s;\n        if(d>std::numeric_limits<std::uint64_t>::max()-plan.count)\
    \ overflow=true;\n        else plan.count+=static_cast<std::uint64_t>(d);\n  \
    \      if constexpr(Keep) plan.sweeps.push_back({s,r});\n    });\n    if(!feasible)return\
    \ std::nullopt;\n    if(overflow)throw std::overflow_error(\"left-neighbor copy\
    \ count exceeds uint64\");\n    return plan;\n}\n} // namespace left_neighbor_copy_detail\n\
    \ntemplate<class Seq,class Eq=std::equal_to<>>\nbool left_neighbor_copy_reachable(const\
    \ Seq& p,const Seq& q,Eq eq={}) {\n    return left_neighbor_copy_detail::scan(p,q,eq,[](auto,auto){});\n\
    }\ntemplate<class Seq,class Eq=std::equal_to<>>\nstd::optional<std::uint64_t>\
    \ left_neighbor_copy_count(const Seq& p,const Seq& q,Eq eq={}) {\n    const auto\
    \ h=left_neighbor_copy_detail::solve<false>(p,q,eq);\n    if(!h)return std::nullopt;\n\
    \    return h->count;\n}\ntemplate<class Seq,class Eq=std::equal_to<>>\nstd::optional<LeftNeighborCopyPlan>\
    \ left_neighbor_copy_plan(const Seq& p,const Seq& q,Eq eq={}) {\n    return left_neighbor_copy_detail::solve<true>(p,q,eq);\n\
    }\n} // namespace eez::daily\n#line 3 \"benchmarks/left_neighbor_copy_plan.cpp\"\
    \n#include <array>\n#include <chrono>\n#include <iostream>\n#include <numeric>\n\
    #line 8 \"benchmarks/left_neighbor_copy_plan.cpp\"\nint main() {\n    using Clock=std::chrono::steady_clock;\n\
    \    std::cout<<\"n count_ms plan_ms writes sweeps\\n\";\n    for (std::size_t\
    \ n:{10000,50000,200000,1000000}) {\n        std::vector<int> p(n),q(n);\n   \
    \     std::iota(p.begin(),p.end(),0);\n        for(std::size_t i=n/2;i<n;++i)q[i]=int(i-n/2+1);\n\
    \        std::array<double,7> dc{},dp{};\n        std::uint64_t writes=0;std::size_t\
    \ sweeps=0;\n        for(std::size_t j=0;j<dc.size();++j){\n            auto t=Clock::now();\n\
    \            const auto c=eez::daily::left_neighbor_copy_count(p,q);\n       \
    \     auto u=Clock::now();\n            const auto w=eez::daily::left_neighbor_copy_plan(p,q);\n\
    \            auto v=Clock::now();\n            if(!c || !w || *c!=w->count ||\
    \ *c!=std::uint64_t(n/2)*(n/2)-1)return 1;\n            dc[j]=std::chrono::duration<double,std::milli>(u-t).count();\n\
    \            dp[j]=std::chrono::duration<double,std::milli>(v-u).count();\n  \
    \          writes=*c;sweeps=w->sweeps.size();\n        }\n        std::sort(dc.begin(),dc.end());std::sort(dp.begin(),dp.end());\n\
    \        std::cout<<n<<\" \"<<dc[3]<<\" \"<<dp[3]<<\" \"<<writes<<\" \"<<sweeps<<\"\
    \\n\";\n    }\n}\n"
  code: "#include \"../daily/algorithm/LeftNeighborCopyPlan.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <chrono>\n#include <iostream>\n#include <numeric>\n\
    #include <vector>\nint main() {\n    using Clock=std::chrono::steady_clock;\n\
    \    std::cout<<\"n count_ms plan_ms writes sweeps\\n\";\n    for (std::size_t\
    \ n:{10000,50000,200000,1000000}) {\n        std::vector<int> p(n),q(n);\n   \
    \     std::iota(p.begin(),p.end(),0);\n        for(std::size_t i=n/2;i<n;++i)q[i]=int(i-n/2+1);\n\
    \        std::array<double,7> dc{},dp{};\n        std::uint64_t writes=0;std::size_t\
    \ sweeps=0;\n        for(std::size_t j=0;j<dc.size();++j){\n            auto t=Clock::now();\n\
    \            const auto c=eez::daily::left_neighbor_copy_count(p,q);\n       \
    \     auto u=Clock::now();\n            const auto w=eez::daily::left_neighbor_copy_plan(p,q);\n\
    \            auto v=Clock::now();\n            if(!c || !w || *c!=w->count ||\
    \ *c!=std::uint64_t(n/2)*(n/2)-1)return 1;\n            dc[j]=std::chrono::duration<double,std::milli>(u-t).count();\n\
    \            dp[j]=std::chrono::duration<double,std::milli>(v-u).count();\n  \
    \          writes=*c;sweeps=w->sweeps.size();\n        }\n        std::sort(dc.begin(),dc.end());std::sort(dp.begin(),dp.end());\n\
    \        std::cout<<n<<\" \"<<dc[3]<<\" \"<<dp[3]<<\" \"<<writes<<\" \"<<sweeps<<\"\
    \\n\";\n    }\n}\n"
  dependsOn:
  - daily/algorithm/LeftNeighborCopyPlan.hpp
  isVerificationFile: false
  path: benchmarks/left_neighbor_copy_plan.cpp
  requiredBy: []
  timestamp: '2026-12-24 01:23:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/left_neighbor_copy_plan.cpp
layout: document
redirect_from:
- /library/benchmarks/left_neighbor_copy_plan.cpp
- /library/benchmarks/left_neighbor_copy_plan.cpp.html
title: benchmarks/left_neighbor_copy_plan.cpp
---
