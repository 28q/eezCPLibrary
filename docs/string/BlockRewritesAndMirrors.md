---
title: 括弧列・対称位置・区間反転と文字列変換
documentation_of: ../../daily/string/BlockRewritesAndMirrors.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-sibling-dyck-max"></a>

## 隣接する平衡二進区間の交換による辞書順最大列

1を開き、0を閉じとする正則列に対し、隣接する非空正則部分列（連続区間）を交換して得られる辞書順最大の列を求める。

- **API:** `maximize_sibling_dyck_blocks(bits)`。不正な列は invalid_argument。
- **根拠:** 原始正則ブロックを木の子とみなす。隣接する正則区間の交換では同じ親の連続する子だけが入れ替わり、兄弟は任意順にできる。子を内部から正規化して降順に置けば最大。原始ブロック同士に真の接頭辞関係はない。
- **計算量:** $O(N^2\log(N+2))$ 時間、$O(N)$ 空間。

<a id="text-nested-parenthesis-reverse"></a>

## 括弧の内側を内から順に反転

整合した丸括弧を含むバイト列に対し、各括弧の中身を内側から反転して括弧を除いた列を求める。

- **API:** `nested_parenthesis_reverse(s)`。不整合な括弧は invalid_argument。
- **根拠:** 対応する括弧に飛ぶたびに走査方向を反転すれば、各深さで必要な向きの本文を1回だけ書き出せる。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-cross-palindrome-cut"></a>

## 一方の接頭辞と他方の接尾辞を同位置で連結する回文判定

等長の二語に対し、一方の接頭辞ともう一方の同じ位置からの接尾辞を連結して回文となる向きと切断点を求める。

- **API:** `cross_palindrome_cut(a,b)`。結果の exchange_sources が真なら b の接頭辞を使用。長さ不一致は invalid_argument。
- **根拠:** 両端から別々の語を比較して一致する外枠を外す。最初の不一致より内側はどちらか一方の語だけで回文にならなければならず、その区間を丸ごと残す切れ目で十分。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-closed-letter-blocks"></a>

## 内部の文字の全出現を含む非交差区間の最大選択数

全ての中身の文字について同じ文字の全出現を含む非空区間を、互いに交わらず最多個選び、同数なら総長を最小化する。

- **API:** `closed_letter_blocks(s)`。入力は任意バイト。全文を覆う必要はなく、選ばなかった隙間を残せる。
- **根拠:** 候補左端はある文字の初出。内部にある文字の最終出現まで右へ伸ばし、左外に漏れる候補を捨てる。残った最小閉包同士は入れ子か素で、包含極小のものを選ぶと個数最大かつ最短。終了位置順、同じなら短い順で貪欲に取ればよい。
- **計算量:** アルファベットの大きさを $A$ として $O(AN+A\log(A+1))$ 時間、$O(A)$ 補助空間（バイトでは $A=256$）。

<a id="text-fixed-gap-distinct-deletions"></a>

## 固定長の区間を1回削除した相異なる列

バイト列と削除長に対し、連続した指定長をちょうど1回消して得られる各結果の代表開始位置を求める。

- **API:** `fixed_erase_representatives(s,k)`。k が長さを超えると空。k=0 では位置0が唯一の代表。
- **根拠:** 開始位置 $i<j$ の削除結果は、$i\le t<j$ の全てで $s_t=s_{t+k}$ のとき、かつそのときだけ等しい。よって不一致を跨ぐごとに新しい同値類が始まる。
- **計算量:** $O(N)$ 時間、出力以外は $O(1)$ 空間。

<a id="text-break-palindrome-lex"></a>

## 回文を一文字だけ置換して最小の非回文にする

英小文字の回文に対し、ちょうど1文字を変えた非回文のうち辞書順最小のものを求める。

- **API:** `break_palindrome_once(s)`。入力が回文でないか英小文字以外なら invalid_argument。長さ0・1は不可能。
- **根拠:** 前半で最初の a 以外を a に下げるのが最良。下げられないなら中央を変えても回文のままで、末尾を b に上げるのが最小。
- **計算量:** $O(N)$ 時間、出力以外は $O(1)$ 空間。

