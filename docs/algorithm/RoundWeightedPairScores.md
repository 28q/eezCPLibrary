---
title: GCD ペアを組む順序で重み付き GCD 和を最大化
documentation_of: ../../daily/algorithm/RoundWeightedPairScores.hpp
---

偶数長の正整数列を添字対に分割し、順に並べた第 $r$ 対へ $r\operatorname{gcd}(A_i,A_j)$ を加える。全添字を一度ずつ使う。 総和の最大値と添字対の順序を求める。

## API

`round_weighted_pair_scores(a)` は `score,rounds` を返す。正の32ビット値、高々18個の偶数長。空の答えは0。

~~~cpp
#include "daily/algorithm/RoundWeightedPairScores.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{3,4,6,8}; auto r=round_weighted_pair_scores(a); assert(r.score==11 && r.rounds.size()==2);
}
~~~

## 正当性と計算量

使った添字の集合だけで次のラウンド番号と残る選択肢が決まる。全ての未使用対を試し、次の使用済集合に最大得点を記録する。最後の対をたどれば手順になる。ラウンド倍率があるので、毎手で最小添字の品を強制すると誤る。

時間 $O(N^2 2^N+N^2\log V)$、空間 $O(2^N+N^2)$。$V$ は値の上限。
