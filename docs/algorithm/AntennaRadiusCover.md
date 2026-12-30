---
title: 半径を増やして整数点列を覆う最小費用を復元する
documentation_of: ../../daily/algorithm/AntennaRadiusCover.hpp
---

整数座標と初期半径の組が与えられる。各半径を1増やす費用を1とし、対応する閉区間の和集合が指定された範囲の全整数点を含むようにする。最小総費用と最終半径を求める。

## API

`eez::daily::antenna_radius_cover(m,antennas)`

最小増加合計と入力順の最終半径。正の長さの列にアンテナが無ければ nullopt。 中心は列内、半径は非負。列外まで届いてよい。空列はアンテナなしで費用零。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(M(N+1))$ 時間、$O(M+N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AntennaRadiusCover.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=antenna_radius_cover(5,{ {2,0} }); assert(p && p->cost==2 && p->radius[0]==2);
}
~~~

## 成立する理由

先頭 $i$ 点を覆った状態から、次の点まで届く最小半径にしたアンテナを加える。もっと広げる場合は、直前の右端アンテナを費用一で一マス延ばす遷移を重ねればよい。逆に各遷移は実行でき、同じアンテナを再利用する場合は最大半径だけが必要である。

**関連問題：** [CF1253E](https://codeforces.com/contest/1253/problem/E)
