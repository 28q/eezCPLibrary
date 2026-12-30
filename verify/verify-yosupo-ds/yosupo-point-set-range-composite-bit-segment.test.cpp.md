---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/data-structure/BitSegmentTree.hpp
    title: "\u70B9\u4EE3\u5165\u30FB\u975E\u53EF\u63DB\u533A\u9593\u7A4D\u30FB\u5883\
      \u754C\u63A2\u7D22\uFF08\u30D3\u30C3\u30C8\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\
      \uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/point_set_range_composite
    links:
    - https://judge.yosupo.jp/problem/point_set_range_composite
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/yosupo-point-set-range-composite-bit-segment.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/point_set_range_composite\"\
    \n#line 2 \"fast/data-structure/BitSegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/data-structure/BitSegmentTree.hpp.html\n\
    #include <bit>\n#include <cassert>\n#include <stdexcept>\n#include <vector>\n\
    namespace eez::fast {\ntemplate<class S, auto Op, auto Identity>\nclass BitSegmentTree\
    \ {\n    int n_, base_;\n    std::vector<S> a_;\n    static int base_for(std::size_t\
    \ n) {\n        if(n > (1u<<29)) throw std::length_error(\"BitSegmentTree size\"\
    );\n        return static_cast<int>(std::bit_ceil(static_cast<unsigned>(n)));\n\
    \    }\n\n    // The first candidate node is known to fail. Descend, consuming\
    \ good siblings.\n    int search_down(int p, S& v, auto& f, bool left) const {\n\
    \        while(p<base_){\n            int q=p*2+!left;\n            auto w=left?Op(v,a_[q]):Op(a_[q],v);\n\
    \            if(f(w)){v=w;q^=1;}\n            p=q;\n        }\n        return\
    \ p-base_+!left;\n    }\npublic:\n    explicit BitSegmentTree(int n=0):n_(n),base_(base_for(static_cast<unsigned>(n))),a_(2u*base_,Identity())\
    \ {}\n    explicit BitSegmentTree(const std::vector<S>& v)\n        :n_(0),base_(base_for(v.size())),a_(2u*base_,Identity())\
    \ {\n        n_=static_cast<int>(v.size());\n        for(int i=0;i<n_;++i)a_[base_+i]=v[i];\n\
    \        for(int p=base_-1;p;--p)a_[p]=Op(a_[p*2],a_[p*2+1]);\n    }\n    void\
    \ set(int i,S x){\n        assert(0<=i&&i<n_);\n        int p=base_+i;\n     \
    \   a_[p]=x;\n        for(p>>=1;p;p>>=1)a_[p]=Op(a_[p*2],a_[p*2+1]);\n    }\n\
    \    S get(int i)const{assert(0<=i&&i<n_);return a_[base_+i];}\n    S all_prod()const{return\
    \ a_[1];}\n    S prod(int l,int r)const{\n        assert(0<=l&&l<=r&&r<=n_);\n\
    \        if(l==r)return Identity();\n        const auto len=static_cast<unsigned>(r-l);\n\
    \        if(std::has_single_bit(len) && (static_cast<unsigned>(l)&(len-1))==0)\n\
    \            return a_[(base_+l)>>std::countr_zero(len)];\n        // Split at\
    \ the least common ancestor. Consume the two disjoint covers\n        // from\
    \ the outside in, skipping zero bits of their lengths.\n        const auto half=std::bit_floor(static_cast<unsigned>(l^(r-1)));\n\
    \        const auto mid=static_cast<unsigned>(r-1)&~(half-1);\n        auto x=mid-l,y=r-mid;\n\
    \        const auto p=static_cast<unsigned>(base_+l-1), q=static_cast<unsigned>(base_+r);\n\
    \        S vl=a_[(p>>std::countr_zero(x))+1], vr=a_[(q>>std::countr_zero(y))-1];\n\
    \        x&=x-1; y&=y-1;\n        while(x){vl=Op(vl,a_[(p>>std::countr_zero(x))+1]);x&=x-1;}\n\
    \        while(y){vr=Op(a_[(q>>std::countr_zero(y))-1],vr);y&=y-1;}\n        return\
    \ Op(vl,vr);\n    }\n    int max_right(int l,auto f)const{\n        assert(0<=l&&l<=n_&&f(Identity()));\n\
    \        if(l==n_)return n_;\n        auto v=Identity();\n        for(unsigned\
    \ x=static_cast<unsigned>(base_+l); x<2u*base_; ){\n            auto step=x&(~x+1);\n\
    \            const int p=x>>std::countr_zero(step);\n            auto w=Op(v,a_[p]);\n\
    \            if(!f(w))return search_down(p,v,f,true);\n            v=w;x+=step;\n\
    \        }\n        return n_;\n    }\n    int min_left(int r,auto f)const{\n\
    \        assert(0<=r&&r<=n_&&f(Identity()));\n        auto v=Identity();\n   \
    \     for(unsigned x=static_cast<unsigned>(r); x; ){\n            auto step=x&(~x+1);\n\
    \            const int p=((base_+x)>>std::countr_zero(step))-1;\n            auto\
    \ w=Op(a_[p],v);\n            if(!f(w))return search_down(p,v,f,false);\n    \
    \        v=w;x-=step;\n        }\n        return 0;\n    }\n};\n}\n#line 3 \"\
    verify/verify-yosupo-ds/yosupo-point-set-range-composite-bit-segment.test.cpp\"\
    \n#include <iostream>\n#line 5 \"verify/verify-yosupo-ds/yosupo-point-set-range-composite-bit-segment.test.cpp\"\
    \nstruct Affine{unsigned a,b;};\nconstexpr unsigned P=998244353;\nAffine concat(Affine\
    \ f,Affine g){\n    return {static_cast<unsigned>(1ull*f.a*g.a%P),static_cast<unsigned>((1ull*f.b*g.a+g.b)%P)};\n\
    }\nAffine identity(){return {1,0};}\nint main(){\n    std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n\
    \    int n,q;std::cin>>n>>q;\n    std::vector<Affine> a(n);\n    for(auto& f:a)std::cin>>f.a>>f.b;\n\
    \    eez::fast::BitSegmentTree<Affine,concat,identity> tree(a);\n    while(q--){\n\
    \        int t,l;unsigned r,x;std::cin>>t>>l>>r>>x;\n        if(!t)tree.set(l,{r,x});\n\
    \        else{const auto f=tree.prod(l,static_cast<int>(r));std::cout<<(1ull*x*f.a+f.b)%P<<'\\\
    n';}\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/point_set_range_composite\"\
    \n#include \"../../fast/data-structure/BitSegmentTree.hpp\"\n#include <iostream>\n\
    #include <vector>\nstruct Affine{unsigned a,b;};\nconstexpr unsigned P=998244353;\n\
    Affine concat(Affine f,Affine g){\n    return {static_cast<unsigned>(1ull*f.a*g.a%P),static_cast<unsigned>((1ull*f.b*g.a+g.b)%P)};\n\
    }\nAffine identity(){return {1,0};}\nint main(){\n    std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n\
    \    int n,q;std::cin>>n>>q;\n    std::vector<Affine> a(n);\n    for(auto& f:a)std::cin>>f.a>>f.b;\n\
    \    eez::fast::BitSegmentTree<Affine,concat,identity> tree(a);\n    while(q--){\n\
    \        int t,l;unsigned r,x;std::cin>>t>>l>>r>>x;\n        if(!t)tree.set(l,{r,x});\n\
    \        else{const auto f=tree.prod(l,static_cast<int>(r));std::cout<<(1ull*x*f.a+f.b)%P<<'\\\
    n';}\n    }\n}\n"
  dependsOn:
  - fast/data-structure/BitSegmentTree.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-point-set-range-composite-bit-segment.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-point-set-range-composite-bit-segment.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-point-set-range-composite-bit-segment.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-point-set-range-composite-bit-segment.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-point-set-range-composite-bit-segment.test.cpp
---
