---
title: 補助券付きの作業者に割り当てられる件数を最大化する
documentation_of: ../../daily/algorithm/BoostedWorkerMatches.hpp
---

作業ごとの必要能力と各人の能力が与えられる。各人は 1 件を担当でき、全体で $P$ 人までその人の能力に $B$ を足せる。 担当可能な最大件数を求める。

## API

`max_boosted_jobs(tasks,workers,pills,boost)` は最大件数。要件・能力・増分は非負32ビット。

~~~cpp
#include "daily/algorithm/BoostedWorkerMatches.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{3,2,1},b{0,3,3};
    assert(max_boosted_jobs(a,b,1,1)==3);
}
~~~

## 正当性と計算量

$k$ 件可能なら、仕事を最も易しい $k$ 件、人を最も強い $k$ 人に置き換えられる。人を弱い順に見て、補助後に届く仕事を deque に入れる。一番易しい仕事を素で担当できるならそこに割り当ててよい（後の担当を交換可能）。できなければどの割当でも補助が要るので、対応可能な最難の仕事に券を使う。後のより強い人には、交換で残る易しい仕事を割り当てられる。

$N,M$ を仕事数・人数、$K=\min(N,M)$ として時間 $O(N\log N+M\log M+K\log(K+2))$、空間 $O(N+M)$。
