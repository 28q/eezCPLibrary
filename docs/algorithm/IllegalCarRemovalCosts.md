---
title: 両端削除と内部の1の削除による全1除去の最小費用
documentation_of: ../../daily/algorithm/IllegalCarRemovalCosts.hpp
---

二値列の左右端の削除と、任意位置の1の個別削除を許す。各操作に費用があるとき、全ての1を削除する最小費用を求める。 最小費用、左右から刈る元の範囲の長さ、個別費用で先に消す元添字。

## API

`eez::daily::illegal_car_removal_costs(marked,front,back,inner)`

費用は非負。inside にある元添字を個別料金で先に消し、元の接頭辞 prefix・接尾辞 suffix のうち残った点をそれぞれ端から消す。個別除去は位置に関係なく使える。不正値・長さ不一致は std::nullopt。

**計算量：** 左端右端と内部除去の費用を累積して $O(N)$ 時間、出力込み $O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/IllegalCarRemovalCosts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,0,1},c{3,3,3};
    auto a=illegal_car_removal_costs(p,1,1,c);
    assert(a && a->cost==2);
}
~~~

## 成立する理由

両端から処理する部分を接頭辞と接尾辞にまとめられる。内側消去が先行しても、その点が後で両端の消去範囲に入る場合は「端に露出した点をその個別価格で消す」方が安いことがある。したがって各端側の印には端価格と個別価格の安い方を使い、中央では全ての印を個別に処理する。中央の右端ごとに最適左端の費用を接頭最小値として更新する。