<a id="text-ordered-overlap-append"></a>

## 語を入力順に最大重なりで追記する

語列に対し、各語の接頭辞と現本文の接尾辞の最長一致部分を共有して追記した最終文字列を求める。

- **API:** `greedy_overlap_append(words)`。並べ替えない。重なりが0なら全文を追記、全語長が一致すれば追記しない。
- **根拠:** 各語をKMPパターンとし、現在の本文末尾だけを語長まで走査する。最後の状態が共有できる最長接頭辞。
- **計算量:** 総入力長 $L$、語数 $K$、最大語長 $W$ として $O(L+K)$ 時間、出力以外 $O(W)$ 空間。

<a id="text-binary-subsequence-clockwise-rotations"></a>

## 二進部分列を右回転して目標列にする

二つの二進列に対し、選んだ任意の部分列を右へ1つ巡回させる操作の最少回数と操作列を求める。

- **API:** `binary_subsequence_rotation_plan(s,t)`。操作どうしの添字は素で任意順に再生できる。長さ・1の個数が異なれば不可能。非二進は invalid_argument。
- **根拠:** 接頭辞の1の個数差を高さとする。1回の回転は各接頭辞を0または同符号の1だけ変えるので、高さの最大値と最小値の差が下界。単位高さの境を横切る位置をまとめると0と1が交互で、開始・終了高さが0なら各組は偶数長。各組1回でその差分を直す。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-cut-reversed-prefix-to-binary-runs"></a>

## 接頭辞反転・末尾移動で固定長の交互同値区間にする全切断位置

二進列と長さを割り切る正整数に対し、空でない接頭辞を反転して末尾へ移した結果が指定長の交互な同色ブロックになる全ての切れ目を求める。

- **API:** `reverse_append_alternating_cuts(s,k)`。接頭辞に全文を選んでもよい。k が0または長さを割り切らなければ invalid_argument。
- **根拠:** 目標は先頭ビットごとに一意。反転した接頭辞と目標末尾の一致は1文字ずつ伸ばす。未反転接尾辞は、先頭k文字以内が同色、以降のk離れた各対が異なることと同値。右から両連続長を更新する。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-disjoint-half-palindrome-shuffles"></a>

## 左右各半分の1区間を独立に並べ替える回文判定

偶数長の英小文字列と、左半分・右半分に1つずつある区間に対し、両区間を別々に並べ替えて全文を回文にできるか答える。

- **API:** `TwoHalfPalindromeShuffle(s).possible(a,b,c,d)`。全区間は元列座標で [a,b), [c,d)。空区間可。奇数長・非英小文字は invalid_argument、範囲外は out_of_range。
- **根拠:** 右半分を反転し同じ座標で比較。区間和集合の外の不一致は直せない。片側だけ動ける位置は相手側の固定文字を消費する。両側の残数が非負で一致すれば重なり部分は任意順に同一配置できる。累積不一致数と文字別累積度数で調べる。
- **計算量:** $A=26$ として構築 $O(AN)$ 時間・空間、各クエリ $O(A)$ 時間・$O(1)$ 補助空間。

## 使用例

~~~cpp
#include "daily/string/BlockRewritesAndMirrors.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(maximize_sibling_dyck_blocks("11011000")=="11100100");
    assert(nested_parenthesis_reverse("a(b(cd)e)f")=="aecdbf");
    assert(cross_palindrome_cut("ulacfd","jizalu"));
    assert(closed_letter_blocks("adefaddaccc").size()==3);
    assert(fixed_erase_representatives("aaabcc",2).size()==4);
    assert(break_palindrome_once("abccba")=="aaccba");
    std::vector<std::string> words{"aba","bab","abx"};
    assert(greedy_overlap_append(words)=="ababx");
    assert(binary_subsequence_rotation_plan("1100","0011")->size()==2);
    assert(!reverse_append_alternating_cuts("11001100",2).empty());
    assert(TwoHalfPalindromeShuffle("abcabc").possible(1,2,3,6));
}
~~~
