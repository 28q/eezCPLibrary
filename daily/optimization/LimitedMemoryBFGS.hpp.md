---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_limited_memory_bfgs.cpp
    title: tests/daily_limited_memory_bfgs.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/LimitedMemoryBFGS.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/LimitedMemoryBFGS.hpp
  bundledCode: "#line 2 \"daily/optimization/LimitedMemoryBFGS.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/LimitedMemoryBFGS.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <deque>\n\
    #include <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nenum class LBFGSStatus { converged,iteration_limit,line_search_failed,breakdown\
    \ };\nstruct LBFGSOptions {\n    std::size_t memory=8,max_iterations=300,max_backtracks=40;\n\
    \    long double gradient_tolerance=1e-8L,initial_step=1,armijo=1e-4L;\n};\nstruct\
    \ LBFGSEvaluation {\n    long double value;\n    std::vector<long double> gradient;\n\
    };\nstruct LBFGSResult {\n    std::vector<long double> x;\n    long double value,gradient_norm;\n\
    \    std::size_t iterations=0,evaluations=0;\n    LBFGSStatus status=LBFGSStatus::breakdown;\n\
    };\n\n// Smooth unconstrained local minimization with objective and gradient callback.\n\
    template<class Evaluate>\nLBFGSResult limited_memory_bfgs(Evaluate&& evaluate,std::vector<long\
    \ double> initial,\n                                LBFGSOptions options={}) {\n\
    \    using R=long double;\n    using V=std::vector<R>;\n    const auto n=initial.size();\n\
    \    const auto finite=[](const V& v) {\n        return std::all_of(v.begin(),v.end(),[](R\
    \ x){return std::isfinite(x);});\n    };\n    if (!finite(initial)||!options.max_backtracks||\n\
    \        !(options.gradient_tolerance>=0&&std::isfinite(options.gradient_tolerance))||\n\
    \        !(options.initial_step>0&&std::isfinite(options.initial_step))||\n  \
    \      !(options.armijo>0&&options.armijo<1))\n        throw std::invalid_argument(\"\
    invalid L-BFGS options or initial point\");\n    const auto norm=[](const V& v)\
    \ {\n        R s=0;\n        for (const auto x:v) s=std::hypot(s,x);\n       \
    \ return s;\n    };\n    const auto dot=[&](const V& a,const V& b) {\n       \
    \ R x=0;\n        for (std::size_t i=0;i<n;++i) x=std::fma(a[i],b[i],x);\n   \
    \     return x;\n    };\n    const auto axpy=[&](V& a,R factor,const V& b) {\n\
    \        for (std::size_t i=0;i<n;++i) a[i]=std::fma(factor,b[i],a[i]);\n    };\n\
    \    const R inf=std::numeric_limits<R>::infinity();\n    LBFGSResult out{std::move(initial),inf,inf};\n\
    \    const auto call=[&](const V& point) {\n        LBFGSEvaluation e=evaluate(point);\n\
    \        ++out.evaluations;\n        if (e.gradient.size()!=n) throw std::invalid_argument(\"\
    invalid L-BFGS gradient size\");\n        return e;\n    };\n    auto current=call(out.x);\n\
    \    if (!std::isfinite(current.value)||!finite(current.gradient)) return out;\n\
    \    out.value=current.value;\n    out.gradient_norm=norm(current.gradient);\n\
    \    if (!std::isfinite(out.gradient_norm)) return out;\n\n    struct Update {\
    \ V s,y; R rho,scale; };\n    std::deque<Update> history;\n    V trial(n),direction;\n\
    \    LBFGSEvaluation next{0,{}};\n    R next_norm=0;\n    const auto line_search=[&](R\
    \ slope) {\n        R step=options.initial_step;\n        for (std::size_t k=0;k<options.max_backtracks&&step>0;++k,step/=2)\
    \ {\n            for (std::size_t i=0;i<n;++i) trial[i]=std::fma(step,direction[i],out.x[i]);\n\
    \            if (trial==out.x) break;\n            if (!finite(trial)) continue;\n\
    \            next=call(trial);\n            if (!std::isfinite(next.value)||!finite(next.gradient))\
    \ continue;\n            if (!(next.value<current.value&&\n                  next.value<=std::fma(options.armijo*step,slope,current.value)))\
    \ continue;\n            next_norm=norm(next.gradient);\n            if (std::isfinite(next_norm))\
    \ return true;\n        }\n        return false;\n    };\n\n    for (;;) {\n \
    \       if (out.gradient_norm<=options.gradient_tolerance) {\n            out.status=LBFGSStatus::converged;\n\
    \            return out;\n        }\n        if (out.iterations==options.max_iterations)\
    \ {\n            out.status=LBFGSStatus::iteration_limit;\n            return\
    \ out;\n        }\n\n        direction=current.gradient;\n        V alpha(history.size());\n\
    \        for (std::size_t i=history.size();i-->0;) {\n            const auto&\
    \ h=history[i];\n            alpha[i]=h.rho*dot(h.s,direction);\n            axpy(direction,-alpha[i],h.y);\n\
    \        }\n        if (!history.empty()) for (auto& x:direction) x*=history.back().scale;\n\
    \        for (std::size_t i=0;i<history.size();++i) {\n            const auto&\
    \ h=history[i];\n            const R beta=h.rho*dot(h.y,direction);\n        \
    \    axpy(direction,alpha[i]-beta,h.s);\n        }\n        for (auto& x:direction)\
    \ x=-x;\n        R slope=dot(current.gradient,direction);\n        const auto\
    \ valid_slope=[](R x){return std::isfinite(x)&&x<0;};\n        const auto steepest=[&]{\n\
    \            history.clear();\n            direction=current.gradient;\n     \
    \       for (auto& x:direction) x=-x;\n            slope=dot(current.gradient,direction);\n\
    \        };\n        if (!valid_slope(slope)||!finite(direction)) steepest();\n\
    \        if (!valid_slope(slope)) return out;\n        bool accepted=line_search(slope);\n\
    \        if (!accepted&&!history.empty()) {\n            steepest();\n       \
    \     if (valid_slope(slope)) accepted=line_search(slope);\n        }\n      \
    \  if (!accepted) { out.status=LBFGSStatus::line_search_failed;return out; }\n\
    \n        if (options.memory) {\n            V s(n),y(n);\n            for (std::size_t\
    \ i=0;i<n;++i) {\n                s[i]=trial[i]-out.x[i];y[i]=next.gradient[i]-current.gradient[i];\n\
    \            }\n            const R sy=dot(s,y),ns=norm(s),ny=norm(y);\n     \
    \       const R cutoff=(32*std::numeric_limits<R>::epsilon()*ns)*ny;\n       \
    \     if (std::isfinite(sy)&&sy>cutoff&&ny>0) {\n                const R scale=(sy/ny)/ny,rho=1/sy;\n\
    \                if (scale>0&&std::isfinite(scale)&&std::isfinite(rho)) {\n  \
    \                  if (history.size()==options.memory) history.pop_front();\n\
    \                    history.push_back({std::move(s),std::move(y),rho,scale});\n\
    \                }\n            }\n        }\n        out.x.swap(trial);\n   \
    \     current=std::move(next);\n        out.value=current.value;\n        out.gradient_norm=next_norm;\n\
    \        ++out.iterations;\n    }\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/LimitedMemoryBFGS.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/LimitedMemoryBFGS.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <deque>\n\
    #include <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nenum class LBFGSStatus { converged,iteration_limit,line_search_failed,breakdown\
    \ };\nstruct LBFGSOptions {\n    std::size_t memory=8,max_iterations=300,max_backtracks=40;\n\
    \    long double gradient_tolerance=1e-8L,initial_step=1,armijo=1e-4L;\n};\nstruct\
    \ LBFGSEvaluation {\n    long double value;\n    std::vector<long double> gradient;\n\
    };\nstruct LBFGSResult {\n    std::vector<long double> x;\n    long double value,gradient_norm;\n\
    \    std::size_t iterations=0,evaluations=0;\n    LBFGSStatus status=LBFGSStatus::breakdown;\n\
    };\n\n// Smooth unconstrained local minimization with objective and gradient callback.\n\
    template<class Evaluate>\nLBFGSResult limited_memory_bfgs(Evaluate&& evaluate,std::vector<long\
    \ double> initial,\n                                LBFGSOptions options={}) {\n\
    \    using R=long double;\n    using V=std::vector<R>;\n    const auto n=initial.size();\n\
    \    const auto finite=[](const V& v) {\n        return std::all_of(v.begin(),v.end(),[](R\
    \ x){return std::isfinite(x);});\n    };\n    if (!finite(initial)||!options.max_backtracks||\n\
    \        !(options.gradient_tolerance>=0&&std::isfinite(options.gradient_tolerance))||\n\
    \        !(options.initial_step>0&&std::isfinite(options.initial_step))||\n  \
    \      !(options.armijo>0&&options.armijo<1))\n        throw std::invalid_argument(\"\
    invalid L-BFGS options or initial point\");\n    const auto norm=[](const V& v)\
    \ {\n        R s=0;\n        for (const auto x:v) s=std::hypot(s,x);\n       \
    \ return s;\n    };\n    const auto dot=[&](const V& a,const V& b) {\n       \
    \ R x=0;\n        for (std::size_t i=0;i<n;++i) x=std::fma(a[i],b[i],x);\n   \
    \     return x;\n    };\n    const auto axpy=[&](V& a,R factor,const V& b) {\n\
    \        for (std::size_t i=0;i<n;++i) a[i]=std::fma(factor,b[i],a[i]);\n    };\n\
    \    const R inf=std::numeric_limits<R>::infinity();\n    LBFGSResult out{std::move(initial),inf,inf};\n\
    \    const auto call=[&](const V& point) {\n        LBFGSEvaluation e=evaluate(point);\n\
    \        ++out.evaluations;\n        if (e.gradient.size()!=n) throw std::invalid_argument(\"\
    invalid L-BFGS gradient size\");\n        return e;\n    };\n    auto current=call(out.x);\n\
    \    if (!std::isfinite(current.value)||!finite(current.gradient)) return out;\n\
    \    out.value=current.value;\n    out.gradient_norm=norm(current.gradient);\n\
    \    if (!std::isfinite(out.gradient_norm)) return out;\n\n    struct Update {\
    \ V s,y; R rho,scale; };\n    std::deque<Update> history;\n    V trial(n),direction;\n\
    \    LBFGSEvaluation next{0,{}};\n    R next_norm=0;\n    const auto line_search=[&](R\
    \ slope) {\n        R step=options.initial_step;\n        for (std::size_t k=0;k<options.max_backtracks&&step>0;++k,step/=2)\
    \ {\n            for (std::size_t i=0;i<n;++i) trial[i]=std::fma(step,direction[i],out.x[i]);\n\
    \            if (trial==out.x) break;\n            if (!finite(trial)) continue;\n\
    \            next=call(trial);\n            if (!std::isfinite(next.value)||!finite(next.gradient))\
    \ continue;\n            if (!(next.value<current.value&&\n                  next.value<=std::fma(options.armijo*step,slope,current.value)))\
    \ continue;\n            next_norm=norm(next.gradient);\n            if (std::isfinite(next_norm))\
    \ return true;\n        }\n        return false;\n    };\n\n    for (;;) {\n \
    \       if (out.gradient_norm<=options.gradient_tolerance) {\n            out.status=LBFGSStatus::converged;\n\
    \            return out;\n        }\n        if (out.iterations==options.max_iterations)\
    \ {\n            out.status=LBFGSStatus::iteration_limit;\n            return\
    \ out;\n        }\n\n        direction=current.gradient;\n        V alpha(history.size());\n\
    \        for (std::size_t i=history.size();i-->0;) {\n            const auto&\
    \ h=history[i];\n            alpha[i]=h.rho*dot(h.s,direction);\n            axpy(direction,-alpha[i],h.y);\n\
    \        }\n        if (!history.empty()) for (auto& x:direction) x*=history.back().scale;\n\
    \        for (std::size_t i=0;i<history.size();++i) {\n            const auto&\
    \ h=history[i];\n            const R beta=h.rho*dot(h.y,direction);\n        \
    \    axpy(direction,alpha[i]-beta,h.s);\n        }\n        for (auto& x:direction)\
    \ x=-x;\n        R slope=dot(current.gradient,direction);\n        const auto\
    \ valid_slope=[](R x){return std::isfinite(x)&&x<0;};\n        const auto steepest=[&]{\n\
    \            history.clear();\n            direction=current.gradient;\n     \
    \       for (auto& x:direction) x=-x;\n            slope=dot(current.gradient,direction);\n\
    \        };\n        if (!valid_slope(slope)||!finite(direction)) steepest();\n\
    \        if (!valid_slope(slope)) return out;\n        bool accepted=line_search(slope);\n\
    \        if (!accepted&&!history.empty()) {\n            steepest();\n       \
    \     if (valid_slope(slope)) accepted=line_search(slope);\n        }\n      \
    \  if (!accepted) { out.status=LBFGSStatus::line_search_failed;return out; }\n\
    \n        if (options.memory) {\n            V s(n),y(n);\n            for (std::size_t\
    \ i=0;i<n;++i) {\n                s[i]=trial[i]-out.x[i];y[i]=next.gradient[i]-current.gradient[i];\n\
    \            }\n            const R sy=dot(s,y),ns=norm(s),ny=norm(y);\n     \
    \       const R cutoff=(32*std::numeric_limits<R>::epsilon()*ns)*ny;\n       \
    \     if (std::isfinite(sy)&&sy>cutoff&&ny>0) {\n                const R scale=(sy/ny)/ny,rho=1/sy;\n\
    \                if (scale>0&&std::isfinite(scale)&&std::isfinite(rho)) {\n  \
    \                  if (history.size()==options.memory) history.pop_front();\n\
    \                    history.push_back({std::move(s),std::move(y),rho,scale});\n\
    \                }\n            }\n        }\n        out.x.swap(trial);\n   \
    \     current=std::move(next);\n        out.value=current.value;\n        out.gradient_norm=next_norm;\n\
    \        ++out.iterations;\n    }\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/LimitedMemoryBFGS.hpp
  requiredBy:
  - tests/daily_limited_memory_bfgs.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/LimitedMemoryBFGS.hpp
