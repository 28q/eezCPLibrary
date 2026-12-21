---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/IntervalGraphColoring.hpp
    title: "\u533A\u9593\u30B0\u30E9\u30D5\u306E\u6700\u5C0F\u5F69\u8272 (IntervalGraphColoring)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/IntervalGraphColoring.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/IntervalGraphColoring.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <numeric>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct ColorInterval { std::int64_t left,right; };\nenum class\
    \ IntervalOverlap { HalfOpen, Closed };\nstruct IntervalGraphColoring {\n    std::size_t\
    \ color_count;\n    std::vector<std::size_t> color,clique;\n    std::optional<std::int64_t>\
    \ overlap_point;\n};\n\n// Half-open empty intervals are isolated graph vertices.\n\
    inline IntervalGraphColoring color_interval_graph(std::span<const ColorInterval>\
    \ intervals,\n    IntervalOverlap mode=IntervalOverlap::HalfOpen) {\n    using\
    \ Id=std::size_t;\n    using I=std::int64_t;\n    using Room=std::pair<I,Id>;\n\
    \    for(auto [l,r]:intervals) if(r<l) throw std::invalid_argument(\"reversed\
    \ color interval\");\n    const bool closed=mode==IntervalOverlap::Closed;\n \
    \   std::vector<Id> order(intervals.size());std::iota(order.begin(),order.end(),Id{0});\n\
    \    std::sort(order.begin(),order.end(),[&](Id i,Id j) {\n        const auto\
    \ [li,ri]=intervals[i];const auto [lj,rj]=intervals[j];\n        return std::tuple{li,ri,i}<std::tuple{lj,rj,j};\n\
    \    });\n    std::priority_queue<Room,std::vector<Room>,std::greater<Room>> occupied;\n\
    \    std::priority_queue<Id,std::vector<Id>,std::greater<Id>> available;\n   \
    \ IntervalGraphColoring ans{0,std::vector<Id>(intervals.size()),{},std::nullopt};\n\
    \    for(Id i:order) {\n        const auto [l,r]=intervals[i];\n        if(!closed\
    \ && l==r) continue;\n        while(!occupied.empty() && (closed?occupied.top().first<l:occupied.top().first<=l))\
    \ {\n            available.push(occupied.top().second);occupied.pop();\n     \
    \   }\n        Id c;\n        if(available.empty()) {\n            c=ans.color_count++;ans.overlap_point=l;\n\
    \        } else { c=available.top();available.pop(); }\n        ans.color[i]=c;\n\
    \        occupied.emplace(r,c);\n    }\n    if(ans.overlap_point) {\n        const\
    \ I t=*ans.overlap_point;\n        ans.clique.reserve(ans.color_count);\n    \
    \    for(Id i=0;i<intervals.size();++i) {\n            auto [l,r]=intervals[i];\n\
    \            if(l<=t && (closed?t<=r:t<r)) ans.clique.push_back(i);\n        }\n\
    \    } else if(!intervals.empty()) {\n        ans.color_count=1;\n        ans.clique.push_back(0);\n\
    \    }\n    return ans;\n}\n\n}  // namespace eez::daily\n#line 3 \"tests/daily_interval_graph_coloring.cpp\"\
    \n#include <bit>\n#include <cassert>\n#line 7 \"tests/daily_interval_graph_coloring.cpp\"\
    \n#include <limits>\n#include <random>\n#line 11 \"tests/daily_interval_graph_coloring.cpp\"\
    \nusing namespace eez::daily;\n\nint main() {\n    std::mt19937 rng(97531);\n\
    \    auto draw=[&](unsigned n){return static_cast<int>(rng()%n);};\n    for(int\
    \ it=0;it<4200;++it) {\n        const int n=draw(10);\n        std::vector<ColorInterval>\
    \ intervals;\n        for(int i=0;i<n;++i) {\n            const int l=draw(23)-11,r=l+draw(8);\n\
    \            intervals.push_back({l,r});\n        }\n        for(auto mode:{IntervalOverlap::HalfOpen,IntervalOverlap::Closed})\
    \ {\n            const bool closed=mode==IntervalOverlap::Closed;\n          \
    \  auto overlap=[&](int i,int j) {\n                const auto [a,b]=intervals.at(i);const\
    \ auto [c,d]=intervals.at(j);\n                return closed?std::max(a,c)<=std::min(b,d):std::max(a,c)<std::min(b,d);\n\
    \            };\n            int opt=0;\n            for(unsigned s=0;s<1U<<n;++s)\
    \ {\n                bool clique=true;\n                for(int i=0;i<n;++i) if(s>>i&1U)\
    \ for(int j=0;j<i;++j)\n                    if((s>>j&1U) && !overlap(i,j)) clique=false;\n\
    \                if(clique) opt=std::max(opt,std::popcount(s));\n            }\n\
    \            const auto x=color_interval_graph(intervals,mode);\n            assert(x.color_count==static_cast<std::size_t>(opt)\
    \ && x.clique.size()==x.color_count &&\n                   x.color.size()==static_cast<std::size_t>(n));\n\
    \            for(int i=0;i<n;++i) {\n                assert(x.color[i]<x.color_count);\n\
    \                for(int j=0;j<i;++j) if(overlap(i,j)) assert(x.color[i]!=x.color[j]);\n\
    \            }\n            for(std::size_t i=0;i<x.clique.size();++i) {\n   \
    \             for(std::size_t j=0;j<i;++j) assert(x.clique[i]!=x.clique[j] &&\
    \ overlap(x.clique[i],x.clique[j]));\n                if(x.overlap_point) {\n\
    \                    const auto [l,r]=intervals.at(x.clique[i]);\n           \
    \         assert(l<=*x.overlap_point && (closed?*x.overlap_point<=r:*x.overlap_point<r));\n\
    \                }\n            }\n        }\n    }\n    constexpr auto lo=std::numeric_limits<std::int64_t>::min(),hi=std::numeric_limits<std::int64_t>::max();\n\
    \    const std::vector<ColorInterval> extremes{ {lo,0}, {0,hi}, {hi,hi}, {0,0}\
    \ };\n    assert(color_interval_graph(extremes).color_count==1);\n    assert(color_interval_graph(extremes,IntervalOverlap::Closed).color_count==3);\n\
    \    const std::vector<ColorInterval> empty{ {lo,lo}, {hi,hi} };\n    const auto\
    \ x=color_interval_graph(empty);\n    assert(x.color_count==1 && !x.overlap_point\
    \ && x.clique==std::vector<std::size_t>{0});\n    std::vector<ColorInterval> all(170000,{lo,hi});\n\
    \    assert(color_interval_graph(all).clique.size()==all.size());\n    try { const\
    \ std::vector<ColorInterval> reversed{{1,0}};(void)color_interval_graph(reversed);assert(false);\
    \ }\n    catch(const std::invalid_argument&) {}\n}\n"
  code: "#include \"../daily/graph/IntervalGraphColoring.hpp\"\n#include <algorithm>\n\
    #include <bit>\n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <random>\n#include <stdexcept>\n#include <vector>\nusing\
    \ namespace eez::daily;\n\nint main() {\n    std::mt19937 rng(97531);\n    auto\
    \ draw=[&](unsigned n){return static_cast<int>(rng()%n);};\n    for(int it=0;it<4200;++it)\
    \ {\n        const int n=draw(10);\n        std::vector<ColorInterval> intervals;\n\
    \        for(int i=0;i<n;++i) {\n            const int l=draw(23)-11,r=l+draw(8);\n\
    \            intervals.push_back({l,r});\n        }\n        for(auto mode:{IntervalOverlap::HalfOpen,IntervalOverlap::Closed})\
    \ {\n            const bool closed=mode==IntervalOverlap::Closed;\n          \
    \  auto overlap=[&](int i,int j) {\n                const auto [a,b]=intervals.at(i);const\
    \ auto [c,d]=intervals.at(j);\n                return closed?std::max(a,c)<=std::min(b,d):std::max(a,c)<std::min(b,d);\n\
    \            };\n            int opt=0;\n            for(unsigned s=0;s<1U<<n;++s)\
    \ {\n                bool clique=true;\n                for(int i=0;i<n;++i) if(s>>i&1U)\
    \ for(int j=0;j<i;++j)\n                    if((s>>j&1U) && !overlap(i,j)) clique=false;\n\
    \                if(clique) opt=std::max(opt,std::popcount(s));\n            }\n\
    \            const auto x=color_interval_graph(intervals,mode);\n            assert(x.color_count==static_cast<std::size_t>(opt)\
    \ && x.clique.size()==x.color_count &&\n                   x.color.size()==static_cast<std::size_t>(n));\n\
    \            for(int i=0;i<n;++i) {\n                assert(x.color[i]<x.color_count);\n\
    \                for(int j=0;j<i;++j) if(overlap(i,j)) assert(x.color[i]!=x.color[j]);\n\
    \            }\n            for(std::size_t i=0;i<x.clique.size();++i) {\n   \
    \             for(std::size_t j=0;j<i;++j) assert(x.clique[i]!=x.clique[j] &&\
    \ overlap(x.clique[i],x.clique[j]));\n                if(x.overlap_point) {\n\
    \                    const auto [l,r]=intervals.at(x.clique[i]);\n           \
    \         assert(l<=*x.overlap_point && (closed?*x.overlap_point<=r:*x.overlap_point<r));\n\
    \                }\n            }\n        }\n    }\n    constexpr auto lo=std::numeric_limits<std::int64_t>::min(),hi=std::numeric_limits<std::int64_t>::max();\n\
    \    const std::vector<ColorInterval> extremes{ {lo,0}, {0,hi}, {hi,hi}, {0,0}\
    \ };\n    assert(color_interval_graph(extremes).color_count==1);\n    assert(color_interval_graph(extremes,IntervalOverlap::Closed).color_count==3);\n\
    \    const std::vector<ColorInterval> empty{ {lo,lo}, {hi,hi} };\n    const auto\
    \ x=color_interval_graph(empty);\n    assert(x.color_count==1 && !x.overlap_point\
    \ && x.clique==std::vector<std::size_t>{0});\n    std::vector<ColorInterval> all(170000,{lo,hi});\n\
    \    assert(color_interval_graph(all).clique.size()==all.size());\n    try { const\
    \ std::vector<ColorInterval> reversed{{1,0}};(void)color_interval_graph(reversed);assert(false);\
    \ }\n    catch(const std::invalid_argument&) {}\n}\n"
  dependsOn:
  - daily/graph/IntervalGraphColoring.hpp
  isVerificationFile: false
  path: tests/daily_interval_graph_coloring.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_interval_graph_coloring.cpp
layout: document
redirect_from:
- /library/tests/daily_interval_graph_coloring.cpp
- /library/tests/daily_interval_graph_coloring.cpp.html
title: tests/daily_interval_graph_coloring.cpp
---
