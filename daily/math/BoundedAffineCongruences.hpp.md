---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: verify/custom/bounded_affine_congruences.cpp
    title: verify/custom/bounded_affine_congruences.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/BoundedAffineCongruences.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/BoundedAffineCongruences.hpp
  bundledCode: "#line 2 \"daily/math/BoundedAffineCongruences.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/BoundedAffineCongruences.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass BoundedAffineCongruences {\npublic:\n    using\
    \ Count=__uint128_t;\n    using Word=std::uint64_t;\n    using Signed=std::int64_t;\n\
    \    using Token=std::size_t;\n    struct Progression {Signed first;Word period;Count\
    \ count;};\nprivate:\n    using W=__int128_t;\n    Progression current_{0,0,0};\n\
    \    std::vector<Progression> history_;\n\n    static Word norm(Signed x,Word\
    \ m){\n        const W r=W(x)%W(m);\n        return Word(r<0?r+m:r);\n    }\n\
    \    static Word mul(Word x,Word y,Word m){return Word(Count(x)*y%m);}\n    static\
    \ Word sub(Word x,Word y,Word m){return x>=y?x-y:m-(y-x);}\n    static Word inverse(Word\
    \ a,Word m){\n        Word r=m,s=a,u=0,v=1;\n        while(s){\n            const\
    \ Word t=sub(u,mul(r/s,v,m),m);\n            r%=s;std::swap(r,s);u=v;v=t;\n  \
    \      }\n        return u;\n    }\n    void set(Progression p){history_.push_back(current_);current_=p;}\n\
    \    Signed at(Count i)const{\n        return Signed(W(current_.first)+W(Count(current_.period)*i));\n\
    \    }\n\npublic:\n    BoundedAffineCongruences(Signed lower,Signed upper){\n\
    \        if(lower<=upper){\n            const Count n=Count(W(upper)-lower)+1;\n\
    \            current_={lower,n>1?Word(1):Word(0),n};\n        }\n    }\n    Count\
    \ count()const{return current_.count;}\n    std::optional<Progression> progression()const{\n\
    \        if(!count())return std::nullopt;\n        return current_;\n    }\n \
    \   std::optional<Signed> first()const{return kth(0);}\n    std::optional<Signed>\
    \ kth(Count i)const{\n        if(i>=count())return std::nullopt;\n        return\
    \ at(i);\n    }\n    bool contains(Signed x)const{\n        if(!count() || x<current_.first)return\
    \ false;\n        if(count()==1)return x==current_.first;\n        const Count\
    \ d=Count(W(x)-current_.first);\n        return d%current_.period==0 && d/current_.period<count();\n\
    \    }\n\n    Token snapshot()const{return history_.size();}\n    void rollback(Token\
    \ t){\n        if(t>history_.size())throw std::out_of_range(\"affine congruence\
    \ rollback token\");\n        if(t==history_.size())return;\n        current_=history_[t];history_.resize(t);\n\
    \    }\n\n    void clip(Signed lower,Signed upper){\n        if(lower>upper ||\
    \ !count() || current_.first>upper || at(count()-1)<lower){\n            set({0,0,0});return;\n\
    \        }\n        if(count()==1){set(current_);return;}\n        const W d=W(lower)-current_.first;\n\
    \        const Count from=d<=0?0:(Count(d)+current_.period-1)/current_.period;\n\
    \        const Count last=(Count(W(upper)-current_.first))/current_.period;\n\
    \        const Count to=std::min(count()-1,last);\n        if(from>to){set({0,0,0});return;}\n\
    \        set({at(from),to==from?0:current_.period,to-from+1});\n    }\n\n    void\
    \ intersect(Signed a,Signed b,Word modulus){\n        if(!modulus)throw std::invalid_argument(\"\
    zero affine congruence modulus\");\n        intersect_residues(norm(a,modulus),norm(b,modulus),modulus);\n\
    \    }\n    void intersect_residues(Word a,Word b,Word m){\n        if(!m)throw\
    \ std::invalid_argument(\"zero affine congruence modulus\");\n        if(!count()\
    \ || m==1){set(current_);return;}\n        const Word A=mul(a,current_.period,m),B=sub(b%m,mul(a,norm(current_.first,m),m),m);\n\
    \        const Word g=std::gcd(A,m);\n        if(B%g){set({0,0,0});return;}\n\
    \        const Word q=m/g, j=q==1?0:mul(B/g,inverse(A/g,q),q);\n        if(j>=count()){set({0,0,0});return;}\n\
    \        const Count n=1+(count()-1-j)/q;\n        // Two surviving values certify\
    \ their spacing fits in uint64_t.\n        const Word period=n>1?Word(Count(current_.period)*q):0;\n\
    \        set({at(j),period,n});\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/BoundedAffineCongruences.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/BoundedAffineCongruences.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass BoundedAffineCongruences {\npublic:\n    using\
    \ Count=__uint128_t;\n    using Word=std::uint64_t;\n    using Signed=std::int64_t;\n\
    \    using Token=std::size_t;\n    struct Progression {Signed first;Word period;Count\
    \ count;};\nprivate:\n    using W=__int128_t;\n    Progression current_{0,0,0};\n\
    \    std::vector<Progression> history_;\n\n    static Word norm(Signed x,Word\
    \ m){\n        const W r=W(x)%W(m);\n        return Word(r<0?r+m:r);\n    }\n\
    \    static Word mul(Word x,Word y,Word m){return Word(Count(x)*y%m);}\n    static\
    \ Word sub(Word x,Word y,Word m){return x>=y?x-y:m-(y-x);}\n    static Word inverse(Word\
    \ a,Word m){\n        Word r=m,s=a,u=0,v=1;\n        while(s){\n            const\
    \ Word t=sub(u,mul(r/s,v,m),m);\n            r%=s;std::swap(r,s);u=v;v=t;\n  \
    \      }\n        return u;\n    }\n    void set(Progression p){history_.push_back(current_);current_=p;}\n\
    \    Signed at(Count i)const{\n        return Signed(W(current_.first)+W(Count(current_.period)*i));\n\
    \    }\n\npublic:\n    BoundedAffineCongruences(Signed lower,Signed upper){\n\
    \        if(lower<=upper){\n            const Count n=Count(W(upper)-lower)+1;\n\
    \            current_={lower,n>1?Word(1):Word(0),n};\n        }\n    }\n    Count\
    \ count()const{return current_.count;}\n    std::optional<Progression> progression()const{\n\
    \        if(!count())return std::nullopt;\n        return current_;\n    }\n \
    \   std::optional<Signed> first()const{return kth(0);}\n    std::optional<Signed>\
    \ kth(Count i)const{\n        if(i>=count())return std::nullopt;\n        return\
    \ at(i);\n    }\n    bool contains(Signed x)const{\n        if(!count() || x<current_.first)return\
    \ false;\n        if(count()==1)return x==current_.first;\n        const Count\
    \ d=Count(W(x)-current_.first);\n        return d%current_.period==0 && d/current_.period<count();\n\
    \    }\n\n    Token snapshot()const{return history_.size();}\n    void rollback(Token\
    \ t){\n        if(t>history_.size())throw std::out_of_range(\"affine congruence\
    \ rollback token\");\n        if(t==history_.size())return;\n        current_=history_[t];history_.resize(t);\n\
    \    }\n\n    void clip(Signed lower,Signed upper){\n        if(lower>upper ||\
    \ !count() || current_.first>upper || at(count()-1)<lower){\n            set({0,0,0});return;\n\
    \        }\n        if(count()==1){set(current_);return;}\n        const W d=W(lower)-current_.first;\n\
    \        const Count from=d<=0?0:(Count(d)+current_.period-1)/current_.period;\n\
    \        const Count last=(Count(W(upper)-current_.first))/current_.period;\n\
    \        const Count to=std::min(count()-1,last);\n        if(from>to){set({0,0,0});return;}\n\
    \        set({at(from),to==from?0:current_.period,to-from+1});\n    }\n\n    void\
    \ intersect(Signed a,Signed b,Word modulus){\n        if(!modulus)throw std::invalid_argument(\"\
    zero affine congruence modulus\");\n        intersect_residues(norm(a,modulus),norm(b,modulus),modulus);\n\
    \    }\n    void intersect_residues(Word a,Word b,Word m){\n        if(!m)throw\
    \ std::invalid_argument(\"zero affine congruence modulus\");\n        if(!count()\
    \ || m==1){set(current_);return;}\n        const Word A=mul(a,current_.period,m),B=sub(b%m,mul(a,norm(current_.first,m),m),m);\n\
    \        const Word g=std::gcd(A,m);\n        if(B%g){set({0,0,0});return;}\n\
    \        const Word q=m/g, j=q==1?0:mul(B/g,inverse(A/g,q),q);\n        if(j>=count()){set({0,0,0});return;}\n\
    \        const Count n=1+(count()-1-j)/q;\n        // Two surviving values certify\
    \ their spacing fits in uint64_t.\n        const Word period=n>1?Word(Count(current_.period)*q):0;\n\
    \        set({at(j),period,n});\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/BoundedAffineCongruences.hpp
  requiredBy:
  - verify/custom/bounded_affine_congruences.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/BoundedAffineCongruences.hpp
