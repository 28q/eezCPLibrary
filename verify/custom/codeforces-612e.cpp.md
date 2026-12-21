---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/PermutationKthRoot.hpp
    title: "\u9806\u5217\u306E K \u4E57\u6839\u306E\u69CB\u6210"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://codeforces.com/problemset/problem/612/E
  bundledCode: "#line 1 \"verify/custom/codeforces-612e.cpp\"\n// Local sample verifier\
    \ for https://codeforces.com/problemset/problem/612/E\n#line 2 \"daily/math/PermutationKthRoot.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/PermutationKthRoot.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Returns any q satisfying q^k=p, where p uses zero-based\
    \ images.\ninline std::optional<std::vector<std::size_t>> permutation_kth_root(\n\
    \    std::span<const std::size_t> p,std::uint64_t k) {\n    using I=std::size_t;\n\
    \    using U=std::uint64_t;\n    static_assert(std::numeric_limits<I>::digits<=64);\n\
    \    if(p.size()==std::numeric_limits<I>::max()) throw std::length_error(\"permutation\
    \ too large\");\n    const auto n=p.size();\n    std::vector<bool> seen(n,false);\n\
    \    for(const auto i:p) {\n        if(i>=n || seen[i]) throw std::invalid_argument(\"\
    invalid permutation image\");\n        seen[i]=true;\n    }\n    if(!k) {\n  \
    \      for(I i=0;i<n;++i) if(p[i]!=i) return std::nullopt;\n        return std::vector<I>(p.begin(),p.end());\n\
    \    }\n    if(k==1) return std::vector<I>(p.begin(),p.end());\n    seen.assign(n,false);\n\
    \    std::vector<std::vector<I>> heads(n+1);\n    for(I i=0;i<n;++i) if(!seen[i])\
    \ {\n        I v=i,len=0;\n        do { seen[v]=true;++len;v=p[v]; } while(v!=i);\n\
    \        heads[len].push_back(i);\n    }\n    std::vector<I> q(n),cycle;\n   \
    \ for(I len=1;len<=n;++len) {\n        const auto& group=heads[len];\n       \
    \ if(group.empty()) continue;\n        U core=k;\n        for(auto g=std::gcd(core,U(len));g>1;g=std::gcd(core,U(len)))\
    \ core/=g;\n        const auto need=k/core;\n        if(need>group.size() || group.size()%need)\
    \ return std::nullopt;\n        const auto width=static_cast<I>(need),step=static_cast<I>(core%len);\n\
    \        cycle.resize(width*len);\n        for(I i=0;i<group.size();i+=width)\
    \ {\n            for(I j=0;j<width;++j) {\n                I row=0,v=group[i+j];\n\
    \                for(I t=0;t<len;++t) {\n                    cycle[row*width+j]=v;\n\
    \                    v=p[v];\n                    row=row>=len-step?row-(len-step):row+step;\n\
    \                }\n            }\n            for(I j=0;j+1<cycle.size();++j)\
    \ q[cycle[j]]=cycle[j+1];\n            q[cycle.back()]=cycle[0];\n        }\n\
    \    }\n    return q;\n}\n}  // namespace eez::daily\n#line 4 \"verify/custom/codeforces-612e.cpp\"\
    \n#include <iostream>\n#line 6 \"verify/custom/codeforces-612e.cpp\"\n\nint main()\
    \ {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    std::size_t\
    \ n;\n    if(!(std::cin>>n)) return 0;\n    std::vector<std::size_t> p(n);\n \
    \   for(auto& x:p) { std::cin>>x;--x; }\n    const auto q=eez::daily::permutation_kth_root(p,2);\n\
    \    if(!q) { std::cout<<-1<<'\\n';return 0; }\n    for(std::size_t i=0;i<n;++i)\
    \ std::cout<<((*q)[i]+1)<<(i+1==n?'\\n':' ');\n}\n"
  code: "// Local sample verifier for https://codeforces.com/problemset/problem/612/E\n\
    #include \"../../daily/math/PermutationKthRoot.hpp\"\n#include <cstddef>\n#include\
    \ <iostream>\n#include <vector>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    std::size_t n;\n    if(!(std::cin>>n)) return\
    \ 0;\n    std::vector<std::size_t> p(n);\n    for(auto& x:p) { std::cin>>x;--x;\
    \ }\n    const auto q=eez::daily::permutation_kth_root(p,2);\n    if(!q) { std::cout<<-1<<'\\\
    n';return 0; }\n    for(std::size_t i=0;i<n;++i) std::cout<<((*q)[i]+1)<<(i+1==n?'\\\
    n':' ');\n}\n"
  dependsOn:
  - daily/math/PermutationKthRoot.hpp
  isVerificationFile: false
  path: verify/custom/codeforces-612e.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: verify/custom/codeforces-612e.cpp
layout: document
redirect_from:
- /library/verify/custom/codeforces-612e.cpp
- /library/verify/custom/codeforces-612e.cpp.html
title: verify/custom/codeforces-612e.cpp
---
