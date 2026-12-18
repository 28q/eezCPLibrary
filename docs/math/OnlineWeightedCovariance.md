---
title: オンライン重み付き共分散
documentation_of: ../../daily/math/OnlineWeightedCovariance.hpp
---

## 問題

非負の重みを持つ二変量観測が一つずつ与えられる。
観測を保存せず、重み付き平均、二つの分散、共分散、相関係数を求める。
別々に集計した観測群の結果をあとから結合できる。

## API

- `add(x,y,weight=1)`: 有限の観測と有限の非負重みを受け取る。ゼロ重みの観測は集計に加えないが、値と重みの検査は行う。
- `merge(other)`: 二群を連結した観測として集計を結合する。入力群が重なる場合はその分を重複して数える。
- `total_weight()` / `mean()` / `population()`: 総重み、平均、総重みで割った母分散・母共分散。
  最初の有効な観測の前に平均とモーメントを求めると std::nullopt。
- `reliability_unbiased()`: 観測ごとの信頼度重みの補正。中心和を
  \\(W-\sum_i w_i^2/W\\) で割る。補正の分母が正でなければ `std::nullopt`。補正結果が非有限の場合は `std::overflow_error`。
  頻度重みを複製回数と見なす \\(W-1\\) の補正とは異なる。
- `correlation()`: Pearson 相関係数。両分散が正の場合のみ値を返し、丸めで範囲を越えた結果は $[-1,1]$ に収める。

数値型は long double。不正な観測値・重みは std::invalid_argument。
結合時に総重みまたは分散・共分散が非有限になると `std::overflow_error`。失敗した追加・結合は元の集計を変えない。
丸め誤差はあり、極端に小さい補正が丸めで消える場合がある。

## 計算量

各操作は時間・補助空間ともに \\(O(1)\\)。
重みの比を \\(a,b\\) とすると、二群結合後の中心二次モーメントは
既存モーメントの重み付き和に \\(ab\\) 倍の平均差の積を加えたものになる。
信頼度の補正係数は \\(1-\sum_i(w_i/W)^2\\) の直接減算を避け、同じ結合時に再帰更新する。

## 使用例

~~~cpp
#include "daily/math/OnlineWeightedCovariance.hpp"
#include <cassert>
#include <cmath>
int main() {
    eez::daily::OnlineWeightedCovariance a,b;
    a.add(0,0);
    b.add(2,4);
    a.merge(b);
    const auto m=a.population();
    assert(m&&std::abs(m->variance_x-1)<1e-12L&&std::abs(m->covariance-2)<1e-12L);
}
~~~
