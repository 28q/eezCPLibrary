---
title: 長さ制限つき共通ブロック部分列（位置重み・復元）
documentation_of: ../../fast/string/WeightedCommonBlocks.hpp
---

## 問題

2列 $A,B$ が与えられる。両方の列で同じ順に現れる、長さ $K$ 以上 $U$ 以下の**一致する連続区間**をいくつか選び、得点を最大化する。区間同士はどちらの列でも重ならない。隣り合う区間を別のブロックとして選んでもよい。

$A[i,i+\ell)=B[j,j+\ell)$ を選ぶと、次の得点を得る。

$$
c+\sum_{t=0}^{\ell-1}(w_A[i+t]+w_B[j+t]).
$$

位置重みとブロック当たりの加点 $c$ は負でもよく、空解の得点は $0$。例えば `xabcyde` と `abcZZde` からは、長さ2〜3の共通ブロック `abc`・`de` をこの順で選べる。

## API

`S = eez::fast::WeightedCommonBlocks` とする。

| 呼び出し・結果 | 意味 |
| --- | --- |
| `S::longest(a,b,k,u)` | 選んだブロックの**長さの合計**を最大化。 |
| `S::solve(a,b,wa,wb,k,u,bonus=0)` | 指定した位置重みとブロック当たり加点で最大得点を計算。 |
| `result.score` | 最大得点（符号付き128ビット）。 |
| `result.blocks` | 選んだ順に `Block{row,col,length}` を返す。開始位置は0始まり。 |
| `result.method` | 実行した方式 `sparse`、`dense`、または自明なケースを即答した `trivial`。 |

入力列は文字列（`std::string_view`、バイト単位）または `std::span<const std::int64_t>`。位置重み列も同じ整数型で、長さを各入力列とそろえる。$1\le K\le U$ が必要。$K>\min(N,M)$ の場合は空解。異なる最適解のどれを返すかは方式により変わる。

最後に `S::Options` を渡すと、復元の有無（`restore`）と `S::Method::automatic / sparse / dense` を選べる。`solve` ではその前の `bonus` も明示する。`restore=false` は得点だけを返す。

## 疎な場合と密な場合

長さを $N,M$、両列で等しい長さ $K$ の区間の**開始位置対の個数**を $H$、短い列の長さを $m=\min(N,M)$ とする。$K=1$ なら $H$ は等しい1文字の位置対の個数。長いブロックだけを許すほど $H$ は減りやすい。

- **疎な場合**：長さ $K$ の区間を完全に一致するもの同士でグループ化する。ハッシュは使わず、短い区間の順位を組み合わせる。開始位置対を行順に走査し、そのブロックより前に置ける解を Fenwick 木で得る。同じ対角線上で一致が途切れず長さ条件を満たす開始位置の中から、単調キューで最良のものを選ぶ。
- **密な場合**：格子を行順に走査し、左・上からの遷移と「ここで一致ブロックを終える」遷移を比較する。ブロック長を全列挙せず、対角線ごとの単調キューで同時に扱う。

| 方式 | 時間 | 追加領域 |
| --- | --- | --- |
| 疎 | $O((N+M)\log(N+M)+H\log m)$ | $O(N+M+H)$ |
| 密 | $O(NM)$ | 得点だけなら $O(N+M+m\min(U,m))$、復元ありなら $O(NM)$ |

空の列があれば定数時間で空解を返す。$m=1$ での疎方式の一致対処理は $O(H)$ で、前処理の上界に含まれる。自動選択では、小さい入力を除き $H$ を数えてから方式を決める。密方式に切り替える場合も、この前処理に $O((N+M)\log(N+M))$ 時間を要する。疎方式が密方式に常勝するわけではない。

**上限**：既定では疎方式は300万の一致対、密方式は3,200万格子セルまで。許された方式の上限を超える場合は、答えを切り詰めず `std::length_error` を投げる。必要に応じて `max_sparse_matches`・`max_dense_cells` を変更可能。これは演算対象の個数の上限であり、バイト単位のメモリ上限ではない。$N+M$ と疎方式の $H$ は `INT_MAX` 未満。負・逆順の長さ条件や重み列の長さ不一致は `std::invalid_argument`。

## 使用例

~~~cpp
#include "fast/string/WeightedCommonBlocks.hpp"
#include <cassert>
int main() {
    using S = eez::fast::WeightedCommonBlocks;
    auto r=S::longest("xabcyde","abcZZde",2,3);
    assert(r.score==5 && r.blocks.size()==2);
    // 隣接するブロックを許す。3文字を1文字ずつ選ぶと加点を3回得る。
    std::vector<std::int64_t> zero(3);
    auto count=S::solve("aaa","aaa",zero,zero,1,3,1);
    assert(count.score==3 && count.blocks.size()==3);
}
~~~

## 実測

独立の密な $O(NM)$ DP（64ビット、復元なし）と同じ得点を確認。GCC 14 `-O3 -mno-avx -mno-avx2`、固定シード、交互5回の中央値。`benchmarks/weighted_common_blocks.cpp` で再現できる。

| 両列の長さ・記号数・最短長 | 密DP | 自動選択 |
| --- | ---: | ---: |
| 9,000・4記号・$K=5$ | 384 ms | 8.12 ms（疎） |
| 9,000・16記号・$K=3$ | 305 ms | 5.93 ms（疎） |
| 5,000・4記号・$K=3$ | 133 ms | 35.5 ms（疎） |
| 1,500・4記号・$K=1$ | 25.0 ms | 32.5 ms（密） |
| 4,000・全て同じ記号・$K=4$ | 247 ms | 225 ms（密） |
