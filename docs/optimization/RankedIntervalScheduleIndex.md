---
title: 重み付き区間スケジューリングの選択集合を総重み順に列挙
documentation_of: ../../fast/optimization/RankedIntervalScheduleIndex.hpp
---

## 問題

重みつきの非空半開区間が与えられる。互いに交わらない区間の選び方を、重みの総和の降順に求める。
端点だけを共有する区間は同時に選べる。重みは負でもよく、空の選択も候補に含める。
座標・重みが同じ区間でも、入力番号が違えば別の区間として扱う。

同じ区間列から列挙をやり直せる。列挙を途中で止めたり、得点だけを受け取って必要な選び方だけを復元したりできる。

## API

名前空間は `eez::fast`。

- `RankedIntervalScheduleIndex(intervals)`：重みつき区間を前処理する。`Interval` は
  `eez::daily::RankedScheduleInterval` と同じ `{start,end,weight}`。座標・重みは符号付き64ビット。
  `start >= end` は `invalid_argument`。区間数は `INT_MAX` 未満。
- `size()` は入力区間数、`optimal_weight()` は最大総重みを返す。
  最大総重みと列挙結果の重みは符号付き128ビット。
- `enumerate(mode = WitnessMode::keep)`：先頭から始まる独立した列挙器を返す。索引への再代入は不可。列挙器がある間は索引を破棄・移動しない。
- `next()`：次の `{weight,handle}` を返す。すべて出力した後は `nullopt`。
  入力が空なら、重み $0$ の空スケジュールを一度だけ返す。
- `indices(handle)`：その列挙器が発行したハンドルから、選んだ区間の入力番号を実施順に復元する。番号は $0$ 始まり。
  ハンドルは別の列挙器には渡さない。列挙器を移動するとそのハンドルは移動先に引き継がれ、代入前の移動先のハンドルは無効。移動元は破棄または再代入のみ可能。未発行の番号は `out_of_range`。
- `WitnessMode::scores_only`：復元履歴を保存しない。`next()` の `handle` は空になり、`indices()` は `logic_error`。

同じ入力の同点順は決定的だが、区間番号列の辞書順ではない。同点の選び方は重複除去しない。

~~~cpp
#include "fast/optimization/RankedIntervalScheduleIndex.hpp"
#include <cassert>
#include <vector>

int main() {
    using I = eez::fast::RankedIntervalScheduleIndex;
    const I::Interval jobs[] = {
        {0, 2, 5},
        {2, 4, 4},
        {1, 3, 7},
    };
    const I index(jobs);
    auto ranking = index.enumerate();
    const auto a = ranking.next();
    assert(a && a->weight == 9 && a->handle);
    assert((ranking.indices(*a->handle) == std::vector<std::size_t>{0, 1}));
    const auto b = ranking.next();
    assert(b && b->weight == 7);
    auto scores = index.enumerate(I::WitnessMode::scores_only);
    const auto first = scores.next();
    assert(first && first->weight == 9 && !first->handle);
}
~~~

## 計算量

区間数を $N$、列挙した件数を $K$ とする。前処理は時間・空間ともに $O(N\log N)$。
優先度付きキューで次の候補を求めるため、$K$ 件の列挙時間は $O(K(\log N+\log K))$、列挙器の領域は $O(K)$。
1件の復元は、最適な既定の遷移から外れた回数を $D$、選んだ区間数を $L$ として $O(D+L)$。
選ばない区間をすべて走査する必要はない。単独の最良解や少数件だけなら、
既存の [重み順の区間スケジュール](https://28q.github.io/eezCPLibrary/daily/optimization/KBestIntervalSchedules.hpp.html) のほうが軽い場合がある。

終了時刻順の動的計画法で、各状態からの最適な遷移と、もう一方を選んだときの損失を求める。
最適な遷移をたどる祖先区間の最小損失を二分累積で取り、その候補を出力したら残りの候補区間を分割する。
この列挙は [Eppstein の最短路列挙](https://www.ics.uci.edu/~eppstein/pubs/p-kpath.html) と同様に、最適経路から外れる遷移を管理する。

## 実測

`benchmarks/ranked_interval_schedule_index.cpp`。GCC 14、`-O3 -mno-avx -mno-avx2`、固定シード、前処理を含む交互実行5回の中央値。
汎用経路列挙は、最適値との差を非負辺重みに変換して `KShortestWalk` を使う。
復元ありの行では汎用版も全経路を取得するが、区間番号列は別途保存しない。

| 区間数・列挙数・条件 | 従来の一括列挙 | この索引 | 汎用経路列挙 |
| --- | ---: | ---: | ---: |
| 2,000・2,800・復元あり | 81.73 ms | 3.14 ms | 17.43 ms |
| 2,000・2,800・得点のみ | 80.74 ms（復元も行う） | 1.02 ms | 1.64 ms |
| 4,300・1,700・全区間が重なる、復元あり | 69.60 ms | 1.20 ms | 22.96 ms |
| 4,300・1,700・区間同士が交わらない、復元あり | 326.75 ms | 43.42 ms | 45.09 ms |
| 9,000・1・全区間が重なる | 1.29 ms | 1.36 ms | 3.63 ms |

特に復元する区間が少ない場合に、通過するだけの状態を省く効果が大きい。
出力する区間が多い場合や $K$ が小さい場合に同じ倍率は期待できない。

検索例：上位K通り、重み付き区間スケジューリング、遅延順位列挙、k-best weighted interval scheduling。
