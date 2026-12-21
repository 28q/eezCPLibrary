---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/binary_quadratic_cut.cpp
    title: tests/binary_quadratic_cut.cpp
  - icon: ':warning:'
    path: verify/custom/binary_quadratic_cut.cpp
    title: verify/custom/binary_quadratic_cut.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/BinaryQuadraticCut.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/BinaryQuadraticCut.hpp
  bundledCode: "#line 2 \"daily/optimization/BinaryQuadraticCut.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/BinaryQuadraticCut.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <tuple>\n\
    #include <vector>\n\nnamespace eez::daily {\nclass BinaryQuadraticCut {\npublic:\n\
    \    using Wide=__int128_t;\n    struct Term {int u,v; std::int64_t coefficient;};\n\
    \    struct Arc {int from,to; Wide capacity;};\n    struct Result {\n        Wide\
    \ twice_lower_bound;\n        std::vector<int> labels; // -1 means unknown.\n\
    \        std::optional<Wide> exact_value;\n    };\nprivate:\n    int n_,s_,t_;\n\
    \    bool lifted_=false;\n    Wide offset_;\n    std::vector<Arc> arcs_;\n\npublic:\n\
    \    BinaryQuadraticCut(std::span<const std::int64_t> unary,std::span<const Term>\
    \ terms,\n                       std::int64_t constant=0):offset_(constant) {\n\
    \        constexpr auto lim=std::size_t(std::numeric_limits<int>::max());\n  \
    \      if(unary.size()>(lim-2)/2 || terms.size()>lim)\n            throw std::length_error(\"\
    binary quadratic cut size\");\n        n_=int(unary.size());\n        std::vector<Wide>\
    \ a(unary.begin(),unary.end());\n        std::vector<Term> pairs;\n        for(auto\
    \ e:terms){\n            if(e.u<0 || e.v<0 || e.u>=n_ || e.v>=n_)\n          \
    \      throw std::out_of_range(\"binary quadratic variable\");\n            if(e.u==e.v){a[e.u]+=e.coefficient;continue;}\n\
    \            if(e.u>e.v)std::swap(e.u,e.v);\n            pairs.push_back(e);\n\
    \        }\n        std::sort(pairs.begin(),pairs.end(),[](auto x,auto y){\n \
    \           return std::tie(x.u,x.v)<std::tie(y.u,y.v);\n        });\n       \
    \ struct Pair {int u,v;Wide b;};\n        std::vector<Pair> unique;\n        for(auto\
    \ [u,v,b]:pairs){\n            if(!unique.empty() && unique.back().u==u && unique.back().v==v)unique.back().b+=b;\n\
    \            else unique.push_back({u,v,b});\n        }\n        for(auto e:unique)if(e.b>0)lifted_=true;\n\
    \        s_=lifted_?2*n_:n_;t_=s_+1;\n        std::vector<Wide> linear(s_);\n\
    \        const auto term=[&](int u,int v,Wide b){\n            // b*x*y = b*x\
    \ + (-b)*x*(1-y), for b<=0.\n            if(b){linear[u]+=b;arcs_.push_back({u,v,-b});}\n\
    \        };\n        if(lifted_){\n            offset_*=2;\n            for(int\
    \ i=0;i<n_;++i){offset_+=a[i];linear[i]+=a[i];linear[i+n_]-=a[i];}\n         \
    \   for(auto [u,v,b]:unique){\n                if(b<0){\n                    offset_+=b;linear[u+n_]-=b;linear[v+n_]-=b;\n\
    \                    term(u,v,b);term(u+n_,v+n_,b);\n                }else if(b>0){\n\
    \                    linear[u]+=b;linear[v]+=b;\n                    term(u,v+n_,-b);term(u+n_,v,-b);\n\
    \                }\n            }\n        }else{\n            linear=std::move(a);\n\
    \            for(auto [u,v,b]:unique)term(u,v,b);\n        }\n        for(int\
    \ i=0;i<s_;++i){\n            if(linear[i]>0)arcs_.push_back({i,t_,linear[i]});\n\
    \            if(linear[i]<0){offset_+=linear[i];arcs_.push_back({s_,i,-linear[i]});}\n\
    \        }\n    }\n    int source() const {return s_;}\n    int sink() const {return\
    \ t_;}\n    int vertex_count() const {return t_+1;}\n    bool lifted() const {return\
    \ lifted_;}\n    Wide offset() const {return offset_;}\n    std::span<const Arc>\
    \ arcs() const {return arcs_;}\n\n    // flow follows arcs() order. Equal flow\
    \ and cut values certify optimality.\n    Result decode(std::span<const std::uint8_t>\
    \ side,std::span<const Wide> flow) const {\n        if(side.size()!=std::size_t(vertex_count())\
    \ || flow.size()!=arcs_.size() || side[s_]!=1 || side[t_]!=0)\n            throw\
    \ std::invalid_argument(\"binary quadratic cut certificate shape\");\n       \
    \ for(auto x:side)if(x>1)throw std::invalid_argument(\"nonbinary cut mask\");\n\
    \        std::vector<Wide> balance(vertex_count());\n        Wide cut=0;\n   \
    \     for(std::size_t i=0;i<arcs_.size();++i){\n            const auto [u,v,cap]=arcs_[i];\n\
    \            if(flow[i]<0 || flow[i]>cap)throw std::invalid_argument(\"invalid\
    \ cut flow\");\n            balance[u]+=flow[i];balance[v]-=flow[i];\n       \
    \     if(side[u] && !side[v])cut+=cap;\n        }\n        for(int i=0;i<s_;++i)if(balance[i])throw\
    \ std::invalid_argument(\"cut flow not conserved\");\n        if(balance[s_]!=cut\
    \ || balance[t_]!=-cut)\n            throw std::invalid_argument(\"cut not certified\
    \ minimum\");\n        Result result{(offset_+cut)*(lifted_?1:2),{},std::nullopt};\n\
    \        bool complete=true;\n        for(int i=0;i<n_;++i){\n            const\
    \ bool known=!lifted_ || side[i]!=side[i+n_];\n            result.labels.push_back(known?int(side[i]):-1);\n\
    \            complete=complete&&known;\n        }\n        if(complete)result.exact_value=result.twice_lower_bound/2;\n\
    \        return result;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/BinaryQuadraticCut.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/BinaryQuadraticCut.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <tuple>\n\
    #include <vector>\n\nnamespace eez::daily {\nclass BinaryQuadraticCut {\npublic:\n\
    \    using Wide=__int128_t;\n    struct Term {int u,v; std::int64_t coefficient;};\n\
    \    struct Arc {int from,to; Wide capacity;};\n    struct Result {\n        Wide\
    \ twice_lower_bound;\n        std::vector<int> labels; // -1 means unknown.\n\
    \        std::optional<Wide> exact_value;\n    };\nprivate:\n    int n_,s_,t_;\n\
    \    bool lifted_=false;\n    Wide offset_;\n    std::vector<Arc> arcs_;\n\npublic:\n\
    \    BinaryQuadraticCut(std::span<const std::int64_t> unary,std::span<const Term>\
    \ terms,\n                       std::int64_t constant=0):offset_(constant) {\n\
    \        constexpr auto lim=std::size_t(std::numeric_limits<int>::max());\n  \
    \      if(unary.size()>(lim-2)/2 || terms.size()>lim)\n            throw std::length_error(\"\
    binary quadratic cut size\");\n        n_=int(unary.size());\n        std::vector<Wide>\
    \ a(unary.begin(),unary.end());\n        std::vector<Term> pairs;\n        for(auto\
    \ e:terms){\n            if(e.u<0 || e.v<0 || e.u>=n_ || e.v>=n_)\n          \
    \      throw std::out_of_range(\"binary quadratic variable\");\n            if(e.u==e.v){a[e.u]+=e.coefficient;continue;}\n\
    \            if(e.u>e.v)std::swap(e.u,e.v);\n            pairs.push_back(e);\n\
    \        }\n        std::sort(pairs.begin(),pairs.end(),[](auto x,auto y){\n \
    \           return std::tie(x.u,x.v)<std::tie(y.u,y.v);\n        });\n       \
    \ struct Pair {int u,v;Wide b;};\n        std::vector<Pair> unique;\n        for(auto\
    \ [u,v,b]:pairs){\n            if(!unique.empty() && unique.back().u==u && unique.back().v==v)unique.back().b+=b;\n\
    \            else unique.push_back({u,v,b});\n        }\n        for(auto e:unique)if(e.b>0)lifted_=true;\n\
    \        s_=lifted_?2*n_:n_;t_=s_+1;\n        std::vector<Wide> linear(s_);\n\
    \        const auto term=[&](int u,int v,Wide b){\n            // b*x*y = b*x\
    \ + (-b)*x*(1-y), for b<=0.\n            if(b){linear[u]+=b;arcs_.push_back({u,v,-b});}\n\
    \        };\n        if(lifted_){\n            offset_*=2;\n            for(int\
    \ i=0;i<n_;++i){offset_+=a[i];linear[i]+=a[i];linear[i+n_]-=a[i];}\n         \
    \   for(auto [u,v,b]:unique){\n                if(b<0){\n                    offset_+=b;linear[u+n_]-=b;linear[v+n_]-=b;\n\
    \                    term(u,v,b);term(u+n_,v+n_,b);\n                }else if(b>0){\n\
    \                    linear[u]+=b;linear[v]+=b;\n                    term(u,v+n_,-b);term(u+n_,v,-b);\n\
    \                }\n            }\n        }else{\n            linear=std::move(a);\n\
    \            for(auto [u,v,b]:unique)term(u,v,b);\n        }\n        for(int\
    \ i=0;i<s_;++i){\n            if(linear[i]>0)arcs_.push_back({i,t_,linear[i]});\n\
    \            if(linear[i]<0){offset_+=linear[i];arcs_.push_back({s_,i,-linear[i]});}\n\
    \        }\n    }\n    int source() const {return s_;}\n    int sink() const {return\
    \ t_;}\n    int vertex_count() const {return t_+1;}\n    bool lifted() const {return\
    \ lifted_;}\n    Wide offset() const {return offset_;}\n    std::span<const Arc>\
    \ arcs() const {return arcs_;}\n\n    // flow follows arcs() order. Equal flow\
    \ and cut values certify optimality.\n    Result decode(std::span<const std::uint8_t>\
    \ side,std::span<const Wide> flow) const {\n        if(side.size()!=std::size_t(vertex_count())\
    \ || flow.size()!=arcs_.size() || side[s_]!=1 || side[t_]!=0)\n            throw\
    \ std::invalid_argument(\"binary quadratic cut certificate shape\");\n       \
    \ for(auto x:side)if(x>1)throw std::invalid_argument(\"nonbinary cut mask\");\n\
    \        std::vector<Wide> balance(vertex_count());\n        Wide cut=0;\n   \
    \     for(std::size_t i=0;i<arcs_.size();++i){\n            const auto [u,v,cap]=arcs_[i];\n\
    \            if(flow[i]<0 || flow[i]>cap)throw std::invalid_argument(\"invalid\
    \ cut flow\");\n            balance[u]+=flow[i];balance[v]-=flow[i];\n       \
    \     if(side[u] && !side[v])cut+=cap;\n        }\n        for(int i=0;i<s_;++i)if(balance[i])throw\
    \ std::invalid_argument(\"cut flow not conserved\");\n        if(balance[s_]!=cut\
    \ || balance[t_]!=-cut)\n            throw std::invalid_argument(\"cut not certified\
    \ minimum\");\n        Result result{(offset_+cut)*(lifted_?1:2),{},std::nullopt};\n\
    \        bool complete=true;\n        for(int i=0;i<n_;++i){\n            const\
    \ bool known=!lifted_ || side[i]!=side[i+n_];\n            result.labels.push_back(known?int(side[i]):-1);\n\
    \            complete=complete&&known;\n        }\n        if(complete)result.exact_value=result.twice_lower_bound/2;\n\
    \        return result;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/BinaryQuadraticCut.hpp
  requiredBy:
  - verify/custom/binary_quadratic_cut.cpp
  - tests/binary_quadratic_cut.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/BinaryQuadraticCut.hpp
