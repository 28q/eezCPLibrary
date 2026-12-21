---
data:
  _extendedDependsOn:
  - icon: ':question:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':warning:'
    path: daily/fps/FPS.hpp
    title: "\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u56DB\u5247\u6F14\u7B97\u30FB\
      \u5FAE\u7A4D\u5206\u30FB\u5DE8\u5927\u6307\u6570\u30FB\u591A\u9805\u5F0F\u9664\
      \u7B97"
  - icon: ':x:'
    path: daily/fps/FormalPowerSeries.hpp
    title: "\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u9006\u5143\u30FB\u5BFE\u6570\
      \u30FB\u6307\u6570\u30FB\u51AA\u30FB\u5E73\u65B9\u6839"
  - icon: ':x:'
    path: daily/fps/RationalFunctionCoefficient.hpp
    title: "\u6709\u7406\u6BCD\u95A2\u6570\u306E\u6307\u5B9A\u4FC2\u6570"
  - icon: ':x:'
    path: daily/fps/SparseFormalPowerSeries.hpp
    title: "\u975E\u96F6\u9805\u304C\u5C11\u306A\u3044\u5F62\u5F0F\u7684\u51AA\u7D1A\
      \u6570\u306E\u6F14\u7B97"
  - icon: ':x:'
    path: daily/fps/TaylorShift.hpp
    title: "\u591A\u9805\u5F0F\u306E\u5E73\u884C\u79FB\u52D5"
  - icon: ':question:'
    path: daily/math/Factor64.hpp
    title: "64\u30D3\u30C3\u30C8\u7D20\u6570\u5224\u5B9A\u30FB\u7D20\u56E0\u6570\u5206\
      \u89E3\u30FB\u7D04\u6570\u5217\u6319"
  - icon: ':x:'
    path: daily/math/ModularSquareRoots.hpp
    title: "\u5408\u6210\u6570\u3092\u542B\u3080\u6CD5\u3067\u306E\u5E73\u65B9\u6839"
  - icon: ':question:'
    path: fast/convolution/ntt998.hpp
    title: ntt998
  - icon: ':x:'
    path: fast/fps/Analytic998.hpp
    title: "\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u6307\u6570\u30FB\u5BFE\u6570\
      \u30FB\u51AA\u30FB\u5E73\u65B9\u6839\uFF08fast\uFF09"
  - icon: ':x:'
    path: fast/fps/detail/fps998_inv.hpp
    title: fast/fps/detail/fps998_inv.hpp
  - icon: ':x:'
    path: fast/fps/detail/fps998_inv_ntt.hpp
    title: fast/fps/detail/fps998_inv_ntt.hpp
  - icon: ':x:'
    path: fast/fps/fps998.hpp
    title: "FPS \u9006\u5143\uFF08fast\uFF09"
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
    \ fast/fps/Analytic998.hpp: line 2: #pragma once found in a non-first line\n"
  code: "// Benchmark only: -O3 -std=c++20 -mavx2. All results are checked outside\
    \ timing.\n#include \"../fast/fps/Analytic998.hpp\"\n#include \"../daily/fps/FPS.hpp\"\
    \n#include <chrono>\n#include <iomanip>\n#include <iostream>\n#include <random>\n\
    using namespace eez::fps998;\nusing Clock=std::chrono::steady_clock;\nstatic auto\
    \ conv=[](std::span<const mint>a,std::span<const mint>b){return eez::ntt998::convolution(a,b);};\n\
    int main(int argc,char** argv){\n    const unsigned n=argc>1?std::stoul(argv[1]):65536,\
    \ reps=argc>2?std::stoul(argv[2]):7;\n    if(!n || !reps)return 1;\n    // Optional\
    \ third argument: keep s nonconstant terms. Add \"spread\" to spread them.\n \
    \   const unsigned support=argc>3?std::stoul(argv[3]):n;\n    const bool show_support=argc>3;\n\
    \    const bool spread=argc>4 && std::string_view(argv[4])==\"spread\";\n    std::mt19937\
    \ gen(9871320);\n    std::cout<<(show_support?\"operation,n,support,shape,\":\"\
    operation,n,\")<<\"fast_us,generic_avx_us,daily_us\\n\";\n    for(int op=0;op<4;++op){\n\
    \        poly f(n);eez::daily::FPS<> d(n);\n        for(usize i=0;i<n;++i){auto\
    \ x=i?gen()%mint::MOD:(op==0?0U:1U);f[i]=x;d[i]=x;}\n        if(show_support){\n\
    \            const usize s=std::min(support,n-1);usize j=0;\n            for(usize\
    \ i=1;i<n;++i){\n                if(j<s && i==(spread?1+j*(n-2)/s:1+j))++j;\n\
    \                else{f[i]=0;d[i]=0;}\n            }\n        }\n        auto\
    \ root=[](mint)->std::optional<mint>{return mint(1);};\n        eez::daily::FormalPowerSeries<mint,decltype(conv)>\
    \ g(conv);\n        auto fast=[&](){switch(op){case 0:return exp(f,n);case 1:return\
    \ log(f,n);case 2:return pow(f,117,n);default:return *sqrt(f,n,root);}};\n   \
    \     auto generic=[&](){switch(op){case 0:return g.exponential(f,n);case 1:return\
    \ g.logarithm(f,n);case 2:return g.power(f,117,n);default:return *g.square_root(f,n,root);}};\n\
    \        auto daily=[&](){switch(op){case 0:return d.exp(n);case 1:return d.log(n);case\
    \ 2:return d.pow(117,n);default:return *d.sqrt(n);}};\n        const auto expect=generic();std::vector<double>\
    \ times[3];\n        auto run=[&](auto&& fn,unsigned id,bool keep){\n        \
    \    auto t=Clock::now();auto y=fn();auto dt=std::chrono::duration<double,std::micro>(Clock::now()-t).count();\n\
    \            if(y.size()!=expect.size())std::abort();\n            for(usize j=0;j<n;++j)if(y[j].val()!=expect[j].val())std::abort();\n\
    \            if(keep)times[id].push_back(dt);\n        };\n        for(unsigned\
    \ r=0;r<=reps;++r)for(unsigned z=0;z<3;++z)switch((z+r)%3){\n          case 0:run(fast,0,r!=0);break;case\
    \ 1:run(generic,1,r!=0);break;default:run(daily,2,r!=0);\n        }\n        std::cout<<std::array{\"\
    exp\",\"log\",\"pow\",\"sqrt\"}[op]<<','<<n;\n        if(show_support)std::cout<<','<<support<<','<<(spread?\"\
    spread\":\"prefix\");\n        for(auto& v:times){std::sort(v.begin(),v.end());std::cout<<','<<std::fixed<<std::setprecision(2)<<v[v.size()/2];}\n\
    \        std::cout<<std::endl;\n    }\n}\n"
  dependsOn:
  - fast/fps/Analytic998.hpp
  - fast/fps/fps998.hpp
  - fast/fps/detail/fps998_inv.hpp
  - fast/fps/detail/fps998_inv_ntt.hpp
  - fast/convolution/ntt998.hpp
  - daily/fps/FPS.hpp
  - daily/convolution/ntt998.hpp
  - daily/math/ModularSquareRoots.hpp
  - daily/math/Factor64.hpp
  - daily/fps/FormalPowerSeries.hpp
  - daily/fps/SparseFormalPowerSeries.hpp
  - daily/fps/TaylorShift.hpp
  - daily/fps/RationalFunctionCoefficient.hpp
  isVerificationFile: false
  path: benchmarks/fps_analytic998.cpp
  requiredBy: []
  timestamp: '2026-12-21 17:05:02+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/fps_analytic998.cpp
layout: document
redirect_from:
- /library/benchmarks/fps_analytic998.cpp
- /library/benchmarks/fps_analytic998.cpp.html
title: benchmarks/fps_analytic998.cpp
---
