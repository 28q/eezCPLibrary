---
title: 回文へ変換する固定操作
documentation_of: ../../daily/string/PalindromeEditOperations.hpp
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="single-byte-deletions-to-palindrome"></a>

## 1種類の文字だけを削って回文にする

削除可能な文字の値を 1 種類選び、$P$ を回文にする。選択を含めて削除数を最小化する。

- **API:** `mono_palindrome_erase(P)`。`MonoPalindromeErase{byte,erased}`。最初から回文なら空手順で `byte=0`。不可能なら `nullopt`。
- **根拠:** 左右が初めて異なる位置では、どちらかにある値を消すしかない。その 2 候補ごとにポインタを走らせ、一致する両端を残し、不一致なら選択文字側だけを削る。同値の両端を両方残しても不利にならない。
- **計算量:** 時間 $O(N)$、領域 $O(N)$。

<a id="erase-palindromic-substrings-to-empty"></a>

## 回文部分文字列の削除で空にする

現在の列から空でない連続した回文を 1 つ選んで削除できる。列を空にする最少回数を求める。

- **API:** `palindrome_block_erases(P,max_n=400)`。回数だけを返す。長さ上限超過は `length_error`。部分列削除とは異なり飛び飛びの文字は一緒に消せない。
- **根拠:** 左端を単独で消すか、最後に同時に消える右端 $j$ と組にする。内側が非空ならその最後の回文削除に同じ両端を加えられる。内側が空なら 1 手。$j$ より右は独立し、これらの最小を区間 DP に取る。
- **計算量:** 時間 $O(N^3)$、領域 $O(N^2)$。

<a id="substitute-into-k-palindromes"></a>

## 文字を置換してちょうど K 個の回文に区切る

1 文字置換を許し、$P$ を空でない $K$ 個の回文の連結にする。置換数を最小化する。

- **API:** `substitute_palindrome_parts(P,K,max_n=360)`。`PalindromeParts{changes,word,ends}`、終端は exclusive。要素数と $K$ が矛盾すれば `nullopt`。空列は $K=0$ のみ可。長さ上限超過は `length_error`。
- **根拠:** 固定区間を回文にする最小費用は、鏡位置の不一致数。区間長順にこれを計算し、最後の切れ目を試す分割 DP により置換数と復元用の境界を決める。
- **計算量:** 時間 $O(KN^2)$、領域 $O(N^2)$。

<a id="single-gap-erasure-to-palindrome"></a>

## 1区間だけ削って回文にする

$P$ から半開区間 1 つを消して回文にする。削除文字数を最小化する。

- **API:** `palindrome_gap_erase(P)`。空区間を許し、既に回文なら `[0,0)`。異なる最適解のどれを返してもよい。
- **根拠:** 元の両端で一致する最大の枠幅を $h$ とする。削除区間の外側で左右を相殺すると、残りの中央は元の連続した回文 $[a,b)$。左の枠が短いなら $a\le h,\ a\le N-b$ が必要で、削除長は $N-a-b$。逆なら $N-b\le h$ で削除長は $a+b-N$。同じ中心では $a+b$ が一定なので、最大半径だけを調べれば条件を最も満たしやすい。Manacher の全中心を走査する。
- **計算量:** 時間・領域 $O(N)$。

<a id="merge-alphabet-symbols-to-palindrome"></a>

## 文字の全出現一括置換による最小回文化回数

1 手である文字の全出現を別の 1 文字に置き換える。固定の目標列ではなく任意の回文へ到達する最少手順を求める。

- **API:** `palindrome_letter_merges(P)`。返す `(from,to)` は符号なしバイト値で、列の全出現に順に適用する。
- **根拠:** 対称な各位置の値は最後には同一でなければならない。これらを辺とする連結成分内の全値を同一にするまでに、成分サイズ引く 1 回の併合が必要。異なる代表元だけを併合してこの下界を達成する。
- **計算量:** バイトアルファベット固定で時間 $O(N)$、領域 $O(1)$。

## 使用例

~~~cpp
#include "daily/string/PalindromeEditOperations.hpp"
#include <cassert>
int main() {
    { auto w=eez::daily::mono_palindrome_erase("abca"); assert(w && w->erased.size()==1); }
    { assert(eez::daily::palindrome_block_erases("abcbaq")==2); }
    { auto w=eez::daily::substitute_palindrome_parts("abc",2); assert(w && w->changes==1); }
    { auto [l,r]=eez::daily::palindrome_gap_erase("abca"); assert(r-l==1); }
    { auto w=eez::daily::palindrome_letter_merges("abca"); assert(w.size()==1); }
}
~~~
