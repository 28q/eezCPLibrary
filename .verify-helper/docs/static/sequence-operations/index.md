---
layout: page
title: 列の操作で選ぶ
---

<article class="sequence-operations" markdown="1">

# 列を P から Q に変える：許される操作で選ぶ

同じ「並べ替え」でも、**何を 1 手と数えるか**で答えが変わる。たとえば `abcd → dcba` は、隣接交換なら 6 手、接頭辞反転なら 1 手、重ならない交換を同時に行えるなら 1 ラウンド。

{% include sequence_operation_chooser.html %}

<details markdown="1"><summary>似た操作の選び分け・具体例</summary>

## 2 位置の値を交換する

| 問題文で許される操作 | 選ぶライブラリと返るもの |
|---|---|
| 隣り合う 2 位置を交換 | [隣接交換距離][adj]：**最小回数**と出現の対応。重複可。特定の**値の組**は交換禁止なら[禁止組つき][forbid]。 |
| 添字差がちょうど k の 2 位置を交換 | [固定間隔の交換][stride]：**最小回数**と圧縮手順。特定の辺を禁止してもよい。 |
| 片方の位置は常に同じ h | [中心を通る交換][star]：**最小回数**と手順。値が重複していても最短。 |
| 任意の 2 位置、または指定した無向辺の両端 | [任意交換・辺交換][swap]：可否、手順、下界。`minimum()` が真なら最短。任意交換では全値が異なる場合や、不一致位置の値が 3 種類以下の場合は常に最短。 |
| 添字ではなく、**現在の値の差**が L 以下なら交換 | [値差制約つき交換][gap]：可否、辞書順最小・最大、実行可能な手順。交換回数の最小化ではない。 |
| 1 ラウンドで、重ならない組を自由に選び同時交換 | [並列交換][parallel]：**最小ラウンド数**（可能なら 0・1・2）と各ラウンドの組。個々の交換回数とは別の目的。 |
| 第 1 段・第 2 段の交換候補があらかじめ決まっている | [指定 2 段の交換][tworound]：各段の候補は添字を共有しない。段の順を守って **2 段合計の交換回数**を最小化。重複可。 |