layout: document
title: "0/1 \u4E8C\u6B21\u76EE\u7684\u95A2\u6570\u306E\u6700\u5C0F\u30AB\u30C3\u30C8\
  \u3068\u4E0B\u754C"
---

## 問題

0/1 変数の選択費用とペアの同時選択費用が与えられる。二次目的関数の最小値、またはその下界と固定できる変数を求める。

## API

- `BinaryQuadraticCut(unary,terms,constant=0)`：目的関数は
  定数 + Σaᵢxᵢ + Σbᵢⱼxᵢxⱼ。入力は符号付き64ビット。
  組は `Term{u,v,coefficient}`、変数番号は 0-indexed で範囲外は `std::out_of_range`。順序違いの組や重複をまとめ、自己対は一次項に加える。
- `vertex_count()`、`source()`、`sink()`、`arcs()` を使って最大流を解きます。
  容量と定数差 `offset()` は符号付き128ビットです。容量自体は非負です。
  `lifted()` が偽なら $n+2$ 頂点（まとめた二次係数がすべて非正）、真なら $2n+2$ 頂点。
- `decode(side,flow)`：各頂点の始点側を1、終点側を0とするマスクと、
  `arcs()` 順の流量を渡します。流量保存則とカット値との一致を確認し、
  不正な証明は `std::invalid_argument`。流量は各容量の範囲内で、カットの始点は1、終点は0でなければならない。
- 結果は `twice_lower_bound`（厳密な下界の2倍）と `labels`。
  `labels` の $-1$ は未確定、$0,1$ は固定できる値。下界は `twice_lower_bound` を2で割った有理数で、奇数なら半整数。任意の割当のうち確定したビットを上書きしても
  元の目的関数は悪化しません。全ビットを復元できたときは `exact_value` も返ります。
  一般の二次目的関数を厳密に最小化する機能ではありません。

辺の項が $m\ge2$ 個なら構築 $O(n+m\log m)$ 時間。$m\le1$ なら構築は頂点数に比例する。証明検査・領域は $O(n+m)$。
最大流の計算量は呼び出し側の解法に依存します。

```cpp
#include <cassert>
#include "daily/optimization/BinaryQuadraticCut.hpp"
int main() {
    using Q=eez::daily::BinaryQuadraticCut;
    const std::int64_t costs[] = {1,2};
    const Q graph(costs, {});
    const std::uint8_t side[] = {0,0,1,0};
    const Q::Wide flow[] = {0,0};
    assert(graph.decode(side,flow).exact_value==0);
}
```

参考: [Kolmogorov, Generalized roof duality and bisubmodular functions](https://arxiv.org/abs/1005.2305)。
