---
title: 任意法の連立一次合同式
documentation_of: ../../fast/linear-algebra/CongruenceSystem.hpp
---

整数行列 `A` を固定し、`A*x ≡ b (mod M)` を複数の右辺について解く。
`M` は素数に限らず、素因数分解やCRTは不要。
解がなければ左側の不可能証明を、同次系が必要なら核の巡回生成元を返す。
可逆な行・列基本変形で対角化するが、Smith 標準形の整除順は保証しない。

## API

`#include "fast/linear-algebra/CongruenceSystem.hpp"`、
型は `eez::fast::CongruenceSystem`。

- `CongruenceSystem(int variables, long long modulus, const std::vector<std::vector<long long>>& matrix)`:
  `M = modulus > 0`、列数 `variables >= 0`。
  全行の長さは列数に一致すること。空行列でも列数を指定できる。
- `solve(const std::vector<long long>& rhs) const`: `Outcome` を返す。
  `feasible` が真なら `solution` が解の1つ、
  偽なら `obstruction` が行ベクトル `w` で、
  `w*A ≡ 0` かつ `w*b ≠ 0 (mod M)`。使わない側の配列は空。
- `kernel() const`: `Generator{order,direction}` の列。
  各方向はその `order` を正確な加法位数に持ち、
  各係数を `[0,order)` で独立に選ぶと核の各元をちょうど1回作る。
  可解なら、得た解に核の任意の元を足したものが全解になる。
- `kernel_size_mod(q) const`: 核の正確な要素数を別の正の法 `q` で割った余り。
  要素数そのものを固定幅で返すAPIではない。正確な値が必要なら
  `kernel()` の各位数の積を多倍長で計算できる。
- `determinant() const`: 正方行列の行列式を `[0,M)` で返す。
  0行0列なら `1 mod M`。

返す解・証明・方向の成分は `[0,M)`。行列と右辺には負値および
`LLONG_MIN` も渡せる。法1では剰余は0のみで、全ての右辺が可解。
負の列数、非正の法、行長や右辺長の不一致、非正方行列の
`determinant()` は `std::invalid_argument`。
行数が `INT_MAX` を超えると `std::length_error`。

```cpp
#include "fast/linear-algebra/CongruenceSystem.hpp"
#include <cassert>

int main() {
    eez::fast::CongruenceSystem a(2,6,{ {2,0}, {0,3} });
    auto yes = a.solve({4,3});
    assert(yes.feasible && 2*yes.solution[0]%6 == 4 && 3*yes.solution[1]%6 == 3);
    assert(a.kernel_size_mod(100) == 6);
    auto no = a.solve({1,0});
    assert(!no.feasible && no.obstruction[0] != 0);
}
```

## 仕組み

法 `M` 上でユニモジュラな基本変形を行い、`U*A*V=D` を作る。
現在のピボットを `a`、`g=gcd(a,M)` とすると、Bézout 係数
`s` について `a*s ≡ g (mod M)`。
ピボット行・列の値 `b` に対し、`g | b` なら
`q=(b/g)*s mod M` による基本変形で消せる。
`g ∤ b` なら行または列の2本に行列式1の gcd 変形を施す。
新しい `g` は古い `g` の真の約数となるため、同じピボットで
行と列を交互に直しても停止する。
確定した行・列にしか影響しない成分の更新は作業行列で省くが、
同じ変形は変換行列 `U,V` に記録する。

各対角係数の方程式は `g | (U*b)[i]` のときだけ解ける。
対角が0なら `g=M` とみなす。割り切れない行では `U` の対応行を
`M/g` 倍すれば、係数側は消えるが右辺側は消えない。
同次解は各対角変数の `M/g` の倍数を法 `M` で選ぶ。
自由変数を含めこれらは独立で、可逆な `V` に戻しても位数と一意性を保つ。
行列式は行・列交換の符号と対角係数の積で求める。

### 数値範囲

入力の生の符号付き64ビット値は先に一つずつ正規化する
（最小値を負に反転させない）。
剰余は `[0,M)`、gcd 変形の係数も入力の大きさで抑えられ、
二積の和・差の絶対値は `2*(2^63-1)^2` 未満で符号付き128ビットに収まる。
`M <= INT_MAX` の場合のみ剰余直前の値を符号付き64ビットに戻せる高速分岐を使う。
`kernel_size_mod(q)` の積は `M` と独立な法 `q` が大きくても128ビットで計算する。

### 計算量

行数 `n`、列数 `m`、`p=min(n,m)`。
構築時の単位行列等には `O(n²+m²)`。
各ピボットでは `O(log(M+1))` 回以下の消去パスがあり、
1パスは保守的に `O(n(n+m)+m²)` 個のスカラー演算。
真に gcd を下げる変形はピボットあたり `O(log(M+1))` 回、
各拡張 Euclid は `O(log(M+1))` 算術ステップ。
合計は
`O(n²+m²+p((n(n+m)+m²)log(M+1)+log²(M+1)))`。
領域 `O(n²+m²)`。1右辺の解法は `O(n²+pm+m)`、
`kernel` は生成元数を `s` として `O(m+sm)`、
`kernel_size_mod` は `O(m)`、`determinant` は `O(1)`。

## 実測

Linux・GCC 14.2・C++20・`-O3 -mno-avx -mno-avx2`、3シード中央値。
数値は構築 / 右辺を全て処理した時間。

| 入力 | この実装 | 比較 |
| --- | ---: | --- |
| 素数法、144×144、右辺1件 | 9.15 / 0.099 ms | 専用LU 1.98 / 0.077 ms |
| 同サイズ、右辺100件 | 9.69 / 11.6 ms | 専用LU再利用 2.18 / 9.03 ms、毎回再消去 230 ms |
| 合成数法 1,000,000,008、230×250、右辺120件 | 41.7 / 21.4 ms | 核250方向 0.310 ms |
| 64ビット上限付近の合成数法、疎な180×760、右辺90件 | 357 / 56.3 ms | 核760方向 4.18 ms |

合成数法では係数を24の倍数にし、可解な右辺と不可能な右辺を混ぜた。
返した全ての解・左側証明・核生成元の位数を独立に確認した。
素数法だけなら、専用LUなどの方が軽く速い。
疎な入力でも、変換行列を密に保持するため疎行列の計算量にはならない。

Library Checker の `matrix_det_arbitrary_mod` の公式生成20ケースで
行列式をローカル公式チェッカーに照合した。
可解性・不可能証明・核の全体は別の全列挙テストで確認した。
オンライン提出はしていない。
