---
title: 二段階の星条件を満たして全ステージを最少手数で完了する
documentation_of: ../../daily/algorithm/TwoStarUnlockCompletion.hpp
---

ステージごとに 1 星・2 星クリアの現在星数しきい値がある。2 星は直接クリアでき、各ステージから得る星は合計 2 まで。 全ステージで 2 星にする最少プレイ回数と順番を求める。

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
