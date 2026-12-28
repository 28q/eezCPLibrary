---
title: 勝者を先頭に残す列で、初めて指定連勝数に達した人と試合数を求める
documentation_of: ../../daily/algorithm/IncumbentStreakChampion.hpp
---

先頭二人が勝負し、強い人が先頭に残り、負けた人は末尾へ移る。同点なら先頭が勝つ。 最初に連続 $K$ 勝する人の元番号と、そこまでの試合数を返す。

## API

`incumbent_streak_champion(strength,k)`。2〜100万人、$1\le K\le10^{18}$。

~~~cpp
#include "daily/algorithm/IncumbentStreakChampion.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int64_t>a{2,1,4,3};auto z=incumbent_streak_champion(a,3);assert(z.first==2 && z.second==4);
}
~~~

## 正当性と計算量

最初の一巡の間は、初期列順の未出場者と現勝者だけを比較する。一巡後は全体の最大者が先頭にいて、同点でも勝つ。以後は残る連勝数をまとめて足せる。

時間 $O(N)$、空間 $O(1)$。
