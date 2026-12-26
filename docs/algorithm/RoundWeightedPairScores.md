---
title: ラウンドが進むほど重くなる最大公約数ペア得点を最大化する
documentation_of: ../../daily/algorithm/RoundWeightedPairScores.hpp
---

偶数個の品から未使用の二品を毎回選び、$r$ 回目には二値の最大公約数の $r$ 倍を得る。全品を一度ずつ使う。 総得点の最大値と、その得点を出す添字対の順番を求める。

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
