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
    - https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneMarginal.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneMarginal.hpp
  bundledCode: "#line 2 \"fast/convolution/detail/BoundedMonotoneMarginal.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneMarginal.hpp.html\n\
    \n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <span>\n#include <vector>\n\nnamespace eez::fast::bounded_monotone_min_plus_detail::marginal_band\
    \ {\n\nusing I=__int128_t;\nusing U=std::uint64_t;\nusing Span=std::span<const\
    \ std::int64_t>;\n\nstruct Work {\n    U rows=0,columns=0,cells=0;\n    bool reversed=false;\n\
    \    int stride=1;\n};\n\n// Input is a nondecreasing signed sequence. The true\
    \ difference is in\n// [0,2^64-1], including the pair {INT64_MIN,INT64_MAX}.\n\
    inline U delta(Span a,int i,int stride){\n    return U(a[i+stride])-U(a[i]);\n\
    }\n\nstruct Extremes { U low,high; };\ninline Extremes sampled(Span a,int stride){\n\
    \    constexpr int size=24;\n    const int d=int(a.size())-stride, count=std::min(d,size);\n\
    \    std::array<U,size> values{};\n    for(int k=0;k<count;++k){\n        const\
    \ U center=U(2*k+1)*unsigned(d)/unsigned(2*count);\n        // A small stagger\
    \ prevents short alternating phases from always\n        // projecting to the\
    \ same sampled residue. Dispatch hint only.\n        const int i=int(std::min(U(d-1),center+unsigned(stride==1?0:k%5)));\n\
    \        values[k]=delta(a,i,stride);\n    }\n    std::sort(values.begin(),values.begin()+count);\n\
    \    const int inset=count>=12?1:0;\n    return {values[inset],values[count-1-inset]};\n\
    }\n\n// Given a candidate threshold, all possible decreases when i increases\n\
    // on a diagonal must land on a marked row or column. Sampled thresholds\n// have\
    \ no role in this certificate; every step is verified here.\ninline std::vector<I>\
    \ oriented_hop(Span a,Span b,U split,int stride,U cap,Work* work=nullptr){\n \
    \   if(stride<1||a.size()<unsigned(stride)||b.size()<unsigned(stride))return {};\n\
    \    const int n=int(a.size()),m=int(b.size()),length=n+(m-1);\n    std::vector<int>\
    \ rows,columns;\n    U visited=U(stride-1)*(U(n)+m);\n    if(visited>cap)return\
    \ {};\n    // The first admissible point of each stride residue is in the first\n\
    \    // stride rows or last stride columns. The endpoint loop supplies row\n \
    \   // zero and the last column; ordinary relaxations supply the rest.\n    for(int\
    \ i=1;i<stride;++i)rows.push_back(i);\n    for(int j=m-stride;j<m-1;++j)columns.push_back(j);\n\
    \    for(int i=0;i<n-stride;++i)if(delta(a,i,stride)<split){\n        if(U(m)>cap-visited)return\
    \ {};\n        visited+=m;rows.push_back(i+stride);\n    }\n    for(int j=0;j<m-stride;++j)if(delta(b,j,stride)>split){\n\
    \        if(U(n)>cap-visited)return {};\n        visited+=n;columns.push_back(j);\n\
    \    }\n    if(work){\n        work->rows=rows.size()-unsigned(stride-1);\n  \
    \      work->columns=columns.size()-unsigned(stride-1);\n        work->cells=visited;work->stride=stride;\n\
    \    }\n    std::vector<I> result(length);\n    if(rows.empty()&&columns.empty()){\n\
    \        std::transform(b.begin(),b.end(),result.begin(),[&](auto y){return I(a.front())+y;});\n\
    \        std::transform(a.begin()+1,a.end(),result.begin()+m,[&](auto x){return\
    \ I(x)+b.back();});\n        return result;\n    }\n    const I wa=I(a.back())-a.front(),wb=I(b.back())-b.front();\n\
    \    if(wa+wb<=std::numeric_limits<std::uint32_t>::max()){\n        using Z=std::uint32_t;\n\
    \        std::vector<Z> x(n),y(m),z(length);\n        for(int i=0;i<n;++i)x[i]=Z(I(a[i])-a.front());\n\
    \        for(int j=0;j<m;++j)y[j]=Z(I(b[j])-b.front());\n        std::copy(y.begin(),y.end(),z.begin());\n\
    \        for(int i=1;i<n;++i)z[(m-1)+i]=x[i]+y.back();\n        for(int i:rows){\n\
    \            Z* const dst=z.data()+i;\n            const Z v=x[i];\n         \
    \   for(int j=0;j<m;++j)dst[j]=std::min(dst[j],Z(v+y[j]));\n        }\n      \
    \  for(int j:columns){\n            Z* const dst=z.data()+j;\n            const\
    \ Z v=y[j];\n            for(int i=0;i<n;++i)dst[i]=std::min(dst[i],Z(x[i]+v));\n\
    \        }\n        const I base=I(a.front())+b.front();\n        for(int k=0;k<length;++k)result[k]=base+z[k];\n\
    \    } else {\n        std::transform(b.begin(),b.end(),result.begin(),[&](auto\
    \ y){return I(a.front())+y;});\n        std::transform(a.begin()+1,a.end(),result.begin()+m,[&](auto\
    \ x){return I(x)+b.back();});\n        for(int i:rows){\n            I* const\
    \ dst=result.data()+i;\n            const I v=a[i];\n            for(int j=0;j<m;++j)dst[j]=std::min(dst[j],v+b[j]);\n\
    \        }\n        for(int j:columns){\n            I* const dst=result.data()+j;\n\
    \            const I v=b[j];\n            for(int i=0;i<n;++i)dst[i]=std::min(dst[i],I(a[i])+v);\n\
    \        }\n    }\n    return result;\n}\n\ninline std::vector<I> oriented(Span\
    \ a,Span b,U split,U cap,Work* work=nullptr){\n    return oriented_hop(a,b,split,1,cap,work);\n\
    }\n\ninline std::vector<I> product(Span a,Span b,Work* work=nullptr,U max_work=24'000'000,int\
    \ max_stride=4){\n    if(a.size()<512||b.size()<512)return {};\n    // Skip the\
    \ sampler on nearly equal mean slopes. This is only a\n    // dispatch hint; oriented_hop\
    \ still checks every marginal it uses.\n    const I pa=(I(a.back())-a.front())*I(b.size()-1);\n\
    \    const I pb=(I(b.back())-b.front())*I(a.size()-1);\n    const I gap=pa>=pb?pa-pb:pb-pa;\n\
    \    if(64*gap<std::max(pa,pb))return {};\n    if(work)*work={};\n    const U\
    \ cap=std::min(max_work,32*U(a.size()+b.size()));\n    for(int stride:{1,2,4}){\n\
    \        if(stride>max_stride)break;\n        const auto x=sampled(a,stride),y=sampled(b,stride);\n\
    \        if(x.low>=y.high){\n            const U t=y.high+(x.low-y.high)/2;\n\
    \            if(auto ans=oriented_hop(a,b,t,stride,cap,work);!ans.empty())return\
    \ ans;\n        }\n        if(y.low>=x.high){\n            const U t=x.high+(y.low-x.high)/2;\n\
    \            if(auto ans=oriented_hop(b,a,t,stride,cap,work);!ans.empty()){\n\
    \                if(work)work->reversed=true;\n                return ans;\n \
    \           }\n        }\n    }\n    return {};\n}\n\n} // namespace eez::fast::bounded_monotone_min_plus_detail::marginal_band\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneMarginal.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneMarginal.hpp.html\n\
    \n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <span>\n#include <vector>\n\nnamespace eez::fast::bounded_monotone_min_plus_detail::marginal_band\
    \ {\n\nusing I=__int128_t;\nusing U=std::uint64_t;\nusing Span=std::span<const\
    \ std::int64_t>;\n\nstruct Work {\n    U rows=0,columns=0,cells=0;\n    bool reversed=false;\n\
    \    int stride=1;\n};\n\n// Input is a nondecreasing signed sequence. The true\
    \ difference is in\n// [0,2^64-1], including the pair {INT64_MIN,INT64_MAX}.\n\
    inline U delta(Span a,int i,int stride){\n    return U(a[i+stride])-U(a[i]);\n\
    }\n\nstruct Extremes { U low,high; };\ninline Extremes sampled(Span a,int stride){\n\
    \    constexpr int size=24;\n    const int d=int(a.size())-stride, count=std::min(d,size);\n\
    \    std::array<U,size> values{};\n    for(int k=0;k<count;++k){\n        const\
    \ U center=U(2*k+1)*unsigned(d)/unsigned(2*count);\n        // A small stagger\
    \ prevents short alternating phases from always\n        // projecting to the\
    \ same sampled residue. Dispatch hint only.\n        const int i=int(std::min(U(d-1),center+unsigned(stride==1?0:k%5)));\n\
    \        values[k]=delta(a,i,stride);\n    }\n    std::sort(values.begin(),values.begin()+count);\n\
    \    const int inset=count>=12?1:0;\n    return {values[inset],values[count-1-inset]};\n\
    }\n\n// Given a candidate threshold, all possible decreases when i increases\n\
    // on a diagonal must land on a marked row or column. Sampled thresholds\n// have\
    \ no role in this certificate; every step is verified here.\ninline std::vector<I>\
    \ oriented_hop(Span a,Span b,U split,int stride,U cap,Work* work=nullptr){\n \
    \   if(stride<1||a.size()<unsigned(stride)||b.size()<unsigned(stride))return {};\n\
    \    const int n=int(a.size()),m=int(b.size()),length=n+(m-1);\n    std::vector<int>\
    \ rows,columns;\n    U visited=U(stride-1)*(U(n)+m);\n    if(visited>cap)return\
    \ {};\n    // The first admissible point of each stride residue is in the first\n\
    \    // stride rows or last stride columns. The endpoint loop supplies row\n \
    \   // zero and the last column; ordinary relaxations supply the rest.\n    for(int\
    \ i=1;i<stride;++i)rows.push_back(i);\n    for(int j=m-stride;j<m-1;++j)columns.push_back(j);\n\
    \    for(int i=0;i<n-stride;++i)if(delta(a,i,stride)<split){\n        if(U(m)>cap-visited)return\
    \ {};\n        visited+=m;rows.push_back(i+stride);\n    }\n    for(int j=0;j<m-stride;++j)if(delta(b,j,stride)>split){\n\
    \        if(U(n)>cap-visited)return {};\n        visited+=n;columns.push_back(j);\n\
    \    }\n    if(work){\n        work->rows=rows.size()-unsigned(stride-1);\n  \
    \      work->columns=columns.size()-unsigned(stride-1);\n        work->cells=visited;work->stride=stride;\n\
    \    }\n    std::vector<I> result(length);\n    if(rows.empty()&&columns.empty()){\n\
    \        std::transform(b.begin(),b.end(),result.begin(),[&](auto y){return I(a.front())+y;});\n\
    \        std::transform(a.begin()+1,a.end(),result.begin()+m,[&](auto x){return\
    \ I(x)+b.back();});\n        return result;\n    }\n    const I wa=I(a.back())-a.front(),wb=I(b.back())-b.front();\n\
    \    if(wa+wb<=std::numeric_limits<std::uint32_t>::max()){\n        using Z=std::uint32_t;\n\
    \        std::vector<Z> x(n),y(m),z(length);\n        for(int i=0;i<n;++i)x[i]=Z(I(a[i])-a.front());\n\
    \        for(int j=0;j<m;++j)y[j]=Z(I(b[j])-b.front());\n        std::copy(y.begin(),y.end(),z.begin());\n\
    \        for(int i=1;i<n;++i)z[(m-1)+i]=x[i]+y.back();\n        for(int i:rows){\n\
    \            Z* const dst=z.data()+i;\n            const Z v=x[i];\n         \
    \   for(int j=0;j<m;++j)dst[j]=std::min(dst[j],Z(v+y[j]));\n        }\n      \
    \  for(int j:columns){\n            Z* const dst=z.data()+j;\n            const\
    \ Z v=y[j];\n            for(int i=0;i<n;++i)dst[i]=std::min(dst[i],Z(x[i]+v));\n\
    \        }\n        const I base=I(a.front())+b.front();\n        for(int k=0;k<length;++k)result[k]=base+z[k];\n\
    \    } else {\n        std::transform(b.begin(),b.end(),result.begin(),[&](auto\
    \ y){return I(a.front())+y;});\n        std::transform(a.begin()+1,a.end(),result.begin()+m,[&](auto\
    \ x){return I(x)+b.back();});\n        for(int i:rows){\n            I* const\
    \ dst=result.data()+i;\n            const I v=a[i];\n            for(int j=0;j<m;++j)dst[j]=std::min(dst[j],v+b[j]);\n\
    \        }\n        for(int j:columns){\n            I* const dst=result.data()+j;\n\
    \            const I v=b[j];\n            for(int i=0;i<n;++i)dst[i]=std::min(dst[i],I(a[i])+v);\n\
    \        }\n    }\n    return result;\n}\n\ninline std::vector<I> oriented(Span\
    \ a,Span b,U split,U cap,Work* work=nullptr){\n    return oriented_hop(a,b,split,1,cap,work);\n\
    }\n\ninline std::vector<I> product(Span a,Span b,Work* work=nullptr,U max_work=24'000'000,int\
    \ max_stride=4){\n    if(a.size()<512||b.size()<512)return {};\n    // Skip the\
    \ sampler on nearly equal mean slopes. This is only a\n    // dispatch hint; oriented_hop\
    \ still checks every marginal it uses.\n    const I pa=(I(a.back())-a.front())*I(b.size()-1);\n\
    \    const I pb=(I(b.back())-b.front())*I(a.size()-1);\n    const I gap=pa>=pb?pa-pb:pb-pa;\n\
    \    if(64*gap<std::max(pa,pb))return {};\n    if(work)*work={};\n    const U\
    \ cap=std::min(max_work,32*U(a.size()+b.size()));\n    for(int stride:{1,2,4}){\n\
    \        if(stride>max_stride)break;\n        const auto x=sampled(a,stride),y=sampled(b,stride);\n\
    \        if(x.low>=y.high){\n            const U t=y.high+(x.low-y.high)/2;\n\
    \            if(auto ans=oriented_hop(a,b,t,stride,cap,work);!ans.empty())return\
    \ ans;\n        }\n        if(y.low>=x.high){\n            const U t=x.high+(y.low-x.high)/2;\n\
    \            if(auto ans=oriented_hop(b,a,t,stride,cap,work);!ans.empty()){\n\
    \                if(work)work->reversed=true;\n                return ans;\n \
    \           }\n        }\n    }\n    return {};\n}\n\n} // namespace eez::fast::bounded_monotone_min_plus_detail::marginal_band\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/convolution/detail/BoundedMonotoneMarginal.hpp
  requiredBy:
  - fast/convolution/BoundedMonotoneMinPlus.hpp
  - benchmarks/bounded_monotone_value_dual.cpp
  - benchmarks/bounded_monotone_one_width.cpp
  - benchmarks/bounded_monotone_sparse_curvature.cpp
  - benchmarks/bounded_monotone_structures.cpp
  - benchmarks/bounded_monotone_min_plus.cpp
  - benchmarks/bounded_monotone_paper.cpp
  - benchmarks/bounded_monotone_marginal.cpp
  - benchmarks/bounded_monotone_periods.cpp
  - tests/bounded_monotone_affine_periods.cpp
  - tests/bounded_monotone_low_runs.cpp
  - tests/bounded_monotone_value_dual.cpp
  - tests/bounded_monotone_affine_pieces.cpp
  - tests/bounded_monotone_sparse_curvature.cpp
  - tests/bounded_monotone_min_plus.cpp
  - tests/bounded_monotone_paper.cpp
  - tests/bounded_monotone_parity.cpp
  - tests/bounded_monotone_marginal.cpp
  - tests/bounded_monotone_packed_search.cpp
  timestamp: '2026-12-23 04:00:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/convolution/detail/BoundedMonotoneMarginal.hpp
layout: document
redirect_from:
- /library/fast/convolution/detail/BoundedMonotoneMarginal.hpp
- /library/fast/convolution/detail/BoundedMonotoneMarginal.hpp.html
title: fast/convolution/detail/BoundedMonotoneMarginal.hpp
---
