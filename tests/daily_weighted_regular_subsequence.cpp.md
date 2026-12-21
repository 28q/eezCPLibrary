---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/WeightedRegularSubsequence.hpp
    title: "\u30AA\u30FC\u30C8\u30DE\u30C8\u30F3\u306B\u53D7\u7406\u3055\u308C\u308B\
      \u6700\u5927\u91CD\u307F\u90E8\u5206\u5217"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/WeightedRegularSubsequence.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WeightedRegularSubsequence.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct WeightedRegularSubsequence {\n    std::int64_t\
    \ weight;\n    std::size_t final_state;\n    std::vector<std::size_t> positions;\n\
    };\n\n// next(q,i) returns the state after keeping i, or nullopt to forbid keeping\
    \ it.\ntemplate<class Next>\nstd::optional<WeightedRegularSubsequence> maximum_weight_regular_subsequence(\n\
    \    std::span<const std::int64_t> weights,std::size_t states,std::size_t start,\n\
    \    std::span<const std::size_t> accepting,Next&& next,bool reconstruct=true)\
    \ {\n    using I=std::int64_t;\n    using Z=std::size_t;\n    if (start>=states)\
    \ throw std::invalid_argument(\"regular subsequence start state\");\n    std::vector<unsigned\
    \ char> final(states,0);\n    for (auto q:accepting) {\n        if (q>=states)\
    \ throw std::invalid_argument(\"regular subsequence accepting state\");\n    \
    \    final[q]=1;\n    }\n    constexpr auto none=std::numeric_limits<Z>::max();\n\
    \    std::vector<Z> prev;\n    if (reconstruct) {\n        if (weights.size()>prev.max_size()/states)\n\
    \            throw std::length_error(\"regular subsequence traceback table too\
    \ large\");\n        prev.assign(weights.size()*states,none);\n    }\n    std::vector<std::optional<I>>\
    \ cur(states),after(states);\n    cur[start]=0;\n    for (Z i=0;i<weights.size();++i)\
    \ {\n        after=cur;\n        const I w=weights[i];\n        for (Z q=0;q<states;++q)\
    \ if (cur[q]) {\n            const std::optional<Z> target=next(q,i);\n      \
    \      if (!target) continue;\n            const auto r=*target;\n           \
    \ if (r>=states) throw std::out_of_range(\"regular subsequence transition state\"\
    );\n            const I a=*cur[q];\n            if ((w>0 && a>std::numeric_limits<I>::max()-w)\n\
    \                || (w<0 && a<std::numeric_limits<I>::min()-w))\n            \
    \    throw std::overflow_error(\"regular subsequence weight overflows int64\"\
    );\n            const I score=a+w;\n            if (!after[r] || *after[r]<score)\
    \ {\n                after[r]=score;\n                if (reconstruct) prev[i*states+r]=q;\n\
    \            }\n        }\n        cur.swap(after);\n    }\n    Z best=none;\n\
    \    for (Z q=0;q<states;++q)\n        if (final[q] && cur[q] && (best==none ||\
    \ *cur[q]>*cur[best])) best=q;\n    if (best==none) return std::nullopt;\n   \
    \ WeightedRegularSubsequence result{*cur[best],best,{}};\n    if (reconstruct)\n\
    \        for (Z i=weights.size(),q=best;i;) {\n            --i;\n            if\
    \ (auto p=prev[i*states+q];p!=none) {\n                result.positions.push_back(i);\n\
    \                q=p;\n            }\n        }\n    std::reverse(result.positions.begin(),result.positions.end());\n\
    \    return result;\n}\n\n} // namespace eez::daily\n#line 2 \"tests/daily_weighted_regular_subsequence.cpp\"\
    \n#include <array>\n#include <cassert>\n#include <numeric>\n#include <random>\n\
    #include <string_view>\nusing namespace eez::daily;\nusing I=std::int64_t;\nusing\
    \ Z=std::size_t;\n\nvoid avoid_hard(std::string_view text,std::span<const I> w,I\
    \ want) {\n    const std::array<Z,4> accept={0,1,2,3};\n    auto step=[&](Z q,Z\
    \ i)->std::optional<Z> {\n        if (text[i]!=\"hard\"[q]) return q;\n      \
    \  if (q<3) return q+1;\n        return std::nullopt;\n    };\n    auto r=maximum_weight_regular_subsequence(w,4,0,accept,step);\n\
    \    assert(r && std::accumulate(w.begin(),w.end(),I(0))-r->weight==want);\n \
    \   Z matched=0;\n    for (auto i:r->positions) if (text[i]==\"hard\"[matched])\
    \ ++matched;\n    assert(matched<4);\n}\nint main() {\n    const I w1[]={3,2,9,11,7,1},w2[]={3,2,6,9,4,8,7,1},w3[]={1,2,3,4,5,6};\n\
    \    avoid_hard(\"hhardh\",w1,5); avoid_hard(\"hhzarwde\",w2,4); avoid_hard(\"\
    hhaarr\",w3,0);\n    std::mt19937 rng(15027);\n    for (int t=0;t<6000;++t) {\n\
    \        const Z n=rng()%13,k=1+rng()%7,start=rng()%k;\n        std::vector<I>\
    \ w(n);\n        for (auto& v:w) v=int(rng()%33)-16;\n        std::vector<Z> accept;\n\
    \        for (Z q=0;q<k;++q) if (rng()&1U) accept.push_back(q);\n        std::vector<Z>\
    \ edges(n*k);\n        for (auto& e:edges) e=rng()%(k+1);\n        auto step=[&](Z\
    \ q,Z i)->std::optional<Z> {\n            const auto r=edges[i*k+q];\n       \
    \     if (r==k) return std::nullopt;\n            return r;\n        };\n    \
    \    std::optional<I> best;\n        for (unsigned mask=0;mask<(1U<<n);++mask)\
    \ {\n            Z q=start;\n            I score=0;\n            for (Z i=0;i<n\
    \ && q<k;++i) if ((mask>>i)&1U) {\n                score+=w[i]; q=edges[i*k+q];\n\
    \            }\n            if (std::find(accept.begin(),accept.end(),q)!=accept.end())\n\
    \                if (!best || score>*best) best=score;\n        }\n        const\
    \ auto result=maximum_weight_regular_subsequence(w,k,start,accept,step);\n   \
    \     const auto score=maximum_weight_regular_subsequence(w,k,start,accept,step,false);\n\
    \        assert(bool(result)==bool(best) && bool(score)==bool(best));\n      \
    \  if (!best) continue;\n        assert(result->weight==*best && score->weight==*best\
    \ && score->positions.empty());\n        Z q=start;\n        I total=0;\n    \
    \    assert(std::is_sorted(result->positions.begin(),result->positions.end()));\n\
    \        assert(std::adjacent_find(result->positions.begin(),result->positions.end())==result->positions.end());\n\
    \        for (auto i:result->positions) {\n            assert(i<w.size() && step(q,i));\n\
    \            total+=w[i];\n            q=*step(q,i);\n        }\n        assert(total==*best\
    \ && q==result->final_state);\n        assert(std::find(accept.begin(),accept.end(),q)!=accept.end());\n\
    \    }\n    constexpr I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \    const I extreme[]={lo,hi};\n    const Z end[]={2};\n    const auto chain=[](Z\
    \ q,Z i)->std::optional<Z>{return q==i?std::optional<Z>(q+1):std::nullopt;};\n\
    \    const auto result=maximum_weight_regular_subsequence(extreme,3,0,end,chain);\n\
    \    assert(result && result->weight==-1 && result->positions.size()==2);\n  \
    \  const I overflow[]={hi,1};\n    try { maximum_weight_regular_subsequence(overflow,3,0,end,chain);\
    \ assert(false); }\n    catch (const std::overflow_error&) {}\n    const std::vector<I>\
    \ large(300001,2);\n    const Z one[]={0};\n    const auto run=maximum_weight_regular_subsequence(large,2,0,one,[](Z\
    \ q,Z){return q^1;},false);\n    assert(run && run->weight==600000 && run->positions.empty());\n\
    }\n"
  code: "#include \"../daily/string/WeightedRegularSubsequence.hpp\"\n#include <array>\n\
    #include <cassert>\n#include <numeric>\n#include <random>\n#include <string_view>\n\
    using namespace eez::daily;\nusing I=std::int64_t;\nusing Z=std::size_t;\n\nvoid\
    \ avoid_hard(std::string_view text,std::span<const I> w,I want) {\n    const std::array<Z,4>\
    \ accept={0,1,2,3};\n    auto step=[&](Z q,Z i)->std::optional<Z> {\n        if\
    \ (text[i]!=\"hard\"[q]) return q;\n        if (q<3) return q+1;\n        return\
    \ std::nullopt;\n    };\n    auto r=maximum_weight_regular_subsequence(w,4,0,accept,step);\n\
    \    assert(r && std::accumulate(w.begin(),w.end(),I(0))-r->weight==want);\n \
    \   Z matched=0;\n    for (auto i:r->positions) if (text[i]==\"hard\"[matched])\
    \ ++matched;\n    assert(matched<4);\n}\nint main() {\n    const I w1[]={3,2,9,11,7,1},w2[]={3,2,6,9,4,8,7,1},w3[]={1,2,3,4,5,6};\n\
    \    avoid_hard(\"hhardh\",w1,5); avoid_hard(\"hhzarwde\",w2,4); avoid_hard(\"\
    hhaarr\",w3,0);\n    std::mt19937 rng(15027);\n    for (int t=0;t<6000;++t) {\n\
    \        const Z n=rng()%13,k=1+rng()%7,start=rng()%k;\n        std::vector<I>\
    \ w(n);\n        for (auto& v:w) v=int(rng()%33)-16;\n        std::vector<Z> accept;\n\
    \        for (Z q=0;q<k;++q) if (rng()&1U) accept.push_back(q);\n        std::vector<Z>\
    \ edges(n*k);\n        for (auto& e:edges) e=rng()%(k+1);\n        auto step=[&](Z\
    \ q,Z i)->std::optional<Z> {\n            const auto r=edges[i*k+q];\n       \
    \     if (r==k) return std::nullopt;\n            return r;\n        };\n    \
    \    std::optional<I> best;\n        for (unsigned mask=0;mask<(1U<<n);++mask)\
    \ {\n            Z q=start;\n            I score=0;\n            for (Z i=0;i<n\
    \ && q<k;++i) if ((mask>>i)&1U) {\n                score+=w[i]; q=edges[i*k+q];\n\
    \            }\n            if (std::find(accept.begin(),accept.end(),q)!=accept.end())\n\
    \                if (!best || score>*best) best=score;\n        }\n        const\
    \ auto result=maximum_weight_regular_subsequence(w,k,start,accept,step);\n   \
    \     const auto score=maximum_weight_regular_subsequence(w,k,start,accept,step,false);\n\
    \        assert(bool(result)==bool(best) && bool(score)==bool(best));\n      \
    \  if (!best) continue;\n        assert(result->weight==*best && score->weight==*best\
    \ && score->positions.empty());\n        Z q=start;\n        I total=0;\n    \
    \    assert(std::is_sorted(result->positions.begin(),result->positions.end()));\n\
    \        assert(std::adjacent_find(result->positions.begin(),result->positions.end())==result->positions.end());\n\
    \        for (auto i:result->positions) {\n            assert(i<w.size() && step(q,i));\n\
    \            total+=w[i];\n            q=*step(q,i);\n        }\n        assert(total==*best\
    \ && q==result->final_state);\n        assert(std::find(accept.begin(),accept.end(),q)!=accept.end());\n\
    \    }\n    constexpr I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \    const I extreme[]={lo,hi};\n    const Z end[]={2};\n    const auto chain=[](Z\
    \ q,Z i)->std::optional<Z>{return q==i?std::optional<Z>(q+1):std::nullopt;};\n\
    \    const auto result=maximum_weight_regular_subsequence(extreme,3,0,end,chain);\n\
    \    assert(result && result->weight==-1 && result->positions.size()==2);\n  \
    \  const I overflow[]={hi,1};\n    try { maximum_weight_regular_subsequence(overflow,3,0,end,chain);\
    \ assert(false); }\n    catch (const std::overflow_error&) {}\n    const std::vector<I>\
    \ large(300001,2);\n    const Z one[]={0};\n    const auto run=maximum_weight_regular_subsequence(large,2,0,one,[](Z\
    \ q,Z){return q^1;},false);\n    assert(run && run->weight==600000 && run->positions.empty());\n\
    }\n"
  dependsOn:
  - daily/string/WeightedRegularSubsequence.hpp
  isVerificationFile: false
  path: tests/daily_weighted_regular_subsequence.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_weighted_regular_subsequence.cpp
layout: document
redirect_from:
- /library/tests/daily_weighted_regular_subsequence.cpp
- /library/tests/daily_weighted_regular_subsequence.cpp.html
title: tests/daily_weighted_regular_subsequence.cpp
---
