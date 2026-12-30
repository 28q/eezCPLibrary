---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/data-structure/BitSegmentTree.hpp
    title: "\u70B9\u4EE3\u5165\u30FB\u975E\u53EF\u63DB\u533A\u9593\u7A4D\u30FB\u5883\
      \u754C\u63A2\u7D22\uFF08\u30D3\u30C3\u30C8\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\
      \uFF09"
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
    fast/data-structure/Int32MinTree.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/data-structure/Int32MinTree.hpp.html\n\
    #ifndef __AVX2__\n#error \"Int32MinTree requires AVX2 (-mavx2).\"\n#endif\n#line\
    \ 8 \"fast/data-structure/Int32MinTree.hpp\"\n#include <climits>\n#line 10 \"\
    fast/data-structure/Int32MinTree.hpp\"\n#include <immintrin.h>\n#include <utility>\n\
    #line 13 \"fast/data-structure/Int32MinTree.hpp\"\nnamespace eez::fast {\nclass\
    \ Int32MinTree {\n    static_assert(sizeof(int)==4);\n    struct alignas(32) Group\
    \ { int x[8]; };\n    using V=__m256i;\n    int n_;\n    std::vector<std::vector<Group>>\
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
    \        return -1;\n    }\nprivate:\n    int top_=INT_MAX;\n};\n}\n#line 3 \"\
    benchmarks/point_segment_trees.cpp\"\n#include <atcoder/segtree>\n#include <algorithm>\n\
    #include <array>\n#line 7 \"benchmarks/point_segment_trees.cpp\"\n#include <type_traits>\n\
    #include <chrono>\n#include <cstdio>\n#include <cstdlib>\n#include <random>\n\
    #include <string>\n#line 14 \"benchmarks/point_segment_trees.cpp\"\nstruct Aff\
    \ { unsigned a,b; };\nAff op(Aff x,Aff y){constexpr unsigned P=998244353;return\
    \ {\n    static_cast<unsigned>(1ull*x.a*y.a%P),\n    static_cast<unsigned>((1ull*x.b*y.a+y.b)%P)};}\n\
    Aff id(){return {1,0};}\nint mn(int a,int b){return std::min(a,b);}\nint inf(){return\
    \ INT_MAX;}\nusing inttree=atcoder::segtree<int,mn,inf>;\nusing bitint=eez::fast::BitSegmentTree<int,mn,inf>;\n\
    using acctree=atcoder::segtree<Aff,op,id>;\nusing bitacc=eez::fast::BitSegmentTree<Aff,op,id>;\n\
    using simd=eez::fast::Int32MinTree;\nunsigned long long hashval(Aff a){return\
    \ (1ull*a.a<<32)|a.b;}\nunsigned long long hashval(int a){return static_cast<unsigned>(a);}\n\
    template<class T> T val(unsigned a,unsigned b);\ntemplate<> Aff val<Aff>(unsigned\
    \ a,unsigned b){return{a%998244353,b%998244353};}\ntemplate<> int val<int>(unsigned\
    \ a, unsigned){return static_cast<int>(a);}\nstruct Q{int l,r;unsigned a,b;int\
    \ type;};\nusing C=std::chrono::steady_clock;\ntemplate<class F> auto run(F fn){\n\
    \    auto t=C::now();auto h=fn();\n    return std::pair{std::chrono::duration<double>(C::now()-t).count(),h};\n\
    }\ntemplate<class Tree,class T>\nauto operate(const std::vector<T>& v,const std::vector<Q>&\
    \ ts,std::vector<unsigned long long>& output){\n    auto t0=C::now();Tree tree(v);\
    \ double build=std::chrono::duration<double>(C::now()-t0).count();\n    auto [time,h]=run([&]{\n\
    \        unsigned long long check=0;\n        int oi=0;\n        for(auto q:ts){\n\
    \            if(q.type==0){tree.set(q.l,val<T>(q.a,q.b));}\n            else if(q.type==1){auto\
    \ x=hashval(tree.prod(q.l,q.r));output[oi++]=x;check+=x;}\n            else if\
    \ constexpr(std::is_same_v<T,int>){\n                if(q.type==2){\n        \
    \            int lim=static_cast<int>(q.a),x=0;\n                    if constexpr\
    \ (std::is_same_v<Tree,simd>)x=tree.first_less(q.l,lim);\n                   \
    \ else x=tree.max_right(q.l,[&](int y){return y>=lim;});\n                   \
    \ output[oi++]=x;check+=x;\n                }else{\n                    int lim=static_cast<int>(q.a),x=0;\n\
    \                    if constexpr (std::is_same_v<Tree,simd>)x=tree.last_less(q.r,lim)+1;\n\
    \                    else x=tree.min_left(q.r,[&](int y){return y>=lim;});\n \
    \                   output[oi++]=x;check+=x;\n                }\n            }\n\
    \        }\n        return check;\n    });\n    return std::array{build,time,static_cast<double>(h&0xffffu)};\n\
    }\nint main(int argc,char**argv){\n    if(argc<5)return 2;\n    int n=std::atoi(argv[1]),ops=std::atoi(argv[2]),updates=std::atoi(argv[3]);\n\
    \    std::string mode=argv[4];int seed=argc>5?std::atoi(argv[5]):3;\n    std::mt19937\
    \ rng(seed);\n    std::vector<Aff> av(n);std::vector<int> mv(n);\n    for(int\
    \ i=0;i<n;++i){auto a=rng(),b=rng();av[i]=val<Aff>(a,b);mv[i]=val<int>(a,b);}\n\
    \    bool bad=mode==\"minimum\",search=mode==\"search\"||mode==\"hit\";\n    if(bad)\
    \ std::fill(mv.begin(),mv.end(),0);\n    std::uniform_int_distribution<int> any(0,n-1);std::vector<Q>\
    \ qs;qs.reserve(ops);\n    for(int i=0;i<ops;++i){\n        int l=any(rng),r=any(rng);if(l>r)std::swap(l,r);\n\
    \        ++r;\n        bool u=(rng()%100)<static_cast<unsigned>(updates);\n  \
    \      int type=u?0:1;\n        if(mode==\"short\")r=std::min(n,l+1+static_cast<int>(rng()%32));\n\
    \        if(mode==\"prefix\")l=0;\n        if(mode==\"dyadic\"){int k=rng()%std::max(1,static_cast<int>(std::bit_width(static_cast<unsigned>(n)))-1);l=(l>>k)<<k;r=std::min(n,l+(1<<k));}\n\
    \        auto a=static_cast<unsigned>(rng()),b=static_cast<unsigned>(rng());\n\
    \        if(u){l=any(rng);if(bad)l=n/2,a=(i&1)?0u:static_cast<unsigned>(-i-1);}\n\
    \        else if (search){type=2+(rng()%2);if(mode==\"search\")a=static_cast<unsigned>(INT_MIN+(rng()%0x4000));}\n\
    \        qs.push_back({l,r,a,b,type});\n    }\n    std::array<std::vector<unsigned\
    \ long long>,5> output;\n    for(auto& o:output)o.resize(ops);\n    std::array<std::array<double,3>,5>\
    \ times{};\n    const bool affine=!search&&!bad;\n    for(int j=0;j<5;++j){\n\
    \        switch((seed+j)%5){\n            case 0: if(affine)times[0]=operate<acctree>(av,qs,output[0]);break;\n\
    \            case 1: if(affine)times[1]=operate<bitacc>(av,qs,output[1]);break;\n\
    \            case 2: times[2]=operate<inttree>(mv,qs,output[2]);break;\n     \
    \       case 3: times[3]=operate<bitint>(mv,qs,output[3]);break;\n           \
    \ case 4: times[4]=operate<simd>(mv,qs,output[4]);break;\n        }\n    }\n \
    \   if((affine&&output[0]!=output[1])||output[2]!=output[3]||output[2]!=output[4])std::abort();\n\
    \    std::printf(\"%d,%d,%d,%s,%d\",n,ops,updates,mode.c_str(),seed);\n    for(auto\
    \ row:times)std::printf(\",%.9f,%.9f\",row[0],row[1]);\n    std::printf(\"\\n\"\
    );\n}\n"
  code: "#include \"../fast/data-structure/BitSegmentTree.hpp\"\n#include \"../fast/data-structure/Int32MinTree.hpp\"\
    \n#include <atcoder/segtree>\n#include <algorithm>\n#include <array>\n#include\
    \ <climits>\n#include <type_traits>\n#include <chrono>\n#include <cstdio>\n#include\
    \ <cstdlib>\n#include <random>\n#include <string>\n#include <vector>\nstruct Aff\
    \ { unsigned a,b; };\nAff op(Aff x,Aff y){constexpr unsigned P=998244353;return\
    \ {\n    static_cast<unsigned>(1ull*x.a*y.a%P),\n    static_cast<unsigned>((1ull*x.b*y.a+y.b)%P)};}\n\
    Aff id(){return {1,0};}\nint mn(int a,int b){return std::min(a,b);}\nint inf(){return\
    \ INT_MAX;}\nusing inttree=atcoder::segtree<int,mn,inf>;\nusing bitint=eez::fast::BitSegmentTree<int,mn,inf>;\n\
    using acctree=atcoder::segtree<Aff,op,id>;\nusing bitacc=eez::fast::BitSegmentTree<Aff,op,id>;\n\
    using simd=eez::fast::Int32MinTree;\nunsigned long long hashval(Aff a){return\
    \ (1ull*a.a<<32)|a.b;}\nunsigned long long hashval(int a){return static_cast<unsigned>(a);}\n\
    template<class T> T val(unsigned a,unsigned b);\ntemplate<> Aff val<Aff>(unsigned\
    \ a,unsigned b){return{a%998244353,b%998244353};}\ntemplate<> int val<int>(unsigned\
    \ a, unsigned){return static_cast<int>(a);}\nstruct Q{int l,r;unsigned a,b;int\
    \ type;};\nusing C=std::chrono::steady_clock;\ntemplate<class F> auto run(F fn){\n\
    \    auto t=C::now();auto h=fn();\n    return std::pair{std::chrono::duration<double>(C::now()-t).count(),h};\n\
    }\ntemplate<class Tree,class T>\nauto operate(const std::vector<T>& v,const std::vector<Q>&\
    \ ts,std::vector<unsigned long long>& output){\n    auto t0=C::now();Tree tree(v);\
    \ double build=std::chrono::duration<double>(C::now()-t0).count();\n    auto [time,h]=run([&]{\n\
    \        unsigned long long check=0;\n        int oi=0;\n        for(auto q:ts){\n\
    \            if(q.type==0){tree.set(q.l,val<T>(q.a,q.b));}\n            else if(q.type==1){auto\
    \ x=hashval(tree.prod(q.l,q.r));output[oi++]=x;check+=x;}\n            else if\
    \ constexpr(std::is_same_v<T,int>){\n                if(q.type==2){\n        \
    \            int lim=static_cast<int>(q.a),x=0;\n                    if constexpr\
    \ (std::is_same_v<Tree,simd>)x=tree.first_less(q.l,lim);\n                   \
    \ else x=tree.max_right(q.l,[&](int y){return y>=lim;});\n                   \
    \ output[oi++]=x;check+=x;\n                }else{\n                    int lim=static_cast<int>(q.a),x=0;\n\
    \                    if constexpr (std::is_same_v<Tree,simd>)x=tree.last_less(q.r,lim)+1;\n\
    \                    else x=tree.min_left(q.r,[&](int y){return y>=lim;});\n \
    \                   output[oi++]=x;check+=x;\n                }\n            }\n\
    \        }\n        return check;\n    });\n    return std::array{build,time,static_cast<double>(h&0xffffu)};\n\
    }\nint main(int argc,char**argv){\n    if(argc<5)return 2;\n    int n=std::atoi(argv[1]),ops=std::atoi(argv[2]),updates=std::atoi(argv[3]);\n\
    \    std::string mode=argv[4];int seed=argc>5?std::atoi(argv[5]):3;\n    std::mt19937\
    \ rng(seed);\n    std::vector<Aff> av(n);std::vector<int> mv(n);\n    for(int\
    \ i=0;i<n;++i){auto a=rng(),b=rng();av[i]=val<Aff>(a,b);mv[i]=val<int>(a,b);}\n\
    \    bool bad=mode==\"minimum\",search=mode==\"search\"||mode==\"hit\";\n    if(bad)\
    \ std::fill(mv.begin(),mv.end(),0);\n    std::uniform_int_distribution<int> any(0,n-1);std::vector<Q>\
    \ qs;qs.reserve(ops);\n    for(int i=0;i<ops;++i){\n        int l=any(rng),r=any(rng);if(l>r)std::swap(l,r);\n\
    \        ++r;\n        bool u=(rng()%100)<static_cast<unsigned>(updates);\n  \
    \      int type=u?0:1;\n        if(mode==\"short\")r=std::min(n,l+1+static_cast<int>(rng()%32));\n\
    \        if(mode==\"prefix\")l=0;\n        if(mode==\"dyadic\"){int k=rng()%std::max(1,static_cast<int>(std::bit_width(static_cast<unsigned>(n)))-1);l=(l>>k)<<k;r=std::min(n,l+(1<<k));}\n\
    \        auto a=static_cast<unsigned>(rng()),b=static_cast<unsigned>(rng());\n\
    \        if(u){l=any(rng);if(bad)l=n/2,a=(i&1)?0u:static_cast<unsigned>(-i-1);}\n\
    \        else if (search){type=2+(rng()%2);if(mode==\"search\")a=static_cast<unsigned>(INT_MIN+(rng()%0x4000));}\n\
    \        qs.push_back({l,r,a,b,type});\n    }\n    std::array<std::vector<unsigned\
    \ long long>,5> output;\n    for(auto& o:output)o.resize(ops);\n    std::array<std::array<double,3>,5>\
    \ times{};\n    const bool affine=!search&&!bad;\n    for(int j=0;j<5;++j){\n\
    \        switch((seed+j)%5){\n            case 0: if(affine)times[0]=operate<acctree>(av,qs,output[0]);break;\n\
    \            case 1: if(affine)times[1]=operate<bitacc>(av,qs,output[1]);break;\n\
    \            case 2: times[2]=operate<inttree>(mv,qs,output[2]);break;\n     \
    \       case 3: times[3]=operate<bitint>(mv,qs,output[3]);break;\n           \
    \ case 4: times[4]=operate<simd>(mv,qs,output[4]);break;\n        }\n    }\n \
    \   if((affine&&output[0]!=output[1])||output[2]!=output[3]||output[2]!=output[4])std::abort();\n\
    \    std::printf(\"%d,%d,%d,%s,%d\",n,ops,updates,mode.c_str(),seed);\n    for(auto\
    \ row:times)std::printf(\",%.9f,%.9f\",row[0],row[1]);\n    std::printf(\"\\n\"\
    );\n}\n"
  dependsOn:
  - fast/data-structure/BitSegmentTree.hpp
  - fast/data-structure/Int32MinTree.hpp
  isVerificationFile: false
  path: benchmarks/point_segment_trees.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/point_segment_trees.cpp
layout: document
redirect_from:
- /library/benchmarks/point_segment_trees.cpp
- /library/benchmarks/point_segment_trees.cpp.html
title: benchmarks/point_segment_trees.cpp
---
