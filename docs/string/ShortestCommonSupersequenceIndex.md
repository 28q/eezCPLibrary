---
title: 最短共通超列の数え上げと辞書順選択
documentation_of: ../../daily/string/ShortestCommonSupersequenceIndex.hpp
---

## 問題

2つの列 $A,B$ とその接尾辞の開始位置 $i,j$ に対して、$A[i:],B[j:]$ をともに部分列として含む最短の列の長さ・種類数を求める。
さらに、最短の列のうち辞書順で指定順位のものを復元する。部分列の位置は連続でなくてよい。

## API

- `eez::daily::ShortestCommonSupersequenceIndex(a, b, cmp=std::less<>{})`：2つの `std::vector<T>` を値渡しで受け取り、保持する。比較器は狭義弱順序。同値な値は同一の文字として数え、両方を同時に消費するときは $A$ の実際の値を出す。
- `length(i=0, j=0)`、`count(i=0, j=0)`：最短長と値列の種類数。両接尾辞が空なら、長さ0の空列が1種類。片方だけが空なら残った接尾辞が唯一の解。個数が `UINT64_MAX` を超えるときのみ `count.saturated` が真になり、`count.value` は `UINT64_MAX`。
- `kth(k, i=0, j=0)`：0始まりの順位 `k` に対応する `vector<T>`。範囲外なら `nullopt`。総数が飽和していれば `UINT64_MAX` 自体も有効な順位。総数がちょうど `UINT64_MAX` の場合は飽和しないので、その順位は無効。
- `i,j` はそれぞれ元の長さまで指定でき、それを超えると `out_of_range`。

~~~cpp
#include "daily/string/ShortestCommonSupersequenceIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    const eez::daily::ShortestCommonSupersequenceIndex index(
        std::vector<char>{'a', 'b'}, std::vector<char>{'b', 'a'});
    assert(index.length() == 3 && index.count().value == 2);
    assert((index.kth(1) == std::vector<char>{'b', 'a', 'b'}));
}
~~~

## 計算量

出力の1文字目は、両列の未使用先頭のいずれか。先頭が同じなら同時に1文字消費できる。
異なる場合は先頭文字ごとに候補が分かれるため、最短長が同じ分岐の種類数を足しても二重計上しない。

列長 $N,M$ に対し、空接尾辞を含む全 $(N+1)(M+1)$ 状態を前処理・保存する。両方が非空なら時間・領域 $O(NM)$、片方だけが空なら長い側に対して線形、両方空なら定数。ベクトルの最大要素数を超える場合は `std::length_error`。
長さ・個数は $O(1)$、復元は出力長 $L$ に対して $O(L)$。その件数が $0$ の場合は定数時間。

## 検証問題

- [LeetCode 1092: Shortest Common Supersequence](https://leetcode.com/problems/shortest-common-supersequence/)（全列から最短列の一例を復元）
