---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/Smawk.hpp
    title: "SMAWK \u306B\u3088\u308B\u5168\u5358\u8ABF\u884C\u5217\u306E\u884C\u6700\
      \u9069\u5316"
  - icon: ':warning:'
    path: daily/dp/CausalMongeDP.hpp
    title: "\u56E0\u679C\u9806\u5E8F\u4ED8\u304D Monge DP\uFF08\u78BA\u5B9A\u6E08\u307F\
      \ DP \u5024\u3067\u9077\u79FB\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"verify/custom/causal_monge_dp.cpp\"\n#include <algorithm>\n\
    #include <iostream>\n#include <string>\n#line 2 \"daily/dp/CausalMongeDP.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/dp/CausalMongeDP.hpp.html\n#line\
    \ 4 \"daily/dp/CausalMongeDP.hpp\"\n#include <cstddef>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n#line 2 \"daily/algorithm/Smawk.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/Smawk.hpp.html\n#line 5\
    \ \"daily/algorithm/Smawk.hpp\"\n#include <numeric>\n#line 8 \"daily/algorithm/Smawk.hpp\"\
    \n\nnamespace eez::daily {\n\n// better(row, candidate, incumbent) is strict;\
    \ equal columns favor the earliest.\n// For i<j and a<b, better(i,b,a) must imply\
    \ better(j,b,a).\ntemplate<class Better>\nstd::vector<std::size_t> smawk(std::size_t\
    \ rows, std::size_t cols, Better better) {\n    using Size = std::size_t;\n  \
    \  using List = std::vector<Size>;\n    if (!rows) return {};\n    if (!cols)\
    \ throw std::invalid_argument(\"SMAWK needs a column for every row\");\n    List\
    \ ans(rows), row_ids(rows), col_ids(cols);\n    std::iota(row_ids.begin(), row_ids.end(),\
    \ Size(0));\n    std::iota(col_ids.begin(), col_ids.end(), Size(0));\n    const\
    \ auto solve = [&](const auto& self, const List& rr, const List& cc) -> void {\n\
    \        if (rr.empty()) return;\n        List keep, odd;\n        keep.reserve(std::min(rr.size(),\
    \ cc.size()));\n        for (Size c : cc) {\n            while (!keep.empty()\
    \ && better(rr[keep.size() - 1], c, keep.back())) keep.pop_back();\n         \
    \   if (keep.size() < rr.size()) keep.push_back(c);\n        }\n        odd.reserve(rr.size()\
    \ / 2);\n        for (Size i = 1; i < rr.size(); i += 2) odd.push_back(rr[i]);\n\
    \        self(self, odd, keep);\n        Size l = 0;\n        for (Size i = 0;\
    \ i < rr.size(); i += 2) {\n            Size r = keep.size() - 1;\n          \
    \  if (i + 1 < rr.size()) {\n                r = l;\n                while (r\
    \ < keep.size() && keep[r] != ans[rr[i + 1]]) ++r;\n                if (r == keep.size())\
    \ throw std::logic_error(\"inconsistent SMAWK comparator\");\n            }\n\
    \            Size best = l;\n            for (Size j = l + 1; j <= r; ++j) if\
    \ (better(rr[i], keep[j], keep[best])) best = j;\n            ans[rr[i]] = keep[best];\n\
    \            l = r;\n        }\n    };\n    solve(solve, row_ids, col_ids);\n\
    \    return ans;\n}\n\n} // namespace eez::daily\n#line 9 \"daily/dp/CausalMongeDP.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class T>\nstruct CausalMongeResult {\n\
    \    std::vector<T> values;\n    std::vector<std::size_t> predecessor;\n};\n\n\
    // The caller supplies exact arithmetic and a fixed Monge transition matrix.\n\
    template<class T,class Cost,class RowWeight>\nCausalMongeResult<T> causal_monge_dp(std::size_t\
    \ n,T initial,Cost cost,RowWeight row_weight){\n    using S=std::size_t;\n   \
    \ struct Choice {T value;S from;};\n    CausalMongeResult<T> out;\n    if(!n)return\
    \ out;\n    std::vector<T> weight;\n    out.values.reserve(n);out.predecessor.reserve(n);weight.reserve(n);\n\
    \    const auto emit=[&](Choice value){\n        const S j=out.values.size();\n\
    \        out.values.push_back(std::move(value.value));\n        out.predecessor.push_back(value.from);\n\
    \        weight.push_back(row_weight(j,std::as_const(out.values.back())));\n \
    \   };\n    emit({std::move(initial),n});\n    const auto value=[&](S i,S j)->T{return\
    \ weight[i]+cost(i,j);};\n\n    // Pending memo entries summarize earlier rows\
    \ with prefix validity.\n    std::vector<S> memo(n,n);\n    S r=0,c=1,memo_end=1;\n\
    \    while(c<n){\n        const S p=c+std::min(c-r,n-1-c);\n        const auto\
    \ source=[&](S j,S i){return i?r+i-1:j<memo_end?memo[j]:n;};\n        const auto\
    \ found=smawk(p-c+1,c-r+1,[&](S offset,S candidate,S incumbent){\n           \
    \ const S j=c+offset,a=source(j,candidate),b=source(j,incumbent);\n          \
    \  if(a==n)return false;\n            if(b==n)return true;\n            return\
    \ value(a,j)<value(b,j);\n        });\n        std::vector<Choice> best;\n   \
    \     best.reserve(found.size());\n        for(S k=0;k<found.size();++k){\n  \
    \          const S j=c+k,i=source(j,found[k]);\n            if(i==n)throw std::logic_error(\"\
    inconsistent causal Monge matrix\");\n            best.push_back({value(i,j),i});\n\
    \        }\n        emit(best[0]);\n        bool restart=false;\n        for(S\
    \ j=c+1;j<=p;++j){\n            T v=value(j-1,j);\n            if(v<best[j-c].value){\n\
    \                emit({std::move(v),j-1});\n                r=j-1;c=j+1;memo_end=c;restart=true;break;\n\
    \            }\n            emit(best[j-c]);\n            if(j<p && value(j-1,p)<best.back().value){\n\
    \                for(S k=j+1;k<=p;++k)memo[k]=best[k-c].from;\n              \
    \  r=j-1;c=j+1;memo_end=p+1;restart=true;break;\n            }\n        }\n  \
    \      if(!restart){c=p+1;r=std::max(r,best.back().from);}\n    }\n    return\
    \ out;\n}\n\n} // namespace eez::daily\n#line 5 \"verify/custom/causal_monge_dp.cpp\"\
    \nint main(){\n    std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n \
    \   int n;\n    long long c;\n    if(!(std::cin>>n>>c)||n<=0)return 1;\n    using\
    \ W=__int128_t;\n    std::vector<long long> h(n);\n    for(auto& x:h)if(!(std::cin>>x)||x\
    \ < -1000000000000LL||x>1000000000000LL)return 1;\n    if(!std::is_sorted(h.begin(),h.end()))return\
    \ 1;\n    const auto a=eez::daily::causal_monge_dp(n,W(0),[&](std::size_t i,std::size_t\
    \ j){\n        const W d=W(h[j])-h[i];return d*d+c;\n    },[](std::size_t,const\
    \ W& x){return x;});\n    W x=a.values.back();\n    const bool neg=x<0;\n    if(neg)x=-x;\n\
    \    std::string s;\n    do{s+=char('0'+x%10);x/=10;}while(x);\n    if(neg)s+='-';\n\
    \    std::reverse(s.begin(),s.end());std::cout<<s<<'\\n';\n}\n"
  code: "#include <algorithm>\n#include <iostream>\n#include <string>\n#include \"\
    ../../daily/dp/CausalMongeDP.hpp\"\nint main(){\n    std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n\
    \    int n;\n    long long c;\n    if(!(std::cin>>n>>c)||n<=0)return 1;\n    using\
    \ W=__int128_t;\n    std::vector<long long> h(n);\n    for(auto& x:h)if(!(std::cin>>x)||x\
    \ < -1000000000000LL||x>1000000000000LL)return 1;\n    if(!std::is_sorted(h.begin(),h.end()))return\
    \ 1;\n    const auto a=eez::daily::causal_monge_dp(n,W(0),[&](std::size_t i,std::size_t\
    \ j){\n        const W d=W(h[j])-h[i];return d*d+c;\n    },[](std::size_t,const\
    \ W& x){return x;});\n    W x=a.values.back();\n    const bool neg=x<0;\n    if(neg)x=-x;\n\
    \    std::string s;\n    do{s+=char('0'+x%10);x/=10;}while(x);\n    if(neg)s+='-';\n\
    \    std::reverse(s.begin(),s.end());std::cout<<s<<'\\n';\n}\n"
  dependsOn:
  - daily/dp/CausalMongeDP.hpp
  - daily/algorithm/Smawk.hpp
  isVerificationFile: false
  path: verify/custom/causal_monge_dp.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: verify/custom/causal_monge_dp.cpp
layout: document
redirect_from:
- /library/verify/custom/causal_monge_dp.cpp
- /library/verify/custom/causal_monge_dp.cpp.html
title: verify/custom/causal_monge_dp.cpp
---
