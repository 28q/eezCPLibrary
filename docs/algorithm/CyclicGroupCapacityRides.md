---
title: 容量上限付き巡回接頭辞移動の累計選択要素重み
documentation_of: ../../daily/algorithm/CyclicGroupCapacityRides.hpp
---

## 問題

正の団体人数の列、定員、運行回数が与えられる。毎回、先頭から乗れるだけの団体を載せ、降車後に同順で列の末尾に戻す。途中で団体を分割しない場合の延べ輸送人数を求める。

## API

`run(group, capacity, rides)` は `{boardings, next}` を返す。非空列の正の団体サイズは定員以下。0 便にも対応。累計が `uint64_t` に収まらなければ `overflow_error`。

## 計算量

団体数を $N$ として時間・空間 $O(N)$。便数の大きさに依存しない。

## なぜ正しいか

各先頭から入る連続団体の最大範囲と次の先頭は、正の人数を使って尺取りでまとめて求められる。運行状態は先頭だけで決まるので、一度出た先頭に戻ったら周回一回の人数と便数を使ってまとめて進め、最後の端数だけを走査する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CyclicGroupCapacityRides.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{1,4,2,1};auto v=CyclicGroupCapacityRides::run(a,6,4);
    assert(v.boardings==21 && v.next==2);
}
~~~
{% endraw %}
