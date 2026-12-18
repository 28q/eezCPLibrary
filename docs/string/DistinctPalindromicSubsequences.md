---
title: 区間に含まれる異なる回文部分列の個数
documentation_of: ../../daily/string/DistinctPalindromicSubsequences.hpp
---

## 問題

固定列と区間に対して、その区間から位置を選んで取り出せる、非空の回文の値列の個数を求める。位置の選び方が異なっても、値列が同じなら1通りと数える。

## API

- `DistinctPalindromicSubsequences(s,mod=1000000007,less={})`：入力は `size()` と添字アクセスを持つ範囲で、値型は `std::ranges::range_value_t<const Seq>` から得る。`less` は狭義弱順序とし、両方向とも偽の値は同一視する。構築後に元の列は参照しない。
- `count(l,r)`：半開区間 $[l,r)$ の個数を法 `mod` で返す。`count()`：全体の個数。いずれも戻り値は正規化済みの `std::uint64_t`。
- `mod` は正の符号なし64ビット整数で、素数でなくてもよい。法0は `std::invalid_argument`、法1なら全て0。空区間は0、範囲外や逆順の区間は `std::out_of_range`。

~~~cpp
#include "daily/string/DistinctPalindromicSubsequences.hpp"
#include <cassert>
#include <string_view>
int main() {
    const eez::daily::DistinctPalindromicSubsequences index(std::string_view("bccb"));
    assert(index.count()==6 && index.count(1,3)==2);
}
~~~

## 計算量

列長 $N$ に対し前処理時間・領域 $O(N^2)$、各照会 $O(1)$。
表は空でない区間だけを持つため、剰余用に $N(N+1)/2$ 個の64ビット要素を確保する。表がベクトルの最大要素数を超える場合は `std::length_error`。両端の値が同じときは、その値で囲んだ結果が内側で既に作られるかどうかを、同じ値の次・前の出現位置から数え分ける。
