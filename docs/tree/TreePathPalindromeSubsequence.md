---
title: 木パス上の最長回文部分列 (TreePathPalindromeSubsequence)
documentation_of: ../../daily/tree/TreePathPalindromeSubsequence.hpp
---

頂点に文字が書かれた木と頂点対が与えられる。二頂点のパスを順に読んでできる列の、最長回文部分列の長さと一例を求める。

## 問題例

パス上の文字を飛ばして選び、前から読んでも後ろから読んでも同じになる最長の列を作る。全パスでの最長値は [Codeforces 1771D](https://codeforces.com/problemset/problem/1771/D) の形式。

## API

- `TreePathPalindromeSubsequence(labels,edges)`: 頂点順のラベルを渡す。ラベルは等値比較できればよい。連結な無向木を受け取る。構築後はラベルを参照しません。空の木は作れますが、有効な頂点照会はありません。
- `length(u,v)` は両端を含むパス上の最長回文部分列長。`subsequence(u,v)` は実際に選んだ頂点を `u` から `v` への順で返す。連続部分列とは異なる。どちらも範囲外の端点は `std::out_of_range`。
- `maximum_length()` は全パス中の最長値（空の木では 0）。頂点数は 65535 以下だが、実用上の上限は利用可能メモリによる。前処理表だけで $N^2+N(N+1)/2$ 個の 16 ビット要素を保持します。

## 計算量

前処理 $O(N^2)$、長さ $O(1)$、復元 $O(L)$、領域 $O(N^2)$。
$N$ は頂点数、$L$ は復元対象のパスの頂点数。ラベルの等値比較は定数時間とします。 C++20、AVX2 不要です。

両端の片方を捨てる遷移と、両端のラベルが等しい場合に両方を選ぶ遷移を比較する。各頂点対から一歩進む頂点を先に求め、短いパスの結果を共有する。

```cpp
#include "daily/tree/TreePathPalindromeSubsequence.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<char> labels{'a','b','c','a'};
        const std::vector<std::pair<int,int>> edges{ {0,1}, {1,2}, {2,3} };
        const TreePathPalindromeSubsequence x(labels,edges);
        assert(x.length(0,3) == 3 && x.subsequence(3,0).size() == 3);
}
```
