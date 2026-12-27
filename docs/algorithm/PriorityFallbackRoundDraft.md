---
title: 個別の希望リストを優先する巡回ドラフトの各チームの獲得順を求める
documentation_of: ../../daily/algorithm/PriorityFallbackRoundDraft.hpp
---

全員で共有する公開順位と各チームの希望順がある。各巡で全チームが一人ずつ、希望の最上位の未獲得者、いなければ公開順位最上位の未獲得者を選ぶ。 指名終了時の各チームの選手番号列を取得順に返す。

## API

`priority_fallback_round_draft(players,preferences,rounds)`。選手番号0からが公開順位。総指名数が選手数を超える場合や番号範囲外は不正入力。

~~~cpp
#include "daily/algorithm/PriorityFallbackRoundDraft.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::size_t>>p{ {1,2},{1} };auto z=priority_fallback_round_draft(4,p,2);assert((z[0]==std::vector<std::size_t>{1,2}));
}
~~~

## 正当性と計算量

既に指名された選手は以後戻らない。各チームの希望列と公開順位のそれぞれで読み取り位置を保存して、選ばれた候補を一度ずつ飛ばす。

選手数 $P$、チーム数 $N$、希望列の総長 $L$、巡数 $R$ に対して時間 $O(P+N+L+NR)$、空間 $O(P+N+NR)$。
