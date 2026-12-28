---
title: 文字の一斉展開・区間別編集・切り出しプロファイル
documentation_of: ../../daily/string/WordMorphismsAndCutProfiles.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-cyclic-successor-expansion-letter-histogram"></a>

## 文字ごとの連続後続字への一斉展開後の頻度を求める

英小文字列と文字別幅に対し、各字をアルファベット円環上の次の指定個数の字で一斉置換し、$T$ 回後の各文字の個数を求める。

- **API:** `cyclic_successor_expansion_histogram(s,rounds,widths,mod)`。幅は0以上26以下、法は正のuint32。幅0は消滅。
- **根拠:** 各文字の寄与は置換前の他の位置と独立なので個数ベクトルに26行の遷移行列を右から掛ける。二進累乗で展開回数だけ合成する。
- **計算量:** $O(N+26^3\log(T+2))$ 時間、$O(26^2)$ 空間。

<a id="text-pack-disjoint-equal-ends-length-floor"></a>

## 両端が同じで指定長以上の区間を最多個選ぶ

文字列と下限長に対し、両端が等しく長さが下限以上の互いに重ならない連続区間を最大個数選ぶ。

- **API:** `pack_same_ends_with_length_floor(s,k=4)`。$k>0$。区間内の他の字に条件はない。
- **根拠:** 右端を左から動かし、その端と同じ字が下限長を確保できる位置に存在するか調べる。最初に終了可能な区間へ最適解の最初の区間を置き換えても後続区間は失われない。
- **計算量:** $O(N+256)$ 時間、結果以外 $O(256)$ 空間。

<a id="text-partition-disjoint-swaps-reversal-replacement-cost"></a>

## 分割した各片で反転・互いに素な交換・置換を使って一致させる

等長の英小文字列 $S,T$ に対し同じ境界で分割し、各片を高々1反転・頂点の重ならない交換・各位置高々1置換で対応片へ変換する最少操作数を求める。

- **API:** `minimize_segment_replace_swap_reverse(s,t)`。長さ不一致なら解なし。各交換・反転・1字置換は1。
- **根拠:** 反転は前に、置換は交換後に移せる。交換が独立置換より有利なのは $x$ を $y$ にしたい位置と逆の位置を同時に直す場合だけ。互いに逆の不一致を最大数結び、両向きの安い方を区間費用として境界DPする。
- **計算量:** $O(N^3+26^2N^2)$ 時間、$O(N+26^2)$ 補助空間。

<a id="text-parse-shortest-unseen-phrases-with-residue"></a>

## 未登録の最短片で順に切り、末尾残余まで可逆に記録する

文字列を左から、辞書にない最短の非空片に到達するたびに切って登録する。最後に登録済みの片しか残らなければ残余として記録し、元の文字列を復元できる形を求める。

- **API:** `parse_shortest_novel_phrases(s); expand_novel_phrase_parse(parse)`。0は空語、各親IDは子より小さい。文字はバイト単位。
- **根拠:** 現在の語句IDから次の文字を足す枝があれば既出なので継続し、なければ新たな最短片となる。各登録片の親を戻って逆に読めば元の順序を復元できる。
- **計算量:** 登録片数 $D$ に対し構築 $O(N\log(D+2))$ 時間・$O(D)$ 空間、展開は出力長に線形。

<a id="text-adjacent-lcp-maximum-after-individual-word-removal"></a>

## 各語を単独で削除した後の隣接最長共通接頭辞を求める

語の列に対し各位置を独立に1個削除し、残る隣接語対の最長共通接頭辞長の最大値を削除位置ごとに求める。

- **API:** `maximum_adjacent_lcp_after_omitting_each(words)`。隣接対がなければ0。元の語順を維持する。
- **根拠:** 消えた語の左側・右側の旧隣接対の最大値は前後累積で共有できる。これら以外では消えた語の左右の2語だけが新たに接する。比較相手が各語につき定数個なので全文長に線形。
- **計算量:** 語数 $M$、総文字数 $L$ に対し $O(M+L)$ 時間、$O(M)$ 空間。

<a id="text-query-expanded-three-key-display-character"></a>

## 複製・反転・末尾削除のキー列から完成表示の指定文字を求める

文字入力と、全文複製・全文反転・末尾削除を表す固定キー列が与えられる。表示全体を展開せずに最終長と指定位置の文字を求める。

- **API:** `ThreeKeyDisplayIndex(keys); size(); at(k)`。英小文字の入力、* は末尾削除、# は複製、% は反転。途中長がuint64を超える場合は例外。
- **根拠:** 各キー後の長さを記録し、問合せ文字の位置を末尾から逆算する。反転では鏡映し、複製では後半の位置を前半へ戻す。追加された末尾に達したとき文字が確定する。
- **計算量:** 構築 $O(N)$ 時間・空間、参照 $O(N)$ 時間、長さ $O(1)$。

<a id="text-one-insert-maximizes-three-letter-embeddings"></a>