layout: document
title: "\u6709\u754C\u6574\u6570\u533A\u9593\u306E\u4E00\u6B21\u5408\u540C\u5F0F\u3092\
  \u8FFD\u52A0\u30FB\u64A4\u56DE"
---

## 問題

整数の閉区間と、一次合同式・範囲制限の追加および撤回に対して、現在の全条件を満たす整数の個数や、小さい方から指定順位の整数を求める。

## API

- `BoundedAffineCongruences(lower,upper)`：両端を含む符号付き64ビット区間。
  逆転した範囲は空集合です。
- `intersect(a,b,m)`：符号付き64ビット a,b に対して ax ≡ b (mod m) を追加。
  m は正の符号なし64ビットです。`intersect_residues(a,b,m)` は
  a,b を符号なし64ビットで渡す版で、内部で法に正規化する。法 $0$ は解集合が空でも `std::invalid_argument`。
- `clip(lower,upper)`：閉区間と交差。`snapshot()` は現在の履歴の深さ、
  `rollback(token)` はその祖先状態まで戻します。
  トークンは深さの整数で、由来は検査しない。同一インスタンスの現在の祖先状態のものだけを使う。深さが現在より大きければ `std::out_of_range`。別分岐に移った後は、以前の深さが再登場しても古い状態を指さない。
