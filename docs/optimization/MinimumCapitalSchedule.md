---
title: 取引を完遂するための最小初期資金
documentation_of: ../../daily/optimization/MinimumCapitalSchedule.hpp
---

各取引での先払い額と、その直後に得る還元額が与えられる。全取引を並べ替え、途中で残高が負にならないために必要な初期資金を最小にする。

## API

- `minimum_capital_schedule(transactions)`：各取引は `CapitalTransaction{payment,cashback}`。最小初期資金 `capital` と元の取引番号の実行順 `order` を返す。

## 制約（適用条件）

- 先払い額・還元額・全先払い額の合計は符号なし64ビット。還元額の合計に上限は置かない。
- 残高が減らない取引を先払い額の昇順、その後に残高が減る取引を還元額の降順で実施する。取引数 $N$ に対し時間 $O(N\log(N+1))$、領域 $O(N)$。
