---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_periodic_and_radial.cpp
    title: tests/daily_periodic_and_radial.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/AbsorbingMarkovChain.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/AbsorbingMarkovChain.hpp
  bundledCode: "#line 2 \"daily/math/AbsorbingMarkovChain.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/AbsorbingMarkovChain.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct MarkovTransition { std::size_t\
    \ to; long double weight; };\nstruct MarkovHittingResult {\n    long double probability;\n\
    \    bool almost_sure;\n    std::optional<long double> conditional_steps;\n};\n\
    \n// Stop immediately on any target. Empty/all-zero rows outside targets are traps.\n\
    inline std::vector<MarkovHittingResult> absorbing_markov_chain(\n    const std::vector<std::vector<MarkovTransition>>&\
    \ edges,std::span<const std::size_t> targets,\n    long double pivot_tolerance=64*std::numeric_limits<long\
    \ double>::epsilon()) {\n    using I=std::size_t;\n    using R=long double;\n\
    \    if(!(pivot_tolerance>=0 && pivot_tolerance<1))\n        throw std::invalid_argument(\"\
    invalid Markov pivot tolerance\");\n    const auto n=edges.size();\n    std::vector<bool>\
    \ target(n),reach(n),bad(n);\n    std::vector<std::vector<I>> rev(n);\n    std::vector<I>\
    \ queue;\n    for(const auto x:targets) {\n        if(x>=n) throw std::invalid_argument(\"\
    invalid Markov target\");\n        if(!target[x]) { target[x]=true;reach[x]=true;queue.push_back(x);\
    \ }\n    }\n    for(I i=0;i<n;++i) for(const auto [j,w]:edges[i]) {\n        if(j>=n\
    \ || !(w>=0) || !std::isfinite(w)) throw std::invalid_argument(\"invalid Markov\
    \ transition\");\n        if(!target[i] && w>0 && i!=j) rev[j].push_back(i);\n\
    \    }\n    const auto propagate=[&](std::vector<bool>& mark) {\n        for(I\
    \ i=0;i<queue.size();++i)\n            for(auto p:rev[queue[i]]) if(!mark[p])\
    \ { mark[p]=true;queue.push_back(p); }\n    };\n    propagate(reach);\n    queue.clear();\n\
    \    std::vector<I> active,id(n,n);\n    for(I i=0;i<n;++i) {\n        if(!reach[i])\
    \ { bad[i]=true;queue.push_back(i); }\n        else if(!target[i]) { id[i]=active.size();active.push_back(i);\
    \ }\n    }\n    propagate(bad);\n    const auto m=active.size();\n    std::vector<std::vector<R>>\
    \ a(m,std::vector<R>(m,0));\n    std::vector<R> rhs(m,0),wait(m,1);\n    for(I\
    \ i=0;i<m;++i) {\n        const auto v=active[i];\n        R scale=0,total=0;\n\
    \        for(const auto [j,w]:edges[v]) if(j!=v) scale=std::max(scale,w);\n  \
    \      for(const auto [j,w]:edges[v]) if(j!=v) total+=w/scale;\n        a[i][i]=1;\n\
    \        for(const auto [j,w]:edges[v]) {\n            const auto q=(w/scale)/total;\n\
    \            if(!std::isfinite(q) || (w>0 && q==0)) throw std::overflow_error(\"\
    Markov probability scale\");\n            if(j==v) wait[i]+=q;\n            else\
    \ if(target[j]) rhs[i]+=q;\n            else if(id[j]!=n) a[i][id[j]]-=q;\n  \
    \      }\n        if(!std::isfinite(wait[i])) throw std::overflow_error(\"Markov\
    \ waiting time overflows\");\n    }\n\n    std::vector<I> swaps(m);\n    for(I\
    \ k=0;k<m;++k) {\n        auto p=k;\n        for(I i=k+1;i<m;++i) if(std::abs(a[i][k])>std::abs(a[p][k]))\
    \ p=i;\n        if(!(std::abs(a[p][k])>pivot_tolerance)) throw std::domain_error(\"\
    ill-conditioned Markov equations\");\n        a[k].swap(a[p]);\n        swaps[k]=p;\n\
    \        for(I i=k+1;i<m;++i) {\n            const auto t=a[i][k]/a[k][k];\n \
    \           a[i][k]=t;\n            for(I j=k+1;j<m;++j) a[i][j]-=t*a[k][j];\n\
    \        }\n    }\n    const auto solve=[&](std::vector<R> b) {\n        for(I\
    \ k=0;k<m;++k) std::swap(b[k],b[swaps[k]]);\n        for(I i=0;i<m;++i) for(I\
    \ j=0;j<i;++j) b[i]-=a[i][j]*b[j];\n        for(auto i=m;i-- >0;) {\n        \
    \    for(auto j=i+1;j<m;++j) b[i]-=a[i][j]*b[j];\n            b[i]/=a[i][i];\n\
    \            if(!std::isfinite(b[i])) throw std::overflow_error(\"Markov solution\
    \ overflows\");\n        }\n        return b;\n    };\n    auto p=solve(std::move(rhs));\n\
    \    for(I i=0;i<m;++i) {\n        if(!bad[active[i]]) p[i]=1;\n        else {\n\
    \            if(!(p[i]>0)) throw std::domain_error(\"Markov probability lost to\
    \ rounding\");\n            p[i]=std::min(R{1},p[i]);\n        }\n        wait[i]*=p[i];\n\
    \    }\n    const auto h=solve(std::move(wait));\n    std::vector<MarkovHittingResult>\
    \ out(n,{0,false,std::nullopt});\n    for(I i=0;i<n;++i) if(target[i]) out[i]={1,true,0};\n\
    \    for(I i=0;i<m;++i) {\n        const auto conditional=h[i]/p[i];\n       \
    \ if(!std::isfinite(conditional) || conditional<1-pivot_tolerance)\n         \
    \   throw std::domain_error(\"unreliable Markov conditional time\");\n       \
    \ out[active[i]]={p[i],!bad[active[i]],std::max(R{1},conditional)};\n    }\n \
    \   return out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/AbsorbingMarkovChain.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/AbsorbingMarkovChain.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct MarkovTransition { std::size_t\
    \ to; long double weight; };\nstruct MarkovHittingResult {\n    long double probability;\n\
    \    bool almost_sure;\n    std::optional<long double> conditional_steps;\n};\n\
    \n// Stop immediately on any target. Empty/all-zero rows outside targets are traps.\n\
    inline std::vector<MarkovHittingResult> absorbing_markov_chain(\n    const std::vector<std::vector<MarkovTransition>>&\
    \ edges,std::span<const std::size_t> targets,\n    long double pivot_tolerance=64*std::numeric_limits<long\
    \ double>::epsilon()) {\n    using I=std::size_t;\n    using R=long double;\n\
    \    if(!(pivot_tolerance>=0 && pivot_tolerance<1))\n        throw std::invalid_argument(\"\
    invalid Markov pivot tolerance\");\n    const auto n=edges.size();\n    std::vector<bool>\
    \ target(n),reach(n),bad(n);\n    std::vector<std::vector<I>> rev(n);\n    std::vector<I>\
    \ queue;\n    for(const auto x:targets) {\n        if(x>=n) throw std::invalid_argument(\"\
    invalid Markov target\");\n        if(!target[x]) { target[x]=true;reach[x]=true;queue.push_back(x);\
    \ }\n    }\n    for(I i=0;i<n;++i) for(const auto [j,w]:edges[i]) {\n        if(j>=n\
    \ || !(w>=0) || !std::isfinite(w)) throw std::invalid_argument(\"invalid Markov\
    \ transition\");\n        if(!target[i] && w>0 && i!=j) rev[j].push_back(i);\n\
    \    }\n    const auto propagate=[&](std::vector<bool>& mark) {\n        for(I\
    \ i=0;i<queue.size();++i)\n            for(auto p:rev[queue[i]]) if(!mark[p])\
    \ { mark[p]=true;queue.push_back(p); }\n    };\n    propagate(reach);\n    queue.clear();\n\
    \    std::vector<I> active,id(n,n);\n    for(I i=0;i<n;++i) {\n        if(!reach[i])\
    \ { bad[i]=true;queue.push_back(i); }\n        else if(!target[i]) { id[i]=active.size();active.push_back(i);\
    \ }\n    }\n    propagate(bad);\n    const auto m=active.size();\n    std::vector<std::vector<R>>\
    \ a(m,std::vector<R>(m,0));\n    std::vector<R> rhs(m,0),wait(m,1);\n    for(I\
    \ i=0;i<m;++i) {\n        const auto v=active[i];\n        R scale=0,total=0;\n\
    \        for(const auto [j,w]:edges[v]) if(j!=v) scale=std::max(scale,w);\n  \
    \      for(const auto [j,w]:edges[v]) if(j!=v) total+=w/scale;\n        a[i][i]=1;\n\
    \        for(const auto [j,w]:edges[v]) {\n            const auto q=(w/scale)/total;\n\
    \            if(!std::isfinite(q) || (w>0 && q==0)) throw std::overflow_error(\"\
    Markov probability scale\");\n            if(j==v) wait[i]+=q;\n            else\
    \ if(target[j]) rhs[i]+=q;\n            else if(id[j]!=n) a[i][id[j]]-=q;\n  \
    \      }\n        if(!std::isfinite(wait[i])) throw std::overflow_error(\"Markov\
    \ waiting time overflows\");\n    }\n\n    std::vector<I> swaps(m);\n    for(I\
    \ k=0;k<m;++k) {\n        auto p=k;\n        for(I i=k+1;i<m;++i) if(std::abs(a[i][k])>std::abs(a[p][k]))\
    \ p=i;\n        if(!(std::abs(a[p][k])>pivot_tolerance)) throw std::domain_error(\"\
    ill-conditioned Markov equations\");\n        a[k].swap(a[p]);\n        swaps[k]=p;\n\
    \        for(I i=k+1;i<m;++i) {\n            const auto t=a[i][k]/a[k][k];\n \
    \           a[i][k]=t;\n            for(I j=k+1;j<m;++j) a[i][j]-=t*a[k][j];\n\
    \        }\n    }\n    const auto solve=[&](std::vector<R> b) {\n        for(I\
    \ k=0;k<m;++k) std::swap(b[k],b[swaps[k]]);\n        for(I i=0;i<m;++i) for(I\
    \ j=0;j<i;++j) b[i]-=a[i][j]*b[j];\n        for(auto i=m;i-- >0;) {\n        \
    \    for(auto j=i+1;j<m;++j) b[i]-=a[i][j]*b[j];\n            b[i]/=a[i][i];\n\
    \            if(!std::isfinite(b[i])) throw std::overflow_error(\"Markov solution\
    \ overflows\");\n        }\n        return b;\n    };\n    auto p=solve(std::move(rhs));\n\
    \    for(I i=0;i<m;++i) {\n        if(!bad[active[i]]) p[i]=1;\n        else {\n\
    \            if(!(p[i]>0)) throw std::domain_error(\"Markov probability lost to\
    \ rounding\");\n            p[i]=std::min(R{1},p[i]);\n        }\n        wait[i]*=p[i];\n\
    \    }\n    const auto h=solve(std::move(wait));\n    std::vector<MarkovHittingResult>\
    \ out(n,{0,false,std::nullopt});\n    for(I i=0;i<n;++i) if(target[i]) out[i]={1,true,0};\n\
    \    for(I i=0;i<m;++i) {\n        const auto conditional=h[i]/p[i];\n       \
    \ if(!std::isfinite(conditional) || conditional<1-pivot_tolerance)\n         \
    \   throw std::domain_error(\"unreliable Markov conditional time\");\n       \
    \ out[active[i]]={p[i],!bad[active[i]],std::max(R{1},conditional)};\n    }\n \
    \   return out;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/AbsorbingMarkovChain.hpp
  requiredBy:
  - tests/daily_periodic_and_radial.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/AbsorbingMarkovChain.hpp
