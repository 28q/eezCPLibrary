---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/sparse_nonnegative_convolution.cpp
    title: benchmarks/sparse_nonnegative_convolution.cpp
  - icon: ':warning:'
    path: benchmarks/sparse_nonnegative_dense_outliers.cpp
    title: benchmarks/sparse_nonnegative_dense_outliers.cpp
  - icon: ':warning:'
    path: benchmarks/sparse_nonnegative_factored_origins.cpp
    title: benchmarks/sparse_nonnegative_factored_origins.cpp
  - icon: ':warning:'
    path: benchmarks/sparse_nonnegative_fold_retention.cpp
    title: benchmarks/sparse_nonnegative_fold_retention.cpp
  - icon: ':warning:'
    path: benchmarks/sparse_nonnegative_guaranteed.cpp
    title: benchmarks/sparse_nonnegative_guaranteed.cpp
  - icon: ':warning:'
    path: benchmarks/sparse_nonnegative_local_tiles.cpp
    title: benchmarks/sparse_nonnegative_local_tiles.cpp
  - icon: ':warning:'
    path: benchmarks/sparse_nonnegative_mixed_radix.cpp
    title: benchmarks/sparse_nonnegative_mixed_radix.cpp
  - icon: ':warning:'
    path: benchmarks/sparse_nonnegative_oblique.cpp
    title: benchmarks/sparse_nonnegative_oblique.cpp
  - icon: ':warning:'
    path: benchmarks/sparse_nonnegative_residue_ladders.cpp
    title: benchmarks/sparse_nonnegative_residue_ladders.cpp
  - icon: ':warning:'
    path: benchmarks/sparse_nonnegative_tile_profiles.cpp
    title: benchmarks/sparse_nonnegative_tile_profiles.cpp
  - icon: ':warning:'
    path: fast/convolution/SparseNonnegativeConvolution.hpp
    title: "\u975E\u8CA0\u6574\u6570\u4FC2\u6570\u306E\u758E\u306A\u7573\u307F\u8FBC\
      \u307F"
  - icon: ':warning:'
    path: tests/convolution64.cpp
    title: tests/convolution64.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_convolution.cpp
    title: tests/sparse_nonnegative_convolution.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_dense_outliers.cpp
    title: tests/sparse_nonnegative_dense_outliers.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_factored_origins.cpp
    title: tests/sparse_nonnegative_factored_origins.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_fold_kernel.cpp
    title: tests/sparse_nonnegative_fold_kernel.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_guaranteed.cpp
    title: tests/sparse_nonnegative_guaranteed.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_lift_kernels.cpp
    title: tests/sparse_nonnegative_lift_kernels.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_local_tiles.cpp
    title: tests/sparse_nonnegative_local_tiles.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_mixed_radix.cpp
    title: tests/sparse_nonnegative_mixed_radix.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_residue_ladders.cpp
    title: tests/sparse_nonnegative_residue_ladders.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_retained_folds.cpp
    title: tests/sparse_nonnegative_retained_folds.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_strided_tiles.cpp
    title: tests/sparse_nonnegative_strided_tiles.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_tile_profiles.cpp
    title: tests/sparse_nonnegative_tile_profiles.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_unit_pairs.cpp
    title: tests/sparse_nonnegative_unit_pairs.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-convolution/convolution64_convolution_mod_1000000007.test.cpp
    title: verify/verify-yosupo-convolution/convolution64_convolution_mod_1000000007.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-convolution/convolution64_convolution_mod_2_64.test.cpp
    title: verify/verify-yosupo-convolution/convolution64_convolution_mod_2_64.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/convolution/Convolution64.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/Convolution64.hpp
  bundledCode: "#line 2 \"fast/convolution/Convolution64.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/convolution/Convolution64.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::fast {\nnamespace convolution64_detail {\nusing U=std::uint64_t;\nusing\
    \ W=__uint128_t;\nusing F=std::uint32_t;\nusing S=std::size_t;\nconstexpr U p0=998244353,p1=754974721,p2=469762049,p01=p0*p1;\n\
    constexpr W product=W(p01)*p2;\nconstexpr S max_length=S(1)<<23;\nstatic_assert(W(max_length)*(W(0xffffffff)*0xffffffff)<product);\n\
    \ntemplate<U P>\nconstexpr F power(U x,U n){\n    U out=1;\n    while(n){if(n&1)out=out*x%P;x=x*x%P;n>>=1;}\n\
    \    return F(out);\n}\ntemplate<U P,U G>\nstd::vector<F> roots(S n){\n    std::vector<F>\
    \ r(n);\n    for(S k=1;k<n;k*=2){\n        const U w=power<P>(G,(P-1)/(2*k));\n\
    \        r[k]=1;\n        for(S j=1;j<k;++j)r[k+j]=F(r[k+j-1]*w%P);\n    }\n \
    \   return r;\n}\ntemplate<U P>\nvoid forward(std::vector<F>& a,const std::vector<F>&\
    \ r){\n    const S n=a.size();\n    for(S k=n/2;k;k/=2) for(S i=0;i<n;i+=2*k){\n\
    \        const F u0=a[i],v0=a[i+k];\n        const F sum0=u0+v0;\n        a[i]=sum0>=P?sum0-P:sum0;a[i+k]=u0>=v0?u0-v0:u0+P-v0;\n\
    \        for(S j=1;j<k;++j){\n            const F u=a[i+j],v=a[i+k+j],sum=u+v;\n\
    \            a[i+j]=sum>=P?sum-P:sum;\n            a[i+k+j]=F(U(u>=v?u-v:u+P-v)*r[k+j]%P);\n\
    \        }\n    }\n}\ntemplate<U P>\nvoid inverse(std::vector<F>& a,const std::vector<F>&\
    \ r){\n    const S n=a.size();\n    for(S k=1;k<n;k*=2) for(S i=0;i<n;i+=2*k){\n\
    \        const F u0=a[i],v0=a[i+k];\n        const F sum0=u0+v0;\n        a[i]=sum0>=P?sum0-P:sum0;a[i+k]=u0>=v0?u0-v0:u0+P-v0;\n\
    \        for(S j=1;j<k;++j){\n            const F u=a[i+j],v=F(U(a[i+k+j])*(P-r[2*k-j])%P),sum=u+v;\n\
    \            a[i+j]=sum>=P?sum-P:sum;\n            a[i+k+j]=u>=v?u-v:u+P-v;\n\
    \        }\n    }\n    const U inv=power<P>(n,P-2);\n    for(auto& x:a)x=F(x*inv%P);\n\
    }\ntemplate<U P,U G,class Consume>\nvoid diagonals(std::span<const U> a,std::span<const\
    \ U> b,S n,S out,U mod,\n               bool direct,int count,Consume consume){\n\
    \    const auto r=roots<P,G>(n);\n    std::array<std::vector<F>,4> data;\n   \
    \ const auto load=[&](std::span<const U> src,int lo,int hi){\n        data[lo].resize(n);\n\
    \        if(!direct)data[hi].resize(n);\n        for(S i=0;i<src.size();++i){\n\
    \            const U x=mod?src[i]%mod:src[i];\n            data[lo][i]=F((direct?x:U(F(x)))%P);\n\
    \            if(!direct)data[hi][i]=F((x>>32)%P);\n        }\n        forward<P>(data[lo],r);\n\
    \        if(!direct)forward<P>(data[hi],r);\n    };\n    load(a,0,1);load(b,2,3);\n\
    \    std::vector<F> w(n);\n    for(int d=0;d<count;++d){\n        if(d==0)for(S\
    \ i=0;i<n;++i)w[i]=F(U(data[0][i])*data[2][i]%P);\n        else if(d==1)for(S\
    \ i=0;i<n;++i)\n            w[i]=F((U(data[0][i])*data[3][i]+U(data[1][i])*data[2][i])%P);\n\
    \        else for(S i=0;i<n;++i)w[i]=F(U(data[1][i])*data[3][i]%P);\n        inverse<P>(w,r);\n\
    \        for(S i=0;i<out;++i)consume(d,i,w[i]);\n    }\n}\n\ninline std::vector<U>\
    \ run(std::span<const U> a,std::span<const U> b,U mod,S budget){\n    if(a.empty()||b.empty())return\
    \ {};\n    if(a.size()>max_length || b.size()>max_length-(a.size()-1))\n     \
    \   throw std::length_error(\"convolution64 transform length exceeded\");\n  \
    \  const S out=a.size()+b.size()-1,small=std::min(a.size(),b.size());\n    if(out>budget/sizeof(U))throw\
    \ std::length_error(\"convolution64 memory budget exceeded\");\n    if(mod==1)return\
    \ std::vector<U>(out);\n    if(small<=16){\n        std::vector<U> c(out);\n \
    \       for(S i=0;i<a.size();++i)for(S j=0;j<b.size();++j){\n            if(mod)c[i+j]=U((W(c[i+j])+W(a[i])*b[j]%mod)%mod);\n\
    \            else c[i+j]+=a[i]*b[j];\n        }\n        return c;\n    }\n\n\
    \    U ma=0,mb=0;\n    for(U x:a)ma=std::max(ma,mod?x%mod:x);\n    for(U x:b)mb=std::max(mb,mod?x%mod:x);\n\
    \    if(!ma||!mb)return std::vector<U>(out);\n    const bool direct=W(ma)*mb<=(product-1)/small;\n\
    \    const int count=direct?1:mod?3:2;\n    const S n=std::bit_ceil(out);\n  \
    \  const W memory=W(out)*(count+1)*sizeof(U)+W(n)*(direct?4:6)*sizeof(F);\n  \
    \  if(memory>budget)throw std::length_error(\"convolution64 memory budget exceeded\"\
    );\n    std::vector<U> c(out),acc(S(count)*out);\n    diagonals<p0,3>(a,b,n,out,mod,direct,count,[&](int\
    \ d,S i,F r){acc[S(d)*out+i]=r;});\n    constexpr U inv0=power<p1>(p0%p1,p1-2),inv01=power<p2>(p01%p2,p2-2);\n\
    \    diagonals<p1,11>(a,b,n,out,mod,direct,count,[&](int d,S i,F r){\n       \
    \ U& x=acc[S(d)*out+i];\n        x+=p0*((r+p1-x%p1)*inv0%p1);\n    });\n    const\
    \ U weights[]={1,mod?U((W(1)<<32)%mod):0,mod?U((W(1)<<64)%mod):0};\n    diagonals<p2,3>(a,b,n,out,mod,direct,count,[&](int\
    \ d,S i,F r){\n        const U x=acc[S(d)*out+i];\n        const W exact=x+W(p01)*((r+p2-x%p2)*inv01%p2);\n\
    \        if(mod)c[i]=U((W(c[i])+(exact%mod)*weights[d]%mod)%mod);\n        else\
    \ c[i]+=U(exact)<<(32*d);\n    });\n    return c;\n}\n} // namespace convolution64_detail\n\
    \ninline std::vector<std::uint64_t> convolution_mod_u64(\n        std::span<const\
    \ std::uint64_t> a,std::span<const std::uint64_t> b,std::uint64_t modulus,\n \
    \       std::size_t memory_budget=std::size_t(512)<<20){\n    if(!modulus)throw\
    \ std::invalid_argument(\"zero convolution64 modulus\");\n    return convolution64_detail::run(a,b,modulus,memory_budget);\n\
    }\ninline std::vector<std::uint64_t> convolution_wrap_u64(\n        std::span<const\
    \ std::uint64_t> a,std::span<const std::uint64_t> b,\n        std::size_t memory_budget=std::size_t(512)<<20){\n\
    \    return convolution64_detail::run(a,b,0,memory_budget);\n}\n} // namespace\
    \ eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/Convolution64.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/convolution/Convolution64.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::fast {\nnamespace convolution64_detail {\nusing U=std::uint64_t;\nusing\
    \ W=__uint128_t;\nusing F=std::uint32_t;\nusing S=std::size_t;\nconstexpr U p0=998244353,p1=754974721,p2=469762049,p01=p0*p1;\n\
    constexpr W product=W(p01)*p2;\nconstexpr S max_length=S(1)<<23;\nstatic_assert(W(max_length)*(W(0xffffffff)*0xffffffff)<product);\n\
    \ntemplate<U P>\nconstexpr F power(U x,U n){\n    U out=1;\n    while(n){if(n&1)out=out*x%P;x=x*x%P;n>>=1;}\n\
    \    return F(out);\n}\ntemplate<U P,U G>\nstd::vector<F> roots(S n){\n    std::vector<F>\
    \ r(n);\n    for(S k=1;k<n;k*=2){\n        const U w=power<P>(G,(P-1)/(2*k));\n\
    \        r[k]=1;\n        for(S j=1;j<k;++j)r[k+j]=F(r[k+j-1]*w%P);\n    }\n \
    \   return r;\n}\ntemplate<U P>\nvoid forward(std::vector<F>& a,const std::vector<F>&\
    \ r){\n    const S n=a.size();\n    for(S k=n/2;k;k/=2) for(S i=0;i<n;i+=2*k){\n\
    \        const F u0=a[i],v0=a[i+k];\n        const F sum0=u0+v0;\n        a[i]=sum0>=P?sum0-P:sum0;a[i+k]=u0>=v0?u0-v0:u0+P-v0;\n\
    \        for(S j=1;j<k;++j){\n            const F u=a[i+j],v=a[i+k+j],sum=u+v;\n\
    \            a[i+j]=sum>=P?sum-P:sum;\n            a[i+k+j]=F(U(u>=v?u-v:u+P-v)*r[k+j]%P);\n\
    \        }\n    }\n}\ntemplate<U P>\nvoid inverse(std::vector<F>& a,const std::vector<F>&\
    \ r){\n    const S n=a.size();\n    for(S k=1;k<n;k*=2) for(S i=0;i<n;i+=2*k){\n\
    \        const F u0=a[i],v0=a[i+k];\n        const F sum0=u0+v0;\n        a[i]=sum0>=P?sum0-P:sum0;a[i+k]=u0>=v0?u0-v0:u0+P-v0;\n\
    \        for(S j=1;j<k;++j){\n            const F u=a[i+j],v=F(U(a[i+k+j])*(P-r[2*k-j])%P),sum=u+v;\n\
    \            a[i+j]=sum>=P?sum-P:sum;\n            a[i+k+j]=u>=v?u-v:u+P-v;\n\
    \        }\n    }\n    const U inv=power<P>(n,P-2);\n    for(auto& x:a)x=F(x*inv%P);\n\
    }\ntemplate<U P,U G,class Consume>\nvoid diagonals(std::span<const U> a,std::span<const\
    \ U> b,S n,S out,U mod,\n               bool direct,int count,Consume consume){\n\
    \    const auto r=roots<P,G>(n);\n    std::array<std::vector<F>,4> data;\n   \
    \ const auto load=[&](std::span<const U> src,int lo,int hi){\n        data[lo].resize(n);\n\
    \        if(!direct)data[hi].resize(n);\n        for(S i=0;i<src.size();++i){\n\
    \            const U x=mod?src[i]%mod:src[i];\n            data[lo][i]=F((direct?x:U(F(x)))%P);\n\
    \            if(!direct)data[hi][i]=F((x>>32)%P);\n        }\n        forward<P>(data[lo],r);\n\
    \        if(!direct)forward<P>(data[hi],r);\n    };\n    load(a,0,1);load(b,2,3);\n\
    \    std::vector<F> w(n);\n    for(int d=0;d<count;++d){\n        if(d==0)for(S\
    \ i=0;i<n;++i)w[i]=F(U(data[0][i])*data[2][i]%P);\n        else if(d==1)for(S\
    \ i=0;i<n;++i)\n            w[i]=F((U(data[0][i])*data[3][i]+U(data[1][i])*data[2][i])%P);\n\
    \        else for(S i=0;i<n;++i)w[i]=F(U(data[1][i])*data[3][i]%P);\n        inverse<P>(w,r);\n\
    \        for(S i=0;i<out;++i)consume(d,i,w[i]);\n    }\n}\n\ninline std::vector<U>\
    \ run(std::span<const U> a,std::span<const U> b,U mod,S budget){\n    if(a.empty()||b.empty())return\
    \ {};\n    if(a.size()>max_length || b.size()>max_length-(a.size()-1))\n     \
    \   throw std::length_error(\"convolution64 transform length exceeded\");\n  \
    \  const S out=a.size()+b.size()-1,small=std::min(a.size(),b.size());\n    if(out>budget/sizeof(U))throw\
    \ std::length_error(\"convolution64 memory budget exceeded\");\n    if(mod==1)return\
    \ std::vector<U>(out);\n    if(small<=16){\n        std::vector<U> c(out);\n \
    \       for(S i=0;i<a.size();++i)for(S j=0;j<b.size();++j){\n            if(mod)c[i+j]=U((W(c[i+j])+W(a[i])*b[j]%mod)%mod);\n\
    \            else c[i+j]+=a[i]*b[j];\n        }\n        return c;\n    }\n\n\
    \    U ma=0,mb=0;\n    for(U x:a)ma=std::max(ma,mod?x%mod:x);\n    for(U x:b)mb=std::max(mb,mod?x%mod:x);\n\
    \    if(!ma||!mb)return std::vector<U>(out);\n    const bool direct=W(ma)*mb<=(product-1)/small;\n\
    \    const int count=direct?1:mod?3:2;\n    const S n=std::bit_ceil(out);\n  \
    \  const W memory=W(out)*(count+1)*sizeof(U)+W(n)*(direct?4:6)*sizeof(F);\n  \
    \  if(memory>budget)throw std::length_error(\"convolution64 memory budget exceeded\"\
    );\n    std::vector<U> c(out),acc(S(count)*out);\n    diagonals<p0,3>(a,b,n,out,mod,direct,count,[&](int\
    \ d,S i,F r){acc[S(d)*out+i]=r;});\n    constexpr U inv0=power<p1>(p0%p1,p1-2),inv01=power<p2>(p01%p2,p2-2);\n\
    \    diagonals<p1,11>(a,b,n,out,mod,direct,count,[&](int d,S i,F r){\n       \
    \ U& x=acc[S(d)*out+i];\n        x+=p0*((r+p1-x%p1)*inv0%p1);\n    });\n    const\
    \ U weights[]={1,mod?U((W(1)<<32)%mod):0,mod?U((W(1)<<64)%mod):0};\n    diagonals<p2,3>(a,b,n,out,mod,direct,count,[&](int\
    \ d,S i,F r){\n        const U x=acc[S(d)*out+i];\n        const W exact=x+W(p01)*((r+p2-x%p2)*inv01%p2);\n\
    \        if(mod)c[i]=U((W(c[i])+(exact%mod)*weights[d]%mod)%mod);\n        else\
    \ c[i]+=U(exact)<<(32*d);\n    });\n    return c;\n}\n} // namespace convolution64_detail\n\
    \ninline std::vector<std::uint64_t> convolution_mod_u64(\n        std::span<const\
    \ std::uint64_t> a,std::span<const std::uint64_t> b,std::uint64_t modulus,\n \
    \       std::size_t memory_budget=std::size_t(512)<<20){\n    if(!modulus)throw\
    \ std::invalid_argument(\"zero convolution64 modulus\");\n    return convolution64_detail::run(a,b,modulus,memory_budget);\n\
    }\ninline std::vector<std::uint64_t> convolution_wrap_u64(\n        std::span<const\
    \ std::uint64_t> a,std::span<const std::uint64_t> b,\n        std::size_t memory_budget=std::size_t(512)<<20){\n\
    \    return convolution64_detail::run(a,b,0,memory_budget);\n}\n} // namespace\
    \ eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/convolution/Convolution64.hpp
  requiredBy:
  - fast/convolution/SparseNonnegativeConvolution.hpp
  - benchmarks/sparse_nonnegative_guaranteed.cpp
  - benchmarks/sparse_nonnegative_convolution.cpp
  - benchmarks/sparse_nonnegative_factored_origins.cpp
  - benchmarks/sparse_nonnegative_mixed_radix.cpp
  - benchmarks/sparse_nonnegative_local_tiles.cpp
  - benchmarks/sparse_nonnegative_oblique.cpp
  - benchmarks/sparse_nonnegative_fold_retention.cpp
  - benchmarks/sparse_nonnegative_residue_ladders.cpp
  - benchmarks/sparse_nonnegative_tile_profiles.cpp
  - benchmarks/sparse_nonnegative_dense_outliers.cpp
  - tests/sparse_nonnegative_guaranteed.cpp
  - tests/sparse_nonnegative_convolution.cpp
  - tests/sparse_nonnegative_factored_origins.cpp
  - tests/sparse_nonnegative_unit_pairs.cpp
  - tests/sparse_nonnegative_mixed_radix.cpp
  - tests/sparse_nonnegative_local_tiles.cpp
  - tests/sparse_nonnegative_lift_kernels.cpp
  - tests/convolution64.cpp
  - tests/sparse_nonnegative_retained_folds.cpp
  - tests/sparse_nonnegative_residue_ladders.cpp
  - tests/sparse_nonnegative_fold_kernel.cpp
  - tests/sparse_nonnegative_tile_profiles.cpp
  - tests/sparse_nonnegative_dense_outliers.cpp
  - tests/sparse_nonnegative_strided_tiles.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-convolution/convolution64_convolution_mod_1000000007.test.cpp
  - verify/verify-yosupo-convolution/convolution64_convolution_mod_2_64.test.cpp