layout: document
title: "\u7121\u5236\u7D04\u306E\u5C40\u6240\u6700\u5C0F\u5316 L-BFGS"
---

## 問題

多変数の滑らかな実関数について、指定した初期点から目的関数と勾配を評価し、
目的関数が小さくなる点を求める。密な Hessian 行列を持たずに、最近の更新履歴を利用する。

## API

- `limited_memory_bfgs(evaluate,initial,options)`:
  初期点の long double ベクトルと、点を受け取って LBFGSEvaluation{value,gradient} を返す関数を渡す。
  勾配は点と同じ長さ。不正な長さやオプション、非有限な初期点は std::invalid_argument。
- LBFGSOptions: memory（保持する曲率ペア数、0 なら最急降下）、max_iterations（採用更新数の上限）、
  max_backtracks（一方向あたりの直線探索の試行上限）、gradient_tolerance（絶対停止閾値）、
  initial_step（直線探索の初期刻み）、armijo（減少条件の係数）。
- 結果は採用した最後の x、その value、gradient_norm、iterations、evaluations と status。
  converged は勾配ノルムが許容以下。iteration_limit は更新上限。
  line_search_failed は有効な下降ステップを採用できず、breakdown は初期評価や下降方向の数値異常。

直線探索で非有限な評価は不採用として刻みを縮める。評価関数が投げた例外はそのまま伝わる。
曲率が十分に正でない履歴は保存しない。制約付き・非滑らかな最適化や、大域最適性の判定には使わない。
この実装の直線探索は Armijo による減少条件であり、Wolfe 条件の探索ではない。

## 計算量

変数数 \\(N\\)、保存する履歴数 \\(M\\)、直線探索一方向の試行上限 \\(B\\) として、
一更新の付帯処理は $O(N(M+B))$。保存領域は基本状態と履歴1件につき、それぞれ $O(N)$。
評価関数は一更新で最大 \\(2B\\) 回（履歴を捨てて最急降下で再試行する場合を含む）。
初期点の評価は一回。

[Liu・Nocedal の L-BFGS 論文](https://users.iems.northwestern.edu/~nocedal/PDFfiles/limited-memory.pdf) の
履歴を有限個だけ使う逆 Hessian 近似に基づく。

## 使用例

~~~cpp
#include "daily/optimization/LimitedMemoryBFGS.hpp"
#include <cassert>
#include <cmath>
int main() {
    using namespace eez::daily;
    const auto r=limited_memory_bfgs([](const std::vector<long double>& x) {
        const auto dx=x[0]-3,dy=x[1]+2;
        return LBFGSEvaluation{dx*dx+dy*dy,{2*dx,2*dy}};
    },{0,0});
    assert(r.status==LBFGSStatus::converged&&std::abs(r.x[0]-3)<1e-10L);
}
~~~
