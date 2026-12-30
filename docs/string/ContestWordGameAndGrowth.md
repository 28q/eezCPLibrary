---
title: 文字列ゲーム・周期反復・ワイルドカード補完
documentation_of: ../../daily/string/ContestWordGameAndGrowth.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-restore-a-literal-in-holes"></a>

## 指定部分文字列を含む辞書順最小ワイルドカード補完

小文字と疑問符の列、連続して含める目標語に対し、全穴を英小文字で埋めた辞書順最小解を求める。

- **API:** `restore_embedded_literal(mask,target)`。疑問符は1個の小文字。空の目標語可。
- **根拠:** 目標の開始位置を固定し、既知の文字が矛盾する候補を除く。残った穴は全て a が最小。全開始位置の候補から最小を選ぶ。
- **計算量:** 元の長さ $N$、目標長 $M\le N$ で $O(N^2)$ 時間、$O(N)$ 空間。

<a id="text-no-palindrome-window-fill"></a>

## 指定長の回文を含まない二文字の穴埋め数

A・B・疑問符の列と正の窓長に対し、どの該当長の窓も回文でないように穴を埋める方法数を求める。

- **API:** `count_fixed_antipalindrome_fills(mask,k,width_cap=18)`。$K>N$ なら全穴が自由。$K\le N$ では $K\le\min(30,\mathrm{width\_cap})$ が必要。
- **根拠:** 末尾 $K-1$ 文字の状態に次の文字を足し、初めて完成する右端窓だけ回文か検査する。回文表を先計算して遷移を定数時間にする。
- **計算量:** $K\le N$ で $O(N2^K)$ 時間、$O(2^K)$ 空間。それ以外 $O(N)$ 時間、$O(1)$ 空間。

<a id="text-zero-or-digit-seven-game"></a>

## 各桁を0か元の数字にする7倍数ゲーム

十進数字と手番列に対し、各手番が左から次の桁を0または元の数字にする。最終値が7の倍数になることをT側が強制できるか求める。

- **API:** `seven_digit_turn_game(digits,turns)`。手番は T/A。Aは7の倍数を避ける。先頭0可。
- **根拠:** 残りを開く直前の剰余について後ろ向きDP。Tの手番は選択肢の論理和、Aの手番は論理積。終端では剰余0のみTの勝ち。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-minimum-width-for-line-budget"></a>

## 行数上限内で単語を折り返す最小の幅

正の単語幅の列と最大行数に対し、順序を保ち行内を1幅の空白でつなぐ折返しのうち、必要幅の最小値を求める。

- **API:** `minimum_space_wrap_width(lengths,max_lines)`。空の文は幅0。語のあるときは正の行数が必要。最適幅が uint64 を超える場合に限り overflow_error。
- **根拠:** 幅を固定し、各行へ入るだけ詰めると各行末の到達点が最大、したがって行数が最小になる。この条件が単調なので幅を二分探索する。
- **計算量:** 幅の探索幅を $W$ とし $O(N\log(W+2))$ 時間、出力以外 $O(1)$ 空間（64ビットでは走査高々64回）。

<a id="text-symbolwise-stretch-in-repetitions"></a>

## 目標文字列の各文字を K 回複製した列が周期反復列の部分列となる最大 K

基礎文字列 S とその反復回数および目標文字列 T が与えられる。T の各文字を K 個ずつ複製した列が S の反復列の部分列となる最大 K を求める。

- **API:** `max_symbol_stretch_in_tape(source,copies,target)`。展開テープの全長は uint64 内。足りないとき0。
- **根拠:** 倍率を固定し、各文字の必要個数を最も早く取り終える位置に進む。出現位置表上の二分探索と周期を飛ばす商・余りで、出現を1個ずつ消費せずに済む。実現可能な倍率は下に閉じる。
- **計算量:** 基礎語長 $N$、目標長 $M$、倍率上界 $U$ で $O(N+M\log(N+2)\log(U+2))$ 時間、$O(N+256)$ 空間。

<a id="text-periodic-tape-repair-window"></a>

## 周期反復文字列における指定文字が K 個以下の最長区間

