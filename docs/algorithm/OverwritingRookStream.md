---
title: 行・列に高々一要素を保つ点挿入・競合点削除の個数管理
documentation_of: ../../daily/algorithm/OverwritingRookStream.hpp
---

空盤に駒を順に置く。置く直前にその行と列にいた駒をすべて除く。各時点で残る駒数と最終配置を求める。

## API

`overwriting_rook_stream(h,w,placements)`。新しい位置は盤内、初期駒はなし。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OverwritingRookStream.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto s=overwriting_rook_stream(3,3,{{0,0},{1,1},{0,1}}); assert((s.first==std::vector<int>{1,2,1}));
}
~~~
{% endraw %}

## 正当性

各行と列に残る駒は高々一つ。行→列と列→行の辞書を両方向で更新すれば、同じ駒を二重に除かず一手を処理できる。

## 計算量・制約

$M$ 操作・最大同時駒数 $K$ として時間 $O(M\log(K+2))$、出力を含む空間 $O(M+K)$。
