---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/parametric_optimum_envelope.cpp
    title: tests/parametric_optimum_envelope.cpp
  - icon: ':warning:'
    path: verify/custom/parametric_optimum_envelope.cpp
    title: verify/custom/parametric_optimum_envelope.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/ParametricOptimumEnvelope.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/ParametricOptimumEnvelope.hpp
  bundledCode: "#line 2 \"daily/optimization/ParametricOptimumEnvelope.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/ParametricOptimumEnvelope.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ Int>\nclass ParametricOptimumEnvelope {\npublic:\n    struct Rational{Int numerator,denominator;};\n\
    \    struct Line {\n        Int intercept,slope;\n        bool operator==(const\
    \ Line&)const=default;\n    };\n    enum class Tie { minimum_slope, maximum_slope\
    \ };\n    struct Piece {Rational start;Line line;};\nprivate:\n    Rational left_,right_;\n\
    \    std::vector<Piece> pieces_;\n    std::size_t calls_=0;\n\n    static Rational\
    \ norm(Rational x){\n        if(x.denominator<=0)throw std::invalid_argument(\"\
    nonpositive parameter denominator\");\n        Int a=x.numerator<0?-x.numerator:x.numerator,b=x.denominator;\n\
    \        while(b!=0){Int r=a%b;a=std::move(b);b=std::move(r);}\n        x.numerator/=a;x.denominator/=a;\n\
    \        return x;\n    }\n    static bool less(const Rational& a,const Rational&\
    \ b){\n        return a.numerator*b.denominator<b.numerator*a.denominator;\n \
    \   }\n    static Int scaled(const Line& a,const Rational& x){\n        return\
    \ a.intercept*x.denominator+a.slope*x.numerator;\n    }\n    struct Witness{Rational\
    \ point;Line line;Tie tie;};\n    static bool contradicts(const Witness& w,const\
    \ Line& a){\n        const Int u=scaled(a,w.point),v=scaled(w.line,w.point);\n\
    \        if(u!=v)return u<v;\n        return w.tie==Tie::minimum_slope?a.slope<w.line.slope:a.slope>w.line.slope;\n\
    \    }\n    [[noreturn]] static void inconsistent(){throw std::invalid_argument(\"\
    inconsistent parametric optimum oracle\");}\n\npublic:\n    template<class Oracle>\n\
    \    ParametricOptimumEnvelope(Rational left,Rational right,Oracle oracle,\n \
    \                              std::size_t call_limit=1'000'000,\n           \
    \                    std::size_t piece_limit=1'000'000)\n        :left_(norm(std::move(left))),right_(norm(std::move(right))){\n\
    \        if(less(right_,left_))throw std::invalid_argument(\"inverted parameter\
    \ interval\");\n        if(!piece_limit)throw std::length_error(\"parametric piece\
    \ limit\");\n        const auto ask=[&](const Rational& x,Tie tie)->Witness{\n\
    \            if(calls_>=call_limit)throw std::length_error(\"parametric oracle\
    \ call limit\");\n            ++calls_;\n            return {x,oracle(x,tie),tie};\n\
    \        };\n        const auto a=ask(left_,Tie::minimum_slope);\n        pieces_.push_back({left_,a.line});\n\
    \        if(!less(left_,right_))return;\n        const auto b=ask(right_,Tie::maximum_slope);\n\
    \        if(a.line==b.line)return;\n        std::vector<std::pair<Witness,Witness>>\
    \ pending{{a,b}};\n        while(!pending.empty()){\n            auto [x,y]=std::move(pending.back());pending.pop_back();\n\
    \            if(x.line.slope<=y.line.slope || contradicts(x,y.line) || contradicts(y,x.line))\n\
    \                inconsistent();\n            const auto t=norm({y.line.intercept-x.line.intercept,x.line.slope-y.line.slope});\n\
    \            if(!less(x.point,t) || less(y.point,t))inconsistent();\n        \
    \    auto z=less(t,y.point)?ask(t,Tie::minimum_slope):y;\n            const Int\
    \ v=scaled(x.line,t),w=scaled(z.line,t);\n            if(w>v || contradicts(x,z.line)\
    \ || contradicts(y,z.line))inconsistent();\n            if(w==v){\n          \
    \      if(z.line!=y.line || !less(pieces_.back().start,t))inconsistent();\n  \
    \              if(pieces_.size()==piece_limit)throw std::length_error(\"parametric\
    \ piece limit\");\n                pieces_.push_back({t,y.line});\n          \
    \  }else{\n                if(!(x.line.slope>z.line.slope && z.line.slope>y.line.slope))inconsistent();\n\
    \                // Every strict discovery adds one eventual piece.\n        \
    \        if(piece_limit-pieces_.size()<=pending.size()+1)\n                  \
    \  throw std::length_error(\"parametric piece limit\");\n                pending.emplace_back(z,std::move(y));\n\
    \                pending.emplace_back(std::move(x),std::move(z));\n          \
    \  }\n        }\n    }\n    std::span<const Piece> pieces()const{return pieces_;}\n\
    \    std::size_t oracle_calls()const{return calls_;}\n    const Line& line_at(const\
    \ Rational& t)const{\n        if(t.denominator<=0 || less(t,left_) || less(right_,t))\n\
    \            throw std::out_of_range(\"parameter outside envelope\");\n      \
    \  auto i=std::upper_bound(pieces_.begin(),pieces_.end(),t,\n            [](const\
    \ Rational& x,const Piece& p){return less(x,p.start);});\n        return (--i)->line;\n\
    \    }\n    Rational value_at(const Rational& t)const{\n        return norm({scaled(line_at(t),t),t.denominator});\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/ParametricOptimumEnvelope.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/ParametricOptimumEnvelope.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ Int>\nclass ParametricOptimumEnvelope {\npublic:\n    struct Rational{Int numerator,denominator;};\n\
    \    struct Line {\n        Int intercept,slope;\n        bool operator==(const\
    \ Line&)const=default;\n    };\n    enum class Tie { minimum_slope, maximum_slope\
    \ };\n    struct Piece {Rational start;Line line;};\nprivate:\n    Rational left_,right_;\n\
    \    std::vector<Piece> pieces_;\n    std::size_t calls_=0;\n\n    static Rational\
    \ norm(Rational x){\n        if(x.denominator<=0)throw std::invalid_argument(\"\
    nonpositive parameter denominator\");\n        Int a=x.numerator<0?-x.numerator:x.numerator,b=x.denominator;\n\
    \        while(b!=0){Int r=a%b;a=std::move(b);b=std::move(r);}\n        x.numerator/=a;x.denominator/=a;\n\
    \        return x;\n    }\n    static bool less(const Rational& a,const Rational&\
    \ b){\n        return a.numerator*b.denominator<b.numerator*a.denominator;\n \
    \   }\n    static Int scaled(const Line& a,const Rational& x){\n        return\
    \ a.intercept*x.denominator+a.slope*x.numerator;\n    }\n    struct Witness{Rational\
    \ point;Line line;Tie tie;};\n    static bool contradicts(const Witness& w,const\
    \ Line& a){\n        const Int u=scaled(a,w.point),v=scaled(w.line,w.point);\n\
    \        if(u!=v)return u<v;\n        return w.tie==Tie::minimum_slope?a.slope<w.line.slope:a.slope>w.line.slope;\n\
    \    }\n    [[noreturn]] static void inconsistent(){throw std::invalid_argument(\"\
    inconsistent parametric optimum oracle\");}\n\npublic:\n    template<class Oracle>\n\
    \    ParametricOptimumEnvelope(Rational left,Rational right,Oracle oracle,\n \
    \                              std::size_t call_limit=1'000'000,\n           \
    \                    std::size_t piece_limit=1'000'000)\n        :left_(norm(std::move(left))),right_(norm(std::move(right))){\n\
    \        if(less(right_,left_))throw std::invalid_argument(\"inverted parameter\
    \ interval\");\n        if(!piece_limit)throw std::length_error(\"parametric piece\
    \ limit\");\n        const auto ask=[&](const Rational& x,Tie tie)->Witness{\n\
    \            if(calls_>=call_limit)throw std::length_error(\"parametric oracle\
    \ call limit\");\n            ++calls_;\n            return {x,oracle(x,tie),tie};\n\
    \        };\n        const auto a=ask(left_,Tie::minimum_slope);\n        pieces_.push_back({left_,a.line});\n\
    \        if(!less(left_,right_))return;\n        const auto b=ask(right_,Tie::maximum_slope);\n\
    \        if(a.line==b.line)return;\n        std::vector<std::pair<Witness,Witness>>\
    \ pending{{a,b}};\n        while(!pending.empty()){\n            auto [x,y]=std::move(pending.back());pending.pop_back();\n\
    \            if(x.line.slope<=y.line.slope || contradicts(x,y.line) || contradicts(y,x.line))\n\
    \                inconsistent();\n            const auto t=norm({y.line.intercept-x.line.intercept,x.line.slope-y.line.slope});\n\
    \            if(!less(x.point,t) || less(y.point,t))inconsistent();\n        \
    \    auto z=less(t,y.point)?ask(t,Tie::minimum_slope):y;\n            const Int\
    \ v=scaled(x.line,t),w=scaled(z.line,t);\n            if(w>v || contradicts(x,z.line)\
    \ || contradicts(y,z.line))inconsistent();\n            if(w==v){\n          \
    \      if(z.line!=y.line || !less(pieces_.back().start,t))inconsistent();\n  \
    \              if(pieces_.size()==piece_limit)throw std::length_error(\"parametric\
    \ piece limit\");\n                pieces_.push_back({t,y.line});\n          \
    \  }else{\n                if(!(x.line.slope>z.line.slope && z.line.slope>y.line.slope))inconsistent();\n\
    \                // Every strict discovery adds one eventual piece.\n        \
    \        if(piece_limit-pieces_.size()<=pending.size()+1)\n                  \
    \  throw std::length_error(\"parametric piece limit\");\n                pending.emplace_back(z,std::move(y));\n\
    \                pending.emplace_back(std::move(x),std::move(z));\n          \
    \  }\n        }\n    }\n    std::span<const Piece> pieces()const{return pieces_;}\n\
    \    std::size_t oracle_calls()const{return calls_;}\n    const Line& line_at(const\
    \ Rational& t)const{\n        if(t.denominator<=0 || less(t,left_) || less(right_,t))\n\
    \            throw std::out_of_range(\"parameter outside envelope\");\n      \
    \  auto i=std::upper_bound(pieces_.begin(),pieces_.end(),t,\n            [](const\
    \ Rational& x,const Piece& p){return less(x,p.start);});\n        return (--i)->line;\n\
    \    }\n    Rational value_at(const Rational& t)const{\n        return norm({scaled(line_at(t),t),t.denominator});\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/ParametricOptimumEnvelope.hpp
  requiredBy:
  - tests/parametric_optimum_envelope.cpp
  - verify/custom/parametric_optimum_envelope.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/ParametricOptimumEnvelope.hpp
