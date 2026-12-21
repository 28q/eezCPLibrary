---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/QuotientIntervals.hpp
    title: "\u6574\u6570\u9664\u7B97\u306E\u5546\u304C\u4E00\u5B9A\u306A\u533A\u9593"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/enumerate_quotients
    links:
    - https://judge.yosupo.jp/problem/enumerate_quotients
  bundledCode: "#line 1 \"verify/verify-yosupo-math/yosupo-enumerate-quotients-daily.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/enumerate_quotients\"\n#line\
    \ 2 \"daily/math/QuotientIntervals.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/QuotientIntervals.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\n\nstruct QuotientInterval {\n    std::uint64_t first,\
    \ last, quotient; // Closed interval.\n};\n\ntemplate<class Visit>\nvoid for_each_quotient_interval(std::uint64_t\
    \ n, std::uint64_t first,\n                                 std::uint64_t last,\
    \ Visit visit, bool reverse=false) {\n    using U=std::uint64_t;\n    if (!first)\
    \ throw std::invalid_argument(\"quotient intervals need positive denominators\"\
    );\n    if (first>last) return;\n    if (reverse) {\n        for (U r=last;;)\
    \ {\n            const U q=n/r;\n            const U start = q == std::numeric_limits<U>::max()\
    \ ? 1 : n/(q+1)+1;\n            const U l=std::max(first,start);\n           \
    \ visit(QuotientInterval{l,r,q});\n            if (l==first) break;\n        \
    \    r=l-1;\n        }\n    } else {\n        for (U l=first;;) {\n          \
    \  const U q=n/l;\n            const U r=q ? std::min(last,n/q) : last;\n    \
    \        visit(QuotientInterval{l,r,q});\n            if (r==last) break;\n  \
    \          l=r+1;\n        }\n    }\n}\n\n} // namespace eez::daily\n#line 4 \"\
    verify/verify-yosupo-math/yosupo-enumerate-quotients-daily.test.cpp\"\n#include\
    \ <iostream>\n#include <vector>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    std::uint64_t n;\n    if(!(std::cin>>n)) return\
    \ 0;\n    std::vector<std::uint64_t> q;\n    eez::daily::for_each_quotient_interval(n,1,n,\n\
    \        [&](auto row){q.push_back(row.quotient);},true);\n    std::cout<<q.size()<<'\\\
    n';\n    for(std::size_t i=0;i<q.size();++i) std::cout<<(i?\" \":\"\")<<q[i];\n\
    \    std::cout<<'\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/enumerate_quotients\"\n\
    #include \"../../daily/math/QuotientIntervals.hpp\"\n#include <cstdint>\n#include\
    \ <iostream>\n#include <vector>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    std::uint64_t n;\n    if(!(std::cin>>n)) return\
    \ 0;\n    std::vector<std::uint64_t> q;\n    eez::daily::for_each_quotient_interval(n,1,n,\n\
    \        [&](auto row){q.push_back(row.quotient);},true);\n    std::cout<<q.size()<<'\\\
    n';\n    for(std::size_t i=0;i<q.size();++i) std::cout<<(i?\" \":\"\")<<q[i];\n\
    \    std::cout<<'\\n';\n}\n"
  dependsOn:
  - daily/math/QuotientIntervals.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-enumerate-quotients-daily.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-enumerate-quotients-daily.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-enumerate-quotients-daily.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-enumerate-quotients-daily.test.cpp.html
title: verify/verify-yosupo-math/yosupo-enumerate-quotients-daily.test.cpp
---
