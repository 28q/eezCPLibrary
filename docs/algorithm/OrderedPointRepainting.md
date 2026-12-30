---
title: 指定値列を順に一点代入する目標列への変換
documentation_of: ../../daily/algorithm/OrderedPointRepainting.hpp
---

列 $P,Q$ と時系列に並んだ色列 $C$ に対し、毎手ちょうど 1 点をその時刻の色で上書きして $Q$ を得られるかを求める。

## API

`eez::daily::ordered_point_repainting(p,q,colors)`

色と位置は独立で、既にその色の位置を選び直してもよい。到達時は長さ $M$ の添字列を返す。長さが違う場合や到達不能なら `std::nullopt`。空列には一手も適用できない。

**計算量：** $O((N+M)\log(N+2))$ 時間、$O(N+M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedPointRepainting.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,1}, q{2,1}, c{3,2};
    auto a=ordered_point_repainting(p,q,c);
    assert(a && a->at(0)==0 && a->at(1)==0);
}
~~~

## 成立する理由

後ろから色を読む。まだ直す必要がある同色の位置があればそこを選ぶ。どれを選んでも他の同色位置と交換可能。なければ目標が同色の任意の位置、または後の手で必ず塗り直す位置を選ぶ。最後の手を置けず、または色を使い切って未修正位置が残る場合に限り失敗する。

元問題：[Codeforces 1481C: Fence Painting](https://codeforces.com/problemset/problem/1481/C)。公式 6 ケースは判定に加え、返した塗り先を順に再生して検証する。
