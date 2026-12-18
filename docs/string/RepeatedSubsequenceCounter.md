---
title: 反復文字列に含められる反復部分列の回数
documentation_of: ../../daily/string/RepeatedSubsequenceCounter.hpp
---

## 問題

2つのバイト列 $A,B$ が与えられる。 $A$ を $N$ 回反復した列から、部分列として $B$ を何回連ねて取り出せるかを求める。または、 $B$ を $K$ 回連ねるために必要な最小の $N$ を求める。

## API

- `RepeatedSubsequenceCounter(base,pattern)`：$A$ と非空の $B$ を渡す。空の $A$ は可。空の $B$ は `std::invalid_argument`。
- `count(n)`：作れる $B$ の連続コピーの最大個数。$n=0$ や空の $A$ では0。ここで連続とは取り出した列の内部での連結を指し、元の列では位置が連続している必要はない。
- `Count.value` は符号なし64ビット。真の値が型の上限を超える場合だけ `overflow=true` で飽和する。
- `minimum_base_copies(k)`：目標 $K$ を満たす最小の $N$。同じ比較を満たす回数のうち最小値を返す。不可能、または必要回数が符号なし64ビットに収まらなければ `std::nullopt`。回数の数え上げが飽和しても、必要な反復回数が範囲内なら返せる。 $K=0$ なら0。

~~~cpp
#include "daily/string/RepeatedSubsequenceCounter.hpp"
#include <cassert>
int main() {
    const eez::daily::RepeatedSubsequenceCounter counter("acb","ab");
    assert(counter.count(4).value==4);
    assert(counter.minimum_base_copies(3)==3);
}
~~~

## 計算量

前処理時間 $O((|A|+1)|B|)$、領域 $O(|B|)$。回数照会 $O(1)$、逆照会 $O(\log(|B|+1))$。

元の列を1コピー読むたび、次に照合する $B$ の中の位置と、完了したコピー数を記録する。位置が再び一致したら以降は同じ周期になる。