基礎文字列と複製数、指定文字、個数上限 K が与えられる。反復列を展開せず、指定文字の出現が K 個以下となる最長連続区間を求める。

- **API:** `longest_periodic_repair_window(word,copies,changes,bad='x')`。全長は uint64 内。空テープは [0,0)。
- **根拠:** 最適な左端は最初か印の直後、右端は次に許されない印か末尾。両端が内部のとき同じ位相の候補長は周期的に一致するため、最初の1周期と左右境界だけを比較する。
- **計算量:** 基礎語長 $N$ に対し $O(N)$ 時間・空間。複製数に比例しない。

<a id="text-lexical-substitution-trajectory"></a>

## 最小一点置換回数の途中状態列の辞書順最小化

等長2語に対し、1回に1文字を置換して目標へ移る最短手順のうち、各手後の語の列が辞書順最小のものを求める。

- **API:** `lexical_shortest_replacement_order(s,t)`。文字順は符号なしバイト順。同じ語は空手順。
- **根拠:** 最短なら不一致位置をちょうど1回ずつ目標に直す。減少する修正がある間は左端を変えるのが、次の語を最小化する。増加する修正だけになれば右端を変えるのが最小。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。全中間語を展開する場合はその出力長に比例。

<a id="text-unrank-star-b-runs"></a>

## 各 * を指定上限の個数の b に置換する文字列の辞書順 K 番目

aと星の列、星1個が出せるbの上限と順位に対し、相異なる完成語を辞書順に並べた指定順位の語を求める。

- **API:** `ranked_star_b_word(pattern,limit,rank)`。rank は1始まりの uint64。limit=0 可。結果は長くても展開しない。
- **根拠:** 連続した星 $G$ 個は0から $GK$ 個のbをちょうど全部表せる。前の星群のb数が少ないほど、次のaが早く現れる（尾なら短い語が先）。各群を基数 $GK+1$ の桁とし、順位から商と余りを逆順に取り出す。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-ternary-minimax-digit-split"></a>

## 三進の各桁和を保ち大きい方を最小化

三進数字列に対し、各桁和が3を法として元の桁になり、辞書順で大きい方が最小となる等長2列を求める。

- **API:** `minimax_ternary_digit_split(s)`。比較は同じ長さの三進表記。先頭0可。元の先頭が2なら両方とも1で始まる。
- **根拠:** まだ同点なら桁2は1と1へ、0は0と0へ分ける。最初の1ではどちらかだけが大きくなるので、以後は大きい側に全て0を置けばその語を最小化できる。和が3以上の候補は同点部分での最大桁を改善しない。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-erase-typing-triples-and-double-pairs"></a>

## aaa と aabb（a≠b）を含まない最小文字削除数

文字列に対し、同じ文字3連続と、異なる文字での AABB をどちらも含まないように、最少の文字を削除する。

- **API:** `erase_three_or_double_double(s)`。A,Bは任意の異なるバイト。
- **根拠:** 各元ランから残せるのは高々2字。連続する元ランを両方2字残すことはできない。各ランを1字残し、長さ2以上のランの連なりで左から1つおきに2字残せばこの上界に達する。追記時に禁則ができる文字だけを飛ばして実現する。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/string/ContestWordGameAndGrowth.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(restore_embedded_literal("?tc????","coder")=="atcoder");
    assert(count_fixed_antipalindrome_fills("???",2)==2);
    assert(seven_digit_turn_game("7","T"));
    assert(minimum_space_wrap_width({3,2,4},2).width==6);
    assert(max_symbol_stretch_in_tape("aabb",2,"ab")==2);
    auto w=longest_periodic_repair_window("ox",4,1); assert(w.begin==0 && w.end==3);
    assert(lexical_shortest_replacement_order("abc","cba")==std::vector<std::size_t>({2,0}));
    auto ranked=ranked_star_b_word("a**a",1,3); assert(ranked && ranked->at(1).second==2);
    auto t=minimax_ternary_digit_split("212"); assert(t.first=="110" && t.second=="102");
    assert(erase_three_or_double_double("aaabbbb")=="aab");
}
~~~
