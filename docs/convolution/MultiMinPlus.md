---
title: 多数の短い列の min-plus 畳み込み（全係数・多肢選択ナップサック）
documentation_of: ../../fast/convolution/MultiMinPlus.hpp
---

<!-- eez:problem-statement -->

## 問題

各グループから 1 つずつ選び、合計がちょうど $k$ になる最小費用を、すべての $k$ について求めます。
例えば商品 $i$ を $j$ 個買う料金を `f[i][j]` とすると、まとめ買いの割引が不規則でも使えます。
$F[k]=\min_{\sum_i x_i=k}\sum_i f_i[x_i]$ を返します。列ごとに長さが違っても構いません。

```cpp
#include "fast/convolution/MultiMinPlus.hpp"
#include <cassert>
using namespace eez::fast;

int main() {
    const auto X = multi_min_plus_inf;
    std::vector<std::vector<long long>> f{ {0, 5, 6}, {0, X, 3}, {0, -1}};
    auto cost = multi_min_plus(f);
    assert((cost == std::vector<long long>{0, -1, 3, 2, 7, 8}));
    auto other = multi_min_plus(f, MultiMinPlusMode::Randomized, 42);
    assert(other == cost);
}
```

## API

名前空間は `eez::fast`。C++17 以降、GCC / Clang の 128 bit 整数を使用します。

- `multi_min_plus(f, mode = MultiMinPlusMode::Auto, seed = ...)` は
  `vector<vector<long long>>` を読み、`vector<long long>` を返します。入力は変更しません。
- `multi_min_plus_inf` は選択禁止・到達不能を表す `LLONG_MAX` です。負のコストも使えます。
- 0 列なら `{0}`、長さ 0 の列を含めば空列です。それ以外の出力長は $1+\sum_i (|f_i|-1)$。
  有限な選択肢のない列を含むと全項が到達不能です。
- 各列の有限値の絶対値最大の総和を `LLONG_MAX` 未満にしてください。
  この保守的な上限を超える場合は `std::overflow_error`、列数・出力長が
  `INT_MAX-1` を超える場合は `std::length_error` です。

## 使い分け

$N$ は列数、$B$ は最大の列長から 1 を引いた値です。以下では $B\ge 1$ とし、対数因子を省略しています。
全モードで作業領域は $O(NB)$ です。

| MultiMinPlusMode | 計算時間の目安 | 使いどころ |
| --- | --- | --- |
| `Auto` | $\widetilde O(NB^3)$ | 既定の厳密解。小規模なら直接計算し、凸な部分をまとめて処理 |
| `Naive` | $O(N^2B^2)$ | 愚直な逐次 DP。検算用 |
| `Deterministic` | $\widetilde O(NB^3)$ | 凸列の事前分類を省いた決定的な分割統治 |
| `Randomized` | $\widetilde O(NB^2\sqrt{\min(N,B)})$ | 乱択で探索幅を狭める。誤答の可能性あり |

列数や列長が小さい場合、乱択の同点処理の方が高くつくことがあります。
乱択は入力と独立な seed を想定します。既定の seed は再現用の固定値です。
候補を見落とすと真値より大きい値（到達不能を含む）を返すことがあります。
厳密解が必要なら `Auto` を選んでください。

## 高速化

- 先頭・末尾の到達不能な添字を除き、有限な添字の差の最大公約数で圧縮します。出力時に元の添字に戻します。
- `Auto` と `Randomized` は有限な添字が等差数列で費用の差分が非減少となる列を抽出します。
  2 択も対象です。同じ公差ごとに差分をソートし、残りの積に対して剰余類別の単調最小値探索で合成します。
  全列がこの形なら $\widetilde O(NB^2)$ です。高い有限値を勝手に禁止扱いすることはありません。
- 一般列は二分してマージします。直前の到達可能な係数の分割位置を引き継ぎ、到達不能な係数では更新しません。
  Zhou の補題 4.3 に基づき、各節点の最大入力幅 $w$ に対し決定的な探索半径を $w^2$ とします。
- 疎な列では有限な添字だけを列挙します。密な列では右列を反転し、連続アクセスで走査します。
  32 要素ごとに左右の区間最小値の和を下界として、改善できないブロックを飛ばします。
- 乱択では一般列をシャッフルし、64 bit の乱数を副キーとして 128 bit で加算します。
  本来の費用を優先し、同点だけを副キーで比較します。非復元抽出の集中を用い、各節点で変更される列数の上限と
  全体の出力長に応じて半径を調整します。乱数の衝突もあり得るため成功を保証しません。

## 参考

- Huanyi Zhou, [On the Structure of (min,+) Convolution](https://arxiv.org/abs/2608.13310), Lemma 4.3, Algorithm 2, Theorems 4.9 and 4.14.
- [maspy 氏の K 個を選ぶ最適化における乱択アルゴリズム](https://maspypy.com/k-個を選ぶ最適化における乱択アルゴリズム)
- 2 列の一方が凸であれば [ConvexKernelMin](https://28q.github.io/eezCPLibrary/daily/convolution/ConvexKernelMin.hpp.html) も使えます。
