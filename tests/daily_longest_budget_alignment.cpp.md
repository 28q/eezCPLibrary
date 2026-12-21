---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/LongestBudgetAlignment.hpp
    title: "\u4E0D\u4E00\u81F4\u8CBB\u7528\u304C\u4E0A\u9650\u4EE5\u5185\u306E\u6700\
      \u9577\u5BFE\u5FDC\u533A\u9593"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/LongestBudgetAlignment.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/LongestBudgetAlignment.hpp.html\n\
    #include <algorithm>\n#include <concepts>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <type_traits>\n#include <utility>\n\
    \nnamespace eez::daily {\n\nstruct LongestBudgetAlignment {\n    std::size_t first=0,second=0,length=0;\n\
    \    std::uint64_t cost=0;\n};\n\n// score(i,j) is a pure integer nonnegative\
    \ comparison cost, without insertions or deletions.\ntemplate<class Score>\nLongestBudgetAlignment\
    \ longest_budget_alignment(\n    std::size_t n,std::size_t m,std::uint64_t budget,Score&&\
    \ score) {\n    using Z=std::size_t;\n    using U=std::uint64_t;\n    using Cost=std::remove_cvref_t<decltype(score(Z{},Z{}))>;\n\
    \    static_assert(std::integral<Cost> && std::numeric_limits<Cost>::digits<=64);\n\
    \    LongestBudgetAlignment best;\n    if (!n || !m) return best;\n    auto cost=[&](Z\
    \ i,Z j) {\n        const Cost w=score(i,j);\n        if constexpr (std::signed_integral<Cost>)\n\
    \            if (w<0) throw std::invalid_argument(\"negative aligned position\
    \ cost\");\n        return U(w);\n    };\n    auto diagonal=[&](Z a,Z b) {\n \
    \       const auto len=std::min(n-a,m-b);\n        U sum=0;\n        for (Z l=0,r=0;r<len;++r)\
    \ {\n            const auto w=cost(a+r,b+r);\n            if (w>budget) {sum=0;l=r+1;continue;}\n\
    \            while (sum>budget-w) {\n                sum-=cost(a+l,b+l);\n   \
    \             ++l;\n            }\n            sum+=w;\n            const auto\
    \ width=r-l+1;\n            if (width>best.length || (width==best.length &&\n\
    \                std::pair{a+l,b+l}<std::pair{best.first,best.second}))\n    \
    \            best={a+l,b+l,width,sum};\n        }\n    };\n    for (Z a=0;a<n;++a)\
    \ diagonal(a,0);\n    for (Z b=1;b<m;++b) diagonal(0,b);\n    return best;\n}\n\
    \ntemplate<class A,class B>\nLongestBudgetAlignment longest_mismatch_alignment(const\
    \ A& a,const B& b,std::uint64_t budget) {\n    return longest_budget_alignment(a.size(),b.size(),budget,[&](std::size_t\
    \ i,std::size_t j) {\n        return !(a[i]==b[j]);\n    });\n}\n\n} // namespace\
    \ eez::daily\n#line 2 \"tests/daily_longest_budget_alignment.cpp\"\n#include <array>\n\
    #include <cassert>\n#include <random>\n#include <string>\n#include <vector>\n\
    using namespace eez::daily;\nusing U=std::uint64_t;\nusing Z=std::size_t;\nconstexpr\
    \ U top=std::numeric_limits<U>::max();\n\ntemplate<class Score>\nLongestBudgetAlignment\
    \ oracle(Z n,Z m,U budget,Score score) {\n    LongestBudgetAlignment best;\n \
    \   for (Z a=0;a<n;++a) for (Z b=0;b<m;++b) {\n        U sum=0;\n        for (Z\
    \ k=0;k<std::min(n-a,m-b);++k) {\n            const U w=score(a+k,b+k);\n    \
    \        if (w>top-sum) break;\n            sum+=w;\n            if (sum>budget)\
    \ break;\n            if (k+1>best.length) best={a,b,k+1,sum};\n        }\n  \
    \  }\n    return best;\n}\nvoid same(LongestBudgetAlignment a,LongestBudgetAlignment\
    \ b) {\n    assert(a.first==b.first && a.second==b.second && a.length==b.length\
    \ && a.cost==b.cost);\n}\nint main() {\n    std::mt19937 rng(9244);\n    for (int\
    \ t=0;t<6800;++t) {\n        const Z n=rng()%20,m=rng()%21;\n        const U budget=t%3==0?top:\
    \ t%3==1?top/2:rng()%42;\n        std::vector<U> w(n*m);\n        for (auto& v:w)\
    \ {\n            const std::array<U,7> choices={0,1,7,19,top-4,top/2,top};\n \
    \           v=choices[rng()%choices.size()];\n        }\n        auto score=[&](Z\
    \ i,Z j){return w[i*m+j];};\n        same(longest_budget_alignment(n,m,budget,score),oracle(n,m,budget,score));\n\
    \        std::vector<int> a(n),b(m);\n        for (auto& x:a) x=int(rng()%6)-3;\n\
    \        for (auto& x:b) x=int(rng()%6)-3;\n        same(longest_mismatch_alignment(a,b,budget),oracle(n,m,budget,[&](Z\
    \ i,Z j){return a[i]!=b[j];}));\n    }\n    try { longest_budget_alignment(1,1,0,[](Z,Z){return\
    \ -1;}); assert(false); }\n    catch (const std::invalid_argument&) {}\n    const\
    \ auto wide=longest_budget_alignment(2,2,top,[](Z i,Z j){return i==j?top:0;});\n\
    \    assert(wide.first==0 && wide.second==0 && wide.length==1 && wide.cost==top);\n\
    \    const auto stress=longest_mismatch_alignment(std::string(22000,'a'),std::string(1300,'a'),0);\n\
    \    assert(stress.length==1300 && stress.first==0 && stress.second==0 && stress.cost==0);\n\
    }\n"
  code: "#include \"../daily/string/LongestBudgetAlignment.hpp\"\n#include <array>\n\
    #include <cassert>\n#include <random>\n#include <string>\n#include <vector>\n\
    using namespace eez::daily;\nusing U=std::uint64_t;\nusing Z=std::size_t;\nconstexpr\
    \ U top=std::numeric_limits<U>::max();\n\ntemplate<class Score>\nLongestBudgetAlignment\
    \ oracle(Z n,Z m,U budget,Score score) {\n    LongestBudgetAlignment best;\n \
    \   for (Z a=0;a<n;++a) for (Z b=0;b<m;++b) {\n        U sum=0;\n        for (Z\
    \ k=0;k<std::min(n-a,m-b);++k) {\n            const U w=score(a+k,b+k);\n    \
    \        if (w>top-sum) break;\n            sum+=w;\n            if (sum>budget)\
    \ break;\n            if (k+1>best.length) best={a,b,k+1,sum};\n        }\n  \
    \  }\n    return best;\n}\nvoid same(LongestBudgetAlignment a,LongestBudgetAlignment\
    \ b) {\n    assert(a.first==b.first && a.second==b.second && a.length==b.length\
    \ && a.cost==b.cost);\n}\nint main() {\n    std::mt19937 rng(9244);\n    for (int\
    \ t=0;t<6800;++t) {\n        const Z n=rng()%20,m=rng()%21;\n        const U budget=t%3==0?top:\
    \ t%3==1?top/2:rng()%42;\n        std::vector<U> w(n*m);\n        for (auto& v:w)\
    \ {\n            const std::array<U,7> choices={0,1,7,19,top-4,top/2,top};\n \
    \           v=choices[rng()%choices.size()];\n        }\n        auto score=[&](Z\
    \ i,Z j){return w[i*m+j];};\n        same(longest_budget_alignment(n,m,budget,score),oracle(n,m,budget,score));\n\
    \        std::vector<int> a(n),b(m);\n        for (auto& x:a) x=int(rng()%6)-3;\n\
    \        for (auto& x:b) x=int(rng()%6)-3;\n        same(longest_mismatch_alignment(a,b,budget),oracle(n,m,budget,[&](Z\
    \ i,Z j){return a[i]!=b[j];}));\n    }\n    try { longest_budget_alignment(1,1,0,[](Z,Z){return\
    \ -1;}); assert(false); }\n    catch (const std::invalid_argument&) {}\n    const\
    \ auto wide=longest_budget_alignment(2,2,top,[](Z i,Z j){return i==j?top:0;});\n\
    \    assert(wide.first==0 && wide.second==0 && wide.length==1 && wide.cost==top);\n\
    \    const auto stress=longest_mismatch_alignment(std::string(22000,'a'),std::string(1300,'a'),0);\n\
    \    assert(stress.length==1300 && stress.first==0 && stress.second==0 && stress.cost==0);\n\
    }\n"
  dependsOn:
  - daily/string/LongestBudgetAlignment.hpp
  isVerificationFile: false
  path: tests/daily_longest_budget_alignment.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_longest_budget_alignment.cpp
layout: document
redirect_from:
- /library/tests/daily_longest_budget_alignment.cpp
- /library/tests/daily_longest_budget_alignment.cpp.html
title: tests/daily_longest_budget_alignment.cpp
---
