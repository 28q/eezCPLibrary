---
title: 順序対 (a,b) と逆順序対 (b,a) の全要素マッチング
documentation_of: ../../daily/algorithm/ReciprocalExchangePartners.hpp
---

各人が一つの出発地と一つの希望先を登録する。相手の出発地が自分の希望先であり、逆も同じときだけ二人を組にできる。 全員をペアにした相手番号を返す。不可能なら解なし。

## API

`reciprocal_exchange_partners(requests)`。地域IDは32ビット、結果は0始まりの相手添字。同一地域内の希望も、別人二人で組める。

~~~cpp
#include "daily/algorithm/ReciprocalExchangePartners.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {1,2},{2,1} };assert(reciprocal_exchange_partners(a)->at(0)==1);
}
~~~

## 正当性と計算量

二地域が異なれば組は互いに逆向きの希望一つずつを消費する。同じ地域を往復する希望は二人一組。逆向きが来るたびに未処理者を一人取り、最後に残りがなければ全希望を満たす。三地域以上の循環による交換は許さない。

時間 $O(N\log N)$、空間 $O(N)$。
