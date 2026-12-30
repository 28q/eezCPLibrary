---
title: 木の各辺毎時1単位の容量制約付き根方向移送
documentation_of: ../../daily/algorithm/TreePacketEvacuation.hpp
---

## 問題


根付き木の各頂点に初期量がある。各整数時刻に各辺を親方向へ高々一単位移送できる。 全量を根へ移す最小完了時刻と、各単位の待機を復元できる到着時間帯。

## API

`tree_packet_evacuation(parent,stock)` は最小完了時刻・各荷物の待機を復元できる到着時間帯を返す。

頂点の保管数に制限なし。一つの荷物は1ラウンドに1辺しか移動できない。頂点 v の j 番目（0始まり）の根到着は first[v]+j。そこから距離だけ遡り、遅延出発後は毎回1辺進めばよい。根の在庫は時刻0に完了。uint64_t を超える完了時刻は overflow_error。

親配列は0始まりで、根だけ `-1` とする。空の木、閉路、範囲外の親は `invalid_argument`。

## 計算量

$N$ は頂点数。 時間 $O(N)$、補助領域 $O(N)$。

## なぜ正しいか

根に入る最後の辺によって荷物を分ける。同じ枝では到着枠が重ならず、深さより早い到着もできない。深さ順に最初の空き枠へ割り当てるとこの制約下で最短になる。全行程を待ちなしで逆算すると、共有する途中の辺でも到着時刻の差が保たれ、衝突しない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TreePacketEvacuation.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> parent{-1,0,1}; std::vector<std::uint64_t> stock{0,0,3};
    auto s=tree_packet_evacuation(parent,stock);
    assert(s.rounds==4 && s.first[2]==2);
}
~~~
{% endraw %}
