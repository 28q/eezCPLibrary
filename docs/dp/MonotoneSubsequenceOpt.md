---
title: 最大重みの単調部分列
documentation_of: ../../daily/dp/MonotoneSubsequenceOpt.hpp
---

各要素にキーと整数重みを持つ列に対して、キーが単調な空でない部分列の最大重み、最大値を達成する個数、実際の添字列を求める。

## API

- `monotone_subsequence_opt<T>(keys, weights, one, strict, less)`：既定ではキーが狭義増加。 `strict=false` で広義増加、`less=std::greater<>{}` で減少になる。`one` で個数の型と単位元 $1$ を指定する。
- 戻り値は `score`、`count`、0始まりの添字列 `indices` を含む。空でない列に限定するので、すべて負の重みなら最大値も負になり得る。`count` は同じキーの列でも、元の添字が異なれば別に数える。空入力は `nullopt`。

## 制約（適用条件）

- 比較器は狭義弱順序。キーは `span<const T>`、重みは同じ長さの `span<const long long>`。長さ不一致は `std::invalid_argument`。
  最大得点が `long long` で表せなければ `std::overflow_error`。個数型の加算は必要範囲を正しく扱えるものを渡す（例：剰余型）。
- $N$ を列長として、時間 $O(N\log N)$、空間 $O(N)$。 $N\le1$ の場合は定数時間。
