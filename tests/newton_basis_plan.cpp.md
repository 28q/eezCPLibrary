---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/fps/NewtonBasisPlan.hpp
    title: "\u5358\u9805\u5F0F\u57FA\u5E95\u3068 Newton \u57FA\u5E95\u306E\u76F8\u4E92\
      \u5909\u63DB"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"tests/newton_basis_plan.cpp\"\n#include <cassert>\n#include\
    \ <iostream>\n#include <random>\n#line 2 \"daily/fps/NewtonBasisPlan.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/fps/NewtonBasisPlan.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class T,class\
    \ Convolve>\nclass NewtonBasisPlan {\n    using Poly=std::vector<T>;\n    using\
    \ Span=std::span<const T>;\n    using S=std::size_t;\n    static constexpr S cutoff=32;\n\
    \    S n_;\n    T zero_,one_;\n    [[no_unique_address]] Convolve convolve_;\n\
    \    std::vector<Poly> product_;\n\n    Poly multiply(Span a,Span b)const{\n \
    \       if(a.empty()||b.empty())return {};\n        const S lim=Poly().max_size();\n\
    \        if(b.size()>lim || a.size()>lim-(b.size()-1))\n            throw std::length_error(\"\
    Newton basis product too large\");\n        const S size=a.size()+b.size()-1;\n\
    \        if(std::min(a.size(),b.size())>cutoff){\n            Poly r=convolve_(a,b);\n\
    \            if(r.size()!=size)throw std::length_error(\"incorrect Newton basis\
    \ convolution length\");\n            return r;\n        }\n        Poly r(size,zero_);\n\
    \        for(S i=0;i<a.size();++i)for(S j=0;j<b.size();++j)\n            r[i+j]=r[i+j]+a[i]*b[j];\n\
    \        return r;\n    }\n    void build(S v,Span nodes){\n        if(nodes.size()==1){product_[v]={zero_-nodes[0],one_};return;}\n\
    \        const S m=nodes.size()/2;\n        build(2*v,nodes.first(m));build(2*v+1,nodes.subspan(m));\n\
    \        product_[v]=multiply(product_[2*v],product_[2*v+1]);\n    }\n    Poly\
    \ reciprocal(Span f,S size)const{\n        Poly h{one_};\n        while(h.size()<size){\n\
    \            const S k=h.size()+std::min(h.size(),size-h.size());\n          \
    \  auto r=multiply(h,f.first(std::min(k,f.size())));\n            r.resize(k,zero_);\n\
    \            for(T& x:r)x=zero_-x;\n            r[0]=r[0]+one_+one_;\n       \
    \     h=multiply(h,r);\n            h.resize(k,zero_);\n        }\n        return\
    \ h;\n    }\n    std::pair<Poly,Poly> divide(Span f,Span g)const{\n        const\
    \ S m=g.size()-1,n=f.size()-m;\n        if(std::min(m,n)<=cutoff){\n         \
    \   Poly a(f.begin(),f.end()),q(n,zero_);\n            for(S i=n;i--!=0;){\n \
    \               q[i]=a[i+m];\n                for(S j=0;j<m;++j)a[i+j]=a[i+j]-q[i]*g[j];\n\
    \            }\n            a.resize(m,zero_);\n            return {std::move(a),std::move(q)};\n\
    \        }\n        const Poly reversed_g(g.rbegin(),g.rbegin()+std::min(n,g.size()));\n\
    \        const Poly reversed_f(f.rbegin(),f.rbegin()+n);\n        auto q=multiply(reversed_f,reciprocal(reversed_g,n));\n\
    \        q.resize(n,zero_);std::reverse(q.begin(),q.end());\n        auto a=multiply(q,g.first(m));a.resize(m,zero_);\n\
    \        for(S i=0;i<m;++i)a[i]=f[i]-a[i];\n        return {std::move(a),std::move(q)};\n\
    \    }\n    void split(S v,Span f,S offset,Poly& out)const{\n        if(f.size()==1){out[offset]=f[0];return;}\n\
    \        auto [a,b]=divide(f,product_[2*v]);\n        split(2*v,a,offset,out);split(2*v+1,b,offset+a.size(),out);\n\
    \    }\n    Poly join(S v,Span f)const{\n        if(f.size()==1)return {f[0]};\n\
    \        const S m=f.size()/2;\n        auto a=join(2*v,f.first(m));\n       \
    \ auto b=multiply(product_[2*v],join(2*v+1,f.subspan(m)));\n        for(S i=0;i<m;++i)b[i]=b[i]+a[i];\n\
    \        return b;\n    }\n    Poly padded(Span f)const{\n        if(f.size()>n_)throw\
    \ std::invalid_argument(\"Newton basis input too long\");\n        Poly out(f.begin(),f.end());\n\
    \        out.resize(n_,zero_);\n        return out;\n    }\npublic:\n    NewtonBasisPlan(Span\
    \ nodes,T zero,T one,Convolve convolve,S max_nodes=4'000'000)\n        :n_(nodes.size()),zero_(std::move(zero)),one_(std::move(one)),convolve_(std::move(convolve)){\n\
    \        if(n_>max_nodes || n_>product_.max_size()/4 || n_>=Poly().max_size())\n\
    \            throw std::length_error(\"Newton basis node budget exceeded\");\n\
    \        if(n_){product_.resize(4*n_);build(1,nodes);}\n    }\n    S size()const{return\
    \ n_;}\n    Poly to_newton(Span coefficients)const{\n        auto f=padded(coefficients);\n\
    \        Poly out(n_,zero_);\n        if(n_)split(1,f,0,out);\n        return\
    \ out;\n    }\n    Poly to_monomial(Span coefficients)const{\n        auto f=padded(coefficients);\n\
    \        return n_?join(1,f):Poly{};\n    }\n};\n\n} // namespace eez::daily\n\
    #line 5 \"tests/newton_basis_plan.cpp\"\ntemplate<int MOD> struct M{\n    int\
    \ value;\n    explicit M(int in):value((in%MOD+MOD)%MOD){}\n    bool operator==(const\
    \ M&)const=default;\n    friend M operator+(M a,M b){return M(a.value+b.value);}\n\
    \    friend M operator-(M a,M b){return M(a.value-b.value);}\n    friend M operator*(M\
    \ a,M b){return M(a.value*b.value);}\n};\ntemplate<int MOD> std::uint64_t run(std::mt19937&\
    \ rng){\n    using K=M<MOD>;\n    using V=std::vector<K>;\n    const auto conv=[](std::span<const\
    \ K> a,std::span<const K> b){\n        V c(a.size()+b.size()-1,K(0));\n      \
    \  for(std::size_t i=0;i<a.size();++i)for(std::size_t j=0;j<b.size();++j)c[i+j]=c[i+j]+a[i]*b[j];\n\
    \        return c;\n    };\n    std::uint64_t checks=0;\n    for(int t=0;t<1550;++t){\n\
    \        const std::size_t n=rng()%112,m=rng()%(n+1);\n        V nodes(n,K(0)),a(m,K(0)),newton(m,K(0));\n\
    \        for(auto& x:nodes)x=K(int(rng()%21)-10);\n        if(t%4==0)std::fill(nodes.begin(),nodes.end(),K(1));\n\
    \        for(auto& x:a)x=K(rng()%MOD);\n        for(auto& x:newton)x=K(rng()%MOD);\n\
    \        const eez::daily::NewtonBasisPlan<K,decltype(conv)> plan(nodes,K(0),K(1),conv);\n\
    \        V f=a,want;\n        f.resize(n,K(0));\n        auto work=f;\n      \
    \  for(K x:nodes){\n            for(auto j=work.size()-1;j>0;--j)work[j-1]=work[j-1]+x*work[j];\n\
    \            want.push_back(work[0]);work.erase(work.begin());\n        }\n  \
    \      assert(plan.to_newton(a)==want && plan.to_monomial(want)==f);\n       \
    \ work.clear();\n        for(auto i=n;i--!=0;){\n            V next(work.size()+1,K(0));\n\
    \            for(std::size_t j=0;j<work.size();++j){\n                next[j]=next[j]-nodes[i]*work[j];\n\
    \                next[j+1]=next[j+1]+work[j];\n            }\n            if(i<m)next[0]=next[0]+newton[i];\n\
    \            work=std::move(next);\n        }\n        assert(plan.to_monomial(newton)==work);\n\
    \        checks+=2*n;\n    }\n    V a(1,K(0)),big(150,K(1));\n    using P=eez::daily::NewtonBasisPlan<K,decltype(conv)>;\n\
    \    try{(void)P(a,K(0),K(1),conv,0);assert(false);}catch(const std::length_error&){}\n\
    \    try{(void)P({},K(0),K(1),conv).to_newton(a);assert(false);}catch(const std::invalid_argument&){}\n\
    \    const auto broken=[](auto,auto){return V{};};\n    try{(void)eez::daily::NewtonBasisPlan<K,decltype(broken)>(big,K(0),K(1),broken);\n\
    \        assert(false);}catch(const std::length_error&){}\n    return checks;\n\
    }\nint main(){\n    std::mt19937 rng(569113);\n    std::cout<<run<2>(rng)+run<8>(rng)<<\"\
    \ direct conversion coefficients\\n\";\n}\n"
  code: "#include <cassert>\n#include <iostream>\n#include <random>\n#include \"../daily/fps/NewtonBasisPlan.hpp\"\
    \ntemplate<int MOD> struct M{\n    int value;\n    explicit M(int in):value((in%MOD+MOD)%MOD){}\n\
    \    bool operator==(const M&)const=default;\n    friend M operator+(M a,M b){return\
    \ M(a.value+b.value);}\n    friend M operator-(M a,M b){return M(a.value-b.value);}\n\
    \    friend M operator*(M a,M b){return M(a.value*b.value);}\n};\ntemplate<int\
    \ MOD> std::uint64_t run(std::mt19937& rng){\n    using K=M<MOD>;\n    using V=std::vector<K>;\n\
    \    const auto conv=[](std::span<const K> a,std::span<const K> b){\n        V\
    \ c(a.size()+b.size()-1,K(0));\n        for(std::size_t i=0;i<a.size();++i)for(std::size_t\
    \ j=0;j<b.size();++j)c[i+j]=c[i+j]+a[i]*b[j];\n        return c;\n    };\n   \
    \ std::uint64_t checks=0;\n    for(int t=0;t<1550;++t){\n        const std::size_t\
    \ n=rng()%112,m=rng()%(n+1);\n        V nodes(n,K(0)),a(m,K(0)),newton(m,K(0));\n\
    \        for(auto& x:nodes)x=K(int(rng()%21)-10);\n        if(t%4==0)std::fill(nodes.begin(),nodes.end(),K(1));\n\
    \        for(auto& x:a)x=K(rng()%MOD);\n        for(auto& x:newton)x=K(rng()%MOD);\n\
    \        const eez::daily::NewtonBasisPlan<K,decltype(conv)> plan(nodes,K(0),K(1),conv);\n\
    \        V f=a,want;\n        f.resize(n,K(0));\n        auto work=f;\n      \
    \  for(K x:nodes){\n            for(auto j=work.size()-1;j>0;--j)work[j-1]=work[j-1]+x*work[j];\n\
    \            want.push_back(work[0]);work.erase(work.begin());\n        }\n  \
    \      assert(plan.to_newton(a)==want && plan.to_monomial(want)==f);\n       \
    \ work.clear();\n        for(auto i=n;i--!=0;){\n            V next(work.size()+1,K(0));\n\
    \            for(std::size_t j=0;j<work.size();++j){\n                next[j]=next[j]-nodes[i]*work[j];\n\
    \                next[j+1]=next[j+1]+work[j];\n            }\n            if(i<m)next[0]=next[0]+newton[i];\n\
    \            work=std::move(next);\n        }\n        assert(plan.to_monomial(newton)==work);\n\
    \        checks+=2*n;\n    }\n    V a(1,K(0)),big(150,K(1));\n    using P=eez::daily::NewtonBasisPlan<K,decltype(conv)>;\n\
    \    try{(void)P(a,K(0),K(1),conv,0);assert(false);}catch(const std::length_error&){}\n\
    \    try{(void)P({},K(0),K(1),conv).to_newton(a);assert(false);}catch(const std::invalid_argument&){}\n\
    \    const auto broken=[](auto,auto){return V{};};\n    try{(void)eez::daily::NewtonBasisPlan<K,decltype(broken)>(big,K(0),K(1),broken);\n\
    \        assert(false);}catch(const std::length_error&){}\n    return checks;\n\
    }\nint main(){\n    std::mt19937 rng(569113);\n    std::cout<<run<2>(rng)+run<8>(rng)<<\"\
    \ direct conversion coefficients\\n\";\n}\n"
  dependsOn:
  - daily/fps/NewtonBasisPlan.hpp
  isVerificationFile: false
  path: tests/newton_basis_plan.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/newton_basis_plan.cpp
layout: document
redirect_from:
- /library/tests/newton_basis_plan.cpp
- /library/tests/newton_basis_plan.cpp.html
title: tests/newton_basis_plan.cpp
---
