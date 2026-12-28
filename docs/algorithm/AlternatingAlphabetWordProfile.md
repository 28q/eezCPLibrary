---
title: 順序付きアルファベット上の交互増減語を末尾値別に数える
documentation_of: ../../daily/algorithm/AlternatingAlphabetWordProfile.hpp
---

長さ $N$ の列を $0,\ldots,D-1$ から重複を許して選ぶ。隣接値は異なり、連続3項が狭義単調にならない列の個数を末尾ごとに求める。

## API

`eez::daily::alternating_alphabet_word_profile(n,d)`

total と ending[j] を法1000000007で返す。空語は total=1 で末尾なし。N は uint64_t、D は非負。入力区間 [L,R] は D=R−L+1 に平行移動できる。

**計算量：** $N\ge2$ で $O(\min(ND,D^3\log N))$ 時間。逐次版は $O(D)$ 空間、行列版は $O(D^2)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AlternatingAlphabetWordProfile.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto c=alternating_alphabet_word_profile(3,3); assert(c.total==10 && c.ending[1]==4);
}
~~~

## 成立する理由

最後が上昇した語だけを状態に取ると、下降した語の状態は値域を左右反転したものに一致する。次の末尾 j では先行する小さい値に終わる下降語の個数を総和する。短い長さでは累積和で更新し、長い長さは同じ固定行列を二乗して適用する。

**関連問題：** [LC3700](https://leetcode.com/problems/number-of-zigzag-arrays-ii/)
