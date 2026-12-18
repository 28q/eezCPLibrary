---
title: Padé 近似
documentation_of: ../../daily/fps/PadeApproximant.hpp
---

## 問題

体上の形式的冪級数の先頭 $L+M+1$ 項に対して、
次数がそれぞれ $L,M$ 以下の多項式 $P,Q$ を求める。
$Q(0)=1$ として、$P/Q$ の展開が与えられた係数と指定次数まで一致することを要求する。

## API

`pade_approximant<Field>(series, L, M)`:
低次順の `std::span<const Field>` を渡す。必要な $N=L+M+1$ 項より後ろは読まない。次数上限の和から内部寸法を表せない場合は `std::length_error`。
結果は `std::optional<PadeApproximant<Field>>`。`numerator` と `denominator` は低次順、末尾の零は除く。
零多項式の分子は空列。分母の定数項を 1 にできる解がなければ std::nullopt。
入力係数が足りなければ std::invalid_argument。

`Field` は既定構築が零元である厳密な体を想定し、逆元には `Field{1}/a` を使う。浮動小数点や合成数を法とする一般の剰余環は対象外。
要求する次数はあくまで上限で、解の次数が下がる場合もある。
解が複数あっても同じ有理関数を表す。分子・分母の最大公約数による約分や、各次数上限に達する解を保証する API ではない。

## 計算量

$N=L+M+1$ として、素朴な多項式除算による拡張 Euclid 法で
体演算 $O(N^2)$、補助空間 $O(N)$。

$(x^N,0),(f,1)$ から出発し、各組 $(R,S)$ が
$R\equiv Sf\pmod{x^N}$ を満たすように多項式除算を行う。
余りの次数が初めて $L$ 以下になったとき、直前の余りの次数を使うと
対応する $S$ の次数は $M$ 以下になる。
任意の条件を満たす組とこの組の交差積は $x^N$ の倍数かつ次数 $N$ 未満なのでゼロ。
連続する Euclid の二組は初期の二組と同じ基底を張るため、任意の解は選んだ組の多項式倍になる。
したがって $S(0)=0$ なら正規化できる解はない。

## 使用例

~~~cpp
#include "daily/fps/PadeApproximant.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
int main() {
    using F=eez::daily::ModInt<998244353>;
    const std::vector<F> f={1,2,4,8};
    const auto result=eez::daily::pade_approximant<F>(f,0,1);
    assert(result&&result->numerator==std::vector<F>{1});
    assert((result->denominator==std::vector<F>{1,-2}));
}
~~~
