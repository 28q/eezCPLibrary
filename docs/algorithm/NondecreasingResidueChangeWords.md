---
title: 隣接剰余が異なる非減少整数列の個数を求める
documentation_of: ../../daily/algorithm/NondecreasingResidueChangeWords.hpp
---

$0$ 以上 $M$ 以下の非減少整数列のうち、隣接する二項が 3 を法として異なる長さ $N$ のものを数える。

## API

`eez::daily::nondecreasing_residue_change_words(n,upper)`

個数を法 998244353 で返す。開始値と終了値はそれぞれ範囲内で自由。 $N\ge1, M\ge0$。$1<N\le M+1$ では $N-1+\lfloor(M-N+1)/3\rfloor<998244353$。

**計算量：** 法を $p$ として $O(N+M+\log p)$ 時間、$O(N+M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/NondecreasingResidueChangeWords.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(nondecreasing_residue_change_words(2,2)==3);
}
~~~

## 成立する理由

差は 3u+1 または 3u+2 と表せる。後者の個数 h を固定して配置を選び、残った余裕を各差と両端に配る。二項係数の累積和とその一次モーメントにより各 h の寄与を定数時間で足せる。

**関連問題：** [ABC276G](https://atcoder.jp/contests/abc276/tasks/abc276_g)
