---
title: 二葉間距離を加点して一葉を削除する最大得点手順
documentation_of: ../../daily/algorithm/MaximumLeafRemovalMileage.hpp
---

## 問題

木で二つの葉を選んで両者間の距離を加算し、片方の葉を撤去する。最後の 1 頂点までの最大総距離と最適手順を求める。

## API

`maximum_leaf_removal_mileage(parent)` は `{mileage, moves}`。各 `moves[i]` は `(取り除く葉, 残す葉)` の順。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

直径の両端を温存し、直径外の葉は常に遠い方の端と組ませて撤去する。最後に直径路を端から削る。最適性の上界として、離心率の総和から、長さ $D$ の道での離心率総和と $D(D+1)/2$ の差を引いた量を使う。直径が変わらない削除では離心率は増えず、この量は得点以上に減る。直径が 1 縮むとき、削除葉を含む旧直径路の反対側の $\lceil D/2\rceil$ 頂点は離心率が 1 減り、補正項が減る量と相殺する。よって全手の得点は初期上界以下。示した手順は直径外の離心率と残りの道の $D(D+1)/2$ をちょうど獲得する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MaximumLeafRemovalMileage.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=maximum_leaf_removal_mileage({-1,0,1,2});
    assert(r.mileage==6 && r.moves.size()==3);
}
~~~
{% endraw %}
