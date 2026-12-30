---
title: 漸化式で生成した処理時間列の最大処理件数と最小完了時刻総和
documentation_of: ../../daily/algorithm/GeneratedDurationContestScore.hpp
---

各所要時間は $t_{i+1}=1+(At_i+B)\bmod C$。解く順は自由で、ペナルティは完了時刻の総和である。 最多正解数と、そのときの最小ペナルティを指定法で返す。

## API

`generated_duration_contest_score(n,time,a,b,c,t0,mod=1000000007)`。$1\le t_0\le C\le10^6$。件数と時間は64ビット。

~~~cpp
#include "daily/algorithm/GeneratedDurationContestScore.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=generated_duration_contest_score(100,15,0,2,3,3);assert(z.first==5 && z.second==45);
}
~~~

## 正当性と計算量

所要時間の初出から同じ状態の再訪までを記録すれば、周期の回数だけ出現頻度に足せる。短いものから解くと解数最大、時刻和最小になる。同じ長さは等差数列の和でまとめる。

時間・空間 $O(C)$。
