---
title: 同字連続長・隣接文字制約と辞書順編集
documentation_of: ../../daily/string/LocalAlphabetRepairs.hpp
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="text-minimax-binary-run-flips"></a>

## 最大の連続長を抑えるビット反転

二値列と点反転の予算に対し、同一ビットの連続長の最大値を最小化する。

- **API:** `minimize_binary_max_run(p,k)`。高々 k 個の位置を反転する。空列は最大長0。
- **根拠:** 上限1では交互列2種の距離を調べる。上限 $b\ge2$ では元の長さ $r$ の run に $\lfloor r/(b+1)\rfloor$ 回が必要。内部でその間隔で反転し、最後が端なら1つ内側にずらせるので十分。
- **計算量:** $O(N\log N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-shortest-two-end-quota"></a>

## 各文字の必要個数を満たす最小接頭辞・接尾辞取得数

列と必要な文字の多重集合に対し、左右の端から最少何文字を取れば必要個数を満たすか求める。

- **API:** `minimum_end_quota(p, quota)`。余分に取る文字を許す。返す2区間は重ならない。
- **根拠:** 残す区間については各個数が「総数−必要数」以下であればよい。右端を伸ばし、超過した文字があれば左端を詰める。
- **計算量:** $O(N+M)$ 時間、$O(1)$ 補助空間。

<a id="text-directional-transition-fill"></a>

## 隣接文字の遷移費用の総和を最小化するワイルドカード補完

C・J・? からなる列と向き別の料金に対し、全ての穴を埋める最小遷移費用を求める。

- **API:** `fill_directional_transitions(p,cj,jc)`。連続 CJ は cj、JC は jc。負料金可、どちらも int32_t。長さは INT32_MAX 以下。
- **根拠:** 末尾の文字2状態で最小費用を更新する。各遷移コストは直前の1文字だけで確定する。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-next-two-back-distinct"></a>

## 直前2文字を繰り返さない列の辞書順次候補

直前1・2文字のどちらとも異なる文字からなる列に対し、同じ条件と長さを保つ次の列を求める。

- **API:** `next_two_back_distinct(p,k)`。最初の k 英小文字、$1\le k\le26$。元の列が違反すると invalid_argument。
- **根拠:** 変更位置を右から探し、その位置だけ大きくして後方を最小にする。3文字以上ならどの有効な接頭辞も延長できる。
- **計算量:** $O(NK)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-neighbor-letter-caption"></a>

## 各極大同字連続区間を長さ3以上にする最小文字シフト費用

英小文字列に対し、アルファベットで隣の文字へ置換し、同じ文字の連続部分を全て長さ3以上にする。

- **API:** `minimum_good_caption(p,cap=20000000)`。端をまたぐ a↔z の置換は不可。解なしは nullopt、復元表の上限超過は length_error。
- **根拠:** 直前の文字とrun長（3以上は同一）を状態とする。文字を変える候補の上位2件を位置ごとに共有し、同点は現在の文字が小さい候補を選ぶ。
- **計算量:** 英字数を $A=26$ として $O(AN)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/string/LocalAlphabetRepairs.hpp"
#include <cassert>
int main() {
    { auto x=eez::daily::minimize_binary_max_run("000001",1);assert(x.max_run==2); }
    { auto x=eez::daily::minimum_end_quota("aaabcc","ac");assert(x&&x->left+x->right==2); }
    { auto x=eez::daily::fill_directional_transitions("C?J",2,3);assert(x.cost==2); }
    { assert(eez::daily::next_two_back_distinct("ab",3)=="ac"); }
    { auto x=eez::daily::minimum_good_caption("cdb");assert(x&&x->cost==2&&x->word=="ccc"); }
}
~~~