互換用の見出しです。この手法は[統合先のガイド](ConstrainedMirrorEdits.hpp.html#text-max-embeddings-one-insert)と同じカタログ項目です。旧APIとこのリンク先は引き続き使えます。

## 1文字挿入後の指定3文字部分列の出現数を最大化する

文字列と長さ3のパターンに対し、1文字を任意位置に挿入した後のパターンの部分列としての出現数を最大化する。

- **API:** `maximize_triple_embeddings_one_insert(s,p="LCT")`。3文字には同じ文字を使ってよい。個数はuint64、超過は例外。
- **根拠:** 挿入した字を使う新規出現のみが増える。第1、第2、第3字として使う個数はそれぞれ右側の末尾2字の埋め込み数、左の1字数と右の1字数の積、左側の先頭2字の埋め込み数。同じ字の担当分を合算して最大を取る。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-first-mark-round-covering-substrings"></a>

## 指定順の位置に印をつけ、印を含む部分文字列が閾値へ達する時点を求める

長さ $N$ の列で指定位置に順に印をつける。印を少なくとも1個含む非空連続区間の数が初めて $K$ 以上となる操作回数を求める。

- **API:** `first_mark_round_covering_substrings(n,order,need)`。重複した印は変化なし。閾値0は0回、初回操作は1回。
- **根拠:** 追加した印を初めて含む区間は、左の直前の印と右の直後の印の間で両端を選ぶ区間だけ。左右の選択肢数の積を加算し、閾値を超えるかは先に除算比較する。
- **計算量:** 操作数 $Q$ に対し $O(Q\log(Q+2))$ 時間、$O(Q)$ 空間。

<a id="text-longest-positive-equal-frequency-ternary-factor"></a>

## 3種類の文字から、現れる字の個数が全て同じ最長区間を取る

3種から成る文字列に対し、使用されている各文字の頻度が全て等しい最長の連続区間を求める。

- **API:** `longest_balanced_ternary_factor(s,alphabet="abc")`。異なる3バイトを指定。空列は空区間。
- **根拠:** 1字種ならラン、2字種なら残りの字で分断して二つの頻度の差が等しい接頭辞対、3字種なら二つの独立な差がともに等しい接頭辞対を取る。それぞれの状態が最初に現れた位置からの長さを比較する。
- **計算量:** $O(N\log N)$ 時間、$O(N)$ 空間。

<a id="text-least-palindromic-rearrangement-above-comparison-word"></a>

## 独立に与えた比較語より大きい最小の回文並べ替えを求める

同長の文字列 $S,T$ に対し、$S$ の全ての文字を使う回文のうち、$T$ より辞書順で厳密に大きい最小のものを求める。

- **API:** `least_palindromic_bag_above_target(bag,target)`。バイトの辞書順。比較語は回文にも入力の並べ替えにも限らない。
- **根拠:** 左半分の個数と中心は頻度から定まる。比較語の左と一致する最長の接頭辞を作り、全文を超えられなければ右から初めて増やせる桁を増やし、残りは昇順に埋めて反射する。
- **計算量:** $O(256N+256)$ 時間、$O(N+256)$ 空間。

<a id="text-largest-divisible-decimal-palindrome"></a>

## 指定桁数の回文で与えた法の倍数となる最大のものを求める

正整数NとKを与える。先頭が0でなく、十進表記がちょうどN桁の回文で、Kの倍数となる最大のものを求める。

- **API:** `largest_divisible_decimal_palindrome(n,k)`。最大の十進表記または不存在。入力は $1\le N\le10^6$、$1\le K\le10^5$、剰余表は1,600万要素まで。
- **根拠:** 外側からi番目の桁dは対称位置と合わせて既知の重みをもつ（中央は一度だけ）。未決定の桁で作れる剰余の集合を内側から表にして、残りで必要な剰余を実現できる最大のdを順に採用する。辞書順最初の差が数値順を決める。
- **計算量:** $O(NK)$ 時間・空間。
- **出典:** [LC3260](https://leetcode.com/problems/find-the-largest-palindrome-divisible-by-k/)。

## 使用例

~~~cpp
#include "daily/string/WordMorphismsAndCutProfiles.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(largest_divisible_decimal_palindrome(3,5)==std::optional<std::string>("595"));
    std::array<unsigned,26> widths{}; widths[0]=2;
    assert(cyclic_successor_expansion_histogram("a",1,widths)[2]==1);
    assert(pack_same_ends_with_length_floor("abca").size()==1);
    assert(minimize_segment_replace_swap_reverse("abc","cba")->cost==1);
    assert(expand_novel_phrase_parse(parse_shortest_novel_phrases("aaaa"))=="aaaa");
    assert(maximum_adjacent_lcp_after_omitting_each({"aa","b","ab"})[1]==1);
    assert(ThreeKeyDisplayIndex("ab#%*").at(0)=='b');
    assert(maximize_triple_embeddings_one_insert("LT").count==1);
    assert(first_mark_round_covering_substrings(3,{1},4)==1);
    auto p=longest_balanced_ternary_factor("aabbc"); assert(p.second-p.first==4);
    assert(least_palindromic_bag_above_target("aabb","abba")=="baab");
}
~~~
