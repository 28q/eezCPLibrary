---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_marginal.cpp
    title: benchmarks/bounded_monotone_marginal.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_min_plus.cpp
    title: benchmarks/bounded_monotone_min_plus.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_one_width.cpp
    title: benchmarks/bounded_monotone_one_width.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_paper.cpp
    title: benchmarks/bounded_monotone_paper.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_periods.cpp
    title: benchmarks/bounded_monotone_periods.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_sparse_curvature.cpp
    title: benchmarks/bounded_monotone_sparse_curvature.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_structures.cpp
    title: benchmarks/bounded_monotone_structures.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_value_dual.cpp
    title: benchmarks/bounded_monotone_value_dual.cpp
  - icon: ':warning:'
    path: fast/convolution/BoundedMonotoneMinPlus.hpp
    title: "\u6709\u754C\u5358\u8ABF min-plus \u7573\u307F\u8FBC\u307F"
  - icon: ':warning:'
    path: tests/bounded_monotone_affine_periods.cpp
    title: tests/bounded_monotone_affine_periods.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_affine_pieces.cpp
    title: tests/bounded_monotone_affine_pieces.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_low_runs.cpp
    title: tests/bounded_monotone_low_runs.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_marginal.cpp
    title: tests/bounded_monotone_marginal.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_min_plus.cpp
    title: tests/bounded_monotone_min_plus.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_packed_search.cpp
    title: tests/bounded_monotone_packed_search.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_paper.cpp
    title: tests/bounded_monotone_paper.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_parity.cpp
    title: tests/bounded_monotone_parity.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_sparse_curvature.cpp
    title: tests/bounded_monotone_sparse_curvature.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_value_dual.cpp
    title: tests/bounded_monotone_value_dual.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneLowBand.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneLowBand.hpp
  bundledCode: "#line 2 \"fast/convolution/detail/BoundedMonotoneLowBand.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneLowBand.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast::bounded_monotone_min_plus_detail\
    \ {\n\ntemplate<class T>\nstruct TiledBand {\n    static constexpr int log_width\
    \ = 11;\n    static constexpr int width = 1 << log_width;\n    std::vector<T>\
    \ best;\n    std::vector<int> cap;\n\n    bool has(int k) const {\n        const\
    \ int threshold = cap[k >> log_width];\n        return threshold >= 0 && best[k]\
    \ <= T(threshold);\n    }\n};\n\n// The score cutoff is chosen separately for\
    \ each output tile. A candidate\n// belonging to a tile arrives from one of two\
    \ adjacent input-block sums.\n// Counting the full block rectangle for both possible\
    \ tiles deliberately\n// overestimates work. Enumerating every pair below its\
    \ actual tile's cutoff\n// makes each returned finite score exact. Other rows\
    \ need a separate solve.\ntemplate<class T>\nTiledBand<T> tiled_band(const std::vector<T>&\
    \ a, const std::vector<T>& rb, bool zeros) {\n    using R=TiledBand<T>;\n    if\
    \ (zeros || std::min(a.size(),rb.size())<64 || a.size()+rb.size()<16384)\n   \
    \     return {};\n    const T ma=*std::max_element(a.begin(),a.end()), mb=*std::max_element(rb.begin(),rb.end());\n\
    \    if (ma>384 || mb>384 || ma+mb>512) return {};\n    // Flat noise is already\
    \ wide in a short window. A wandering trend\n    // usually has a much smaller\
    \ short-window span: let the old tree handle it.\n    const auto flat = [](const\
    \ std::vector<T>& x, T range) {\n        constexpr int samples = 16;\n       \
    \ const std::size_t width = std::min<std::size_t>(512, x.size());\n        std::array<T,\
    \ samples> spans{};\n        for (int i = 0; i < samples; ++i) {\n           \
    \ const auto l = std::size_t(std::uint64_t(i) * (x.size()-width) / (samples-1));\n\
    \            const auto [lo, hi] = std::minmax_element(x.begin()+l, x.begin()+l+width);\n\
    \            spans[i] = *hi - *lo;\n        }\n        auto mid = spans.begin()\
    \ + samples/2;\n        std::nth_element(spans.begin(), mid, spans.end());\n \
    \       return 4 * (*mid) >= range;\n    };\n    if (!flat(a, ma) || !flat(rb,\
    \ mb)) return {};\n    const int width=R::width, lev=int(ma+mb)+1;\n    const\
    \ int n=int(a.size()),m=int(rb.size()),len=n+(m-1);\n    using Entry=std::pair<unsigned,std::vector<int>>;\n\
    \    using Block=std::vector<Entry>;\n    const auto partition=[&](const std::vector<T>&\
    \ x,int xmax,bool rev){\n        std::vector<Block> blocks((x.size()+width-1)>>R::log_width);\n\
    \        std::vector<std::vector<int>> vals(xmax+1);\n        for(int l=0;l<int(x.size());)\
    \ {\n            const int r=l+std::min(width,int(x.size())-l);\n            for(int\
    \ i=l;i<r;++i) {\n                const auto v=x[rev?int(x.size())-1-i:i];\n \
    \               vals[std::size_t(v)].push_back(i);\n            }\n          \
    \  auto& b=blocks[l>>R::log_width];\n            for(unsigned v=0;v<vals.size();++v)\
    \ if(!vals[v].empty()) {\n                b.emplace_back(v,std::move(vals[v]));\n\
    \                vals[v].clear();\n            }\n            l=r;\n        }\n\
    \        return blocks;\n    };\n    const auto x=partition(a,int(ma),false),\
    \ y=partition(rb,int(mb),true);\n    std::uint64_t X=0,Y=0;\n    for(const auto&\
    \ b:x)X+=b.size();\n    for(const auto& b:y)Y+=b.size();\n    if(X*Y>std::min<std::uint64_t>(18'000'000,48*std::uint64_t(len)))\
    \ return {};\n    const int out_tiles=((len-1)>>R::log_width)+1;\n    std::vector<std::uint64_t>\
    \ counts(std::size_t(out_tiles+1)*lev);\n    for(int i=0;i<int(x.size());++i)for(int\
    \ j=0;j<int(y.size());++j){\n        auto* c=counts.data()+std::size_t(i+j)*lev;\n\
    \        for(const auto& [u,xs]:x[i])for(const auto& [v,ys]:y[j]){\n         \
    \   const auto w=std::uint64_t(xs.size())*ys.size();\n            c[u+v]+=w;c[lev+u+v]+=w;\n\
    \        }\n    }\n    std::vector<int> cap(out_tiles+1,-1);\n    constexpr unsigned\
    \ pairs_per_output=56;\n    std::uint64_t work=0;\n    for(int i=0;i<out_tiles;++i){\n\
    \        std::uint64_t sofar=0;\n        const auto* c=counts.data()+std::size_t(i)*lev;\n\
    \        const auto budget=unsigned(std::min(width,len-i*width))*pairs_per_output;\n\
    \        for(int v=0;v<lev && sofar+c[v]<=budget;++v){\n            sofar+=c[v];\n\
    \            cap[i]=v;\n        }\n        work+=sofar;\n    }\n    if(work<std::uint64_t(len)/4)return\
    \ {};\n    std::vector<T> best(len,~T(0));\n    for(int i=0;i<int(x.size());++i)for(int\
    \ j=0;j<int(y.size());++j){\n        const int ca=cap[i+j],cb=cap[i+j+1],c=std::max(ca,cb);\n\
    \        if(c<0)continue;\n        for(const auto& [u,xs]:x[i]) {\n          \
    \  if(int(u)>c)break;\n            for(const auto& [v,ys]:y[j]){\n           \
    \     const int score=int(u+v);\n                if(score>c)break;\n         \
    \       if(score<=ca && score<=cb) {\n                    for(const int xi:xs)for(const\
    \ int yi:ys) {\n                        const int k=xi+yi;best[k]=std::min(best[k],T(score));\n\
    \                    }\n                } else {\n                    for(const\
    \ int xi:xs)for(const int yi:ys) {\n                        const int k=xi+yi;if(score<=cap[k>>R::log_width])best[k]=std::min(best[k],T(score));\n\
    \                    }\n                }\n            }\n        }\n    }\n \
    \   return {std::move(best), std::move(cap)};\n}\n\n} // namespace eez::fast::bounded_monotone_min_plus_detail\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneLowBand.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneLowBand.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast::bounded_monotone_min_plus_detail\
    \ {\n\ntemplate<class T>\nstruct TiledBand {\n    static constexpr int log_width\
    \ = 11;\n    static constexpr int width = 1 << log_width;\n    std::vector<T>\
    \ best;\n    std::vector<int> cap;\n\n    bool has(int k) const {\n        const\
    \ int threshold = cap[k >> log_width];\n        return threshold >= 0 && best[k]\
    \ <= T(threshold);\n    }\n};\n\n// The score cutoff is chosen separately for\
    \ each output tile. A candidate\n// belonging to a tile arrives from one of two\
    \ adjacent input-block sums.\n// Counting the full block rectangle for both possible\
    \ tiles deliberately\n// overestimates work. Enumerating every pair below its\
    \ actual tile's cutoff\n// makes each returned finite score exact. Other rows\
    \ need a separate solve.\ntemplate<class T>\nTiledBand<T> tiled_band(const std::vector<T>&\
    \ a, const std::vector<T>& rb, bool zeros) {\n    using R=TiledBand<T>;\n    if\
    \ (zeros || std::min(a.size(),rb.size())<64 || a.size()+rb.size()<16384)\n   \
    \     return {};\n    const T ma=*std::max_element(a.begin(),a.end()), mb=*std::max_element(rb.begin(),rb.end());\n\
    \    if (ma>384 || mb>384 || ma+mb>512) return {};\n    // Flat noise is already\
    \ wide in a short window. A wandering trend\n    // usually has a much smaller\
    \ short-window span: let the old tree handle it.\n    const auto flat = [](const\
    \ std::vector<T>& x, T range) {\n        constexpr int samples = 16;\n       \
    \ const std::size_t width = std::min<std::size_t>(512, x.size());\n        std::array<T,\
    \ samples> spans{};\n        for (int i = 0; i < samples; ++i) {\n           \
    \ const auto l = std::size_t(std::uint64_t(i) * (x.size()-width) / (samples-1));\n\
    \            const auto [lo, hi] = std::minmax_element(x.begin()+l, x.begin()+l+width);\n\
    \            spans[i] = *hi - *lo;\n        }\n        auto mid = spans.begin()\
    \ + samples/2;\n        std::nth_element(spans.begin(), mid, spans.end());\n \
    \       return 4 * (*mid) >= range;\n    };\n    if (!flat(a, ma) || !flat(rb,\
    \ mb)) return {};\n    const int width=R::width, lev=int(ma+mb)+1;\n    const\
    \ int n=int(a.size()),m=int(rb.size()),len=n+(m-1);\n    using Entry=std::pair<unsigned,std::vector<int>>;\n\
    \    using Block=std::vector<Entry>;\n    const auto partition=[&](const std::vector<T>&\
    \ x,int xmax,bool rev){\n        std::vector<Block> blocks((x.size()+width-1)>>R::log_width);\n\
    \        std::vector<std::vector<int>> vals(xmax+1);\n        for(int l=0;l<int(x.size());)\
    \ {\n            const int r=l+std::min(width,int(x.size())-l);\n            for(int\
    \ i=l;i<r;++i) {\n                const auto v=x[rev?int(x.size())-1-i:i];\n \
    \               vals[std::size_t(v)].push_back(i);\n            }\n          \
    \  auto& b=blocks[l>>R::log_width];\n            for(unsigned v=0;v<vals.size();++v)\
    \ if(!vals[v].empty()) {\n                b.emplace_back(v,std::move(vals[v]));\n\
    \                vals[v].clear();\n            }\n            l=r;\n        }\n\
    \        return blocks;\n    };\n    const auto x=partition(a,int(ma),false),\
    \ y=partition(rb,int(mb),true);\n    std::uint64_t X=0,Y=0;\n    for(const auto&\
    \ b:x)X+=b.size();\n    for(const auto& b:y)Y+=b.size();\n    if(X*Y>std::min<std::uint64_t>(18'000'000,48*std::uint64_t(len)))\
    \ return {};\n    const int out_tiles=((len-1)>>R::log_width)+1;\n    std::vector<std::uint64_t>\
    \ counts(std::size_t(out_tiles+1)*lev);\n    for(int i=0;i<int(x.size());++i)for(int\
    \ j=0;j<int(y.size());++j){\n        auto* c=counts.data()+std::size_t(i+j)*lev;\n\
    \        for(const auto& [u,xs]:x[i])for(const auto& [v,ys]:y[j]){\n         \
    \   const auto w=std::uint64_t(xs.size())*ys.size();\n            c[u+v]+=w;c[lev+u+v]+=w;\n\
    \        }\n    }\n    std::vector<int> cap(out_tiles+1,-1);\n    constexpr unsigned\
    \ pairs_per_output=56;\n    std::uint64_t work=0;\n    for(int i=0;i<out_tiles;++i){\n\
    \        std::uint64_t sofar=0;\n        const auto* c=counts.data()+std::size_t(i)*lev;\n\
    \        const auto budget=unsigned(std::min(width,len-i*width))*pairs_per_output;\n\
    \        for(int v=0;v<lev && sofar+c[v]<=budget;++v){\n            sofar+=c[v];\n\
    \            cap[i]=v;\n        }\n        work+=sofar;\n    }\n    if(work<std::uint64_t(len)/4)return\
    \ {};\n    std::vector<T> best(len,~T(0));\n    for(int i=0;i<int(x.size());++i)for(int\
    \ j=0;j<int(y.size());++j){\n        const int ca=cap[i+j],cb=cap[i+j+1],c=std::max(ca,cb);\n\
    \        if(c<0)continue;\n        for(const auto& [u,xs]:x[i]) {\n          \
    \  if(int(u)>c)break;\n            for(const auto& [v,ys]:y[j]){\n           \
    \     const int score=int(u+v);\n                if(score>c)break;\n         \
    \       if(score<=ca && score<=cb) {\n                    for(const int xi:xs)for(const\
    \ int yi:ys) {\n                        const int k=xi+yi;best[k]=std::min(best[k],T(score));\n\
    \                    }\n                } else {\n                    for(const\
    \ int xi:xs)for(const int yi:ys) {\n                        const int k=xi+yi;if(score<=cap[k>>R::log_width])best[k]=std::min(best[k],T(score));\n\
    \                    }\n                }\n            }\n        }\n    }\n \
    \   return {std::move(best), std::move(cap)};\n}\n\n} // namespace eez::fast::bounded_monotone_min_plus_detail\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/convolution/detail/BoundedMonotoneLowBand.hpp
  requiredBy:
  - tests/bounded_monotone_packed_search.cpp
  - tests/bounded_monotone_low_runs.cpp
  - tests/bounded_monotone_min_plus.cpp
  - tests/bounded_monotone_affine_pieces.cpp
  - tests/bounded_monotone_sparse_curvature.cpp
  - tests/bounded_monotone_value_dual.cpp
  - tests/bounded_monotone_paper.cpp
  - tests/bounded_monotone_parity.cpp
  - tests/bounded_monotone_marginal.cpp
  - tests/bounded_monotone_affine_periods.cpp
  - fast/convolution/BoundedMonotoneMinPlus.hpp
  - benchmarks/bounded_monotone_periods.cpp
  - benchmarks/bounded_monotone_min_plus.cpp
  - benchmarks/bounded_monotone_structures.cpp
  - benchmarks/bounded_monotone_sparse_curvature.cpp
  - benchmarks/bounded_monotone_value_dual.cpp
  - benchmarks/bounded_monotone_paper.cpp
  - benchmarks/bounded_monotone_one_width.cpp
  - benchmarks/bounded_monotone_marginal.cpp
  timestamp: '2026-12-23 02:30:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/convolution/detail/BoundedMonotoneLowBand.hpp
layout: document
redirect_from:
- /library/fast/convolution/detail/BoundedMonotoneLowBand.hpp
- /library/fast/convolution/detail/BoundedMonotoneLowBand.hpp.html
title: fast/convolution/detail/BoundedMonotoneLowBand.hpp
---
