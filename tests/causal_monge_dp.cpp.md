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
  bundledCode: "#line 1 \"tests/causal_monge_dp.cpp\"\n#include <cassert>\n#include\
    \ <cstdint>\n#include <iostream>\n#include <random>\n#line 2 \"daily/dp/CausalMongeDP.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/dp/CausalMongeDP.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n#line 2 \"daily/algorithm/Smawk.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/Smawk.hpp.html\n\
    #line 5 \"daily/algorithm/Smawk.hpp\"\n#include <numeric>\n#line 8 \"daily/algorithm/Smawk.hpp\"\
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
    \ out;\n}\n\n} // namespace eez::daily\n#line 6 \"tests/causal_monge_dp.cpp\"\n\
    using S=std::size_t;\nusing W=__int128_t;\nint main(){\n    std::mt19937 rng(11752);\n\
    \    S cells=0,calls=0;\n    double max_calls=0;\n    for(int t=0;t<12500;++t){\n\
    \        const S n=rng()%85;\n        std::vector<W> a(n),b(n);\n        std::vector<std::vector<W>>\
    \ matrix(n,std::vector<W>(n));\n        for(S i=0;i<n;++i){\n            a[i]=int(rng()%21)-10;b[i]=int(rng()%17)-8;\n\
    \            for(S j=0;j<n;++j)if(i && j){\n                const int cross=t%7?int(rng()%6):0;\n\
    \                matrix[i][j]=matrix[i][j-1]+matrix[i-1][j]-matrix[i-1][j-1]-cross;\n\
    \            }\n        }\n        for(S i=0;i<n;++i)for(S j=0;j<n;++j)\n    \
    \        if(t%9)matrix[i][j]+=a[i]+b[j];\n        auto weight=[&](S i,W x)->W{return\
    \ t%3==0?x:i%2?-x+3:x-2;};\n        std::vector<W> want(n),row(n);\n        std::vector<S>\
    \ pre(n,n);\n        if(n)row[0]=weight(0,want[0]);\n        for(S j=1;j<n;++j){\n\
    \            pre[j]=0;want[j]=row[0]+matrix[0][j];\n            for(S i=1;i<j;++i){\n\
    \                const W y=row[i]+matrix[i][j];\n                if(y<want[j]){want[j]=y;pre[j]=i;}\n\
    \            }\n            row[j]=weight(j,want[j]);\n        }\n        S known=0,used=0;\n\
    \        const auto got=eez::daily::causal_monge_dp(n,W(0),[&](S i,S j){\n   \
    \         assert(i<known && i<j && j<n);++used;\n            return matrix[i][j];\n\
    \        },[&](S i,const W& x){assert(i==known++ && x==want[i]);return weight(i,x);});\n\
    \        assert(known==n && got.values==want && got.predecessor==pre);\n     \
    \   assert(used<=32*n);\n        if(n)max_calls=std::max(max_calls,double(used)/n);\n\
    \        calls+=used;cells+=n;\n    }\n    const auto wide=eez::daily::causal_monge_dp(3,W(1)<<90,\n\
    \        [](S,S){return W(1)<<80;},[](S,const W& x){return x;});\n    assert(wide.values.back()==(W(1)<<90)+(W(1)<<80)\
    \ && wide.predecessor.back()==0);\n    std::cout<<cells<<\" cells, \"<<calls<<\"\
    \ cost calls, max \"<<max_calls<<\" per state\\n\";\n}\n"
  code: "#include <cassert>\n#include <cstdint>\n#include <iostream>\n#include <random>\n\
    #include \"../daily/dp/CausalMongeDP.hpp\"\nusing S=std::size_t;\nusing W=__int128_t;\n\
    int main(){\n    std::mt19937 rng(11752);\n    S cells=0,calls=0;\n    double\
    \ max_calls=0;\n    for(int t=0;t<12500;++t){\n        const S n=rng()%85;\n \
    \       std::vector<W> a(n),b(n);\n        std::vector<std::vector<W>> matrix(n,std::vector<W>(n));\n\
    \        for(S i=0;i<n;++i){\n            a[i]=int(rng()%21)-10;b[i]=int(rng()%17)-8;\n\
    \            for(S j=0;j<n;++j)if(i && j){\n                const int cross=t%7?int(rng()%6):0;\n\
    \                matrix[i][j]=matrix[i][j-1]+matrix[i-1][j]-matrix[i-1][j-1]-cross;\n\
    \            }\n        }\n        for(S i=0;i<n;++i)for(S j=0;j<n;++j)\n    \
    \        if(t%9)matrix[i][j]+=a[i]+b[j];\n        auto weight=[&](S i,W x)->W{return\
    \ t%3==0?x:i%2?-x+3:x-2;};\n        std::vector<W> want(n),row(n);\n        std::vector<S>\
    \ pre(n,n);\n        if(n)row[0]=weight(0,want[0]);\n        for(S j=1;j<n;++j){\n\
    \            pre[j]=0;want[j]=row[0]+matrix[0][j];\n            for(S i=1;i<j;++i){\n\
    \                const W y=row[i]+matrix[i][j];\n                if(y<want[j]){want[j]=y;pre[j]=i;}\n\
    \            }\n            row[j]=weight(j,want[j]);\n        }\n        S known=0,used=0;\n\
    \        const auto got=eez::daily::causal_monge_dp(n,W(0),[&](S i,S j){\n   \
    \         assert(i<known && i<j && j<n);++used;\n            return matrix[i][j];\n\
    \        },[&](S i,const W& x){assert(i==known++ && x==want[i]);return weight(i,x);});\n\
    \        assert(known==n && got.values==want && got.predecessor==pre);\n     \
    \   assert(used<=32*n);\n        if(n)max_calls=std::max(max_calls,double(used)/n);\n\
    \        calls+=used;cells+=n;\n    }\n    const auto wide=eez::daily::causal_monge_dp(3,W(1)<<90,\n\
    \        [](S,S){return W(1)<<80;},[](S,const W& x){return x;});\n    assert(wide.values.back()==(W(1)<<90)+(W(1)<<80)\
    \ && wide.predecessor.back()==0);\n    std::cout<<cells<<\" cells, \"<<calls<<\"\
    \ cost calls, max \"<<max_calls<<\" per state\\n\";\n}\n"
  dependsOn:
  - daily/dp/CausalMongeDP.hpp
  - daily/algorithm/Smawk.hpp
  isVerificationFile: false
  path: tests/causal_monge_dp.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/causal_monge_dp.cpp
layout: document
redirect_from:
- /library/tests/causal_monge_dp.cpp
- /library/tests/causal_monge_dp.cpp.html
title: tests/causal_monge_dp.cpp
---
