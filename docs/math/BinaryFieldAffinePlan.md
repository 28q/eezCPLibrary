---
title: 二元拡大体の線形化多項式と逆像
documentation_of: ../../daily/math/BinaryFieldAffinePlan.hpp
---

## 問題

体 \(K=\mathrm{GF}(2^B)\) と係数 \(c,a_0,\dots,a_{m-1}\in K\) が与えられる。
写像

\[
L(x)=c+\sum_{i=0}^{m-1}a_i x^{2^i}
\]

に対し、指定した \(x\) の像、指定した \(y\) の逆像、または \(k\) 回反復した像を求める。
逆像は全列挙せず、**代表解と XOR 基底**で表す。

## API

`eez::daily::BinaryFieldAffinePlan plan(field, a, c = 0)`

- `field` は [BinaryExtensionField](BinaryExtensionField.hpp.html)。元は同じ多項式基底の下位 \(B\) ビットで表す。\(1\le B\le64\)。
- `a[i]` は \(x^{2^i}\) の係数。特に `a[0]` は **定数ではなく \(x\) の係数**。定数項は `c` に渡す。空列なら定数写像。
- `apply(x)` は \(L(x)\)。`rank()` は定数項を除いた線形部分の階数。
- `one_preimage(y)` は \(L(x)=y\) の解を一つ返す。解なしなら `std::nullopt`。解が \(0\) の場合と区別する。
- `kernel_basis()` は線形部分の核の独立な方向を示す読み取り専用ビュー。代表解 \(x_0\) があれば、全解は \(x_0\) と基底ベクトルの任意の部分集合の XOR。個数は \(2^{B-\mathrm{rank}}\) で、64 ビット整数に収まらない場合もある。
- `affine_map()` は [AffineXorMap](../linear-algebra/AffineXorMap.hpp.html) への参照。`power(k)` で写像を \(k\) 回合成する。これは体の元の \(k\) 乗ではない。別の写像と合成する場合は同じビット座標で使う。

係数・定数項が \(B\) ビットからはみ出すと `std::invalid_argument`、`apply`・`one_preimage` の引数がはみ出すと `std::out_of_range`。
plan は必要な表を所有し、構築後に元の体や係数列を保持する必要はない。

## 使用例

\(\mathrm{GF}(8)\) 上で \(x\mapsto x^2+x+1\) の逆像を求める。
\(y=1\) のとき解は \(0,1\) の二つ。

~~~cpp
#include "daily/math/BinaryFieldAffinePlan.hpp"
#include <array>
#include <cassert>
int main() {
    using namespace eez::daily;
    using U = BinaryExtensionField::Word;
    BinaryExtensionField field(3, 0b011); // t^3 + t + 1
    std::array<U, 2> coeff{1, 1};         // x + x^2
    BinaryFieldAffinePlan f(field, coeff, 1);
    auto x = f.one_preimage(1);
    assert(x && f.apply(*x) == 1);
    auto kernel = f.kernel_basis();
    assert(kernel.size() == 1 && kernel[0] == 1);
    assert(f.apply(*x ^ kernel[0]) == 1);
    auto twice = f.affine_map().power(2);
    assert(twice.apply(5) == f.apply(f.apply(5)));
}
~~~

## 仕組みと計算量

\(x\mapsto x^{2^i}\) は \(\mathbb F_2\) 線形で、\(x^{2^B}=x\)。
したがって添字を \(B\) で割った余りごとに係数を XOR し、各基底ベクトルの像から線形写像の列を作れる。
列を XOR 消去し、同じ消去を元の座標にも記録すると、各ピボットの原像と核の基底が得られる。

64 ビットワード演算での上界は次の通り。体は構築済みとする。

| 操作 | 計算量 |
|---|---|
| plan の構築 | \(O(m+B^2\max(1,\min(m,B)))\) |
| 像・代表解を 1 件求める | \(O(B)\) |
| 階数・核のビューを取得 | \(O(1)\) |
| \(k\) 回反復する写像を作る（\(k\ge2\)） | \(O(B^2\log k)\) |

構築後に保持する列・核基底は \(O(B)\) ワード、消去表は長さ 64 の配列 2 本。
