---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_rank_carry_and_convex.cpp
    title: tests/daily_rank_carry_and_convex.cpp
  - icon: ':warning:'
    path: verify/custom/codeforces-612e.cpp
    title: verify/custom/codeforces-612e.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/PermutationKthRoot.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/PermutationKthRoot.hpp
  bundledCode: "#line 2 \"daily/math/PermutationKthRoot.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PermutationKthRoot.hpp.html\n\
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
    \    }\n    return q;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/PermutationKthRoot.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/PermutationKthRoot.hpp.html\n\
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
    \    }\n    return q;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/PermutationKthRoot.hpp
  requiredBy:
  - verify/custom/codeforces-612e.cpp
  - tests/daily_rank_carry_and_convex.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/PermutationKthRoot.hpp
layout: document
title: "\u9806\u5217\u306E K \u4E57\u6839\u306E\u69CB\u6210"
---

## 問題

順列 $$p$$ と非負整数 $$K$$ が与えられる。$$q^K=p$$ を満たす順列 $$q$$ を求める。

## API

`permutation_kth_root(p,k)`

入力は0始まりの行き先を並べた `span<const size_t>` と `uint64_t` の指数。解は同じ形式の `vector<size_t>`。
行き先が範囲外、または重複すれば `std::invalid_argument`。根がなければ `nullopt`。空順列は有効で、根も空。
指数0では入力が恒等順列のときだけ根が存在し、この実装は恒等順列を返す。指数1では入力のコピーを返す。
長さごとに、互除法で $$K$$ から該当の素因数をすべて除き、必要な束の大きさを求める。素因数分解は不要。

[Codeforces 612E: Square Root of Permutation](https://codeforces.com/problemset/problem/612/E) は $$K=2$$ の例。

## 計算量

固定 64 ビット幅で時間・領域 $$O(N)$$。

## 使用例

~~~cpp
#include "daily/math/PermutationKthRoot.hpp"
#include <cassert>
#include <vector>
int main() {
    const std::vector<std::size_t> p{1,0,3,2};
    const auto q=eez::daily::permutation_kth_root(p,2).value();
    for(std::size_t i=0;i<p.size();++i) assert(q[q[i]]==p[i]);
}
~~~
