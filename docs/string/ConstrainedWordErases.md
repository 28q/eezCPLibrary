---
title: 選べる位置に制約のある文字削除・置換
documentation_of: ../../daily/string/ConstrainedWordErases.hpp
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="break-literal-subsequence"></a>

## 指定語が部分列でなくなる最少文字削除

$P$ から何文字かを消し、空でない指定語 $Q$ が部分列としても現れないようにする。必要な削除数の最小値を求める。

- **API:** `break_literal_subsequence(P,Q)`。`optional<size_t>`。$Q$ が空なら `nullopt`、最初から含まなければ 0。
- **根拠:** 貪欲な部分列照合で進んだ文字数を状態とし、全文字一致だけ禁止する。次に必要な文字と違う場合は保持が有利。一致する状態だけ、消すか進めるかの更新を逆順で行う。これは出現組数が少ないとき、汎用オートマトン DP の全状態走査より軽い。
- **計算量:** 時間 $O(N+M+H)$、領域 $O(M)$。$H$ は $P_i=Q_j$ となる添字組数。

<a id="histogram-interval-patch"></a>

## 1区間の書換えで文字頻度を一致させる最短区間

$P$ の 1 区間を同じ長さの任意文字列に書き換え、各文字の個数を $Q$ と一致させる。最短の書き換え区間と置換内容を求める。

- **API:** `histogram_patch(P,Q)`。`optional<HistogramPatch{left,replacement}>`。長さ不一致は `nullopt`。既に同じ分布なら空の書き換え。
- **根拠:** 区間外で各文字の個数が目標以下なら、不足分を区間内に書き込むことができ、それ以外は不可能。進む窓の外側で個数超過の文字種数を維持し、各右端で可能な最短窓を比較する。
- **計算量:** 時間 $O(N+A)$、結果を除く領域 $O(A)$。$A=256$。

<a id="uniform-double-ended-peeling"></a>

## 同じ文字からなる接頭辞と接尾辞を同時に消す

同じ 1 種類の文字だけからなる空でない接頭辞と接尾辞を、重ならないように選んで同時に消す。残す文字数を最小化する。

- **API:** `equal_end_peel(P)`。`pair<size_t,size_t>`。両端が違う場合は削れず、長さ 1 の同文字列は空にできない。
- **根拠:** 両端が一致し異なるランなら、片側のランだけを先に尽くすとそこで止まる。両側のランをすべて同時に削る選択が最も短い候補を含む。全体が一つのランで 2 文字以上なら、二つに分割し全削除できる。
- **計算量:** 時間 $O(N)$、補助領域 $O(1)$。
- **関連:** [残す長さだけを返す別API](BoundariesAndLetterWindows.hpp.html#text-erase-uniform-pairs-of-end-blocks)。

<a id="delete-unlike-position-pairs"></a>

## 異なる記号2個の同時削除による目標部分列の構成

$P$ の異なる値をもつ任意の 2 位置を同時に消す。$Q$ を順序通りに残せるかを判定し、できれば消去ペアを列挙する。

- **API:** `erase_unlike_pairs(P,Q)`。`optional<vector<pair<size_t,size_t>>>`。2 位置は隣接していなくてよい。ペアの添字はすべて操作前のもの。
- **根拠:** まず $Q$ を貪欲に埋め込む。どの埋め込みでも残るべき文字の個数は同じ。余りが $2h$ 個で全ての文字数が $h$ 以下であることが必要。余りを文字種ごとに並べ、前半と後半の対応位置を組にすれば同字は距離 $h$ に届かず、十分性も示せる。
- **計算量:** 時間・領域 $O(N+A)$。$A=256$。

<a id="star-erase-lexicographic-tie"></a>

## 各 * と左側残存最小文字の削除による辞書順最小列

左から各星印で、その星と左に残る最小バイト 1 個を削る。同じ値の候補から選択して、最終文字列を辞書順最小にする。

- **API:** `star_erase_minimum(P)`。`optional<StarErase{word,erased}>`。消せる文字がない星印があれば `nullopt`。文字順は符号なしバイト順。
- **根拠:** 消す文字の値は毎回決まるので、位置の選択で後続操作の個数条件は変わらない。最小文字の右端を優先して削れば、同じ値の早い出現を残せる。間の文字はそれ以上であるため辞書順で悪化しない。
- **計算量:** 文字種数 $A\le256$ で時間 $O(N\log(A+2))$、領域 $O(N+A)$。

## 使用例

~~~cpp
#include "daily/string/ConstrainedWordErases.hpp"
#include <cassert>
int main() {
    { assert(eez::daily::break_literal_subsequence("aabb","ab")==2); }
    { auto x=eez::daily::histogram_patch("aaaa","aabb"); assert(x && x->replacement=="bb"); }
    { auto [l,r]=eez::daily::equal_end_peel("aabccbaa"); assert(l==r); }
    { auto x=eez::daily::erase_unlike_pairs("xyabc","abc"); assert(x && x->size()==1); }
    { auto x=eez::daily::star_erase_minimum("aaba*"); assert(x && x->word=="aab"); }
}
~~~
