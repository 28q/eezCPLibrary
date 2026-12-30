---
title: 一次費用関数の最適値の区分線形包絡と切替点
documentation_of: ../../daily/optimization/ParametricOptimumEnvelope.hpp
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