**出力数に上限がある問題では注意。** 辺交換の手順は最短とは限らない。たとえば [AtCoder ABC233 F](https://atcoder.jp/contests/abc233/tasks/abc233_f) には 50 万回の出力上限があり、到達可能でも通常版の手順は上限を超えることがある。上限の保証と元の辺番号が必要なら、[葉から確定する辺交換](https://28q.github.io/eezCPLibrary/daily/algorithm/LeafRoutedEdgeSwaps.hpp.html)を使う。成分サイズ s ごとに s(s−1)/2 回以下で、N=1000 なら全体で最大 499,500 回。

## 区間・要素を動かす

| 問題文で許される操作 | 選ぶライブラリと返るもの |
|---|---|
| 1 回だけ区間を反転／指定区間を巡回シフト | [1 区間の反転・シフト][one]：反転なら最短の**区間長**または長さ指定の解、シフトなら指定区間で一致する全シフト量。 |
| 1 回だけ区間を安定ソート | [安定ソート区間][sort]：成立する**全区間**を圧縮。等しいキーを持つ別レコードの前後関係も照合。 |
| 1 回だけ連続ブロックを挿入・削除／1 要素を抜き挿し | [1 回の編集位置][splice]：成立する**全開始位置**または**全出発・到着位置対**を範囲で返す。到着位置は挿し直した後の添字。 |
| 1 要素を何度でも抜き、先頭・末尾へ／任意位置へ挿す | 行き先が[先頭・末尾だけ][ends]なら最短手順に加え、方向別の回数上限も判定。[任意位置][relocate]ならその条件での最短手順。どちらも重複可。 |
| 接頭辞を何度でも逆順にする | [通常の接頭辞反転][pancake]は逆順化だけ。[二進列の接頭辞反転][binary]は**逆順化とビット反転を同時に**行う。いずれも上界つきの手順で、一般に最短ではない。 |
| 連続する 3 要素を右へ 1 個ずつ回す | [隣接 3 要素の回転][triple]：右回転だけでの可否と圧縮手順。重複可。返す手数は実行回数で、最短とは限らない。 |
| 毎回 k 個の箱へ分け、箱内の順序を保ってつなぐ | [安定 k 分割][stable]：**最小ラウンド数**と各回の箱番号。各要素は相異なるラベルで識別する。同じ値の出現の割当は最適化しない。 |
| 空きマスへ駒を隣接移動。L は左、R は右のみ | [一方向スライド][slide]：**最小手数**と圧縮手順。駒同士を交換・飛び越しはできない。 |
| 入力順に 1 本のスタックへ積み、取り出した順を Q にする | [鉄道スタック][rail]：手順と必要容量。値が重複して厳密判定の上限を超えると `unknown` があり、これは「不可能」ではない。 |

## 値を書き換える・盤面を変える

| 問題文で許される操作 | 選ぶライブラリと返るもの |
|---|---|
| 区間全体を一律に +1 / −1、または同じ固定マスクで XOR | [区間単位加減算][add]：最小回数・圧縮手順、加算専用も可。[固定マスク XOR][xor]：最短手順。任意区間・prefix・suffix・固定長を区別する。 |
| 隣のマスへ数量を 1 単位ずつ移す | [隣接輸送][transfer]：直線・円環での**最小輸送回数**と辺ごとの輸送量。途中の在庫を非負に保つモードもある。 |
| 全列で、記号 x のすべての出現を同じ y に置換 | [記号の一斉置換][symbol]：使える記号集合を明示し、**最短置換列**。控えの記号の有無で可否が変わる。 |
| 区間全体をその時点の最大値または最小値で上書き | [区間の極値上書き][extreme]：常に最大値、または常に最小値という条件での**最短手順**。両方を混ぜない。 |
| 二値盤面で長方形の四隅だけ反転 | [四隅反転][corner]：隣接する 2×2 に限定すれば**最短**。任意の 2 行・2 列を選べる場合は可否と手順を返すが、最短保証はない。 |


**値と個体の違い**：問題が「同じ数なら同じ」とするなら、そのまま値を渡す。個体を区別する問題なら、元の位置などの識別子を添える。識別子を付けると、値だけを一致させる問題とは最小回数が変わることがある。

[adj]: https://28q.github.io/eezCPLibrary/daily/string/AdjacentSwapStringDistance.hpp.html
[forbid]: https://28q.github.io/eezCPLibrary/daily/string/ConstrainedAdjacentSwaps.hpp.html
[stride]: https://28q.github.io/eezCPLibrary/daily/algorithm/FixedStrideSwapPlan.hpp.html
[star]: https://28q.github.io/eezCPLibrary/daily/algorithm/StarSwapPlan.hpp.html
[swap]: https://28q.github.io/eezCPLibrary/daily/algorithm/SwapRearrangement.hpp.html
[gap]: https://28q.github.io/eezCPLibrary/daily/algorithm/ValueGapSwapIndex.hpp.html
[parallel]: https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelSwapRounds.hpp.html
[tworound]: https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRoundSwapPlan.hpp.html
[one]: https://28q.github.io/eezCPLibrary/daily/algorithm/OneIntervalRearrangement.hpp.html
[sort]: https://28q.github.io/eezCPLibrary/daily/algorithm/SingleStableSortIntervals.hpp.html
[splice]: https://28q.github.io/eezCPLibrary/daily/algorithm/SingleSequenceSplice.hpp.html
[ends]: https://28q.github.io/eezCPLibrary/daily/algorithm/MoveToEndTransform.hpp.html
[relocate]: https://28q.github.io/eezCPLibrary/daily/algorithm/SingleElementRelocation.hpp.html
[pancake]: https://28q.github.io/eezCPLibrary/daily/algorithm/PancakePrefixRearrangement.hpp.html
[binary]: https://28q.github.io/eezCPLibrary/daily/string/BinaryPrefixReverseComplement.hpp.html
[slide]: https://28q.github.io/eezCPLibrary/daily/string/DirectionalTokenSlide.hpp.html
[add]: https://28q.github.io/eezCPLibrary/daily/algorithm/UnitRangeAdditionTransform.hpp.html
[xor]: https://28q.github.io/eezCPLibrary/daily/algorithm/FixedMaskIntervalXor.hpp.html
[transfer]: https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborUnitTransfer.hpp.html
[rail]: https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRailwayStack.hpp.html
[triple]: https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentTripleRotation.hpp.html
[stable]: https://28q.github.io/eezCPLibrary/daily/algorithm/StablePartitionRounds.hpp.html
[symbol]: https://28q.github.io/eezCPLibrary/daily/string/GlobalSymbolReplacementPlan.hpp.html
[extreme]: https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalExtremumOverwrite.hpp.html
[corner]: https://28q.github.io/eezCPLibrary/daily/algorithm/RectangleCornerFlips.hpp.html

</details>

</article>
