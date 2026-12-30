---
title: 各段階の状態選択と距離比例切替費用の最小化 DP
documentation_of: ../../daily/dp/MultistageSwitchingPlan.hpp
---

昇順の状態座標、各段階の状態費用、段階間の切替係数に対して、状態費用と座標差に比例する切替費用の総和を最小にする経路を求める。

## API

- `multistage_switching_plan(positions,fees,rates)`： `fees[t][s]` は段階 $t$ の状態 $s$ の費用。 `nullopt` は使用不能。`rates[t]` は段階 $t$ から $t+1$ への係数で、切替費用は $$rate_t\lvert x_i-x_j\rvert$$。
- `cost` が最小値、`states` が段階順の状態番号。実現不能なら `nullopt`、段階なしなら空の計画。

## 制約（適用条件）

- 座標は符号付き64ビットで昇順（同値可）。状態費用・DP中の費用は符号付き64ビットに収まること。係数は符号なし64ビット。
- 左右二方向の走査で各状態の最適な直前状態を求める。段階数 $T$、状態数 $S$ に対し、時間・復元込み空間 $O(TS)$。

検索例：場所を毎日選び移動距離と維持費の総和を最小化、linear absolute switching cost path DP.
