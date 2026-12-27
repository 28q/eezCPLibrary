---
title: 各ラウンド直前の順位順に二人ずつ対戦させて最終順位を求める
documentation_of: ../../daily/algorithm/SwissGestureTournament.hpp
---

偶数人の各ラウンドのじゃんけんの手が与えられる。隣接順位同士で対戦し、勝者に1点、引き分けは双方0点。次の順位は勝数降順、同点は元番号昇順。 最終の順位順に元番号と勝数を返す。

## API

`swiss_gesture_tournament(moves)`。文字はグーG、チョキC、パーP、手数は全員同じ。人の番号は0始まり。

~~~cpp
#include "daily/algorithm/SwissGestureTournament.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::string> moves{"G","C","P","G"}; auto p=swiss_gesture_tournament(moves); assert(p[0].first==0 && p[1].first==2);
}
~~~

## 正当性と計算量

直前順位から重複しない組を作り、与えられた手で勝敗を確定させる。一ラウンド全員処理した後だけ順位を再整列するので、同じラウンドの結果が対戦組に入り込まない。

人数 $N$・回数 $R$ に対して時間 $O(N+RN\log(N+2))$、入力を除く空間 $O(N)$。