- `count()` は符号なし128ビットで、2^64 個も表せます。
  `first()` は最小解、空なら `std::nullopt`。`kth(k)` は昇順の0始まりで、範囲外なら `std::nullopt`。
  `contains(x)` は所属判定。`progression()` は `{first,period,count}`。
  空なら `nullopt`、1点だけなら period=0 です。

現在の等差数列を一次合同式に代入し、添字の合同式を解きます。
2点以上残るときだけ間隔を掛け合わせるため、無制限な CRT 法の積は作りません。
法 $m\ge2$ の合同式の追加は $O(\log m)$、$m=1$ の追加と他の問い合わせは定数時間。履歴の追加は償却 O(1)、撤回にかかる時間は捨てる履歴数以下です。
履歴の要素数は現在の更新深さに比例する。ただし巻き戻しても配列の確保済み容量は残り得る。

```cpp
#include <cassert>
#include "daily/math/BoundedAffineCongruences.hpp"
int main() {
    eez::daily::BoundedAffineCongruences set(-10,10);
    const auto state=set.snapshot();
    set.intersect(2,4,6); // x ≡ 2 mod 3
    assert(set.first()==-10 && set.kth(1)==-7 && !set.contains(0));
    set.rollback(state);
    assert(set.count()==21);
}
```
