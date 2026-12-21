---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/QuadraticWordWrap.hpp
    title: "\u884C\u306E\u4F59\u308A\u5E45\u306E\u4E8C\u4E57\u548C\u3092\u6700\u5C0F\
      \u306B\u3059\u308B\u6539\u884C"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/QuadraticWordWrap.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/QuadraticWordWrap.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct QuadraticWordWrap {\n    std::uint64_t cost;\n\
    \    std::vector<std::size_t> boundaries;\n};\n\n// Word widths, fixed inter-word\
    \ gap, and line capacity are measured in the same units.\ninline std::optional<QuadraticWordWrap>\n\
    quadratic_word_wrap(std::span<const std::uint32_t> words,std::uint32_t width,\n\
    \                    std::uint32_t gap=1,bool last_line_free=true) {\n    using\
    \ I=std::size_t;\n    using U=std::uint64_t;\n    constexpr I limit=2000000;\n\
    \    if (width>limit || gap>limit) throw std::invalid_argument(\"quadratic wrap\
    \ width or gap exceeds 2000000\");\n    const I n=words.size();\n    if (n>limit)\
    \ throw std::length_error(\"quadratic wrap needs at most 2000000 words\");\n \
    \   if (!n) return QuadraticWordWrap{0,{0}};\n    std::vector<U> x(n+1),dp(n+1);\n\
    \    std::vector<I> parent(n+1);\n    for (I i=0;i<n;++i) {\n        if (words[i]>width)\
    \ return std::nullopt;\n        x[i+1]=x[i]+words[i]+gap;\n    }\n    const U\
    \ capacity=U(width)+gap;\n    const I none=n+1;\n    std::vector<I> tree(4*(n+1),none);\n\
    \    const auto value=[&](I i,I j) {\n        const U unused=x[i]+capacity-x[j];\
    \ // only called over the feasible interval of line i\n        return std::pair{dp[i]+unused*unused,i};\n\
    \    };\n    const auto better=[&](I a,I b,I j) { return a!=none && (b==none ||\
    \ value(a,j)<value(b,j)); };\n\n    // Inside a covered segment, all candidates\
    \ have the same x^2 term.\n    const auto add_line=[&](auto&& self,I v,I l,I r,I\
    \ src)->void {\n        if (tree[v]==none) {tree[v]=src;return;}\n        const\
    \ I m=(l+r)/2;\n        const bool left=better(src,tree[v],l),mid=better(src,tree[v],m);\n\
    \        if (mid) std::swap(src,tree[v]);\n        if (r-l<=1) return;\n     \
    \   if (left!=mid) self(self,2*v,l,m,src);\n        else self(self,2*v+1,m,r,src);\n\
    \    };\n    const auto add_range=[&](auto&& self,I v,I l,I r,I a,I b,I src)->void\
    \ {\n        if (b<=l || r<=a) return;\n        if (a<=l && r<=b) {add_line(add_line,v,l,r,src);return;}\n\
    \        const I m=(l+r)/2;\n        self(self,2*v,l,m,a,b,src);\n        self(self,2*v+1,m,r,a,b,src);\n\
    \    };\n    const auto insert=[&](I i) {\n        const I end=static_cast<I>(std::upper_bound(x.begin(),x.end(),x[i]+capacity)-x.begin());\n\
    \        add_range(add_range,1,0,n+1,i+1,end,i);\n    };\n    insert(0);\n   \
    \ for (I j=1;j<=n;++j) {\n        I v=1,l=0,r=n+1,best=none;\n        while (true)\
    \ {\n            if (better(tree[v],best,j)) best=tree[v];\n            if (r-l==1)\
    \ break;\n            const I m=(l+r)/2;\n            if (j<m) {v*=2;r=m;}\n \
    \           else {v=2*v+1;l=m;}\n        }\n        const auto [z,i]=value(best,j);\n\
    \        dp[j]=z;\n        parent[j]=i;\n        if (j<n) insert(j);\n    }\n\n\
    \    if (last_line_free) {\n        auto best=std::pair{dp[n-1],n-1};\n      \
    \  for (I i=0;i<n;++i)\n            if (x[i]+capacity>=x[n]) best=std::min(best,std::pair{dp[i],i});\n\
    \        dp[n]=best.first;\n        parent[n]=best.second;\n    }\n    QuadraticWordWrap\
    \ out{dp[n],{n}};\n    for (I j=n;j;j=parent[j]) out.boundaries.push_back(parent[j]);\n\
    \    std::reverse(out.boundaries.begin(),out.boundaries.end());\n    return out;\n\
    }\n\n} // namespace eez::daily\n#line 2 \"tests/daily_quadratic_word_wrap.cpp\"\
    \n#include <cassert>\n#include <random>\n\nusing namespace eez::daily;\nusing\
    \ Id=std::size_t;\nusing U=std::uint64_t;\nusing V=std::uint32_t;\nusing Words=std::vector<V>;\n\
    \nstatic std::optional<U> direct(const Words& w,V width,V gap,bool last) {\n \
    \   std::vector<std::optional<U>> dp(w.size()+1);\n    dp[0]=0;\n    for (Id i=0;i<w.size();++i)\
    \ if (dp[i]) {\n        U used=0;\n        for (Id j=i;j<w.size();++j) {\n   \
    \         used+=w[j]+(i!=j ? gap : 0);\n            if (used>width) break;\n \
    \           const U slack=width-used;\n            const U cost=*dp[i]+(last &&\
    \ j+1==w.size() ? 0 : slack*slack);\n            if (!dp[j+1] || *dp[j+1]>cost)\
    \ dp[j+1]=cost;\n        }\n    }\n    return dp.back();\n}\n\nstatic void verify(const\
    \ Words& w,V width,V gap,bool last) {\n    const auto got=quadratic_word_wrap(w,width,gap,last);\n\
    \    assert(got.has_value()==direct(w,width,gap,last).has_value());\n    if (!got)\
    \ return;\n    assert(got->cost==direct(w,width,gap,last));\n    const auto& b=got->boundaries;\n\
    \    assert(!b.empty() && b.front()==0 && b.back()==w.size());\n    U actual=0;\n\
    \    for (Id i=1;i<b.size();++i) {\n        assert(b[i-1]<b[i] && b[i]<=w.size());\n\
    \        U used=U(gap)*(b[i]-b[i-1]-1);\n        for (Id j=b[i-1];j<b[i];++j)\
    \ used+=w[j];\n        assert(used<=width);\n        if (!last || i+1<b.size())\
    \ actual+=(width-used)*(width-used);\n    }\n    assert(actual==got->cost);\n\
    }\n\nint main() {\n    verify({},0,0,false);\n    verify({3,2,3},6,1,true);\n\
    \    verify({0,0,0,0},0,1,true);\n    verify({1},0,0,false);\n    for (unsigned\
    \ mask=0;mask<(1U<<12);++mask) {\n        Words w;\n        for (int i=0;i<6;++i)\
    \ w.push_back((mask>>(2*i))&3);\n        for (V width:{0,1,4,7})\n           \
    \ for (V gap:{0,1,2}) {verify(w,width,gap,true);verify(w,width,gap,false);}\n\
    \    }\n    std::mt19937 rng(71277);\n    for (int t=0;t<13300;++t) {\n      \
    \  const V scale=t%8 ? 1 : 40000;\n        const V width=(rng()%51)*scale, gap=(rng()%6)*scale;\n\
    \        Words w(rng()%100);\n        for (auto& x:w) x=(rng()%(1+std::min<V>(width/scale,t%5==0\
    \ ? 2 : 50)))*scale;\n        if (t%9==0 && !w.empty()) w[rng()%w.size()]=width+1;\n\
    \        verify(w,width,gap,t%2);\n    }\n    bool threw=false;\n    try { (void)quadratic_word_wrap({},2000001);\
    \ }\n    catch (const std::invalid_argument&) {threw=true;}\n    assert(threw);\n\
    \    const Words large(100000,1500000);\n    const auto t=quadratic_word_wrap(large,2000000,2000000,false);\n\
    \    assert(t && t->cost==250000000000ULL*large.size() && t->boundaries.size()==large.size()+1);\n\
    }\n"
  code: "#include \"../daily/string/QuadraticWordWrap.hpp\"\n#include <cassert>\n\
    #include <random>\n\nusing namespace eez::daily;\nusing Id=std::size_t;\nusing\
    \ U=std::uint64_t;\nusing V=std::uint32_t;\nusing Words=std::vector<V>;\n\nstatic\
    \ std::optional<U> direct(const Words& w,V width,V gap,bool last) {\n    std::vector<std::optional<U>>\
    \ dp(w.size()+1);\n    dp[0]=0;\n    for (Id i=0;i<w.size();++i) if (dp[i]) {\n\
    \        U used=0;\n        for (Id j=i;j<w.size();++j) {\n            used+=w[j]+(i!=j\
    \ ? gap : 0);\n            if (used>width) break;\n            const U slack=width-used;\n\
    \            const U cost=*dp[i]+(last && j+1==w.size() ? 0 : slack*slack);\n\
    \            if (!dp[j+1] || *dp[j+1]>cost) dp[j+1]=cost;\n        }\n    }\n\
    \    return dp.back();\n}\n\nstatic void verify(const Words& w,V width,V gap,bool\
    \ last) {\n    const auto got=quadratic_word_wrap(w,width,gap,last);\n    assert(got.has_value()==direct(w,width,gap,last).has_value());\n\
    \    if (!got) return;\n    assert(got->cost==direct(w,width,gap,last));\n   \
    \ const auto& b=got->boundaries;\n    assert(!b.empty() && b.front()==0 && b.back()==w.size());\n\
    \    U actual=0;\n    for (Id i=1;i<b.size();++i) {\n        assert(b[i-1]<b[i]\
    \ && b[i]<=w.size());\n        U used=U(gap)*(b[i]-b[i-1]-1);\n        for (Id\
    \ j=b[i-1];j<b[i];++j) used+=w[j];\n        assert(used<=width);\n        if (!last\
    \ || i+1<b.size()) actual+=(width-used)*(width-used);\n    }\n    assert(actual==got->cost);\n\
    }\n\nint main() {\n    verify({},0,0,false);\n    verify({3,2,3},6,1,true);\n\
    \    verify({0,0,0,0},0,1,true);\n    verify({1},0,0,false);\n    for (unsigned\
    \ mask=0;mask<(1U<<12);++mask) {\n        Words w;\n        for (int i=0;i<6;++i)\
    \ w.push_back((mask>>(2*i))&3);\n        for (V width:{0,1,4,7})\n           \
    \ for (V gap:{0,1,2}) {verify(w,width,gap,true);verify(w,width,gap,false);}\n\
    \    }\n    std::mt19937 rng(71277);\n    for (int t=0;t<13300;++t) {\n      \
    \  const V scale=t%8 ? 1 : 40000;\n        const V width=(rng()%51)*scale, gap=(rng()%6)*scale;\n\
    \        Words w(rng()%100);\n        for (auto& x:w) x=(rng()%(1+std::min<V>(width/scale,t%5==0\
    \ ? 2 : 50)))*scale;\n        if (t%9==0 && !w.empty()) w[rng()%w.size()]=width+1;\n\
    \        verify(w,width,gap,t%2);\n    }\n    bool threw=false;\n    try { (void)quadratic_word_wrap({},2000001);\
    \ }\n    catch (const std::invalid_argument&) {threw=true;}\n    assert(threw);\n\
    \    const Words large(100000,1500000);\n    const auto t=quadratic_word_wrap(large,2000000,2000000,false);\n\
    \    assert(t && t->cost==250000000000ULL*large.size() && t->boundaries.size()==large.size()+1);\n\
    }\n"
  dependsOn:
  - daily/string/QuadraticWordWrap.hpp
  isVerificationFile: false
  path: tests/daily_quadratic_word_wrap.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_quadratic_word_wrap.cpp
layout: document
redirect_from:
- /library/tests/daily_quadratic_word_wrap.cpp
- /library/tests/daily_quadratic_word_wrap.cpp.html
title: tests/daily_quadratic_word_wrap.cpp
---