documentation_of: fast/convolution/Convolution64.hpp
layout: document
title: "\u4EFB\u610F\u306E64\u30D3\u30C3\u30C8\u6CD5\u30FBmod 2\u2076\u2074 \u306E\
  \u591A\u9805\u5F0F\u7573\u307F\u8FBC\u307F"
---

## API

- `convolution_mod_u64(a,b,modulus,memory_budget=512MiB)`：
  任意の正の符号なし64ビット法で畳み込みます。入力係数は関数内で正規化し、出力は法未満です。
  法0は例外、法1は全係数が0です。
- `convolution_wrap_u64(a,b,memory_budget=512MiB)`：符号なし64ビットの桁あふれ、
  すなわち法 2^64 の畳み込みです。入力・出力は符号なし64ビット。
- 空の入力があれば空を返します。その他では出力長 `n+m-1` は最大 2^23。
  内部バッファ（返値を含む、呼び出し側の入力を除く）の予算超過は例外です。
  予算は要素バッファのバイト数のみで、呼び出し側の入力や実行時のオーバーヘッドは含みません。
  超過は `length_error`。全体の RSS を512 MiB 以下に制限するものではありません。
  最大変換長 2^23、64ビット一般法の3対角成分を使う測定では、
  2本の入力を含めたピーク RSS は525,696 KiB（約513 MiB）でした。

固定の3素数で NTT し、CRT の積より前の整数係数が小さい場合はそのまま復元します。
上限が大きい場合は上下32ビットに分け、低×低・低×高+高×低・高×高を別々に復元します。
2^64 の場合は高×高を計算しません。比較・復元・剰余は全て整数で行います。

長い入力は変換長 L に対し O(L log L) 時間、O(L) 領域で、L は出力長以上の最小の2冪です。
短い方が16要素以下なら直接積を使います。AVX2 は必要ありません。

```cpp
#include <cassert>
#include "fast/convolution/Convolution64.hpp"
int main() {
    const std::uint64_t a[] = {2,3}, b[] = {5,7};
    const auto c=eez::fast::convolution_mod_u64(a,b,11);
    assert(c[0]==10 && c[1]==7 && c[2]==10);
}
```
