---
title: 接尾辞を先頭に移す操作でちょうど K 手後に目標列を得る通り数
documentation_of: ../../daily/algorithm/SuffixFrontRotationWalks.hpp
---

## 問題

列 $P,Q$ と非負整数 $K$ が与えられる。長さ $N$ の列から、長さ $1$ 以上 $N-1$ 以下の接尾辞を切り取って先頭に移す。ちょうど $K$ 回で $P$ を $Q$ にできるかと、そのような**接尾辞の長さの列**の個数を法 $m$ で求める。

例えば `ababab` は、長さ 2 の接尾辞でも長さ 4 の接尾辞でも、1 手で元の列に戻る。途中や最後の列が同じでも選んだ長さが違えば別の手順である。`abcd` から `cdab` へは 2 手では $(1,1),(3,3)$ の 2 通り。

## API

- `SuffixFrontRotationWalks w(P,Q)`：定数時間で添字アクセスと等値比較ができる列を受け取る。構築後に元の列を保持しない。
- `w.matching_offsets()`：$P$ の右回転のうち $Q$ と一致するずらし幅の個数。空列同士は恒等の 1 個と数える。
- `w.shortest_suffix()`：到達不能なら `nullopt`、$P=Q$ なら 0（操作なし）。それ以外で可能なら、1 手解のうち最小の接尾辞長を返す。
- `w.reachable_exactly(K)`：ちょうど $K$ 手で到達できるか。個数の剰余が 0 であることは到達不能を意味しない。
- `w.ways_exactly(K,m=1000000007)`：長さ $K$ の操作列の個数を $m$ で割った余り。$K,m$ は `uint64_t`、$m$ は正整数。$m=1$ なら常に 0、$m=0$ は `invalid_argument`。素数性や $N$ との互いに素性は不要。

長さが異なる場合は常に到達不能。$K=0$ は恒等のみ。$N=0,1$ では 1 回も操作できない。$N=2$ なら毎回 1 つしか選択肢がなく、偶奇で結果が決まる。$N\ge3$ なら 2 手以上で任意のずらし幅に到達できる。異なる始点・終点のどちらでもない中継点を選べるためである。以後も任意の手数で可能。

~~~cpp
#include "daily/algorithm/SuffixFrontRotationWalks.hpp"
#include <cassert>
#include <string>
int main() {
    eez::daily::SuffixFrontRotationWalks w(std::string("ababab"),std::string("ababab"));
    assert(w.matching_offsets()==3 && w.shortest_suffix()==0);
    assert(w.reachable_exactly(1));
    assert(w.ways_exactly(1)==2 && w.ways_exactly(1,2)==0);
}
~~~

## 計算方法

$P$ を 1 周と、さらに先頭から $N-1$ 要素だけ読んだ列に対して KMP で $Q$ を照合する。列を複製せずに一致するずらし幅の総数 $C$ と恒等回転の一致を記録する。同じ列が複数のずらし幅で現れても、それらは異なる終点である。

各ずらし幅からは、自身を除く全てのずらし幅へちょうど 1 種類の操作で移る。$N\ge3$ のとき、$k$ 手で恒等に戻る個数を $A_k$、固定した 1 個の非零のずらし幅に着く個数を $B_k$ とする。$A_0=1,B_0=0$ から、$A_{k+1}=(N-1)B_k$、$B_{k+1}=A_k+(N-2)B_k$。差を取ると $A_k-B_k=(-1)^k$ となる。従って偶数 $k$ で $B_{k+2}=(N-1)^2 B_k+(N-2)$。この一変数の漸化式を反復二乗でまとめ、最後に必要なら奇数の 1 手を加える。答えは $CB_K$ に、恒等回転が一致するときだけ $(-1)^K$ を加えたもの。法上の割り算を使わない。

構築は時間・一時領域 $O(N)$、構築後の保存領域は $O(1)$。照会は可否・最短が $O(1)$。個数は $K>1$ で $O(\log K)$ 回の剰余乗算、$K\le1$ は定数回。積が 64 ビットを超える場合だけ、1 回の剰余乗算を最大 64 回の倍加で行う。

[LeetCode 2851: String Transformation](https://leetcode.com/problems/string-transformation/) の操作。文字列に限らず、整数列などの等値比較できる列にも使える。
