---
title: 位置区間ごとの部分配列 fold の件数（値指定・値域指定）
documentation_of: ../../fast/data-structure/OfflineSubarrayFoldCounts.hpp
---

## 問題

整数列 $A$ と結合的な二項演算 $\circ$ が与えられる。クエリの位置区間 $[L,R)$ に含まれる空でない部分配列について、左から順に畳み込んだ値が指定値に一致する、または指定した値域に入る件数を求める。全クエリに共通する部分配列の長さの範囲も指定できる。

例えば $A=(6,10,15)$ を GCD で畳み込むと、位置区間全体で値が2以下になる部分配列は $(6,10)$ と $(6,10,15)$ の2件。クエリごとに位置区間・値の条件を変えられる。入力列を変更する機能はない。

## API

`S = eez::fast::OfflineSubarrayFoldCounts<T>` とする。`T` は64ビット以下の整数型。入力は `std::span<const T>`、結果はクエリ順の `vector<int64_t>`。

| 呼び出し・設定 | 意味 |
| --- | --- |
| `S::exact(a, queries, op)` | `ExactQuery{l,r,value}`。位置 $[l,r)$ 内で、畳み込み値が `value` と等しい個数。 |
| `S::bands(a, queries, op)` | `BandQuery{l,r,low,high}`。位置 $[l,r)$ 内で、畳み込み値が閉区間 $[low,high]$ に入る個数。 |
| `Options{min_length,max_length,max_run_visits,max_events}` | 共通の長さ範囲（両端を含む）と2つの作業量上限。最後の引数で渡す。既定の長さは1以上。 |

`op(x,y)` は左から適用される。交換法則や単位元は不要。空の位置区間・逆順の値域は0件。不正な位置 $$l<0,r<l,r>N$$ は `std::out_of_range`、不正な長さ範囲は `std::invalid_argument`。

既定では調べた接尾辞グループの合計が1,200万、保存するイベントが400万を超えると `std::length_error`。両方とも個数であり、バイト数ではない。イベントの添字には別途 `INT_MAX` 未満の制限がある。列長とクエリ数も `INT_MAX` 未満。C++20 と128ビット整数に対応した GCC/Clang 向け。

固定の1値を問い合わせながら点更新する GCD は [DynamicGcdSubarrays](https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicGcdSubarrays.hpp.html) の用途。位置区間を指定せず、列全体で長さ・値域を変えて調べるなら [OfflineSubarrayAggregateBands](https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineSubarrayAggregateBands.hpp.html) を使う。

## 計算量と仕組み

$F$ を調べる位置範囲全体で生成した接尾辞グループ数、$Q$ をクエリ数とする。演算を1回 $O(1)$ として、位置区間の直接走査に回さない主要経路は次のとおり。

| 条件 | 時間 | 追加領域 |
| --- | --- | --- |
| 指定値との一致 | $O((F+Q)\log(F+Q+2))$ | $O(N+F+Q)$ |
| 値域 | $O((F+Q)\log^2(F+Q+2))$ | $O(N+F+Q)$ |

短い位置区間や、全体の走査長が小さい場合は、それぞれの範囲で接尾辞グループを作る直接法に回す。この経路の時間は、その方法で生成したグループ数とクエリ数に線形。GCD やビット AND/OR では同じ値の接尾辞がまとまりやすいが、一般の演算では $F$ が二次になる場合がある。

右端 $e$ と畳み込み値が同じ接尾辞の開始位置を整数区間 $[u,v)$ にまとめる。$e\le R$ かつ値域に入るとき、このグループが開始位置 $L$ 以上に寄与する個数は

$$
\max(v-L,0)-\max(u-L,0).
$$

完全一致の場合は値ごとに右端を掃引し、開始位置の境界を Fenwick 木で集計する。値域では「上端以下」の集計から「下端未満」を引く。値順の分割統治と右端の掃引を組み合わせて両方を求める。

## 使用例

~~~cpp
#include "fast/data-structure/OfflineSubarrayFoldCounts.hpp"
#include <cassert>
#include <numeric>
int main() {
    using S=eez::fast::OfflineSubarrayFoldCounts<std::uint64_t>;
    std::vector<std::uint64_t> a{6,10,15};
    auto gcd=[](auto x,auto y){return std::gcd(x,y);};
    std::vector<S::BandQuery> q{ {0,3,0,2}, {1,3,0,2} };
    assert(S::bands(a,q,gcd)==std::vector<std::int64_t>({2,0}));
    std::vector<S::ExactQuery> one{ {0,3,2} };
    assert(S::exact(a,one,gcd)==std::vector<std::int64_t>({1}));
}
~~~

[GCD query（ICPC Vietnam National 2022）](https://vnoi-admin.github.io/statements/icpc/2022/national/g.pdf) の $1$ 始まりの入力 $(l,r,d)$ は `BandQuery{l-1,r,0,d}` に対応する。テストには同問題のサンプルを含める。

## 実測

`benchmarks/offline_subarray_fold_counts.cpp` で全件を照合した。GCC 14 `-O3 -mno-avx -mno-avx2`、処理の前準備込み、固定シード、交互5回の中央値。完全一致の比較側は、値ごとに既存の固定値 GCD データ構造を作る方法と各クエリを直接走査する方法のうち速い方。値域は直接走査と比較した。

| 入力 | 比較実装 | 本実装 |
| --- | ---: | ---: |
| 16,000要素・広い完全一致クエリ3,200件 | 102 ms | 5.09 ms |
| 16,000要素・位置幅12以下の完全一致クエリ3,200件 | 1.33 ms | 1.62 ms |
| 14,000要素・広い値域クエリ2,400件 | 1,600 ms | 26.0 ms |
| 14,000要素・位置幅420以下の値域クエリ2,400件 | 58.5 ms | 13.6 ms |

短いクエリでは直接走査との差は小さく、本実装が遅くなる場合もある。`--stress` で正の乱数列・上限付き GCD の合成入力（$N=Q=200,000$）を確認したところ、約1.25秒・最大RSS約72 MiB。公式ジャッジへの提出や、全入力についての通過時間の確認ではない。
