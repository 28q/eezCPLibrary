---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_sparse_and_spectrum.cpp
    title: tests/daily_sparse_and_spectrum.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-daily-sparse-fps-exp.test.cpp
    title: verify/verify-yosupo-fps/yosupo-daily-sparse-fps-exp.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-daily-sparse-fps-inv.test.cpp
    title: verify/verify-yosupo-fps/yosupo-daily-sparse-fps-inv.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-daily-sparse-fps-log.test.cpp
    title: verify/verify-yosupo-fps/yosupo-daily-sparse-fps-log.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-daily-sparse-fps-pow.test.cpp
    title: verify/verify-yosupo-fps/yosupo-daily-sparse-fps-pow.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-daily-sparse-fps-sqrt.test.cpp
    title: verify/verify-yosupo-fps/yosupo-daily-sparse-fps-sqrt.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/fps/SparseFormalPowerSeries.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class F>\nclass SparseFormalPowerSeries {\npublic:\n    using\
    \ Term=std::pair<std::size_t,F>;\n    using Poly=std::vector<F>;\nprivate:\n \
    \   std::vector<Term> terms_;\n\n    static F invert(F a) {\n        if(a==F{0})\
    \ throw std::domain_error(\"zero sparse FPS denominator\");\n        const F b=[&]\
    \ {\n            if constexpr(requires { a.inv(); }) return a.inv();\n       \
    \     else return F{1}/a;\n        }();\n        if(!(a*b==F{1})) throw std::domain_error(\"\
    nonunit sparse FPS denominator\");\n        return b;\n    }\n    static Poly\
    \ inverse_integers(std::size_t n) {\n        Poly t(n,F{1});\n        if(n<=1)\
    \ return t;\n        for(std::size_t i=1;i<n;++i) t[i]=t[i-1]*static_cast<F>(i);\n\
    \        auto u=invert(t.back());\n        for(auto i=n-1;i>0;--i) {\n       \
    \     t[i]=t[i-1]*u;\n            u=u*static_cast<F>(i);\n        }\n        return\
    \ t;\n    }\n\n    F constant() const { return !terms_.empty() && !terms_.front().first\
    \ ? terms_.front().second : F{0}; }\n\n    Poly shifted_power(F alpha,F value,std::size_t\
    \ n) const {\n        const auto d=terms_.front().first;\n        if(terms_.size()==1\
    \ || terms_[1].first-d>=n) {\n            Poly g(n,F{0});g[0]=value;return g;\n\
    \        }\n        const auto scale=invert(terms_.front().second);\n        const\
    \ auto div=inverse_integers(n);\n        std::vector<Term> coeff;\n        std::vector<F>\
    \ weighted;\n        for(std::size_t j=1;j<terms_.size();++j) {\n            const\
    \ auto [i,x]=terms_[j];\n            if(i-d>=n) break;\n            coeff.push_back({i-d,x*scale});\n\
    \            weighted.push_back(static_cast<F>(i-d)*(alpha+F{1}));\n        }\n\
    \        Poly g(n,F{0});\n        g[0]=value;\n        for(std::size_t i=1;i<n;++i)\
    \ {\n            const auto deg=static_cast<F>(i);\n            F s{0};\n    \
    \        for(std::size_t j=0;j<coeff.size();++j) {\n                const auto\
    \ [q,x]=coeff[j];\n                if(q>i) break;\n                s=s+(weighted[j]-deg)*x*g[i-q];\n\
    \            }\n            g[i]=s*div[i];\n        }\n        return g;\n   \
    \ }\npublic:\n    explicit SparseFormalPowerSeries(std::span<const Term> terms)\
    \ {\n        for(std::size_t i=0;i<terms.size();++i) {\n            if(i && terms[i-1].first>=terms[i].first)\n\
    \                throw std::invalid_argument(\"sparse FPS terms must strictly\
    \ increase\");\n            if(!(terms[i].second==F{0})) terms_.push_back(terms[i]);\n\
    \        }\n    }\n\n    Poly inverse(std::size_t n) const {\n        if(!n) return\
    \ {};\n        const auto c=invert(constant());\n        Poly g(n,F{0});\n   \
    \     g[0]=c;\n        for(std::size_t i=1;i<n;++i) {\n            F s{0};\n \
    \           for(std::size_t j=1;j<terms_.size();++j) {\n                const\
    \ auto [q,x]=terms_[j];\n                if(q>i) break;\n                s=s+x*g[i-q];\n\
    \            }\n            g[i]=(F{0}-s)*c;\n        }\n        return g;\n \
    \   }\n\n    Poly logarithm(std::size_t n) const {\n        if(!n) return {};\n\
    \        if(!(constant()==F{1})) throw std::invalid_argument(\"sparse FPS log\
    \ needs constant one\");\n        Poly out(n,F{0});\n        if(terms_.size()==1\
    \ || terms_[1].first>=n) return out;\n        const auto div=inverse_integers(n);\n\
    \        Poly d(n,F{0});\n        for(const auto& [q,x]:terms_) if(q && q<n) d[q]=static_cast<F>(q)*x;\n\
    \        for(std::size_t i=1;i<n;++i) {\n            for(std::size_t j=1;j<terms_.size();++j)\
    \ {\n                const auto [q,x]=terms_[j];\n                if(q>=i) break;\n\
    \                d[i]=d[i]-x*d[i-q];\n            }\n            out[i]=d[i]*div[i];\n\
    \        }\n        return out;\n    }\n\n    Poly exponential(std::size_t n)\
    \ const {\n        if(!n) return {};\n        if(!(constant()==F{0})) throw std::invalid_argument(\"\
    sparse FPS exp needs constant zero\");\n        if(terms_.empty() || terms_.front().first>=n)\
    \ {\n            Poly g(n,F{0});g[0]=F{1};return g;\n        }\n        const\
    \ auto div=inverse_integers(n);\n        auto coeff=terms_;\n        for(auto&\
    \ [q,x]:coeff) x=x*static_cast<F>(q);\n        Poly g(n,F{0});\n        g[0]=F{1};\n\
    \        for(std::size_t i=1;i<n;++i) {\n            F s{0};\n            for(const\
    \ auto& [q,x]:coeff) {\n                if(q>i) break;\n                s=s+x*g[i-q];\n\
    \            }\n            g[i]=s*div[i];\n        }\n        return g;\n   \
    \ }\n\n    Poly power(std::uint64_t k,std::size_t n) const {\n        if(!n) return\
    \ {};\n        Poly out(n,F{0});\n        if(!k) { out[0]=F{1};return out; }\n\
    \        if(k==1) {\n            for(const auto& [q,x]:terms_) if(q<n) out[q]=x;\n\
    \            return out;\n        }\n        if(terms_.empty()) return out;\n\
    \        const auto v=terms_.front().first;\n        if(v && k>(n-1)/v) return\
    \ out;\n        const auto shift=v?std::size_t(k)*v:0;\n        F c{1},x=terms_.front().second;\n\
    \        const auto alpha=static_cast<F>(k);\n        while(k) {\n           \
    \ if(k&1) c=c*x;\n            k>>=1;\n            if(k) x=x*x;\n        }\n  \
    \      auto g=shifted_power(alpha,c,n-shift);\n        std::copy(g.begin(),g.end(),out.begin()+shift);\n\
    \        return out;\n    }\n\n    template<class ChooseRoot>\n    std::optional<Poly>\
    \ square_root(std::size_t n,ChooseRoot choose) const {\n        Poly out(n,F{0});\n\
    \        if(terms_.empty() || terms_.front().first>=n) return out;\n        const\
    \ auto [v,c]=terms_.front();\n        if(v&1) return std::nullopt;\n        const\
    \ auto s=choose(c);\n        if(!s || !((*s)*(*s)==c)) return std::nullopt;\n\
    \        auto g=shifted_power(invert(F{2}),*s,n-v);\n        std::copy(g.begin(),g.end(),out.begin()+v/2);\n\
    \        return out;\n    }\n};\n}  // namespace eez::daily\n"
  code: "#pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class F>\nclass SparseFormalPowerSeries\
    \ {\npublic:\n    using Term=std::pair<std::size_t,F>;\n    using Poly=std::vector<F>;\n\
    private:\n    std::vector<Term> terms_;\n\n    static F invert(F a) {\n      \
    \  if(a==F{0}) throw std::domain_error(\"zero sparse FPS denominator\");\n   \
    \     const F b=[&] {\n            if constexpr(requires { a.inv(); }) return\
    \ a.inv();\n            else return F{1}/a;\n        }();\n        if(!(a*b==F{1}))\
    \ throw std::domain_error(\"nonunit sparse FPS denominator\");\n        return\
    \ b;\n    }\n    static Poly inverse_integers(std::size_t n) {\n        Poly t(n,F{1});\n\
    \        if(n<=1) return t;\n        for(std::size_t i=1;i<n;++i) t[i]=t[i-1]*static_cast<F>(i);\n\
    \        auto u=invert(t.back());\n        for(auto i=n-1;i>0;--i) {\n       \
    \     t[i]=t[i-1]*u;\n            u=u*static_cast<F>(i);\n        }\n        return\
    \ t;\n    }\n\n    F constant() const { return !terms_.empty() && !terms_.front().first\
    \ ? terms_.front().second : F{0}; }\n\n    Poly shifted_power(F alpha,F value,std::size_t\
    \ n) const {\n        const auto d=terms_.front().first;\n        if(terms_.size()==1\
    \ || terms_[1].first-d>=n) {\n            Poly g(n,F{0});g[0]=value;return g;\n\
    \        }\n        const auto scale=invert(terms_.front().second);\n        const\
    \ auto div=inverse_integers(n);\n        std::vector<Term> coeff;\n        std::vector<F>\
    \ weighted;\n        for(std::size_t j=1;j<terms_.size();++j) {\n            const\
    \ auto [i,x]=terms_[j];\n            if(i-d>=n) break;\n            coeff.push_back({i-d,x*scale});\n\
    \            weighted.push_back(static_cast<F>(i-d)*(alpha+F{1}));\n        }\n\
    \        Poly g(n,F{0});\n        g[0]=value;\n        for(std::size_t i=1;i<n;++i)\
    \ {\n            const auto deg=static_cast<F>(i);\n            F s{0};\n    \
    \        for(std::size_t j=0;j<coeff.size();++j) {\n                const auto\
    \ [q,x]=coeff[j];\n                if(q>i) break;\n                s=s+(weighted[j]-deg)*x*g[i-q];\n\
    \            }\n            g[i]=s*div[i];\n        }\n        return g;\n   \
    \ }\npublic:\n    explicit SparseFormalPowerSeries(std::span<const Term> terms)\
    \ {\n        for(std::size_t i=0;i<terms.size();++i) {\n            if(i && terms[i-1].first>=terms[i].first)\n\
    \                throw std::invalid_argument(\"sparse FPS terms must strictly\
    \ increase\");\n            if(!(terms[i].second==F{0})) terms_.push_back(terms[i]);\n\
    \        }\n    }\n\n    Poly inverse(std::size_t n) const {\n        if(!n) return\
    \ {};\n        const auto c=invert(constant());\n        Poly g(n,F{0});\n   \
    \     g[0]=c;\n        for(std::size_t i=1;i<n;++i) {\n            F s{0};\n \
    \           for(std::size_t j=1;j<terms_.size();++j) {\n                const\
    \ auto [q,x]=terms_[j];\n                if(q>i) break;\n                s=s+x*g[i-q];\n\
    \            }\n            g[i]=(F{0}-s)*c;\n        }\n        return g;\n \
    \   }\n\n    Poly logarithm(std::size_t n) const {\n        if(!n) return {};\n\
    \        if(!(constant()==F{1})) throw std::invalid_argument(\"sparse FPS log\
    \ needs constant one\");\n        Poly out(n,F{0});\n        if(terms_.size()==1\
    \ || terms_[1].first>=n) return out;\n        const auto div=inverse_integers(n);\n\
    \        Poly d(n,F{0});\n        for(const auto& [q,x]:terms_) if(q && q<n) d[q]=static_cast<F>(q)*x;\n\
    \        for(std::size_t i=1;i<n;++i) {\n            for(std::size_t j=1;j<terms_.size();++j)\
    \ {\n                const auto [q,x]=terms_[j];\n                if(q>=i) break;\n\
    \                d[i]=d[i]-x*d[i-q];\n            }\n            out[i]=d[i]*div[i];\n\
    \        }\n        return out;\n    }\n\n    Poly exponential(std::size_t n)\
    \ const {\n        if(!n) return {};\n        if(!(constant()==F{0})) throw std::invalid_argument(\"\
    sparse FPS exp needs constant zero\");\n        if(terms_.empty() || terms_.front().first>=n)\
    \ {\n            Poly g(n,F{0});g[0]=F{1};return g;\n        }\n        const\
    \ auto div=inverse_integers(n);\n        auto coeff=terms_;\n        for(auto&\
    \ [q,x]:coeff) x=x*static_cast<F>(q);\n        Poly g(n,F{0});\n        g[0]=F{1};\n\
    \        for(std::size_t i=1;i<n;++i) {\n            F s{0};\n            for(const\
    \ auto& [q,x]:coeff) {\n                if(q>i) break;\n                s=s+x*g[i-q];\n\
    \            }\n            g[i]=s*div[i];\n        }\n        return g;\n   \
    \ }\n\n    Poly power(std::uint64_t k,std::size_t n) const {\n        if(!n) return\
    \ {};\n        Poly out(n,F{0});\n        if(!k) { out[0]=F{1};return out; }\n\
    \        if(k==1) {\n            for(const auto& [q,x]:terms_) if(q<n) out[q]=x;\n\
    \            return out;\n        }\n        if(terms_.empty()) return out;\n\
    \        const auto v=terms_.front().first;\n        if(v && k>(n-1)/v) return\
    \ out;\n        const auto shift=v?std::size_t(k)*v:0;\n        F c{1},x=terms_.front().second;\n\
    \        const auto alpha=static_cast<F>(k);\n        while(k) {\n           \
    \ if(k&1) c=c*x;\n            k>>=1;\n            if(k) x=x*x;\n        }\n  \
    \      auto g=shifted_power(alpha,c,n-shift);\n        std::copy(g.begin(),g.end(),out.begin()+shift);\n\
    \        return out;\n    }\n\n    template<class ChooseRoot>\n    std::optional<Poly>\
    \ square_root(std::size_t n,ChooseRoot choose) const {\n        Poly out(n,F{0});\n\
    \        if(terms_.empty() || terms_.front().first>=n) return out;\n        const\
    \ auto [v,c]=terms_.front();\n        if(v&1) return std::nullopt;\n        const\
    \ auto s=choose(c);\n        if(!s || !((*s)*(*s)==c)) return std::nullopt;\n\
    \        auto g=shifted_power(invert(F{2}),*s,n-v);\n        std::copy(g.begin(),g.end(),out.begin()+v/2);\n\
    \        return out;\n    }\n};\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/fps/SparseFormalPowerSeries.hpp
  requiredBy:
  - tests/daily_sparse_and_spectrum.cpp
  timestamp: '2026-12-19 03:30:21+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-fps/yosupo-daily-sparse-fps-exp.test.cpp
  - verify/verify-yosupo-fps/yosupo-daily-sparse-fps-inv.test.cpp
  - verify/verify-yosupo-fps/yosupo-daily-sparse-fps-log.test.cpp
  - verify/verify-yosupo-fps/yosupo-daily-sparse-fps-pow.test.cpp
  - verify/verify-yosupo-fps/yosupo-daily-sparse-fps-sqrt.test.cpp
documentation_of: daily/fps/SparseFormalPowerSeries.hpp
layout: document
title: "\u975E\u96F6\u9805\u304C\u5C11\u306A\u3044\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\
  \u306E\u6F14\u7B97"
---

## 問題

次数と係数の疎な列が与えられる。元の冪級数の逆元・対数・指数・冪・平方根を先頭 \(N\) 項まで求める。

## API

`SparseFormalPowerSeries<F>(terms), inverse(n), logarithm(n), exponential(n), power(k,n), square_root(n,choose)`

項は `(次数, 係数)` を次数の厳密昇順で渡す。係数 0 は無視し、出力は密な列。
逆元・対数・指数の定数項はそれぞれ単元、1、0 が必要。冪は非負の整数指数を取り、0 乗は 1。
平方根はスカラーの根の選択関数を取り、非自明な場合は法で 2 が単元であることが必要。奇数の先頭次数や根なしは `nullopt`。
逆元以外の一般の場合は、必要次数までの正整数および正規化に使う先頭係数が単元であることを要求する。\(S\) は入力項数、整数冪では先頭係数の累乗の \(O(\log(k+2))\) を別途要する。

## 計算量

時間 \(O((N+1)(S+1))\)、領域 \(O(N+S)\)

## 使用例

~~~cpp
#include "daily/fps/SparseFormalPowerSeries.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
#include <vector>
int main() {
    using F=eez::daily::ModInt<101>;
    using FPS=eez::daily::SparseFormalPowerSeries<F>;
    const std::vector<FPS::Term> terms{ {0,1},{2,1} };
    const auto g=FPS(terms).power(2,5);
    assert(g==std::vector<F>({1,0,2,0,1}));
}
~~~
