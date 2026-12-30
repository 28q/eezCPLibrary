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
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/data-structure/BitSegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/data-structure/BitSegmentTree.hpp.html\n\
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
    \        v=w;x-=step;\n        }\n        return 0;\n    }\n};\n}\n#line 2 \"\
    tests/bit_segment_tree.cpp\"\n#include <algorithm>\n#include <array>\n#line 5\
    \ \"tests/bit_segment_tree.cpp\"\n#include <cstdint>\n#include <random>\n#include\
    \ <string>\n#include <string_view>\n#line 10 \"tests/bit_segment_tree.cpp\"\n\n\
    struct Word {\n    std::string s;\n    Word()=delete;\n    explicit Word(std::string\
    \ a):s(std::move(a)){}\n};\nWord cat(const Word& x,const Word& y){return Word(x.s+y.s);}\n\
    Word empty(){return Word(\"\");}\nconstexpr unsigned P=998244353;\nstruct Affine\
    \ {unsigned a,b; bool operator==(const Affine&)const=default;};\nAffine concat(Affine\
    \ f,Affine g){\n    return {static_cast<unsigned>(1ull*f.a*g.a%P),static_cast<unsigned>((1ull*f.b*g.a+g.b)%P)};\n\
    }\nAffine one(){return {1,0};}\nusing W=eez::fast::BitSegmentTree<Word,cat,empty>;\n\
    using A=eez::fast::BitSegmentTree<Affine,concat,one>;\n\nint main(){\n    std::mt19937\
    \ rng(20261218);\n    W zero;assert(zero.prod(0,0).s.empty());\n    auto ok=[](const\
    \ Word& x){return x.s.empty();};\n    assert(zero.max_right(0,ok)==0&&zero.min_left(0,ok)==0);\n\
    \    try{ W bad(-1); assert(false); }catch(const std::length_error&){}\n    try{\
    \ W bad((1<<29)+1); assert(false); }catch(const std::length_error&){}\n    for(int\
    \ n : {0,1,2,3,7,8,9,15,16,17,31,32,33,63,64,65,257,511,512,513,1023,1024,1025}){\n\
    \        for(int rep=0;rep<14;++rep){\n            std::string s(n,'a');\n   \
    \         std::vector<Word> v;\n            std::vector<Affine> a;\n         \
    \   for(char& x:s){\n                x='a'+rng()%4;v.emplace_back(std::string(1,x));\n\
    \                a.push_back({static_cast<unsigned>(rng()%P),static_cast<unsigned>(rng()%P)});\n\
    \            }\n            W t(v);A u(a);\n            for(int k=0;k<500;++k){\n\
    \                unsigned l=rng()%(n+1),r=rng()%(n+1);if(l>r)std::swap(l,r);\n\
    \                if(n&&k%4==0){\n                    unsigned i=rng()%n;\n   \
    \                 s[i]='a'+rng()%4;t.set(i,Word(std::string(1,s[i])));\n     \
    \               a[i]={k%16?static_cast<unsigned>(rng()%P):0u,static_cast<unsigned>(rng()%P)};\n\
    \                    u.set(i,a[i]);assert(t.get(i).s[0]==s[i]&&u.get(i)==a[i]);\n\
    \                }\n                assert(t.all_prod().s==s&&t.prod(l,r).s==s.substr(l,r-l));\n\
    \                auto f=u.prod(l,r);\n                for(unsigned arg:{0u,1u,73u}){\n\
    \                    unsigned y=arg;\n                    for(unsigned i=l;i<r;++i)y=(1ull*a[i].a*y+a[i].b)%P;\n\
    \                    assert((1ull*f.a*arg+f.b)%P==y);\n                }\n   \
    \             const unsigned len=1+rng()%13;\n                std::string p=s.substr(l,len),q=s.substr(r-std::min<unsigned>(r,len),std::min<unsigned>(r,len));\n\
    \                if(!p.empty()&&k%3==0)p[rng()%p.size()]='z';\n              \
    \  if(!q.empty()&&k%3==0)q[rng()%q.size()]='z';\n                const auto pr=[&](const\
    \ Word& z){return p.starts_with(z.s);};\n                const auto pl=[&](const\
    \ Word& z){return q.ends_with(z.s);};\n                unsigned x=l,y=r;\n   \
    \             while(x<static_cast<unsigned>(n)&&x-l<p.size()&&s[x]==p[x-l])++x;\n\
    \                while(y&&r-y<q.size()&&s[y-1]==q[q.size()-1-(r-y)])--y;\n   \
    \             assert(t.max_right(l,pr)==static_cast<int>(x));\n              \
    \  assert(t.min_left(r,pl)==static_cast<int>(y));\n            }\n        }\n\
    \    }\n}\n"
  code: "#include \"../fast/data-structure/BitSegmentTree.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cassert>\n#include <cstdint>\n#include <random>\n\
    #include <string>\n#include <string_view>\n#include <vector>\n\nstruct Word {\n\
    \    std::string s;\n    Word()=delete;\n    explicit Word(std::string a):s(std::move(a)){}\n\
    };\nWord cat(const Word& x,const Word& y){return Word(x.s+y.s);}\nWord empty(){return\
    \ Word(\"\");}\nconstexpr unsigned P=998244353;\nstruct Affine {unsigned a,b;\
    \ bool operator==(const Affine&)const=default;};\nAffine concat(Affine f,Affine\
    \ g){\n    return {static_cast<unsigned>(1ull*f.a*g.a%P),static_cast<unsigned>((1ull*f.b*g.a+g.b)%P)};\n\
    }\nAffine one(){return {1,0};}\nusing W=eez::fast::BitSegmentTree<Word,cat,empty>;\n\
    using A=eez::fast::BitSegmentTree<Affine,concat,one>;\n\nint main(){\n    std::mt19937\
    \ rng(20261218);\n    W zero;assert(zero.prod(0,0).s.empty());\n    auto ok=[](const\
    \ Word& x){return x.s.empty();};\n    assert(zero.max_right(0,ok)==0&&zero.min_left(0,ok)==0);\n\
    \    try{ W bad(-1); assert(false); }catch(const std::length_error&){}\n    try{\
    \ W bad((1<<29)+1); assert(false); }catch(const std::length_error&){}\n    for(int\
    \ n : {0,1,2,3,7,8,9,15,16,17,31,32,33,63,64,65,257,511,512,513,1023,1024,1025}){\n\
    \        for(int rep=0;rep<14;++rep){\n            std::string s(n,'a');\n   \
    \         std::vector<Word> v;\n            std::vector<Affine> a;\n         \
    \   for(char& x:s){\n                x='a'+rng()%4;v.emplace_back(std::string(1,x));\n\
    \                a.push_back({static_cast<unsigned>(rng()%P),static_cast<unsigned>(rng()%P)});\n\
    \            }\n            W t(v);A u(a);\n            for(int k=0;k<500;++k){\n\
    \                unsigned l=rng()%(n+1),r=rng()%(n+1);if(l>r)std::swap(l,r);\n\
    \                if(n&&k%4==0){\n                    unsigned i=rng()%n;\n   \
    \                 s[i]='a'+rng()%4;t.set(i,Word(std::string(1,s[i])));\n     \
    \               a[i]={k%16?static_cast<unsigned>(rng()%P):0u,static_cast<unsigned>(rng()%P)};\n\
    \                    u.set(i,a[i]);assert(t.get(i).s[0]==s[i]&&u.get(i)==a[i]);\n\
    \                }\n                assert(t.all_prod().s==s&&t.prod(l,r).s==s.substr(l,r-l));\n\
    \                auto f=u.prod(l,r);\n                for(unsigned arg:{0u,1u,73u}){\n\
    \                    unsigned y=arg;\n                    for(unsigned i=l;i<r;++i)y=(1ull*a[i].a*y+a[i].b)%P;\n\
    \                    assert((1ull*f.a*arg+f.b)%P==y);\n                }\n   \
    \             const unsigned len=1+rng()%13;\n                std::string p=s.substr(l,len),q=s.substr(r-std::min<unsigned>(r,len),std::min<unsigned>(r,len));\n\
    \                if(!p.empty()&&k%3==0)p[rng()%p.size()]='z';\n              \
    \  if(!q.empty()&&k%3==0)q[rng()%q.size()]='z';\n                const auto pr=[&](const\
    \ Word& z){return p.starts_with(z.s);};\n                const auto pl=[&](const\
    \ Word& z){return q.ends_with(z.s);};\n                unsigned x=l,y=r;\n   \
    \             while(x<static_cast<unsigned>(n)&&x-l<p.size()&&s[x]==p[x-l])++x;\n\
    \                while(y&&r-y<q.size()&&s[y-1]==q[q.size()-1-(r-y)])--y;\n   \
    \             assert(t.max_right(l,pr)==static_cast<int>(x));\n              \
    \  assert(t.min_left(r,pl)==static_cast<int>(y));\n            }\n        }\n\
    \    }\n}\n"
  dependsOn:
  - fast/data-structure/BitSegmentTree.hpp
  isVerificationFile: false
  path: tests/bit_segment_tree.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/bit_segment_tree.cpp
layout: document
redirect_from:
- /library/tests/bit_segment_tree.cpp
- /library/tests/bit_segment_tree.cpp.html
title: tests/bit_segment_tree.cpp
---
