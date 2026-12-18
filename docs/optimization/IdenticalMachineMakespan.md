---
title: 同一機械への仕事割当の最短完了時刻
documentation_of: ../../daily/optimization/IdenticalMachineMakespan.hpp
---

非負の処理時間を持つ仕事と同じ性能の機械の台数に対して、各仕事を1台に割り当てたとき、全機械の完了時刻の最大値を最小にする。

## API

- `identical_machine_makespan(duration,machines)`：最適な `makespan` と、機械ごとの元の0始まりの仕事番号グループ `jobs` を返す。
- 空の機械は返さない。空の仕事列なら費用 $0$。仕事があるのに機械が $0$ 台なら `nullopt`。

## 制約（適用条件）

- 仕事は途中の分割・別機械への移動なし。非空グループを作れる限り分けた方が悪化しないため、使用台数は機械数と仕事数の小さい方。
- $K\ge N$ なら、各仕事を別の機械に割り当てる。この場合は $N>17$ や、全仕事の処理時間の和が表せない場合も扱える。
  部分集合DPに進む $0<K<N$ の場合は、$N>17$ なら `std::length_error`、処理時間の和が `uint64_t` を超えるなら `std::overflow_error`。
- 部分集合DPは時間 $O(K3^N)$、空間 $O(K2^N)$。個別割当では時間と返却領域が $O(N)$。

検索例：同じ機械に仕事を自由に振り分け、最大負荷を最小化、identical parallel machine makespan.
