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
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/sum_of_floor_of_linear
    links:
    - https://judge.yosupo.jp/problem/sum_of_floor_of_linear
  bundledCode: "#line 1 \"verify/verify-yosupo-math/yosupo-sum-of-floor-of-linear.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/sum_of_floor_of_linear\"\n\
    #line 2 \"daily/math/FloorWordFold.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/FloorWordFold.hpp.html\n\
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
    }\n\n} // namespace eez::daily\n#line 3 \"verify/verify-yosupo-math/yosupo-sum-of-floor-of-linear.test.cpp\"\
    \n\n#include <algorithm>\n#include <iostream>\n#include <string>\n\nusing U=__uint128_t;\n\
    struct Area { U dx,dy,area; };\nstatic Area join(Area a,Area b) {\n    return\
    \ {a.dx+b.dx,a.dy+b.dy,a.area+b.area+a.dy*b.dx};\n}\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int q;\n    if (!(std::cin>>q)) return 0;\n \
    \   const Area x{1,0,0},y{0,1,0},id{0,0,0};\n    while(q--) {\n        std::uint64_t\
    \ n,m,a,b;\n        std::cin>>n>>m>>a>>b;\n        U value=eez::daily::floor_word_fold(n,m,a,b,x,y,id,join).area;\n\
    \        std::string out;\n        do { out.push_back(char('0'+value%10)); value/=10;\
    \ } while(value);\n        std::reverse(out.begin(),out.end());\n        std::cout<<out<<'\\\
    n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/sum_of_floor_of_linear\"\
    \n#include \"../../daily/math/FloorWordFold.hpp\"\n\n#include <algorithm>\n#include\
    \ <iostream>\n#include <string>\n\nusing U=__uint128_t;\nstruct Area { U dx,dy,area;\
    \ };\nstatic Area join(Area a,Area b) {\n    return {a.dx+b.dx,a.dy+b.dy,a.area+b.area+a.dy*b.dx};\n\
    }\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int q;\n    if (!(std::cin>>q)) return 0;\n    const Area x{1,0,0},y{0,1,0},id{0,0,0};\n\
    \    while(q--) {\n        std::uint64_t n,m,a,b;\n        std::cin>>n>>m>>a>>b;\n\
    \        U value=eez::daily::floor_word_fold(n,m,a,b,x,y,id,join).area;\n    \
    \    std::string out;\n        do { out.push_back(char('0'+value%10)); value/=10;\
    \ } while(value);\n        std::reverse(out.begin(),out.end());\n        std::cout<<out<<'\\\
    n';\n    }\n}\n"
  dependsOn:
  - daily/math/FloorWordFold.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-sum-of-floor-of-linear.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-sum-of-floor-of-linear.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-sum-of-floor-of-linear.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-sum-of-floor-of-linear.test.cpp.html
title: verify/verify-yosupo-math/yosupo-sum-of-floor-of-linear.test.cpp
---
