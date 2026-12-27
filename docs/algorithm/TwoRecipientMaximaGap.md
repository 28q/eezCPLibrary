---
title: 各売場をどちらかの受取人に割り当て、二人の最高額の差を最小化する
documentation_of: ../../daily/algorithm/TwoRecipientMaximaGap.hpp
---

各売場には第一の人に渡す際の価格と第二の人に渡す際の価格がある。売場ごとにどちらか一方へ渡し、二人とも少なくとも一個受け取る。 二人それぞれの最高額の差の最小値と、各品の受取先を返す。

## API

`two_recipient_maxima_gap(values)`。価格は符号付き32ビットでよい。売場が二未満なら解なし。

~~~cpp
#include "daily/algorithm/TwoRecipientMaximaGap.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::int32_t,std::int32_t>> a{ {1,2},{2,1} }; assert(two_recipient_maxima_gap(a)->gap==0);
}
~~~

## 正当性と計算量

第一価格で整列し、第一の人が受け取る最後の売場を固定する。それ以後は全て第二の人に確定し、第二価格の最大が下限になる。前方の任意の一品を第二の人に追加する場合は、第一最高額の直前・直後の第二価格だけで最善を達成できる。後方だけで非空なら追加しない場合も調べる。

時間 $O(N\log N)$、空間 $O(N)$。
