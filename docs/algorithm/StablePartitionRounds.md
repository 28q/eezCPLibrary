---
title: 安定 k 分割による順列変換の最小操作回数
documentation_of: ../../daily/algorithm/StablePartitionRounds.hpp
---

## 問題

相異なる $N$ 個の要素からなる列 $P$ と、その並べ替え $Q$ が与えられる。各操作で全要素を $k$ 群（番号 $0,\ldots,k-1$）に分け、**各群の内部の現在順序を保ったまま**、群番号の昇順に連結する。$P$ を $Q$ にする最小操作回数と各回の群割当を求める。$k=2$ なら安定二分割（逆リフルシャッフル）である。以後、各群を箱、各同時操作をラウンドとも呼ぶ。

例えば $P=[0,1,2,3,4]$, $Q=[3,0,4,1,2]$ には安定二分割が 2 回必要。現在位置順に次のラベルを使えば達成できる。

| 実行直前の列 | 各位置の箱番号 | 分割後の列 |
|---|---|---|
| $[0,1,2,3,4]$ | $[1,0,0,0,1]$ | $[1,2,3,0,4]$ |
| $[1,2,3,0,4]$ | $[1,1,0,0,0]$ | $[3,0,4,1,2]$ |

## 使用例

~~~cpp
#include "daily/algorithm/StablePartitionRounds.hpp"
#include <cassert>
#include <cstddef>
#include <vector>

int main() {
    using T = eez::daily::StablePartitionRounds;
    using V = std::vector<std::size_t>;
    V q{3,0,4,1,2}; // Q に並ぶ元の添字。P は [0,1,2,3,4]。
    auto t = T::from_permutation(q).value();
    assert(t.min_rounds(2) == 2 && t.min_buckets(1) == 3);
    auto w = t.plan(2).value();
    assert((w.labels(0) == V{1,0,0,0,1}));
    assert((w.order_after(1) == V{1,2,3,0,4}));
    assert((w.labels(1) == V{1,1,0,0,0})); // 第 2 回の「現在位置」順
    assert(w.order_after(w.rounds()) == q);
}
~~~

## API

名前空間は `eez::daily`。添字・ラウンドは 0 始まり。

- `StablePartitionRounds::from_permutation(q)`：$Q$ に現れる元の添字列から構築する。`q` は `vector<size_t>`、値が $[0,N)$ の順列でない場合は `nullopt`。
- `StablePartitionRounds::from_sequences(p,q[,cmp])`：任意の相異なるラベル（整数・文字など）を元の添字に引き直す。長さ・ラベル集合が違う場合や、同値なラベルが重複する場合は `nullopt`。同じ値の出現を自由に交換して最適化する問題には対応しない。
- `t.rising_runs()`：$Q$ に並ぶ元添字列を極大な連続増加区間に分けた本数 $R$。空列は 0。`run_of_source()` は各元添字に対応する区間番号を返す。
- `t.min_rounds(k=2)` / `t.plan(k=2)`：最小回数 / その圧縮手順。$k\le 1$ では、はじめから一致している場合だけ 0 回で可、それ以外は `nullopt`。
- `t.min_buckets(d)`：高々 $d$ 回で十分な最小の**正の**箱数。0 回で一致していなければ `nullopt`、既に一致していれば 1。
- `w.rounds()` / `w.bucket(original_id, round)`：手順の長さ / 指定された元の要素がその回に入る箱。ラベルは移動しても元 ID で引ける。
- `w.order_after(s)`：最初の $s$ 回を終えた列を元 ID で返す。直前の回から再生する必要はない。$0\le s\le$`w.rounds()`。
- `w.labels(round)`：指定したラウンドの**開始時の位置順**に箱番号を返す。手順の範囲外の元 ID・ラウンドには例外 `std::out_of_range`。

## 最適性

各要素が $d$ 回に受け取った箱番号の履歴を考える。安定分割を繰り返した結果は、履歴を**最後の箱番号から**辞書順に並べた順であり、同じ履歴の内部では元の順序のまま。従って、最終列は高々 $k^d$ 本の元添字の連続増加区間の連結となり、$R\le k^d$ が必要である。

逆に、$Q$ の各極大連続増加区間に先頭から $0,1,\ldots,R-1$ と番号を付ける。区間番号を $k$ 進表記し、各桁を**下位から順に**箱番号として使えば、安定な基数ソートによって区間番号順に並ぶ。区間内は元の順序がちょうど $Q$ の順序なので十分。$R\ge 2, k\ge 2$ の最小回数は $\lceil\log_k R\rceil$。実装は浮動小数点を使わず整数除算で求める。

## 計算量

$L$ を最小ラウンド数とする。既に一致する場合や空列では回数・箱数の判定は定数時間。対数は 1 以上とする。

| 操作 | 時間 | 内容 |
|---|---|---|
| `from_permutation` / `from_sequences` | $O(N)$ / $O(N\log N)$ | ラベル比較は定数時間とする |
| `min_rounds` / `min_buckets` | $O(L)$ / $O(\log^2 N)$ | 箱数は二分探索 |
| `plan` | $O(N+L)$ | 全 $NL$ 個のラベル表を持たず、元要素ごとの区間番号と桁の重みだけ保持 |
| `rounds`, `bucket` | $O(1)$ | 個別の問い合わせ |
| `order_after`, `labels` | $O(N)$ | 直前までの下位桁をキーに 1 回の計数ソート |

構築・各問い合わせの領域は $O(N)$ 以下。箱数 $k$ が $N$ より大きくても $k$ 個の配列は作らない。

## 検証

$N\le 6$, $0\le k\le 4$ で、各ラウンドの箱割当を全列挙する独立 BFS と全順列を比較。返したラベルを現在位置に適用して各途中順序と最終列も検証する。20 万要素の逆順、最大の size_t を箱数にした場合、不正な順列、空列も含む。
