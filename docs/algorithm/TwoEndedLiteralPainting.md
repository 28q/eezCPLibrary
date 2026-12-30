---
title: 接頭辞または接尾辞の一括代入による列変換
documentation_of: ../../daily/algorithm/TwoEndedLiteralPainting.hpp
---

色列 $P,Q$ に対し、任意の色で接頭辞または接尾辞を上書きして一致させる最小手順を求める。

## API

`eez::daily::two_ended_literal_painting(p,q)`

同じ長さなら常に到達可能。最短手順を (left,right,color) の順序付き列で返す。長さ違いは `std::nullopt`。色は負でもよい。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/TwoEndedLiteralPainting.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{9,2,3,9}, q{1,2,3,4};
    assert(two_ended_literal_painting(p,q)->size()==2);
}
~~~

## 成立する理由

一度も触らない位置は連続し、そこでは $P_i=Q_i$。各手で最終的に残る位置も区間であり、一つの目標色の連続区間しか担えない。よって触らない部分の前後にある色の連の数の和が下界。外側を順に短く塗り直せばこの回数を達成できる。触らない部分は一致する極大区間まで広げてよく、全体を塗る場合も含めて最小を選ぶ。
