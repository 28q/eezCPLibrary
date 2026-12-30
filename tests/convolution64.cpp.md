---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/convolution/Convolution64.hpp
    title: "\u4EFB\u610F\u306E64\u30D3\u30C3\u30C8\u6CD5\u30FBmod 2\u2076\u2074 \u306E\
      \u591A\u9805\u5F0F\u7573\u307F\u8FBC\u307F"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"tests/convolution64.cpp\"\n#include <cassert>\n#include\
    \ <limits>\n#include <random>\n#line 2 \"fast/convolution/Convolution64.hpp\"\n\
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
    \ eez::fast\n#line 5 \"tests/convolution64.cpp\"\nusing U=std::uint64_t;\nusing\
    \ W=__uint128_t;\nusing namespace eez::fast;\nint main(){\n    std::mt19937_64\
    \ rng(119934);\n    constexpr U hi=std::numeric_limits<U>::max();\n    for(int\
    \ t=0;t<1850;++t){\n        std::vector<U> a(rng()%100),b(rng()%98);\n       \
    \ const U m=t%5==0?1:t%5==1?998244353:t%5==2?hi-t:t%5==3?U(1)<<63:1+(rng()%hi);\n\
    \        for(U& x:a)x=t%5?rng():rng()%20;\n        for(U& x:b)x=t%6?rng():rng()%20;\n\
    \        if(t%17==0)std::fill(a.begin(),a.end(),0);\n        const auto c=convolution_mod_u64(a,b,m),d=convolution_wrap_u64(a,b);\n\
    \        std::vector<U> x(a.empty()||b.empty()?0:a.size()+b.size()-1),y(x.size());\n\
    \        for(std::size_t i=0;i<a.size();++i)for(std::size_t j=0;j<b.size();++j){\n\
    \            x[i+j]=U((x[i+j]+W(a[i])*b[j]%m)%m);\n            y[i+j]+=a[i]*b[j];\n\
    \        }\n        assert(c==x && d==y);\n    }\n    const std::vector<U> x(90,hi-1),y(80,hi-2);\n\
    \    try{(void)convolution_mod_u64(x,y,0);assert(false);}catch(const std::invalid_argument&){}\n\
    \    try{(void)convolution_mod_u64(x,y,hi,8);assert(false);}catch(const std::length_error&){}\n\
    \    try{(void)convolution_mod_u64(x,y,hi,10000);assert(false);}catch(const std::length_error&){}\n\
    \    const auto z=convolution_mod_u64(x,y,hi);\n    for(std::size_t i=0;i<z.size();++i)assert(z[i]==2*std::min({i+1,x.size(),y.size(),z.size()-i}));\n\
    }\n"
  code: "#include <cassert>\n#include <limits>\n#include <random>\n#include \"../fast/convolution/Convolution64.hpp\"\
    \nusing U=std::uint64_t;\nusing W=__uint128_t;\nusing namespace eez::fast;\nint\
    \ main(){\n    std::mt19937_64 rng(119934);\n    constexpr U hi=std::numeric_limits<U>::max();\n\
    \    for(int t=0;t<1850;++t){\n        std::vector<U> a(rng()%100),b(rng()%98);\n\
    \        const U m=t%5==0?1:t%5==1?998244353:t%5==2?hi-t:t%5==3?U(1)<<63:1+(rng()%hi);\n\
    \        for(U& x:a)x=t%5?rng():rng()%20;\n        for(U& x:b)x=t%6?rng():rng()%20;\n\
    \        if(t%17==0)std::fill(a.begin(),a.end(),0);\n        const auto c=convolution_mod_u64(a,b,m),d=convolution_wrap_u64(a,b);\n\
    \        std::vector<U> x(a.empty()||b.empty()?0:a.size()+b.size()-1),y(x.size());\n\
    \        for(std::size_t i=0;i<a.size();++i)for(std::size_t j=0;j<b.size();++j){\n\
    \            x[i+j]=U((x[i+j]+W(a[i])*b[j]%m)%m);\n            y[i+j]+=a[i]*b[j];\n\
    \        }\n        assert(c==x && d==y);\n    }\n    const std::vector<U> x(90,hi-1),y(80,hi-2);\n\
    \    try{(void)convolution_mod_u64(x,y,0);assert(false);}catch(const std::invalid_argument&){}\n\
    \    try{(void)convolution_mod_u64(x,y,hi,8);assert(false);}catch(const std::length_error&){}\n\
    \    try{(void)convolution_mod_u64(x,y,hi,10000);assert(false);}catch(const std::length_error&){}\n\
    \    const auto z=convolution_mod_u64(x,y,hi);\n    for(std::size_t i=0;i<z.size();++i)assert(z[i]==2*std::min({i+1,x.size(),y.size(),z.size()-i}));\n\
    }\n"
  dependsOn:
  - fast/convolution/Convolution64.hpp
  isVerificationFile: false
  path: tests/convolution64.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/convolution64.cpp
layout: document
redirect_from:
- /library/tests/convolution64.cpp
- /library/tests/convolution64.cpp.html
title: tests/convolution64.cpp
---
