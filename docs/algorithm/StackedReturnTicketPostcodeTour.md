---
title: スタック逆順の帰還制約下での辞書順最小の初訪問番号列
documentation_of: ../../daily/algorithm/StackedReturnTicketPostcodeTour.hpp
---

## 問題

同じ桁数の異なる駅番号と無向道路に対し、往路で未訪問駅に進み、復路は最後の未消化往路から戻る。全駅の初訪問番号列が辞書順最小になる巡回を求める。

## API

`stacked_return_ticket_postcode_tour(code, roads)`。駅識別子は同じ正の長さ・相異なる文字列。往路は未訪問駅に進み、戻るときだけ既存の往路を逆順に使う。空の網では空の旅程。

## 計算量

識別子長 $L$ として時間 $O(LN\log N+N^2(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

次に訪ねる候補を番号順に試す。現在の往路スタックで最も深く候補に接続できる駅から出れば、元に戻れなくなる駅の数は最小である。取り消した駅を除く残りの道路網で未訪問駅全てが残存スタックに連結なら、未訪問の各成分を DFS 式に巡り、必要に応じて復路券で戻れる。完了可能な最小の候補を毎回選ぶのが辞書順最小。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/StackedReturnTicketPostcodeTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto t=stacked_return_ticket_postcode_tour({"10","30","20"},{{0,1},{0,2}});
    assert(t && (t->order==std::vector<int>{0,2,1}) && t->from.back()==0);
}
~~~
{% endraw %}
