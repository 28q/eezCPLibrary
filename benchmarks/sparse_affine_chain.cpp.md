---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/dp/SparseAffineChain.hpp
    title: "2\u5217\u306E\u5019\u88DC\u4F4D\u7F6E\u304B\u3089\u30AE\u30E3\u30C3\u30D7\
      \u7F70\u5247\u4ED8\u304D\u6700\u5927\u5F97\u70B9\u306E\u5897\u52A0\u5217\u3092\
      \u9078\u3076"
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
    \ fast/dp/SparseAffineChain.hpp: line 3: #pragma once found in a non-first line\n"
  code: "#include \"../fast/dp/SparseAffineChain.hpp\"\n#include <array>\n#include\
    \ <chrono>\n#include <cstdlib>\n#include <iomanip>\n#include <iostream>\n#include\
    \ <random>\n#include <string_view>\nusing S=eez::fast::SparseAffineChain; using\
    \ W=S::Wide; using I=S::I64; using V=std::vector<S::Anchor>;\n// Independent sorted\
    \ quadratic scan. Coordinates/scores in these benchmarks are\n// deliberately\
    \ small enough for a faster signed 64-bit baseline.\nstatic I brute(V a,S::Gap\
    \ x,S::Gap y){\n    std::sort(a.begin(),a.end(),[](auto s,auto t){return s.row!=t.row?s.row<t.row:s.col<t.col;});\n\
    \    auto gap=[](I d,S::Gap g){return d==1?I(0):g.open+(d-2)*g.extend;};\n   \
    \ std::vector<I> dp(a.size()); I ans=0;\n    for(std::size_t i=0;i<a.size();++i){\n\
    \        I best=0;\n        for(std::size_t j=0;j<i && a[j].row<a[i].row;++j)\
    \ {\n            if(a[j].col>=a[i].col || dp[j]<=0) continue;\n            best=std::max(best,dp[j]-gap(a[i].row-a[j].row,x)-gap(a[i].col-a[j].col,y));\n\
    \        }\n        ans=std::max(ans,dp[i]=best+a[i].score);\n    }\n    return\
    \ ans;\n}\ntemplate<class F> static std::pair<W,double> timed(F&& f,int repeats){\n\
    \    auto a=std::chrono::steady_clock::now(); W s=0;\n    for(int i=0;i<repeats;++i)\
    \ s+=f();\n    auto b=std::chrono::steady_clock::now();\n    return {s,std::chrono::duration<double,std::micro>(b-a).count()/repeats};\n\
    }\nstatic void run(std::string_view name,const V& a,S::Gap x,S::Gap y,int rep=1){\n\
    \    auto plain=[&]{return W(brute(a,x,y));};\n    auto fast=[&]{return S::solve(a,x,y,false).score;};\n\
    \    if(plain()!=fast())std::abort();\n    std::array<double,5> p{},f{};\n   \
    \ for(int i=0;i<5;++i){\n        std::pair<W,double> u,v;\n        if(i%2==0){u=timed(plain,rep);\
    \ v=timed(fast,rep);}\n        else {v=timed(fast,rep); u=timed(plain,rep);}\n\
    \        if(u.first!=v.first)std::abort();\n        p[i]=u.second; f[i]=v.second;\n\
    \    }\n    std::sort(p.begin(),p.end());std::sort(f.begin(),f.end());\n    std::cout<<name<<\"\
    \ \"<<a.size()<<\" scalar_us \"<<p[2]<<\" fast_us \"<<f[2]<<\" ratio \"<<p[2]/f[2]<<'\\\
    n';\n}\nint main(){\n    std::mt19937_64 gen(4771188);\n    auto random=[&](int\
    \ n,int range){V a(n);for(auto& p:a)p={I(gen()%range),I(gen()%range),I(gen()%600)-100};return\
    \ a;};\n    std::cout<<std::fixed<<std::setprecision(2);\n    run(\"tiny\",random(16,30),{70,1},{50,3},400);\n\
    \    run(\"sparse\",random(4096,36000),{70,1},{50,3});\n    run(\"clustered\"\
    ,random(4096,256),{70,1},{50,3});\n    run(\"linear\",random(4096,1300),{2,2},{3,3});\n\
    \    V a=random(4096,8000); for(auto& p:a) p.row=0;\n    run(\"same-row-control\"\
    ,a,{70,1},{50,3});\n}\n"
  dependsOn:
  - fast/dp/SparseAffineChain.hpp
  isVerificationFile: false
  path: benchmarks/sparse_affine_chain.cpp
  requiredBy: []
  timestamp: '2026-12-22 12:15:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/sparse_affine_chain.cpp
layout: document
redirect_from:
- /library/benchmarks/sparse_affine_chain.cpp
- /library/benchmarks/sparse_affine_chain.cpp.html
title: benchmarks/sparse_affine_chain.cpp
---
