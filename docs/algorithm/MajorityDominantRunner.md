---
title: 全ベクトルに成分の過半数で厳密に小さいベクトルを探す
documentation_of: ../../daily/algorithm/MajorityDominantRunner.hpp
---

各選手の種目別記録が与えられ、小さい記録が勝ち、同記録は勝ちに含めない。相手ごとに全種目の厳密な過半数で勝つことを要求する。 全ての他選手に勝つ候補がいればその添字を返す。

## API

`majority_dominant_runner(rows)`。各行は同じ正の種目数でなければならない。選手 0 人または該当者なしは `nullopt`。多数勝ちは推移的とは限らず、比較関数としてソートしてはいけない。

~~~cpp
#include "daily/algorithm/MajorityDominantRunner.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::int32_t>> a{ {1,3,1},{2,1,2},{3,2,3} }; assert(majority_dominant_runner(a)==0);
}
~~~

## 正当性と計算量

候補を一人保ち、新たな選手が候補に勝つ場合だけ交代する。真の全勝者が存在するなら、登場時に現候補を必ず破り、その後は誰にも破られない。最後に残った候補を全員と直接照合すれば、循環や引き分けがあっても誤認しない。

選手数 $N$・種目数 $D$ として時間 $O(ND)$、追加空間 $O(1)$。