layout: document
title: "\u4E00\u6B21\u8CBB\u7528\u95A2\u6570\u306E\u6700\u9069\u5024\u306E\u533A\u5206\
  \u7DDA\u5F62\u5305\u7D61\u3068\u5207\u66FF\u70B9"
---

## 問題

固定された実行可能集合と、各解の費用をパラメータ $t$ の一次式で表す最適化オラクルが与えられる。閉区間における最小費用を区分一次関数として求める。例えば、辺重みが t の一次式で変わる全域木では、
各 t で Kruskal 法を実行して選んだ辺の切片と傾きを足せばオラクルになります。

## API

- `ParametricOptimumEnvelope<Int>(left,right,oracle,call_limit,piece_limit)`：
  有理数 `{numerator,denominator}` の閉区間を指定します。分母は正です。
  `Int` は中間積も収まる符号付き整数型。既定の上限は両方100万。呼び出し回数・区間数の上限を超える場合は `std::length_error`。左右端が同じなら、その点を1回問い合わせる。
- `oracle(t,tie)` は、同じ固定された実行可能集合の中で t における
  最小値を与える `Line{intercept,slope}` を返します。
  同値なら `minimum_slope` で傾き最小、`maximum_slope` で傾き最大を返してください。
  矛盾が検出された場合は例外ですが、オラクルの答えの正当性を一般に証明するものではありません。
