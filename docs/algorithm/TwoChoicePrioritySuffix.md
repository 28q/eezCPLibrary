---
title: 第一候補がなければ第二候補を受け取る配布を全接尾辞で評価する
documentation_of: ../../daily/algorithm/TwoChoicePrioritySuffix.hpp
---

各人は二つの品種を希望し、品は各一つ。先頭から順に、残っている第一候補を選び、なければ第二候補を選ぶ。どちらもなければ何も得ない。 先頭の何人かが欠席した全ての場合に、受け取れた人数を求める。

## API

`two_choice_priority_suffix(item_count,preferences)`。各対は0始まりの第一・第二希望。結果の $i$ 番目は出席者 $[i,N)$ の獲得人数。希望重複を許す。

~~~cpp
#include "daily/algorithm/TwoChoicePrioritySuffix.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::size_t,std::size_t>> p{ {0,1},{0,2},{2,1} }; assert((two_choice_priority_suffix(3,p)==std::vector<std::size_t>{3,2,1}));
}
~~~

## 正当性と計算量

後ろから優先度の高い人を加え第一希望へ割り込ませる。取られた人が第一希望を持っていた場合のみ第二希望を試す。先の人の所有物は奪わない。これは順に配った結果の変化をそのまま伝播する処理で、各人は第一から第二、次に無所有へ高々二回しか追い出されない。

品種数 $M$・人数 $N$ として時間・空間 $O(N+M)$。
