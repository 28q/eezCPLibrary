---
data:
  _extendedDependsOn:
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
  code: "#include \"../fast/fps/Analytic998.hpp\"\n\n#include <array>\n#include <cassert>\n\
    #include <iostream>\n#include <limits>\n#include <random>\n\nusing namespace eez::fps998;\n\
    \n// Deliberately no transforms, FPS inverse, or daily FPS in any oracle.\nstatic\
    \ poly mult(const poly& a,const poly& b,usize n) {\n    poly r(n);\n    for(usize\
    \ i=0;i<std::min(n,a.size());++i)\n        for(usize j=0;j<std::min(n-i,b.size());++j)r[i+j]+=a[i]*b[j];\n\
    \    return r;\n}\nstatic poly binpow(poly a,std::uint64_t k,usize n) {\n    poly\
    \ r(n);if(n)r[0]=1;\n    while(k){if(k&1)r=mult(r,a,n);k>>=1;if(k)a=mult(a,a,n);}\n\
    \    return r;\n}\nstatic poly exp_ref(const poly& a,usize n) {\n    poly r(n);if(n)r[0]=1;\n\
    \    for(usize i=1;i<n;++i){\n        for(usize j=1;j<=i&&j<a.size();++j)r[i]+=mint(j)*a[j]*r[i-j];\n\
    \        r[i]*=mint(i).inv();\n    }\n    return r;\n}\n// Compare f*(log f)'\
    \ = f' coefficientwise, also at padded indices.\nstatic void log_identity(const\
    \ poly& a,usize n) {\n    auto l=log(a,n);assert(l.size()==n);if(n)assert(l[0]==mint(0));\n\
    \    for(usize i=1;i<n;++i){\n        mint sum=0;\n        for(usize j=1;j<=i;++j)if(i-j<a.size())sum+=mint(j)*l[j]*a[i-j];\n\
    \        assert(sum==(i<a.size()?mint(i)*a[i]:mint{}));\n    }\n}\ntemplate<class\
    \ E,class F> static void must_throw(F fn) {\n    bool hit=false;try{fn();}catch(const\
    \ E&){hit=true;}assert(hit);\n}\nint main() {\n    auto no_root=[](mint)->std::optional<mint>{return\
    \ {};};\n    std::mt19937 rng(998721);\n    // Direct/NTT, short-tail, mid-tail,\
    \ full doubled correction, sparse cutoffs.\n    for(usize n:std::array<usize,22>{0,1,2,15,16,17,63,64,65,79,80,81,95,96,97,127,128,129,193,255,256,301})\n\
    \        for(unsigned shape=0;shape<5;++shape) {\n            usize m=shape==0?n/2:shape==1?n+9:n;\n\
    \            poly a(m);for(usize i=1;i<m;++i)a[i]=mint(rng());\n            if(shape>=3)for(usize\
    \ i=shape==3?13:14;i<m;++i)a[i]=0;\n            const auto orig=a;\n         \
    \   assert(exp(a,n)==exp_ref(a,n));assert(a==orig);\n            if(!a.empty())a[0]=1;else\
    \ if(n)a.push_back(1);\n            log_identity(a,n);\n            if(!a.empty())a[0]=rng()%9+1;\n\
    \            for(unsigned k: {0u,1u,2u,3u,117u})assert(pow(a,k,n)==binpow(a,k,n));\n\
    \            if(!a.empty())a[0]=0;\n            assert(pow(a,5,n)==binpow(a,5,n));\n\
    \            for(usize v:std::array<usize,3>{0,1,3}) {\n                poly want(n);\n\
    \                if(v<n)want[v]=mint(3);\n                for(usize j=v+1;j<n;++j)want[j]=mint(rng());\n\
    \                const auto square=mult(want,want,n);\n                for(int\
    \ sign:{1,-1}) {\n                    auto s=sqrt(square,n,[sign](mint)->std::optional<mint>{return\
    \ mint(3*sign);});\n                    assert(s&&s->size()==n&&mult(*s,*s,n)==square);\n\
    \                    if(2*v<n){\n                        for(usize j=0;j<n-v;++j)assert((*s)[j]==mint(sign)*want[j]);\n\
    \                        for(usize j=n-v;j<n;++j)assert((*s)[j]==mint(0));\n \
    \                   }else assert(*s==poly(n));\n                }\n          \
    \  }\n        }\n    // Sparse recurrences: cluster or spread terms, either side\
    \ of the cutoff,\n    // and retain leading valuation/sign. Inputs need not be\
    \ polynomial squares.\n    for(usize nn:std::array<usize,3>{65,128,193})for(usize\
    \ nnz:{12,13,23,24,25})\n        for(bool spread:{false,true}){\n            poly\
    \ a(nn);a[0]=9;\n            for(usize j=0;j<nnz;++j)a[1+(spread?j*(nn-2)/nnz:j)]=mint(rng()%100000+1);\n\
    \            assert(pow(a,117,nn)==binpow(a,117,nn));\n            auto y=sqrt(a,nn,[](mint)->std::optional<mint>{return\
    \ mint(-3);});\n            assert(y&&y->front()==mint(-3)&&mult(*y,*y,nn)==a);\n\
    \            a[0]=1;log_identity(a,nn);a[0]=0;assert(exp(a,nn)==exp_ref(a,nn));\n\
    \        }\n    auto max=std::numeric_limits<std::uint64_t>::max();\n    for(auto\
    \ k:std::array<std::uint64_t,4>{max,998244353,998244354,2ull*998244353})\n   \
    \     for(const auto& a:{poly{2,3,5},poly{0,1,3},poly{},poly{0,0,4}})\n      \
    \      assert(pow(a,k,63)==binpow(a,k,63));\n    assert(exp(poly{0,1},5)==exp_ref(poly{0,1},5));\n\
    \    assert(log(poly{},0).empty());assert(exp(poly{1},0).empty());assert(pow(poly{},0,0).empty());\n\
    \    assert(sqrt(poly{2},0,no_root)==std::optional(poly{}));\n    assert(sqrt(poly(7),7,no_root)==std::optional(poly(7)));\n\
    \    assert(!sqrt(poly{0,1},3,no_root));\n    assert(!sqrt(poly{1},3,no_root));\n\
    \    assert(!sqrt(poly{1},4,[](mint)->std::optional<mint>{return mint(2);}));\n\
    \    must_throw<std::invalid_argument>([]{log(poly{},1);});\n    must_throw<std::invalid_argument>([]{log(poly{0},1);});\n\
    \    must_throw<std::invalid_argument>([]{exp(poly{1},1);});\n    must_throw<std::length_error>([]{exp(poly{},analytic_max_size+1);});\n\
    \    must_throw<std::length_error>([]{log(poly{},analytic_max_size+1);});\n  \
    \  must_throw<std::length_error>([]{pow(poly{},0,analytic_max_size+1);});\n  \
    \  must_throw<std::length_error>([&]{sqrt(poly{},analytic_max_size+1,no_root);});\n\
    \    std::cout<<\"fast analytic FPS: differential and domain checks passed\\n\"\
    ;\n}\n"
  dependsOn:
  - fast/fps/Analytic998.hpp
  - fast/fps/fps998.hpp
  - fast/fps/detail/fps998_inv.hpp
  - fast/fps/detail/fps998_inv_ntt.hpp
  - fast/convolution/ntt998.hpp
  isVerificationFile: false
  path: tests/fast_analytic998.cpp
  requiredBy: []
  timestamp: '2026-12-21 17:05:02+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/fast_analytic998.cpp
layout: document
redirect_from:
- /library/tests/fast_analytic998.cpp
- /library/tests/fast_analytic998.cpp.html
title: tests/fast_analytic998.cpp
---