- `pieces()`：開始点と直線を左から順に返します。切替点では右側の直線を使います。
  `line_at(t)` と `value_at(t)` は閉区間内でのみ利用でき、範囲外は `std::out_of_range`。`value_at` は分母が正の既約分数を返す。正でない分母は `std::invalid_argument`。
  `oracle_calls()` は呼び出し回数です。

両端で最適な直線の交点を調べます。交点でより安い直線が見つかれば区間を分け、
見つからなければ2本で区間を覆えます。出力 K 区間に対し O(K) 回のオラクル呼び出しと
O(K) 領域、構築後の検索は O(log K) 回の有理数比較です。
整数演算の費用は係数のビット長に依存します。

```cpp
#include <cassert>
#include <boost/multiprecision/cpp_int.hpp>
#include "daily/optimization/ParametricOptimumEnvelope.hpp"
int main() {
    using P=eez::daily::ParametricOptimumEnvelope<boost::multiprecision::cpp_int>;
    const P p({0,1},{2,1},[](const P::Rational& t,P::Tie tie)->P::Line{
        return t.numerator<t.denominator ||
            (t.numerator==t.denominator && tie==P::Tie::maximum_slope)
            ? P::Line{0,1}:P::Line{1,0};
    });
    assert(p.pieces().size()==2 && p.line_at({1,1}).slope==0);
}
```
