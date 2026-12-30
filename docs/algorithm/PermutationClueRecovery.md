---
title: 隣接差・接頭辞極値・累積和などからの順列復元
documentation_of: ../../daily/algorithm/PermutationClueRecovery.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationClueRecovery.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto p = permutation_from_adjacent_differences({-2,1});
    assert(p && *p == std::vector<int>({2,0,1}));
    auto m = permutation_from_missing_prefix_sum({1,6,8,15});
    assert(m && m->permutation.size()==5);
    assert(minimum_alphabet_comparison_order({1,1,-1,-1}).alphabet_size==3);
}
~~~

<a id="restore-permutation-from-adjacent-differences"></a>

## 隣接差から順列を復元

長さ N−1 の差列 D に対し、各位置で P[i+1]−P[i]=D[i] となる置換 P を求める。

`permutation_from_adjacent_differences(differences)`：一意のゼロ始まり置換、または nullopt。

差を累積した相対位置 $X_i$ を作る。置換の最小値が0なので、全項から最小 $X_i$ を引く以外に候補はない。範囲と重複を検査する。[CF1141 C](https://codeforces.com/problemset/problem/1141/C)。時間・空間 $O(N)$。

<a id="restore-permutation-missing-prefix-sum"></a>

## 1個欠けた累積和から順列を復元

値 P[i]+1 の累積和 N 個から1個だけ消された昇順列 S に対し、符合する置換 P を求める。

`permutation_from_missing_prefix_sum(sums)`：元置換の1例、欠損した累積和と元位置、または nullopt。

総和は $T=N(N+1)/2$。末尾が $T$ 未満なら最後の和が抜けたので追加し、差が置換か判定する。末尾が $T$ なら差のうちちょうど1項が連続する2値の合計になっている。範囲外または2回目の出現をその1項とし、未使用2値の合計と一致するか検査する。[CF1851 D](https://codeforces.com/problemset/problem/1851/D)。時間・空間 $O(N)$、和は64ビット。

<a id="restore-permutation-floor-quotients"></a>

## 位置と値の商の整数部分から順列を復元

整数列 B に対し、各位置 i で floor((i+1)/(P[i]+1))=B[i] となる置換 P を求める。

`permutation_from_floor_quotients(b)`：条件を満たす置換の1例、または nullopt。

未知数 $x=P_i+1$ には $\lfloor(i+1)/(B_i+1)\rfloor+1\le x$ と $x\le\lfloor(i+1)/B_i\rfloor$ が必要十分（$B_i=0$ の上端は $N$）。値を小さい順に割り当て、現在選べる位置のうち右端が最小のものを選ぶ交換法で取りこぼさない。[CF1701 D](https://codeforces.com/problemset/problem/1701/D)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="restore-permutation-prefix-extrema-pair"></a>

## 接頭辞の最小値・最大値を指定する順列の個数と構成

各接頭辞の最小値 L[i] と最大値 R[i] が与えられる。両方を満たす置換を求め、その通り数を数える。

`permutation_from_prefix_extrema(low,high,mod=1000000007)`：置換1例と正の法 mod での個数、または nullopt。

極値が変化する位置は新しい極値そのものが強制される。同時に両極値を変えるのは不可能。変化しない位置 $i$ では、既使用の $i$ 項が全て区間 $[L_i,R_i]$ にあるため未使用候補は $R_i-L_i+1-i$ 個。以後に強制される新極値は外側にしか現れないのでどの候補も安全である。候補集合を順序付き集合で管理し、個数は各段階の候補数の積。時間 $O(N\log N)$、空間 $O(N)$。

<a id="restore-permutation-adjacent-maxima"></a>

## 隣接2項の最大列から順列を復元

各位置で隣接2値の最大 M[i] が与えられる。M[i]=max(P[i],P[i+1]) となる置換を求める。

`permutation_from_adjacent_maxima(b)`：可否と置換1例。

各位置の値の上限は接続する辺の指定最大値の最小。最大値 $x$ とされた全辺はただ1つの値 $x$ の位置に接続する必要がある。その候補位置の上限は必ず $x$ であり、別の強制値の候補とは交わらない。強制値を置いた後、残る上限と未使用値を小さい順に対応させれば必要十分。時間 $O(N\log N)$、空間 $O(N)$。

<a id="restore-permutation-absolute-adjacent-gaps"></a>

## 隣接絶対差を指定した順列の構成

N−1 個の非負整数 D に対し、隣接する値の差の絶対値が各 D[i] となる置換を求める。

`permutation_from_absolute_adjacent_gaps(gaps)`：N≤18 の厳密可否と1例。上限超過は length_error。

使用済み集合 $S$ と最後の値 $v$ だけで次に参照する差 $D_{\lvert S\rvert-1}$ が決まる。次の値は $v+D$ または $v-D$ の範囲内未使用候補のみ。部分集合DPには到達した親を保存し、全集合から復元する。時間・空間 $O(N2^N)$。

<a id="construct-half-extrema-permutation"></a>

## 前半の最小値と後半の最大値を指定した順列の構成

偶数長 N の置換に対し、左半分の最小値 a、右半分の最大値 b を指定する。

`permutation_from_half_extrema(n,a,b)`：条件を満たす置換1例、または nullopt。

$a$ は左、$b$ は右に置く。残り各値が左右どちらに所属できるかは $x>a$ と $x<b$ によって決まる。どちらも不可、または一方の強制値が半分を超えれば不可能。それ以外なら両側許可の値を不足側に置ける。[CF1612 B](https://codeforces.com/problemset/problem/1612/B)。時間・空間 $O(N)$。

<a id="permute-to-prescribed-mirror-pair-sums"></a>

## 対称位置の値の和を指定した順列の構成

N=2M の置換で各 i<M に対し P[i]+P[N−1−i]=S[i] となる配置を求める。

`permutation_from_mirror_pair_sums(sums)`：N≤18 の厳密可否と1例。上限超過は length_error。

使用済み集合 $S$ の大きさの半分が次の鏡ペア番号。未使用値 $a$ を選べば相方 $b$ は指定和から一意。$a<b$ の向きだけを調べても左右対称なので可否は変わらない。集合DPに最後のペアを記録して配置を戻す。時間 $O(N2^N)$、空間 $O(2^N)$。

<a id="minimum-alphabet-comparison-pattern"></a>

## 隣接不等号を満たす整数列の最小異値数

各隣接値間に < または > を指定する。重複を許した整数列で全条件を満たし、使用する異なる値の種類数を最小化する。

`minimum_alphabet_comparison_order(signs)`：最少種類数と0から始まる順位列。signs は +1 が昇順、−1 が降順。

同じ向きの不等号が $L$ 個連続すると少なくとも $L+1$ 種類が必要。値から大きい値に有向辺を張った道グラフで、各頂点に入る最長経路長を順位にすると全条件を満たす。左方向と右方向からの連続長の最大を取ればよい。[CF1837 B](https://codeforces.com/problemset/problem/1837/B)。時間・空間 $O(N)$。
