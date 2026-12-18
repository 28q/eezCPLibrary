---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/data-structure/BitSegmentTree.hpp
    title: "\u70B9\u4EE3\u5165\u3068\u975E\u53EF\u63DB\u533A\u9593\u7A4D\u306E\u30D3\
      \u30C3\u30C8\u30BB\u30B0\u30E1\u30F3\u30C8\u6728"
  - icon: ':heavy_check_mark:'
    path: fast/data-structure/Int32MinTree.hpp
    title: "\u70B9\u4EE3\u5165\u3068\u7B26\u53F7\u4ED8\u304D32\u30D3\u30C3\u30C8\u533A\
      \u9593\u6700\u5C0F\u306EAVX2\u6728"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ fast/data-structure/BitSegmentTree.hpp: line 2: #pragma once found in a non-first\
    \ line\n"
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
  timestamp: '2026-12-18 18:04:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/point_segment_trees.cpp
layout: document
redirect_from:
- /library/benchmarks/point_segment_trees.cpp
- /library/benchmarks/point_segment_trees.cpp.html
title: benchmarks/point_segment_trees.cpp
---
