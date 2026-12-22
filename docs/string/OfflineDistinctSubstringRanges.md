---
title: 各位置区間に現れる異なる部分文字列の個数と長さの和
documentation_of: ../../fast/string/OfflineDistinctSubstringRanges.hpp
---

## 問題

長さ $N$ の列 $A$ と位置区間 $[l,r)$ のクエリが与えられる。各クエリで、区間内に現れる異なる空でない連続部分列を数える。同じ値の並びが複数の位置に現れても1種類と数え、その長さも1回だけ和に加える。全クエリに共通する長さの範囲を指定できる。

例えば $A=\texttt{aaba}$、区間 $[1,4)$ では、対象は `a, b, ab, ba, aba` の5種類。長さの総和は9、長さ2に限ると2種類で総和4。

## API

`S = eez::fast::OfflineDistinctSubstringRanges` とする。

| 呼び出し・型 | 意味 |
| --- | --- |
| `S::solve(a, queries)` | 各クエリの答えを入力順に返す。`a` は `std::string_view`（バイト単位）または64ビット以下の整数型の `std::span`。 |
| `Query{l,r}` | 0始まりの位置の半開区間。 |
| `Result::count` | 異なる連続部分列の個数（`int64_t`）。 |
| `Result::total_length` | その長さの総和（符号付き128ビット）。 |
| `Options{min_length,max_length,sum_lengths,max_states}` | 共通の長さ範囲（両端を含む）、長さの和の有無、接尾辞オートマトンの確保状態数の上限。追加の最後の引数で渡す。 |

既定では長さ1以上、長さの和も求める。`sum_lengths=false` なら `total_length=0`。位置の範囲違反や逆順は `std::out_of_range`、不正な長さ範囲は `std::invalid_argument`。空区間や最短長より短い区間の答えは0。

列長は `INT_MAX/2` 未満、クエリ数は `INT_MAX` 未満。接尾辞オートマトン1つにつき、処理長 $n$ に対する最大状態数の見積もり $2n+1$ が既定400万を超えるなら `std::length_error`。C++20 と128ビット整数に対応する GCC/Clang 向け。

列全体だけの順位・選択には [DistinctSubstringIndex](https://28q.github.io/eezCPLibrary/daily/string/DistinctSubstringIndex.hpp.html)、記号単位の異なる値の個数には [OfflineDistinctCount](https://28q.github.io/eezCPLibrary/daily/data-structure/OfflineDistinctCount.hpp.html) を使える。

## 方式と計算量

有効なクエリがなければ、全クエリの検査だけで終了する。以下の索引を使う2方式は $N\ge2$ のときの計算量。長さ1の列では端点共有の方式が選ばれ、クエリの整列費用は残る。

- **広い区間が多数**：接尾辞オートマトンで、同じ位置に終わる連続部分列のグループを作る。各種類を「いままでで最後に現れた開始位置」に1回だけ計上すると、右端 $r$ まで処理した時点で、開始位置 $l$ 以降の集計がクエリの答えになる。最新位置の変更は suffix link 木の経路更新なので、重軽分解と Fenwick 木で更新する。時間 $O(N\log^2 N+Q\log N)$、領域 $O(N+Q)$。
- **短い区間・端点を共有するクエリが多い**：同じ左端（または右端）のクエリをまとめ、接尾辞オートマトンを必要な長さまで1回だけ延長する。まとめて処理する長さの総和を $M$ として、時間 $O(M\log(\sigma+1)+Q\log(Q+1))$、領域 $O(N+Q)$。左右のうち $M$ が少ない方を選ぶ。$\sigma$ は記号の種類数。
- **長さを1種類だけ指定し、広い区間が多数**：同じ長さの部分文字列を接尾辞配列の LCP でグループ化し、各位置区間で異なるグループの個数を求める。時間 $O((N+Q)\log N)$。長さ1では接尾辞配列が不要。長さ2以上ではさらに `SuffixIndex` の LCP 補助表が必要（64要素ごとのブロックについての疎テーブル）。

整数列の記号圧縮には別途最大 $O(N\log N)$ 時間。記号が26種類以下のときは、オートマトンの遷移で固定配列を使う。

## 使用例

~~~cpp
#include "fast/string/OfflineDistinctSubstringRanges.hpp"
#include <cassert>
int main() {
    using S=eez::fast::OfflineDistinctSubstringRanges;
    std::vector<S::Query> q{ {1,4}, {2,2} };
    auto ans=S::solve("aaba",q);
    assert(ans[0].count==5 && ans[0].total_length==9);
    assert(ans[1].count==0);
    auto only_two=S::solve("aaba",q,{2,2});
    assert(only_two[0].count==2 && only_two[0].total_length==4);
}
~~~

[How Many Substrings?（HackerRank）](https://www.hackerrank.com/challenges/how-many-substrings/problem) の両端を含む入力は、右端に1を足して渡す。同問題のサンプルをローカルで照合した。

## 実測

`benchmarks/offline_distinct_substring_ranges.cpp` で、左右いずれかの端点を共有するクエリをまとめ、必要な長さだけ接尾辞オートマトンを延長する独立実装と比較した。個数と長さの和の両方を照合。GCC 14 `-O3 -mno-avx -mno-avx2`、固定シード、前処理込み、交互5回の中央値。

| 入力 | 端点ごとの比較実装 | 本実装 |
| --- | ---: | ---: |
| 24,000要素・26種類・広いクエリ2,800件 | 704 ms | 15.2 ms |
| 24,000要素・4種類・長さ3〜1,200・広いクエリ2,800件 | 1,154 ms | 24.2 ms |
| 24,000要素・長さ7のみ・広いクエリ2,800件 | 989 ms | 7.85 ms |
| 24,000要素・クエリ幅12以下 | 0.635 ms | 0.671 ms |
| 60,000要素・左端が共通のクエリ35,000件 | 8.85 ms | 13.0 ms |

端点を共有しやすい入力では専用のまとめ処理が有利。本実装も自動でその方式を選ぶが、準備の違いで比較実装より遅い場合がある。`--stress` の合成入力では、$N=Q=200,000$ の英小文字乱数が約425 ms、周期3が約168 ms、最大RSSは約42 MiB。公式ジャッジに提出した結果ではない。
