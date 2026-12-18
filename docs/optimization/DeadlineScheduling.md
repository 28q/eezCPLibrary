---
title: 締切内に実施できる仕事の最大個数
documentation_of: ../../daily/optimization/DeadlineScheduling.hpp
---

処理時間と締切を持つ仕事列に対して、同時に一つだけ処理できるとき、締切に間に合う仕事の最大個数と実施順を求める。

## API

- `deadline_scheduling(jobs)`：各仕事を `{duration,deadline}` で指定する。時刻 $0$ にすべて開始可能で、仕事の中断は不要。
- 結果の `indices` は選んだ元の仕事番号を実施順に並べた列。時刻 $0$ から続けて実施すれば、各仕事は締切までに終わる。`finish` は全仕事の終了時刻。

## 制約（適用条件）

- 処理時間と締切は非負の符号付き64ビット整数。処理時間 $0$ と締切ちょうどの完了も扱う。
- $N\geq2$ で時間 $O(N\log N)$、空間 $O(N)$。
