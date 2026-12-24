---
title: 隣接交換による回文の最小構築
documentation_of: ../../daily/string/PalindromeAdjacentSwaps.hpp
---

## 問題

バイト列または整数列に対して、隣接する要素の交換で**いずれかの回文**にするための最小回数と、その回文を求める。[LeetCode 2193](https://leetcode.com/problems/minimum-number-of-moves-to-make-palindrome/) はこの最小回数を尋ねる例。既に目標列 $Q$ が指定されている場合は、回文を選び直さず [隣接交換距離](AdjacentSwapStringDistance.hpp.html) を使う。

## API

- `palindrome_adjacent_swaps(s)`：`std::string_view` のバイト列または整数型の `std::span` を渡す。回文にできない（出現数が奇数の値が2種類以上）ときは `std::nullopt`。NUL を含む列は長さ付きビューで渡せる。
- `swaps` は最小回数。`source_indices[j]` は回文の第 $j$ 要素に対応する入力の0始まり添字。この並びで回文を復元できる。返すのは最小交換回数を達成する一例で、個々の交換操作や辞書順最小の回文は保証しない。
- 空列では費用0、添字列も空。入力長から計算した上界 $N(N-1)/2$ が符号なし64ビットに収まらなければ、個別の答えによらず `std::length_error`。

### 現在位置での交換手順も必要なとき

`source_indices` は**元の添字**であり、そのまま交換位置には使えない。元の添字列 $0,1,\ldots,N-1$ をこの順列へ動かす [FixedStrideSwapPlan](../algorithm/FixedStrideSwapPlan.hpp.html) を、距離 1 で作るとよい。復元先は既に選んだ最適回文であり、元の添字を使うので同じ値があっても対応を取り違えない。

~~~cpp
#include "daily/string/PalindromeAdjacentSwaps.hpp"
#include "daily/algorithm/FixedStrideSwapPlan.hpp"
#include <algorithm>
#include <cassert>
#include <numeric>
#include <string>
#include <vector>
int main() {
    using namespace eez::daily;
    std::string s="aabb";
    auto p=palindrome_adjacent_swaps(s);
    assert(p && p->swaps==2);
    std::vector<std::size_t> id(s.size());
    std::iota(id.begin(),id.end(),std::size_t{0});
    auto h=FixedStrideSwapPlan::build(id,p->source_indices,1);
    assert(h && h->count()==p->swaps);
    h->for_each_swap([&](auto i,auto j){ std::swap(s[i],s[j]); });
    assert(std::equal(s.begin(),s.end(),s.rbegin()));
}
~~~

この追加の計算も $O(N\log N)$ 時間・$O(N)$ 領域。圧縮手順は高々 $N$ 本の `runs()` で表せる。各交換を列挙するときだけ、最小交換数 $K$ に応じて $O(K)$ 時間が加わる。

## 計算量

列の長さを $N$ として時間 $O(N\log N)$、追加領域 $O(N)$。

同じ値の要素を元の順序のまま対応させれば、左右対称となる相手は値ごとの両端から決まる。2組を比べると、左の元添字が小さい組を外側に置いても、その2組に関する転倒数は増えない。この順序で回文を作り、元添字の転倒数を求める。
