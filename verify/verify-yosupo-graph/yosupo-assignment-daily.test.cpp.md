---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/optimization/RectangularAssignment.hpp
    title: "\u9577\u65B9\u5F62\u306E\u6700\u5C0F\u8CBB\u7528\u5272\u5F53"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/assignment
    links:
    - https://judge.yosupo.jp/problem/assignment
  bundledCode: "#line 1 \"verify/verify-yosupo-graph/yosupo-assignment-daily.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/assignment\"\n#line 2 \"daily/optimization/RectangularAssignment.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/optimization/RectangularAssignment.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct RectangularAssignmentResult\
    \ {\n    std::int64_t cost = 0;\n    std::vector<std::size_t> column;\n    std::vector<std::int64_t>\
    \ row_dual, column_dual;\n};\n\n// Complete N\xD7M cost matrix (N<=M): choose\
    \ distinct columns, one per row.\ninline RectangularAssignmentResult rectangular_assignment(\n\
    \    const std::vector<std::vector<std::int64_t>>& cost) {\n    using I = std::int64_t;\n\
    \    const auto n=cost.size();\n    if (!n) return {};\n    const auto m=cost.front().size();\n\
    \    if (n>m) throw std::invalid_argument(\"assignment has more rows than columns\"\
    );\n    constexpr auto inf = std::numeric_limits<I>::max();\n    const auto lim\
    \ = n <= static_cast<std::uint64_t>(inf/8)-1 ? inf/8/(I(n)+1) : 0;\n    std::vector<I>\
    \ u(n+1),v(m+1);\n    for (std::size_t i=0;i<n;++i) {\n        if (cost[i].size()!=m)\
    \ throw std::invalid_argument(\"ragged cost matrix\");\n        for (auto x:cost[i])\
    \ if (x < -lim || x > lim)\n            throw std::overflow_error(\"assignment\
    \ cost bound\");\n        u[i+1]=*std::min_element(cost[i].begin(),cost[i].end());\n\
    \    }\n    std::vector<std::size_t> owner(m+1),from(m+1);\n    for (std::size_t\
    \ i=1;i<=n;++i) {\n        owner[0]=i;\n        std::size_t j=0;\n        std::vector<I>\
    \ slack(m+1,inf);\n        std::vector<bool> seen(m+1);\n        do {\n      \
    \      seen[j]=true;\n            const auto row=owner[j];\n            auto delta=inf;\n\
    \            std::size_t k=0;\n            for (std::size_t b=1;b<=m;++b) if (!seen[b])\
    \ {\n                const I d=cost[row-1][b-1]-u[row]-v[b];\n               \
    \ if (d<slack[b]) {slack[b]=d;from[b]=j;}\n                if (slack[b]<delta)\
    \ {delta=slack[b];k=b;}\n            }\n            for (std::size_t b=0;b<=m;++b)\
    \ {\n                if (seen[b]) {\n                    u[owner[b]]+=delta;\n\
    \                    if (b) v[b]-=delta;\n                } else slack[b]-=delta;\n\
    \            }\n            j=k;\n        } while (owner[j]);\n        while (j)\
    \ {\n            const auto k=from[j];\n            owner[j]=owner[k];\n     \
    \       j=k;\n        }\n    }\n    RectangularAssignmentResult result;\n    result.column.resize(n);\n\
    \    for (std::size_t j=1;j<=m;++j) if (owner[j]) {\n        const auto i=owner[j]-1;\n\
    \        result.column[i]=j-1;\n        result.cost+=cost[i][j-1];\n    }\n  \
    \  result.row_dual.assign(u.begin()+1,u.end());\n    result.column_dual.assign(v.begin()+1,v.end());\n\
    \    return result;\n}\n\n} // namespace eez::daily\n#line 4 \"verify/verify-yosupo-graph/yosupo-assignment-daily.test.cpp\"\
    \n#include <iostream>\n#line 6 \"verify/verify-yosupo-graph/yosupo-assignment-daily.test.cpp\"\
    \n\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int n;\n    if (!(std::cin >> n)) return 0;\n    std::vector<std::vector<std::int64_t>>\
    \ a(n,std::vector<std::int64_t>(n));\n    for (auto& row : a) for (auto& x : row)\
    \ std::cin >> x;\n    const auto result = eez::daily::rectangular_assignment(a);\n\
    \    std::cout << result.cost << '\\n';\n    for (int i=0;i<n;++i) std::cout <<\
    \ result.column[i] << \" \\n\"[i+1==n];\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/assignment\"\n#include\
    \ \"../../daily/optimization/RectangularAssignment.hpp\"\n#include <cstdint>\n\
    #include <iostream>\n#include <vector>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n;\n    if (!(std::cin >> n)) return 0;\n\
    \    std::vector<std::vector<std::int64_t>> a(n,std::vector<std::int64_t>(n));\n\
    \    for (auto& row : a) for (auto& x : row) std::cin >> x;\n    const auto result\
    \ = eez::daily::rectangular_assignment(a);\n    std::cout << result.cost << '\\\
    n';\n    for (int i=0;i<n;++i) std::cout << result.column[i] << \" \\n\"[i+1==n];\n\
    }\n"
  dependsOn:
  - daily/optimization/RectangularAssignment.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-graph/yosupo-assignment-daily.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-graph/yosupo-assignment-daily.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-graph/yosupo-assignment-daily.test.cpp
- /verify/verify/verify-yosupo-graph/yosupo-assignment-daily.test.cpp.html
title: verify/verify-yosupo-graph/yosupo-assignment-daily.test.cpp
---
