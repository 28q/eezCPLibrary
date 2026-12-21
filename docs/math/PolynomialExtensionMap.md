---
title: 生成元の像を指定する拡大体の写像・基底変換
documentation_of: ../../daily/math/PolynomialExtensionMap.hpp
---

## 問題

同じ基礎体 \(F\) 上の二つの表示 \(A=F[x]/(f), B=F[y]/(g)\) と、\(x\) の移し先 \(b\in B\) が与えられる。
各 \(a\in A\) に対して \(x=b\) を代入した像を求める。逆向きには、与えられた \(v\in B\) を表せる \(a\) があるか判定し、あれば一つ返す。

例えば同じ有限体を異なる既約多項式で表したとき、生成元の像を一度指定すれば、両方の座標で値を読み書きできる。小さい体を大きい体に埋め込むときも同じ API を使う。

## API

両辺の型は `PolynomialExtensionField<F>`。基礎体 \(F\) は正確な四則演算・等値比較ができる体とする。\(s=\deg f,\ t=\deg g\)。座標は低次から順に、移す前は長さ \(s\)、移した後は長さ \(t\) のベクトルで渡す。

| 操作 | 結果 |
|---|---|
| `PolynomialExtensionMap<F> phi(A, B, b)` | \(f(b)=0\) を検査し、\(1,b,\ldots,b^{s-1}\) を準備。根を自動で探す操作ではない。 |
| `phi.apply(a)` | 上の列の \(a\) による線形結合。 |
| `phi.source_degree(), phi.target_degree()` | それぞれ \(s,t\)。 |
| `auto p = phi.preimage_plan()` | 原像を繰り返し求める場合だけ消去を前計算する。 |
| `p.preimage(v)` | 原像を一つ返す。像の外なら `std::nullopt`。 |
| `p.rank(), p.is_injective(), p.is_surjective()` | 像の次元、単射か、全射か。 |
| `p.kernel_basis()` | 核の \(F\)-基底。原像全体は一つの原像にこの基底の線形結合を加えたもの。 |

\(f(b)\ne 0\) または座標の長さ違いは `std::invalid_argument`。写像と原像用プランはいずれも構築時のオブジェクトを参照し続けない。

## なぜ正しいか

\(f(b)=0\) なら、\(f\) の倍数を足しても \(b\) での評価値は変わらない。従ってこの置換は商の上で定まり、加算・乗算・単位元を保つ。\(f\) が既約なら定義域は体なので単射であり、さらに \(s=t\) なら同型となる。可約な法も使えるが、このときは単射とは限らない。

## 計算量

基礎体演算を単位とする。写像の構築は \(O(st^2)\) 時間・\(O(st)\) 空間、順方向の変換は \(O(st)\) 時間。

逆向きのプランは \(r=\operatorname{rank}\phi\) として \(O(rt(s+t))\) 時間・\(O(t(s+t))\) 空間。一つの原像は \(O(t^2+s)\) 時間、核基底の列挙は \(O(s(1+s-r))\) 時間。同型でなくても使用できる。

## 使用例

\(\mathbb F_3\) 上で \(x^2+x+2=0\) と \(y^2+1=0\) は同じ9元体を定める。\(x\mapsto 1+y\) を選ぶと、\(2+x\) は \(y\) に移る。

~~~cpp
#include "daily/math/ModInt.hpp"
#include "daily/math/PolynomialExtensionMap.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    using F = ModInt<3>;
    using K = PolynomialExtensionField<F>;
    K a({2, 1, 1}), b({1, 0, 1});
    PolynomialExtensionMap<F> phi(a, b, {1, 1});
    assert(phi.apply({2, 1}) == b.generator());
    auto p = phi.preimage_plan();
    assert(p.is_injective() && p.is_surjective());
    assert(p.preimage(b.generator()).value() == K::Element({2, 1}));
}
~~~
