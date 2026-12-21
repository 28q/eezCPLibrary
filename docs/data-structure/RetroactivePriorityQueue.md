---
title: 過去の追加・最小削除を編集できる優先度付きキュー
documentation_of: ../../daily/data-structure/RetroactivePriorityQueue.hpp
---

固定した時刻の列に push と最小値の pop を置く。
過去の操作を挿入・削除しながら、列の最後まで実行した後に残る個数と最優先の値を求める。

## API

- `RetroactivePriorityQueue<T,Less>(n,less)`：$0$ から $N-1$ の時刻をすべて空にする。既定では値の小さい順を優先する。
- `insert_push(i,x)`、`insert_pop(i)`：空の時刻 $i$ に操作を追加する。
- `erase(i)`：時刻 $i$ の操作を取り消す。
- `size()`、`empty()`：全履歴を適用した後の要素数・空判定。
- `top()`：最優先の `{slot,value}`。空なら `nullopt`。
- `survives(i)`：時刻 $i$ の push が履歴の最後まで残るか。pop・空スロット・消費済み push では false。`occupied(i)` はどの種類の操作でも置かれていれば真。
- `slots()`：時刻の枠数。

履歴中に一度でも空のキューを pop する編集、埋まった時刻への追加、空時刻の削除は、状態を変えず `false`。
無効な時刻の番号は std::out_of_range で、合法な時刻への編集が拒否されたときの false とは異なる。
比較上の優先度が等しければスロット番号が小さい push を先に取り出す。編集した順番は関係しない。
照会は履歴全体に対してのみ可能。途中の時点の最小値や、各 pop で取り除かれた値は取得しない。

## 計算量

初期化・領域 $O(N)$、各履歴編集 $O(\log N)$（$N\le1$ では定数時間）、最後の状態の照会 $O(1)$。
値の比較・コピーを定数時間とする。時刻の数は `int` の範囲内。

## 考え方

最後まで残らない push を $+1$、pop を $-1$、その他を $0$ と置く。
この列の累積和が $0$ となる境界を使うと、一つの履歴編集で生存集合から出入りする候補を一つに絞れる。
pop の追加や、後から pop される push の削除では、直後の境界より前に追加された生存要素のうち最優先のものを消す。
pop の削除では、直前の境界以降に追加された消滅要素のうち最も優先度が低いものを戻す。
push の追加では同じ候補と新しい値を比べ、優先度が低い方が残る。
セグメント木の累積和の極値と境界探索でその時刻を取得する。
別の累積和（全 push を $+1$ とする）で、空の pop を生じる編集を事前に検出する。

参考：[Demaine, Iacono and Langerman, Retroactive Data Structures, §5.4](https://erikdemaine.org/papers/Retroactive_TALG/)。
