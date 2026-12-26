---
title: 二つの図形を平行移動で重ねて最大一致数を求める
documentation_of: ../../daily/algorithm/TranslatedMaskOverlap.hpp
---

二つの二値長方形に対し、第一の図形の黒セルを整数ベクトルで平行移動して、第二の黒セルと重なる個数を最大にする。盤外へのはみ出しは許す。

## API

`translated_mask_overlap(a,b)`。1が黒。最大値が正なら同点の (行差,列差) の辞書順最小を返す。どちらかに黒セルが無ければ (0,0)。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TranslatedMaskOverlap.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto r=translated_mask_overlap({"11"},{"011"});
    assert(r.overlap==2&&(r.translation==Cell{0,1}));
}
~~~
{% endraw %}

## 正当性

1組の黒セルが重なる移動ベクトルは座標差ただ一つ。すべての対の座標差を数えると、ベクトルごとの頻度が移動後の重なり数になる。

## 計算量・制約

両盤のセル数合計 $N$、黒セル数 $A,B$、異なる差数 $D$ として時間 $O(N+AB\log(D+2))$、領域 $O(A+B+D)$。
