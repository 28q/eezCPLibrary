---
title: 3 値の勝敗関係と順位隣接ペアによる反復順位更新
documentation_of: ../../daily/algorithm/SwissGestureTournament.hpp
---

偶数個の要素について、各反復時の 3 値ラベルが与えられる。順位で隣接する二要素を組にし、循環的勝敗関係で勝者へ 1 加算する。順位は得点降順、同点は元添字昇順。 反復終了後の順位と得点を返す。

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
