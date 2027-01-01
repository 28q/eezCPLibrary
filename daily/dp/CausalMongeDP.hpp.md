---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/Smawk.hpp
    title: "SMAWK \u306B\u3088\u308B\u5168\u5358\u8ABF\u884C\u5217\u306E\u884C\u6700\
      \u9069\u5316"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/causal_monge_dp.cpp
    title: tests/causal_monge_dp.cpp
  - icon: ':warning:'
    path: verify/custom/causal_monge_dp.cpp
    title: verify/custom/causal_monge_dp.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/CausalMongeDP.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/CausalMongeDP.hpp
  bundledCode: "#line 2 \"daily/dp/CausalMongeDP.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/CausalMongeDP.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <stdexcept>\n#include <utility>\n\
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
    \ out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/CausalMongeDP.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/CausalMongeDP.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n#include \"../algorithm/Smawk.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nstruct CausalMongeResult {\n    std::vector<T> values;\n\
    \    std::vector<std::size_t> predecessor;\n};\n\n// The caller supplies exact\
    \ arithmetic and a fixed Monge transition matrix.\ntemplate<class T,class Cost,class\
    \ RowWeight>\nCausalMongeResult<T> causal_monge_dp(std::size_t n,T initial,Cost\
    \ cost,RowWeight row_weight){\n    using S=std::size_t;\n    struct Choice {T\
    \ value;S from;};\n    CausalMongeResult<T> out;\n    if(!n)return out;\n    std::vector<T>\
    \ weight;\n    out.values.reserve(n);out.predecessor.reserve(n);weight.reserve(n);\n\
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
    \ out;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/Smawk.hpp
  isVerificationFile: false
  path: daily/dp/CausalMongeDP.hpp
  requiredBy:
  - tests/causal_monge_dp.cpp
  - verify/custom/causal_monge_dp.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/CausalMongeDP.hpp
layout: document
title: "\u56E0\u679C\u9806\u5E8F\u4ED8\u304D Monge DP\uFF08\u78BA\u5B9A\u6E08\u307F\
  \ DP \u5024\u3067\u9077\u79FB\uFF09"
---

遷移元の DP 値が確定してからでないと行を評価できない Monge 型の最小化を、
遷移コストの呼び出し回数を抑えて解きます。

## API

- `causal_monge_dp(n,initial,cost,row_weight)`：
  `values[0]=initial`、j>0 に対し
  `values[j] = min_{i<j}(row_weight(i,values[i]) + cost(i,j))`。
  `predecessor[j]` は最小の最適遷移元。`predecessor[0]=n`。
  n=0 は空。確定した `row_weight` は各状態につき1回だけ呼びます。
- 固定された有限の遷移費用が、a<b<c<d に対して
  `cost(a,c)+cost(b,d) <= cost(a,d)+cost(b,c)` を満たす必要があります。
  条件は自動検査しません。遷移元は必ず確定済みですが、遷移先 j の費用を
  j の値が確定する前に問い合わせるので、未来の費用パラメータはあらかじめ必要です。
- 加算・比較は引数の型に従います。和が収まる型（例: 符号付き128ビット）を
  選んでください。無限大の特別扱い・オーバーフロー検査はありません。

確定済みの行に SMAWK を適用し、新たに確定した行が解を変えるところで探索範囲を切り直します。
繰り越す行は、それ以前の行の最小値です。各候補には有効な列の前方区間があり、
後の列で候補になる行は先の列でも候補です。新しい行が先の列でこの最小値を
厳密に下回れば、Monge 条件により後の列でも残る全候補を下回ります。
各段の費用は捨てる行または確定する列に割り当てられるため、費用・行重みの呼び出しは O(n)。
補助領域も O(n) です。

```cpp
#include <cassert>
#include "daily/dp/CausalMongeDP.hpp"
int main(){
    const auto r=eez::daily::causal_monge_dp(5,0LL,
        [](std::size_t i,std::size_t j){const auto d=static_cast<long long>(j-i);return d*d;},
        [](std::size_t,const long long& x){return x;});
    assert(r.values[4]==4 && r.predecessor[4]==3);
}
```

参考: [Galil–Park, A linear-time algorithm for concave one-dimensional dynamic programming](https://gwern.net/doc/cs/algorithm/1990-galil.pdf)。
高さが昇順の [AtCoder DP Contest Z](https://atcoder.jp/contests/dp/tasks/dp_z) は二乗距離を使う特殊例です。
