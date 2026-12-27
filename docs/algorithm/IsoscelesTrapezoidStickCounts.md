---
title: 平行四辺形でない正面積の二等辺台形を作れる四本の棒の選択数を求める
documentation_of: ../../daily/algorithm/IsoscelesTrapezoidStickCounts.hpp
---

正の長さを持つ棒が与えられる。四本を選んで、二本の脚は等長で二本の平行底辺は異長である正面積の台形を作る。 同一の四本は配置によらず一回として選び方を数える。

## API

`isosceles_trapezoid_stick_count(sticks)`。正32ビット長、10万本以下、答えは符号なし64ビット。種類数 $D$ に二乗時間を使う。

~~~cpp
#include "daily/algorithm/IsoscelesTrapezoidStickCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>x{2,3,3,4,3}; assert(isosceles_trapezoid_stick_count(x)==5);
}
~~~

## 正当性と計算量

脚長 $L$、底辺 $a<b$ に対して非退化の条件は $b-a<2L$。脚長の棒がちょうど2本なら、この長さを除く異長の底辺対を累積度数と二本指で数え、脚を二本選ぶ数を掛ける。脚長が3本なら別の一本の長さが $3L$ 未満であればよく、同じ四本を三重に数えないように三本まとめて選ぶ。4本全て同長では不可。

時間 $O(N\log(N+2)+D^2)$、空間 $O(D)$（値別の度数を保持）。