layout: document
title: "Markov \u9023\u9396\u306E\u5230\u9054\u78BA\u7387\u3068\u6761\u4EF6\u4ED8\u304D\
  \u5230\u9054\u6642\u9593"
---

## 問題

重み付き遷移と停止状態の集合が与えられる。各状態から停止集合へ到達する確率と、到達する条件での平均ステップ数を求める。

## API

`absorbing_markov_chain(edges,targets[,pivot_tolerance])`

同じ状態からの非負重みを正規化して遷移確率とする。停止状態からの遷移は使わないが、辺の入力検査はそこからの遷移にも行う。停止状態での到達確率は1、時間は0。
停止状態でなく、正の出辺がなければ停止集合に到達しない行き止まりとなる。ゼロ重みの辺は到達可能性に影響しない。
`probability` は到達確率、`almost_sure` は確率 1 で止まるかの構造的判定。到達不能なら `probability=0`、`almost_sure=false`、`conditional_steps=nullopt`。
`almost_sure` は正の重みの辺の構造から判定する。丸めで `probability` が1になっても `almost_sure` が偽の場合がある。
条件付き平均時間は成功した経路だけの平均。到達確率が 1 のときに通常の平均到達時間と一致する。
$$A$$ は停止集合へ到達可能な非停止状態の数。確率と時間は `long double` の近似で、極端なスケールでは `std::overflow_error`、ピボットや結果の信頼性検査に失敗すると `std::domain_error` になり得る。

## 計算量

状態数 $N$、辺数 $E$、重複を含む停止状態リスト長 $L$ で、時間 $O(N+E+L+A^3)$、追加領域 $O(N+E+A^2)$。

## 使用例

~~~cpp
#include "daily/math/AbsorbingMarkovChain.hpp"
#include <cassert>
#include <vector>
int main() {
    const std::vector<std::vector<eez::daily::MarkovTransition>> edges{ { {1,1},{2,1} },{},{} };
    const std::vector<std::size_t> stop{1};
    const auto h=eez::daily::absorbing_markov_chain(edges,stop);
    assert(h[0].probability==0.5L && !h[0].almost_sure && h[0].conditional_steps==1);
}
~~~
