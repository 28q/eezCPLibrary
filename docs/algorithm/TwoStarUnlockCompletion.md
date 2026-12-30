---
title: 二段階の到達条件と 1・2 の加算値をもつ操作の最小実行回数
documentation_of: ../../daily/algorithm/TwoStarUnlockCompletion.hpp
---

各対象に現在の合計値が満たすべき 1 段階目・2 段階目の下限がある。直接 2 段階目を実行してよく、その対象で初めて得た増分と残りの増分を合わせて対象ごとに合計 2 を得る。 全対象を 2 段階目まで実行する最少回数と順序を求める。

## API

`two_star_route(levels)` は `(ステージ添字,達成段階)` の列か `nullopt`。段階は 1 または 2。しきい値は非負32ビット。

~~~cpp
#include "daily/algorithm/TwoStarUnlockCompletion.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {0,2},{0,1} };
    auto p=two_star_route(a); assert(p && p->size()==3);
}
~~~

## 正当性と計算量

可能な 2 星は直ちに取る。後回しにする理由はなく、同ステージの不要な 1 星プレイを省ける。1 星しか取れないときは、2 星の条件が最も遠いステージを優先する。この選択を $A$、別解の選択を $B$ とする。どちらも未取得で1星可能。$A$ の2星前に代わりに $B$ が得るはずだった1星は $A$ の1星として先取りする。$A$ の2星が先に必要になったなら、その時点では $B$ の2星も可能なので両者の2星の順を交換できる。$B$ の2星が先に来ればまだ $B$ は0星で、その場で余分な1星を回収できる。よって手数を増やさない。

時間 $O(N\log N)$、出力込み空間 $O(N)$。
