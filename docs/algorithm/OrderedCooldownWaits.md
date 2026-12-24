---
title: 順序を変えずに同じ種類の仕事の間へ待機を挿入する
documentation_of: ../../daily/algorithm/OrderedCooldownWaits.hpp
---

単位時間の仕事列、開始可能時刻、その回の実行後に同じ種類を待たせる時間が与えられる。順序を保って全仕事を終了する。 最短終了時刻と各仕事の開始時刻。

## API

`eez::daily::ordered_cooldown_waits(label,release,cooldown)`

時刻は 0 始まり。仕事は [s,s+1)、同種の次回は s+1+cooldown[i] 以降。空列は 0。不正値・長さ不一致は std::nullopt。

**計算量：** ラベル種類数 $U$ として $O(N\log(U+2))$ 時間、答え込み $O(N+U)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedCooldownWaits.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> a{7,8,7},r{0,0,0},c{3,0,0};
    auto s=ordered_cooldown_waits(a,r,c);
    assert(s && s->finish==5 && s->starts[2]==4);
}
~~~

## 成立する理由

固定順序では次の開始時刻の下限は前回終了、自身の解禁、前の同種仕事からの待機期限の最大。各仕事を最早に置くとその終了・次の同種期限も最早になり、遅らせて得をする後続仕事はない。
