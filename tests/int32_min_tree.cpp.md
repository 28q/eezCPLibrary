---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/data-structure/Int32MinTree.hpp
    title: "\u7B26\u53F7\u4ED8\u304D32\u30D3\u30C3\u30C8\u5217\u306E\u70B9\u4EE3\u5165\
      \u30FB\u533A\u9593\u6700\u5C0F\u5024\u30FB\u95BE\u5024\u63A2\u7D22\uFF08AVX2\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/data-structure/Int32MinTree.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/data-structure/Int32MinTree.hpp.html\n\
    #ifndef __AVX2__\n#error \"Int32MinTree requires AVX2 (-mavx2).\"\n#endif\n#include\
    \ <bit>\n#include <cassert>\n#include <climits>\n#include <stdexcept>\n#include\
    \ <immintrin.h>\n#include <utility>\n#include <vector>\nnamespace eez::fast {\n\
    class Int32MinTree {\n    static_assert(sizeof(int)==4);\n    struct alignas(32)\
    \ Group { int x[8]; };\n    using V=__m256i;\n    int n_;\n    std::vector<std::vector<Group>>\
    \ a_;\n    static V inf(){return _mm256_set1_epi32(INT_MAX);}\n    static V load(const\
    \ Group& g){return _mm256_load_si256(reinterpret_cast<const V*>(&g));}\n    static\
    \ int horizontal(V x){\n        __m128i v=_mm_min_epi32(_mm256_castsi256_si128(x),_mm256_extracti128_si256(x,1));\n\
    \        v=_mm_min_epi32(v,_mm_shuffle_epi32(v,0x4e));\n        v=_mm_min_epi32(v,_mm_shuffle_epi32(v,0xb1));\n\
    \        return _mm_cvtsi128_si32(v);\n    }\n    static V clip(V x,int lo,int\
    \ hi){\n        const auto i=_mm256_setr_epi32(0,1,2,3,4,5,6,7);\n        auto\
    \ ok=_mm256_and_si256(_mm256_cmpgt_epi32(i,_mm256_set1_epi32(lo-1)),\n       \
    \                         _mm256_cmpgt_epi32(_mm256_set1_epi32(hi),i));\n    \
    \    return _mm256_blendv_epi8(inf(),x,ok);\n    }\n    static unsigned less(V\
    \ x,V threshold){return static_cast<unsigned>(_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(threshold,x))));}\n\
    \    static std::vector<Group> filled(unsigned n){\n        Group g{};\n     \
    \   _mm256_store_si256(reinterpret_cast<V*>(&g),inf());\n        return std::vector<Group>(n,g);\n\
    \    }\n    int descend(unsigned h,unsigned node,V bound,bool left)const {\n \
    \       while(h){\n            const unsigned b=less(load(a_[--h][node]),bound);\n\
    \            node=node*8+(left?std::countr_zero(b):std::bit_width(b)-1);\n   \
    \     }\n        return static_cast<int>(node);\n    }\npublic:\n    explicit\
    \ Int32MinTree(const std::vector<int>& v={}):n_(0){\n        if(v.size()>static_cast<unsigned>(INT_MAX))\
    \ throw std::length_error(\"Int32MinTree size\");\n        n_=static_cast<int>(v.size());\n\
    \        unsigned g=(v.size()+7)/8;\n        if(!g)return;\n        a_.push_back(filled(g));\n\
    \        for(unsigned i=0;i<v.size();++i)a_[0][i/8].x[i%8]=v[i];\n        while(g>1){\n\
    \            auto next=filled((g+7)/8);\n            for(unsigned i=0;i<g;++i)next[i/8].x[i%8]=horizontal(load(a_.back()[i]));\n\
    \            g=(g+7)/8;\n            a_.push_back(std::move(next));\n        }\n\
    \        top_=horizontal(load(a_.back()[0]));\n    }\n    int get(int i)const\
    \ {assert(0<=i&&i<n_);return a_[0][i/8].x[i%8];}\n    int all_prod()const{return\
    \ top_;}\n    void set(int i,int x){\n        assert(0<=i&&i<n_);\n        unsigned\
    \ p=i;\n        for(unsigned h=0;h<a_.size();++h){\n            auto& g=a_[h][p/8];\n\
    \            const int old=g.x[p%8];\n            if(old==x)return;\n        \
    \    g.x[p%8]=x;p/=8;\n            const bool last=h+1==a_.size();\n         \
    \   const int mn=last?top_:a_[h+1][p/8].x[p%8];\n            // If neither value\
    \ contributes to the minimum, no ancestor changes.\n            if(x>=mn&&old>mn)return;\n\
    \            x=x<mn?x:horizontal(load(g));\n        }\n        top_=x;\n    }\n\
    \    int prod(int l,int r)const {\n        assert(0<=l&&l<=r&&r<=n_);\n      \
    \  if(l==r)return INT_MAX;\n        if(l+1==r)return get(l);\n        V v=inf();\n\
    \        unsigned x=l,y=r;\n        // Carry only complete groups up; accumulate\
    \ fringe lanes in one vector.\n        for(unsigned h=0;x<y;++h){\n          \
    \  const auto& a=a_[h];\n            if(x/8==(y-1)/8){\n                v=_mm256_min_epi32(v,clip(load(a[x/8]),x%8,(y-1)%8+1));\n\
    \                break;\n            }\n            if(x%8)v=_mm256_min_epi32(v,clip(load(a[x/8]),x%8,8));\n\
    \            if(y%8)v=_mm256_min_epi32(v,clip(load(a[y/8]),0,y%8));\n        \
    \    x=(x+7)/8;y/=8;\n        }\n        return horizontal(v);\n    }\n    //\
    \ Smallest i>=l with a[i]<bound, n if none.\n    int first_less(int l,int bound)const{\n\
    \        assert(0<=l&&l<=n_);\n        if(l==n_)return n_;\n        auto b=_mm256_set1_epi32(bound);\n\
    \        unsigned x=l;\n        for(unsigned h=0;h<a_.size();++h){\n         \
    \   auto& a=a_[h];\n            if(x/8>=a.size())break;\n            if(unsigned\
    \ mask=less(load(a[x/8]),b)&(255u<<(x%8)))return descend(h,(x&~7u)+std::countr_zero(mask),b,true);\n\
    \            x=x/8+1;\n        }\n        return n_;\n    }\n    // Largest i<r\
    \ with a[i]<bound, -1 if none.\n    int last_less(int r,int bound)const{\n   \
    \     assert(0<=r&&r<=n_);\n        auto b=_mm256_set1_epi32(bound);\n       \
    \ unsigned x=r;\n        for(unsigned h=0;x;++h){\n            auto& a=a_[h];\n\
    \            const unsigned p=(x-1)/8, k=(x-1)%8+1;\n            if(unsigned mask=less(load(a[p]),b)&((1u<<k)-1))return\
    \ descend(h,p*8+std::bit_width(mask)-1,b,false);\n            x=p;\n        }\n\
    \        return -1;\n    }\nprivate:\n    int top_=INT_MAX;\n};\n}\n#line 2 \"\
    tests/int32_min_tree.cpp\"\n#include <algorithm>\n#line 5 \"tests/int32_min_tree.cpp\"\
    \n#include <random>\n#line 7 \"tests/int32_min_tree.cpp\"\n\nusing T=eez::fast::Int32MinTree;\n\
    int main(){\n    std::mt19937 rng(20261218);\n    for(int n : {0,1,2,7,8,9,15,16,17,63,64,65,127,511,512,513,4095,4096,4097,131073}){\n\
    \        for(int rep=0;rep<(n>4097?1:15);++rep){\n            std::vector<int>\
    \ a(n);\n            for(int& x:a)x=rep%3==0?0:rep%3==1?static_cast<int>(rng()):INT_MAX;\n\
    \            T t(a);\n            const auto bound=[&](int k){\n             \
    \   if(k%5==0)return INT_MAX;\n                if(k%5==1)return INT_MIN;\n   \
    \             if(k%5==2)return 0;\n                if(k%5==3)return INT_MIN+10007;\n\
    \                return static_cast<int>(rng());\n            };\n           \
    \ for(int k=0;k<(n>4097?350:700);++k){\n                int l=rng()%(n+1),r=rng()%(n+1);if(l>r)std::swap(l,r);\n\
    \                if(n&&k%3!=1){\n                    int i=rep%3==0?n/2:rng()%n;\n\
    \                    t.set(i,a[i]=bound(k));assert(t.get(i)==a[i]);\n        \
    \        }\n                const auto min=[](auto b,auto e){return b==e?INT_MAX:*std::min_element(b,e);};\n\
    \                assert(t.prod(l,r)==min(a.begin()+l,a.begin()+r));\n        \
    \        if(k%7==0)assert(t.all_prod()==min(a.begin(),a.end()));\n           \
    \     int x=l,y=r-1,lim=bound(k+1);\n                while(x<n&&a[x]>=lim)++x;\n\
    \                while(y>=0&&a[y]>=lim)--y;\n                assert(x==t.first_less(l,lim)&&y==t.last_less(r,lim));\n\
    \            }\n        }\n    }\n}\n"
  code: "#include \"../fast/data-structure/Int32MinTree.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <climits>\n#include <random>\n#include <vector>\n\
    \nusing T=eez::fast::Int32MinTree;\nint main(){\n    std::mt19937 rng(20261218);\n\
    \    for(int n : {0,1,2,7,8,9,15,16,17,63,64,65,127,511,512,513,4095,4096,4097,131073}){\n\
    \        for(int rep=0;rep<(n>4097?1:15);++rep){\n            std::vector<int>\
    \ a(n);\n            for(int& x:a)x=rep%3==0?0:rep%3==1?static_cast<int>(rng()):INT_MAX;\n\
    \            T t(a);\n            const auto bound=[&](int k){\n             \
    \   if(k%5==0)return INT_MAX;\n                if(k%5==1)return INT_MIN;\n   \
    \             if(k%5==2)return 0;\n                if(k%5==3)return INT_MIN+10007;\n\
    \                return static_cast<int>(rng());\n            };\n           \
    \ for(int k=0;k<(n>4097?350:700);++k){\n                int l=rng()%(n+1),r=rng()%(n+1);if(l>r)std::swap(l,r);\n\
    \                if(n&&k%3!=1){\n                    int i=rep%3==0?n/2:rng()%n;\n\
    \                    t.set(i,a[i]=bound(k));assert(t.get(i)==a[i]);\n        \
    \        }\n                const auto min=[](auto b,auto e){return b==e?INT_MAX:*std::min_element(b,e);};\n\
    \                assert(t.prod(l,r)==min(a.begin()+l,a.begin()+r));\n        \
    \        if(k%7==0)assert(t.all_prod()==min(a.begin(),a.end()));\n           \
    \     int x=l,y=r-1,lim=bound(k+1);\n                while(x<n&&a[x]>=lim)++x;\n\
    \                while(y>=0&&a[y]>=lim)--y;\n                assert(x==t.first_less(l,lim)&&y==t.last_less(r,lim));\n\
    \            }\n        }\n    }\n}\n"
  dependsOn:
  - fast/data-structure/Int32MinTree.hpp
  isVerificationFile: false
  path: tests/int32_min_tree.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/int32_min_tree.cpp
layout: document
redirect_from:
- /library/tests/int32_min_tree.cpp
- /library/tests/int32_min_tree.cpp.html
title: tests/int32_min_tree.cpp
---
