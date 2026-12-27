---
title: 自分の得点を渡して相手が上限を超えると除外される順位表で、最高順位を求める
documentation_of: ../../daily/algorithm/DonationCapRanking.hpp
---

自分と相手の得点が与えられる。自分の得点を相手へ分けてよい。相手の得点が個別上限を超えると順位表から除外される。同点は上位に数えない。 到達可能な最高順位と、その順位を実現する相手への移転額を返す。

## API

`donation_cap_ranking(own,opponents)`。相手は(得点,上限)で各値 $10^{18}$ 以下。相手を半端に増やす操作は不要。

~~~cpp
#include "daily/algorithm/DonationCapRanking.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint64_t,std::uint64_t>>p{ {6,6},{9,9} };auto z=donation_cap_ranking(5,p);assert(z.rank==1);
}
~~~

## 正当性と計算量

除外には「上限−現在得点+1」の移転が必要。一局面では自分より上位にいる相手のうち除外費用の最小の人から試してよい。より高い費用を先に使うより残点が減らず、同数の相手を消せる。後で上位に入る相手の先払いはその時まで遅らせられる。残点が減るたび、新たに上位になった相手をヒープに加えながら各時点の順位を比べる。

時間 $O(N\log N)$、空間 $O(N)$。
