---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/FloorWordFold.hpp
    title: "\u5E8A\u95A2\u6570\u306E\u683C\u5B50\u7D4C\u8DEF\u3092\u9806\u5E8F\u4ED8\
      \u304D\u3067\u96C6\u7D04 (FloorWordFold)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/FloorWordFold.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/FloorWordFold.hpp.html\n\
    \n#include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily {\n\n// Fold\
    \ Y^y(0) and then (X * Y^(y(i+1)-y(i))) for i in [0,n),\n// where y(i)=floor((a*i+b)/m).\
    \ Operation order is significant.\ntemplate<class T,class Op>\nT floor_word_fold(std::uint64_t\
    \ n,std::uint64_t m,std::uint64_t a,std::uint64_t b,\n                  const\
    \ T& x,const T& y,const T& identity,Op op) {\n    using U=__uint128_t;\n    if\
    \ (m==0) throw std::invalid_argument(\"floor_word_fold modulus\");\n    auto power=[&](T\
    \ base,U exp) {\n        T acc=identity;\n        while (exp) {\n            if\
    \ (exp&1) acc=op(acc,base);\n            exp>>=1;\n            if (exp) base=op(base,base);\n\
    \        }\n        return acc;\n    };\n    auto fold=[&](auto&& self,U n0,U\
    \ m0,U a0,U b0,const T& x0,const T& y0) -> T {\n        T prefix=power(y0,b0/m0);\n\
    \        b0%=m0;\n        if (!n0) return prefix;\n        T step=op(x0,power(y0,a0/m0));\n\
    \        a0%=m0;\n        const U rises=(a0*n0+b0)/m0;\n        if (!rises) return\
    \ op(prefix,power(step,n0));\n        // x_last is the first x at the last integer\
    \ vertical level.\n        // Swap the two axes to aggregate the runs before this\
    \ final rise.\n        const U intercept=m0-b0+a0-1;\n        const U x_last=(rises*m0-b0+a0-1)/a0;\n\
    \        T before=self(self,rises-1,a0,m0,intercept,y0,step);\n        return\
    \ op(op(op(prefix,before),y0),power(step,n0-x_last));\n    };\n    return fold(fold,n,m,a,b,x,y);\n\
    }\n\n} // namespace eez::daily\n#line 2 \"tests/floor_word_fold.cpp\"\n\n#include\
    \ <algorithm>\n#include <cassert>\n#include <limits>\n#include <random>\n#include\
    \ <string>\n#include <utility>\n\nusing eez::daily::floor_word_fold;\nusing U=__uint128_t;\n\
    using W=std::uint64_t;\nusing Affine=std::pair<W,W>;\nconstexpr W P=998244353;\n\
    static Affine mul(Affine a,Affine b) {\n    return {a.first*b.first%P,(a.second*b.first+b.second)%P};\n\
    }\n// Independently exponentiate an affine map from its geometric series.\nstatic\
    \ W modpow(W b,U e) {\n    W a=1;\n    for(;e;e/=2,b=b*b%P) if(e%2) a=a*b%P;\n\
    \    return a;\n}\nstatic Affine direct_pow(Affine a,U e) {\n    auto [x,y]=a;\n\
    \    if(x==1) return {1,W(e%P)*y%P};\n    W p=modpow(x,e);\n    return {p,((p+P-1)%P)*modpow((x+P-1)%P,P-2)%P*y%P};\n\
    }\nstatic Affine literal(W n,W m,W a,W b,Affine x,Affine y) {\n    U prev=b/m;\n\
    \    auto acc=direct_pow(y,prev);\n    for(W i=0;i<n;++i) {\n        U next=(U(a)*(i+1)+b)/m;\n\
    \        acc=mul(mul(acc,x),direct_pow(y,next-prev));\n        prev=next;\n  \
    \  }\n    return acc;\n}\n\nint main() {\n    auto cat=[](const std::string& a,const\
    \ std::string& b){return a+b;};\n    for(W n=0;n<13;++n) for(W m=1;m<16;++m)\n\
    \        for(W a=0;a<25;++a) for(W b=0;b<26;++b) {\n            W prev=b/m;\n\
    \            std::string word(prev,'Y');\n            for(W i=0;i<n;++i) {\n \
    \               W next=(a*(i+1)+b)/m;\n                word+='X';\n          \
    \      word.append(next-prev,'Y');\n                prev=next;\n            }\n\
    \            assert(floor_word_fold(n,m,a,b,std::string(\"X\"),std::string(\"\
    Y\"),std::string{},cat)==word);\n        }\n    std::mt19937_64 rng(52719841);\n\
    \    const Affine x{2,3},y{5,7},id{1,0};\n    const W mx=std::numeric_limits<W>::max();\n\
    \    for(int i=0;i<7500;++i) {\n        W n=i%8==0?mx:rng(),m=i%5==0?1:i%5==1?mx:rng()|1;\n\
    \        W a=i%7==0?m-1:rng(),b=i%6==0?mx:rng();\n        W k=std::min(n,rng());\n\
    \        W rest=W((U(a)*k+b)%m);\n        assert((floor_word_fold(n,m,a,b,x,y,id,mul)==mul(\n\
    \            floor_word_fold(k,m,a,b,x,y,id,mul),\n            floor_word_fold(n-k,m,a,rest,x,y,id,mul))));\n\
    \        W small=rng()%22;\n        assert(floor_word_fold(small,m,a,b,x,y,id,mul)==literal(small,m,a,b,x,y));\n\
    \    }\n    using Count=std::pair<U,U>;\n    auto add=[](Count a,Count b) { return\
    \ Count{a.first+b.first,a.second+b.second}; };\n    const Count cx{1,0},cy{0,1},ci{0,0};\n\
    \    assert((floor_word_fold(mx,1,mx,mx,cx,cy,ci,add)==Count{mx,U(mx)*mx+mx}));\n\
    \    assert((floor_word_fold(mx,mx,mx-1,mx-2,cx,cy,ci,add)==Count{mx,mx-1}));\n\
    \    assert((floor_word_fold(0,1,mx,mx,cx,cy,ci,add)==Count{0,mx}));\n    bool\
    \ rejected=false;\n    try { floor_word_fold(1,0,0,0,x,y,id,mul); }\n    catch(const\
    \ std::invalid_argument&) { rejected=true; }\n    assert(rejected);\n}\n"
  code: "#include \"../daily/math/FloorWordFold.hpp\"\n\n#include <algorithm>\n#include\
    \ <cassert>\n#include <limits>\n#include <random>\n#include <string>\n#include\
    \ <utility>\n\nusing eez::daily::floor_word_fold;\nusing U=__uint128_t;\nusing\
    \ W=std::uint64_t;\nusing Affine=std::pair<W,W>;\nconstexpr W P=998244353;\nstatic\
    \ Affine mul(Affine a,Affine b) {\n    return {a.first*b.first%P,(a.second*b.first+b.second)%P};\n\
    }\n// Independently exponentiate an affine map from its geometric series.\nstatic\
    \ W modpow(W b,U e) {\n    W a=1;\n    for(;e;e/=2,b=b*b%P) if(e%2) a=a*b%P;\n\
    \    return a;\n}\nstatic Affine direct_pow(Affine a,U e) {\n    auto [x,y]=a;\n\
    \    if(x==1) return {1,W(e%P)*y%P};\n    W p=modpow(x,e);\n    return {p,((p+P-1)%P)*modpow((x+P-1)%P,P-2)%P*y%P};\n\
    }\nstatic Affine literal(W n,W m,W a,W b,Affine x,Affine y) {\n    U prev=b/m;\n\
    \    auto acc=direct_pow(y,prev);\n    for(W i=0;i<n;++i) {\n        U next=(U(a)*(i+1)+b)/m;\n\
    \        acc=mul(mul(acc,x),direct_pow(y,next-prev));\n        prev=next;\n  \
    \  }\n    return acc;\n}\n\nint main() {\n    auto cat=[](const std::string& a,const\
    \ std::string& b){return a+b;};\n    for(W n=0;n<13;++n) for(W m=1;m<16;++m)\n\
    \        for(W a=0;a<25;++a) for(W b=0;b<26;++b) {\n            W prev=b/m;\n\
    \            std::string word(prev,'Y');\n            for(W i=0;i<n;++i) {\n \
    \               W next=(a*(i+1)+b)/m;\n                word+='X';\n          \
    \      word.append(next-prev,'Y');\n                prev=next;\n            }\n\
    \            assert(floor_word_fold(n,m,a,b,std::string(\"X\"),std::string(\"\
    Y\"),std::string{},cat)==word);\n        }\n    std::mt19937_64 rng(52719841);\n\
    \    const Affine x{2,3},y{5,7},id{1,0};\n    const W mx=std::numeric_limits<W>::max();\n\
    \    for(int i=0;i<7500;++i) {\n        W n=i%8==0?mx:rng(),m=i%5==0?1:i%5==1?mx:rng()|1;\n\
    \        W a=i%7==0?m-1:rng(),b=i%6==0?mx:rng();\n        W k=std::min(n,rng());\n\
    \        W rest=W((U(a)*k+b)%m);\n        assert((floor_word_fold(n,m,a,b,x,y,id,mul)==mul(\n\
    \            floor_word_fold(k,m,a,b,x,y,id,mul),\n            floor_word_fold(n-k,m,a,rest,x,y,id,mul))));\n\
    \        W small=rng()%22;\n        assert(floor_word_fold(small,m,a,b,x,y,id,mul)==literal(small,m,a,b,x,y));\n\
    \    }\n    using Count=std::pair<U,U>;\n    auto add=[](Count a,Count b) { return\
    \ Count{a.first+b.first,a.second+b.second}; };\n    const Count cx{1,0},cy{0,1},ci{0,0};\n\
    \    assert((floor_word_fold(mx,1,mx,mx,cx,cy,ci,add)==Count{mx,U(mx)*mx+mx}));\n\
    \    assert((floor_word_fold(mx,mx,mx-1,mx-2,cx,cy,ci,add)==Count{mx,mx-1}));\n\
    \    assert((floor_word_fold(0,1,mx,mx,cx,cy,ci,add)==Count{0,mx}));\n    bool\
    \ rejected=false;\n    try { floor_word_fold(1,0,0,0,x,y,id,mul); }\n    catch(const\
    \ std::invalid_argument&) { rejected=true; }\n    assert(rejected);\n}\n"
  dependsOn:
  - daily/math/FloorWordFold.hpp
  isVerificationFile: false
  path: tests/floor_word_fold.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/floor_word_fold.cpp
layout: document
redirect_from:
- /library/tests/floor_word_fold.cpp
- /library/tests/floor_word_fold.cpp.html
title: tests/floor_word_fold.cpp
---
