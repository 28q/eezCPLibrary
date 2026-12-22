---
title: 点変更履歴と値域を指定する区間最頻値
documentation_of: ../../daily/algorithm/OfflineRangeModeByValue.hpp
---

初期列、一点置換の列、照会がまとめて与えられる。
各照会では、何個の置換を適用した時点を見るか、どの添字範囲・値域を対象とするかが指定される。
対象に含まれる値の最大出現回数と、その回数を取る値を求める。

同率の値が複数あれば、その種類数、比較順の先頭と末尾、指定順位の値を返す。
出現しない値は最頻値の候補に含めない。

## API

- `offline_range_mode_by_value<T>(initial,changes,queries,less)`：照会入力順の結果列を返す。
- `MoPointAssignment<T>{index,value}`：第 `index` 要素を `value` に置換する。
- `RangeModeByValueQuery<T>{range,low,high,kth}`： `range={l,r,time}` は、
  先頭から `time` 個の置換を適用した後の半開添字区間 $[l,r)$。
- `low` と `high` は比較順での閉値域の境界。 `nullopt` はその側に境界なし。
  上下逆の値域は空として扱う。
- `RangeModeByValueResult<T>` の `frequency` が最大出現回数、 `tied` が同率最頻の値の種類数。
- `first`、 `last` は同率の先頭・末尾。 `kth` は同率内で $0$ 始まりの指定順位。
  対象が空なら回数・種類数は $0$、値はすべて `nullopt`。順位だけ範囲外なら `kth` のみ `nullopt`。

比較器は狭義弱順序とする。
比較器で同値の値は同じキーとし、返す値は初期列と置換列から最初に与えられた代表。
全照会と置換を先に渡すオフライン処理であり、直前の答えで次の入力が決まる場合には使えない。

## 計算量

初期要素と置換の合計を $P$、照会数を $Q$、異なるキー数を $D$ とする。
Mo 順に範囲を動かす際の位置移動と、適用・取消を行う置換の総数を $V$ とする。

- ソート・圧縮・順序決定は最悪 $$O(P\log^2 P+Q\log Q+Q\log D)$$。整列対象が $1$ 件以下ならその整列は定数時間、$D\le1$ なら照会の値域の変換は全体で $$O(Q)$$。
- 各位置移動、適用・取消、照会は $$O(\log D)$$、合計 $$O((V+Q)\log D)$$。$D\le1$ では各操作は定数時間。
- 領域 $O(P+Q)$。

値順セグメント木の各節点で、最大出現数とそれを持つキー数を保持する。
値域に入る節点だけを見て同率キーを数え、その個数を使って $k$ 番目のキーまで降りる。
置換や値域制限がなく、最頻値を高速に反復照会する場合は専用の `RangeModeIndex` も使える。

## Verify

[Library Checker - Static Range Mode Query](https://judge.yosupo.jp/problem/static_range_mode_query)
は、置換・値域制限なしで、最頻値を一つ求める場合にあたる。
