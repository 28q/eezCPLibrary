---
title: 十進の桁を追加・削除・簡約する操作
documentation_of: ../../daily/string/DecimalDigitEdits.hpp
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="delete-digits-to-positive-modulus"></a>

## 最少個の桁を消して倍数を残す

十進列 P から何桁か消し、先頭ゼロのない非負の M の倍数を残す。数 0 は1桁で表す。

- **API:** `erase_digits_to_multiple(P,M,work=50000000)`。数字以外・法0は invalid_argument。法100万または作業量上限を超えると length_error。空列は有効な数ではない。
- **根拠:** 先頭は非ゼロのみで開始し、余りごとの最長部分列を更新する。単独の0は別候補にして、0から桁を継ぎ足した非標準表記を排除する。
- **計算量:** 時間 $O(NM)$、領域 $O(M)$。

<a id="one-contiguous-digit-map"></a>

## 1区間に桁写像を適用して文字列を最大化する

数字ごとの置換先を与え、P の高々1つの区間の全桁を指定通りに置換できる。辞書順最大の結果を求める。

- **API:** `maximize_digit_mapping_patch(P,map)`。map の長さは10。DigitPatch が value,begin,end を返す。空操作も可。不正な桁や写像は invalid_argument。
- **根拠:** 最初に改善できる位置まで待ち、そこから悪化しない限り区間を伸ばす。途中の等値は後ろの改善を妨げない。最左の相違桁で大小が決まる。
- **計算量:** 時間 $O(N)$、出力以外 $O(1)$。

<a id="insert-digit-maximize-signed-value"></a>

## 1桁を挿入して符号付き数を最大化する

符号を保ったまま与えた十進1桁を P の数字部分に挿入し、値が最大の表記を求める。

- **API:** `maximize_signed_digit_insert(P,digit)`。符号は省略または -。桁数が同じ候補を数値比較するので、出力の先頭0も許す。桁数0や非数字は invalid_argument。
- **根拠:** 正数では挿入桁より小さい最初の桁の前に置く。負数では絶対値を最小にするので比較が逆。該当しないなら末尾。
- **計算量:** 時間 $O(N)$、出力以外 $O(1)$。

<a id="silly-substitution-phases"></a>

## d(d+1)→d+2 (mod 10) の巡回順反復縮約後の文字列

0から9の相を巡回し、相 d では隣接する d,(d+1) mod 10 を (d+2) mod 10 に縮める。1周で変化しなくなった列を求める。

- **API:** `silly_digit_substitutions(P)`。同じ相で一致する対は重ならない。非数字は invalid_argument。異なる相を自由な順に簡約する問題ではない。
- **根拠:** 生きた桁を双方向リンクでつなぎ、対の開始候補を数字別に持つ。消去後に新たな対が生じ得るのは融合点とその左隣だけ。古い候補は取り出す時に真偽を再確認する。
- **計算量:** 時間・領域 $O(N)$。

<a id="append-allowed-digits-to-multiple"></a>

## 許可桁を末尾に足して倍数にする

非空の十進表記 P へ許可された桁だけを追記して M の倍数にする。最短で、同じ長さなら辞書順最小の接尾辞を求める。

- **API:** `append_digits_to_multiple(P,M,allowed)`。初めから倍数なら空語。法0や非数字は invalid_argument、法100万超は length_error。元の0や追記の0は許す。
- **根拠:** 現在の余りだけで次の余りが決まる。元の余りから幅優先探索し、許可桁を昇順に調べることで同じ手数なら辞書順最小になる。
- **計算量:** 時間 $O(N+10M+L)$、領域 $O(M)$。L は許可桁リスト長。

## 使用例

~~~cpp
#include "daily/string/DecimalDigitEdits.hpp"
#include <cassert>
int main() {
    { assert(eez::daily::erase_digits_to_multiple("7135",5)==0); }
    { auto w=eez::daily::maximize_digit_mapping_patch("0123","9223456789"); assert(w.value=="9223"); }
    { assert(eez::daily::maximize_signed_digit_insert("-321",'2')=="-2321"); }
    { assert(eez::daily::silly_digit_substitutions("012")=="22"); }
    { assert(eez::daily::append_digits_to_multiple("1",3,"12").value()=="2"); }
}
~~~
