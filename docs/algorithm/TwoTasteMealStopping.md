---
title: 二つの味の累計が上限を初めて超えるまで、何皿食べるかの最小値と最大値を求める
documentation_of: ../../daily/algorithm/TwoTasteMealStopping.hpp
---

各皿に非負の甘さと塩味がある。自由に並べ替えた食事を先頭から食べ、どちらかの累計が上限を初めて超えた皿までで終了する。 食べる皿数の最小値と最大値をそれぞれ別APIで返す。

## API

`minimum_two_taste_meals(dishes,x,y)` は各上限を64ビットで受ける。最大版 `maximum_two_taste_meals(dishes,x,y,cell_cap)` は小さい側の上限を使う擬多項式DPで、セル数上限超過は例外。両APIとも超えた皿を含み、全皿が上限内なら皿数を返す。

~~~cpp
#include "daily/algorithm/TwoTasteMealStopping.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<TwoTasteDish>d{ {4,0},{0,4},{2,2} }; assert(minimum_two_taste_meals(d,3,3)==1 && maximum_two_taste_meals(d,3,3)==2);
}
~~~

## 正当性と計算量

最も早い超過は、どちらか一方だけに注目し値の大きい順に食べれば達成できる。最も遅い超過は、二属性とも上限内で食べられる部分集合の最大要素数に、残りがあれば1を足す。皿数と一方の総量を状態にし、もう一方の最小総量を0-1 DPで求める。

皿数 $N$ と小さい側の上限 $S$ に対し、最小版は時間 $O(N\log N)$・空間 $O(N)$。最大版は時間 $O(N^2(S+1))$・空間 $O(N(S+1))$。
