---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/BoundedRationalNeighbors.hpp
    title: "\u5206\u5B50\u30FB\u5206\u6BCD\u306E\u72EC\u7ACB\u4E0A\u9650\u306E\u3082\
      \u3068\u3067\u6709\u7406\u6570\u3092\u631F\u3080 (BoundedRationalNeighbors)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/rational_approximation
    links:
    - https://judge.yosupo.jp/problem/rational_approximation
  bundledCode: "#line 1 \"verify/verify-yosupo-math/yosupo-rational-approximation.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/rational_approximation\"\n\
    #line 2 \"daily/math/BoundedRationalNeighbors.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/BoundedRationalNeighbors.hpp.html\n\
    \n#include <algorithm>\n#include <cstdint>\n#include <stdexcept>\n\nnamespace\
    \ eez::daily {\n\nstruct RationalFraction {\n    std::uint64_t numerator,denominator;\n\
    \    friend bool operator==(RationalFraction,RationalFraction)=default;\n};\n\
    struct BoundedRationalNeighbors { RationalFraction lower,upper; };\n\n// Floor\
    \ and ceiling among positive reduced fractions with independent caps.\n// A missing\
    \ lower/upper neighbor is represented by 0/1 or 1/0 respectively.\ninline BoundedRationalNeighbors\
    \ bounded_rational_neighbors(\n    std::uint64_t x,std::uint64_t y,std::uint64_t\
    \ max_p,std::uint64_t max_q) {\n    if(!x || !y || !max_p || !max_q)\n       \
    \ throw std::invalid_argument(\"positive target and bounds required\");\n    RationalFraction\
    \ lower{0,1},upper{1,0};\n    // Errors x*b-y*a and y*c-x*d for the current adjacent\
    \ a/b and c/d.\n    // Batched subtraction never increases either error or forms\
    \ a cross product.\n    auto left_error=x,right_error=y;\n    while(lower.numerator<=max_p-upper.numerator\
    \ &&\n          lower.denominator<=max_q-upper.denominator) {\n        const bool\
    \ go_right=left_error>=right_error;\n        auto& moving=go_right?lower:upper;\n\
    \        const auto& fixed=go_right?upper:lower;\n        auto& error=go_right?left_error:right_error;\n\
    \        const auto other=go_right?right_error:left_error;\n        auto k=error/other;\n\
    \        if(fixed.numerator)\n            k=std::min(k,(max_p-moving.numerator)/fixed.numerator);\n\
    \        if(fixed.denominator)\n            k=std::min(k,(max_q-moving.denominator)/fixed.denominator);\n\
    \        moving.numerator+=k*fixed.numerator;\n        moving.denominator+=k*fixed.denominator;\n\
    \        error-=k*other;\n        if(!error) return {moving,moving};\n    }\n\
    \    // Every fraction strictly between adjacent bounds has numerator and\n  \
    \  // denominator at least those of their mediant.\n    return {lower,upper};\n\
    }\n\n} // namespace eez::daily\n#line 3 \"verify/verify-yosupo-math/yosupo-rational-approximation.test.cpp\"\
    \n\n#include <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int t;\n    if (!(std::cin>>t)) return 0;\n \
    \   while(t--) {\n        std::uint64_t n,x,y;\n        std::cin>>n>>x>>y;\n \
    \       auto [lo,hi]=eez::daily::bounded_rational_neighbors(x,y,n,n);\n      \
    \  std::cout<<lo.numerator<<' '<<lo.denominator<<' '\n                 <<hi.numerator<<'\
    \ '<<hi.denominator<<'\\n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/rational_approximation\"\
    \n#include \"../../daily/math/BoundedRationalNeighbors.hpp\"\n\n#include <iostream>\n\
    \nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int t;\n    if (!(std::cin>>t)) return 0;\n    while(t--) {\n        std::uint64_t\
    \ n,x,y;\n        std::cin>>n>>x>>y;\n        auto [lo,hi]=eez::daily::bounded_rational_neighbors(x,y,n,n);\n\
    \        std::cout<<lo.numerator<<' '<<lo.denominator<<' '\n                 <<hi.numerator<<'\
    \ '<<hi.denominator<<'\\n';\n    }\n}\n"
  dependsOn:
  - daily/math/BoundedRationalNeighbors.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-rational-approximation.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-rational-approximation.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-rational-approximation.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-rational-approximation.test.cpp.html
title: verify/verify-yosupo-math/yosupo-rational-approximation.test.cpp
---
