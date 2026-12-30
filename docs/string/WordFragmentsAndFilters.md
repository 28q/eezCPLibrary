---
title: 辞書回避・断片組立・規則的な文字列編集
documentation_of: ../../daily/string/WordFragmentsAndFilters.hpp
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="text-delete-forbidden-factors"></a>

## 辞書語が現れない列への最少削除

英小文字列と禁止語辞書に対し、削除後に禁止語が連続部分文字列として現れない最少削除数を求める。

- **API:** `delete_forbidden_factors(p,dict,cap=3000000)`。空の禁止語があると不可能。削除で新たに連結される文字間にも制約が及ぶ。表超過は length_error。
- **根拠:** Aho–Corasick の終端とその失敗辺の子孫を禁止状態とする。各位置で削除か、安全な状態への遷移を選ぶ。
- **計算量:** 総辞書長 $L$、状態数 $S$ として $O(L+26S+NS)$ 時間・$O(26S+NS)$ 空間（空語を含む辞書の入力処理は語数分）。

<a id="text-even-parities-one-erase"></a>

## 高々1文字削除と一点置換による偶数長周期2の列変換

英小文字列に対し、高々1回の削除と位置置換で偶数長かつ偶数位置・奇数位置がそれぞれ同字の列にする。

- **API:** `repair_even_period_two(p)`。2個の代表文字が等しくてもよい。削除も置換も1手。
- **根拠:** 奇数長はちょうど1削除する。削除より右だけ偶奇が反転するので、左右の出現数を合算し各偶奇で最頻文字を残す。
- **計算量:** 英字数 $A=26$ として $O(AN)$ 時間・$O(A)$ 補助空間。

<a id="text-assemble-fixed-length-factors"></a>

## 固定長の全部分文字列の多重集合から文字列を復元

同じ長さの断片の多重集合に対し、連続する窓がその多重集合に一致する列を1つ復元する。

- **API:** `assemble_kgrams(grams)`。空の入力は空列。長さの異なる断片・空断片は invalid_argument。同じ断片も添字で区別する。
- **根拠:** 各断片の先頭と末尾の $K-1$ 文字を頂点、断片を有向辺とみなす。全辺を通るオイラー路が必要十分。
- **計算量:** 断片数 $F$・長さ $K$ に対し $O(FK\log(F+1))$ 時間、出力含め $O(F+K)$ 空間。

<a id="text-reconstruct-prefix-suffix-bag"></a>

## 全ての真接頭辞・真接尾辞の多重集合から文字列を復元

長さ n の文字列の全ての非空真接頭辞・真接尾辞の多重集合が与えられる。多重集合を実現する元文字列を全て求める。

- **API:** `restore_prefix_suffix_fragments(n,pieces)`。$n\ge2$、解は高々2語。ラベルが複数通りなら各語につき1例。
- **根拠:** 長さ $n-1$ の2片のうち一方は接頭辞、他方は接尾辞。2方向の候補を作り、全長の断片の対が一致するか確認する。
- **計算量:** 断片文字数の和を $L$ として $O(L+n)$ 時間、$O(n)$ 補助空間。

<a id="text-k-separated-letter-decrements"></a>

## 指定個数の区間で文字を一つ下げる

英小文字列に対し、間を1文字以上空けたちょうど k 個の非空区間の文字を1つ前の文字に変えて辞書順最小の列を求める。

- **API:** `smallest_interval_predecessors(p,k)`。a の前は z。区間内は全て1段だけ下げる。
- **根拠:** 各位置で辞書順に有利な選択をまず試す。未処理部分で追加可能な区間数は、直前が選択済みかによって決まる最大値までの任意の個数。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/string/WordFragmentsAndFilters.hpp"
#include <cassert>
int main() {
    { auto x=eez::daily::delete_forbidden_factors("ababa",{"aba"});assert(x&&x->deletions==1); }
    { auto x=eez::daily::repair_even_period_two("abxab");assert(x.edits==1&&x.deleted==2); }
    { auto x=eez::daily::assemble_kgrams({"ab","bc","cd"});assert(x&&x->word=="abcd"); }
    { auto x=eez::daily::restore_prefix_suffix_fragments(3,{"a","bc","ab","c"});assert(x.size()==1&&x[0].word=="abc"); }
    { auto x=eez::daily::smallest_interval_predecessors("abca",1);assert(x&&x->word=="aaba"); }
}
~~~
