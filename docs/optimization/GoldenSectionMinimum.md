---
title: 黄金分割探索による連続最小化
documentation_of: ../../daily/optimization/GoldenSectionMinimum.hpp
---

## 問題

有限な閉区間上に最小値を一つの点または一つの連続区間で取る単峰関数が与えられる。
導関数を使わず、最小点を少なくとも一つ含む小さな区間と、評価した最良点を求める。

## API

`golden_section_minimum(f,left,right,abs_tol=1e-12L,rel_tol=1e-12L,max_steps=256)`:
端点・関数値は有限な long double。端点は昇順、絶対許容誤差は非負、
相対許容誤差は \\([0,1]\\)。関数は最小値を取る区間の左で狭義単調減少、
右で狭義単調増加とする。より高い値の平坦部や複数の局所最小を持つ一般の関数には使えない。

- left, right: 結果の探索区間。best, f_best: 区間内で評価済みの最良点とその値。
- evaluations: 関数評価数。
- status: tolerance は区間幅が $$\mathrm{abs\_tol}+\mathrm{rel\_tol}\max(\lvert a\rvert,\lvert b\rvert)$$ 以下、
  resolution は丸めにより必要な内点を分離できない、budget は反復上限で終了。
- 不正な端点・許容誤差は std::invalid_argument、非有限な関数値は std::domain_error。

端点も評価するため、端点が最小の場合も扱える。両端が同じなら評価1回で `tolerance`、
異なる端点で `max_steps=0` なら端点2個を評価し、幅がすでに許容内なら `tolerance`、それ以外は `budget`。
区間の判定は関数の比較が前提の単調性と整合することに依存する。
区間幅の停止条件は、関数値の最適値との差に対する誤差保証ではない。

## 計算量

区間縮小を $I$ 回行うとき、評価数は高々 $I+4$、関数評価を除く時間は $O(I)$（縮小0回は定数）、追加空間は $O(1)$。
黄金比により一方の内点と評価値を次回に再利用するので、通常は一反復につき新しい関数評価は一回。

## 使用例

~~~cpp
#include "daily/optimization/GoldenSectionMinimum.hpp"
#include <cassert>
#include <cmath>
int main() {
    const auto r=eez::daily::golden_section_minimum([](long double x) {
        const auto d=x-2;
        return d*d;
    },-5,7);
    assert(r.left<=2&&2<=r.right&&std::abs(r.best-2)<1e-9L);
}
~~~
