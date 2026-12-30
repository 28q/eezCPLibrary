---
title: 括弧列の経路・回転変換・辞書文字列連結
documentation_of: ../../daily/string/BracketWalksAndLiteralAssembly.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-maintain-valid-dyck-walk-on-bracket-line"></a>

## 括弧列を往復して正しい語を読めるか一文字更新ごとに判定する

括弧列の先頭から隣接位置間を移動して末尾へ至る。開始・終了を含む訪問文字を順に読むと正しい括弧語になる歩行の存在を、点反転ごとに求める。

- **API:** `DynamicDyckWalkOnWord(s); flip(i); possible()`。同じ位置や辺を複数回通れる。空列は開始位置がなく不可。
- **根拠:** 長さは偶数、両端は開・閉が必要。隣接同字対がなければそのまま歩く。あれば最初が開開、最後が閉閉でなければ、交互しかない前後から進むと負の深さになる。逆にこれら二辺で往復し、中央で必要な偶数の深さを積み最後に消費すればよい。
- **計算量:** 構築 $O(N\log N)$、更新 $O(\log N)$、照会 $O(1)$、空間 $O(N)$。

<a id="text-sum-all-factor-costs-to-balance-by-right-rotation-or-insertion"></a>

## 各部分括弧語を一区間右回転または挿入で整える費用を合計する

括弧列の各非空区間を独立に取り出す。任意区間の一つ右への巡回移動または一字挿入を一手として、正しい括弧語にする最少手数を全区間について合計する。

- **API:** `sum_balancing_costs_by_rotations_or_insertions(s)`。厳密な64ビット和を保証する上限は百万字。
- **根拠:** 未対応の閉・開がそれぞれc,o個なら一手で各々高々一個減る。後ろの未対応開を未対応閉の前に移すと両方一個減り、片側だけなら挿入で埋まる。従って費用はmax(c,o)、接頭高では両端高の最大から内部最小を引いた値。全ての両端最大は高さ頻度から、区間最小の総和は単調スタックで求める。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-assemble-target-from-multiple-source-factors-at-least-two"></a>

## 辞書の長さ2以上の部分文字列から目標文字列を構成

参照語集合の連続部分語で長さ2以上のものを何度でも使える。目標語をそれらに分け、各片に対応する出典語と位置を返す。

- **API:** `spell_by_multiword_factors_of_length_at_least_two(words,target)`。証拠で返す片は2字か3字。片数の最小化はしない。
- **根拠:** 全ての2以上の整数は2と3の和であり、一つの参照片を同じ語の内部でさらに細分できる。従って長さ2と3だけの辞書で接頭到達性を判定すれば必要十分。
- **計算量:** 総出典長L・目標長M・異なる2/3字片数Dで $O((L+M)\log(D+1))$ 時間、$O(D+M)$ 空間。

<a id="text-find-letter-permutation-bounding-entire-relabelled-word"></a>

## 語全体の辞書順が上下限の間に入る文字置換を求める

先頭K英字を一対一に置き換える。元語をこの置換で写した語が、指定した辞書順の閉区間に入るような置換表を一つ求める。

- **API:** `relabel_word_into_lexicographic_interval(s,lo,hi,alphabet)`。等長三語、0≤K≤26。上限未満が強制されるのではなく両端を許す。
- **根拠:** 下限と同じ接頭辞を可能な限り保ち、上に分岐できた最新の位置の部分対応を記憶する。その位置で最小の上方向を選び、未割当文字は以後の初出順に最小値を付けると、下限以上の最小の像を得る。最後に上限と比較する。
- **計算量:** $O(KN+K)$ 時間、像を含め $O(N+K)$ 空間。

<a id="text-shorten-by-repainting-and-merging-equal-letter-pairs"></a>

## 隣接等字2文字を任意1文字に縮約する最短文字列

隣接する同字対を任意の一文字に置き換えられる。達成可能な最短長と、そこまでの具体的な操作列を求める。

- **API:** `shortest_by_equal_pair_repaint_merge(s,final_letter)`。初めから同字対がないときは操作なし。操作できる非空語は指定の一文字にできる。
- **根拠:** 最初の同字対を見つけ、この対を隣にある字と同じ字へ合成すると次の同字対が得られる。左側を吸収し切ってから右側を吸収すれば一字まで達する。非空語は空にできないので最適。
- **計算量:** $O(N)$ 時間、手順出力 $O(N)$ 空間。

<a id="text-least-word-after-exactly-k-reverse-or-mirror-append-steps"></a>

## 全文反転・逆順追記をちょうど K 回行う辞書順最小列

各手で全語を反転するか、現在語の末尾にその逆順を追加する。厳密にK回後の語で辞書順最小なものを、巨大な反復を展開せず求める。

- **API:** `least_word_after_exact_reversals_or_mirror_appends(w,moves)`。Kは非負のuint64。元問題の偶数Kに限らず奇数も扱う。
- **根拠:** 一回でも追記した後は回文で、反転しても同じ、さらに追記すれば既存語の後ろに同じ語が続くだけ。追記なしの場合と、逆向きから一回だけ追記した場合を比較すれば十分。K=1でも逆向きはこの式の中で初期語に一致する。
- **計算量:** $O(N)$ 時間・空間、Kによらない。

<a id="text-insert-one-key-to-maximize-neighbor-transition-typing-score"></a>

## 隣接文字の一致・不一致得点を最大化する一文字挿入

先頭は2点、以降は直前と異なる文字なら2点、同じ文字なら1点とする。許可文字集合から1文字を選び任意位置に挿入して、総得点を最大化する。

- **API:** `maximize_typing_transitions_by_one_insertion(s,allowed)`。元語の両端にも挿入できる。辞書に照会しない固定のキーストローク得点。
- **根拠:** 挿入で変わるのは元の隣接辺一本と新しい二辺だけ。両端と空語は対応する片側の差分を使い、全ての候補を列挙する。
- **計算量:** 許容字数Aで $O(N+(N+1)A)$ 時間、$O(1)$ 補助空間。

<a id="text-profile-word-runs-by-nested-parenthesis-depth"></a>

## 括弧の深さごとに単語数と最長語長を求める

英字・下線・対応する丸括弧からなるテキストを与える。各深さにある極大な英字列の個数と最大長を求める。

- **API:** `word_runs_by_parenthesis_depth(s)`。元問題より深い入れ子も扱う。不対応括弧と対象外文字は例外。
- **根拠:** 英字の連続を一語としてその時の深さに加え、左右括弧で深さを増減し、下線は区切りとする。未対応の閉じ括弧と最後に残る深さは不正を証明する。
- **計算量:** $O(N)$ 時間、最大深さDで $O(D+1)$ 空間。

<a id="text-solve-even-versus-odd-substring-take-scoring-game"></a>

## 偶数長・奇数長の区間を取る交互ゲームの最適得点差を求める

先手は偶数長（空も可）、後手は奇数長の連続区間を取り、その英字順位の合計を得る。空になるまで最善に選ぶときの先手得点から後手得点を引いた値を求める。

- **API:** `even_odd_factor_take_game_margin(s)`。英小文字a～zの得点は1～26。空入力は0。
- **根拠:** 偶数長なら先手が全部を取る。奇数長なら先手の最初の手の後ろに奇数長の残りがあり後手が全部取れる。残りには元の左右端の少なくとも一方が含まれるので、価値が小さい端だけを残すのが最適。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-erase-selected-first-occurrences-to-reach-target"></a>

## 選択文字の最左出現の削除による目標部分列への到達判定

毎回一種類の文字を選び、現在語でその最左の一個を消す。指定した目標語を残せるか判定し、可能なら元の削除添字を実行順に返す。

- **API:** `erase_chosen_letters_first_occurrences(s,target)`。同じ字が複数あればどれを消すかは選べない。
- **根拠:** 各字の削除個数は元と目標の個数差で一意。前からその個数だけ取り除き、残る文字順が目標と一致するか検査する。異なる字の削除順は影響しない。
- **計算量:** $O(N+M)$ 時間、$O(256)$ 補助空間と削除列。

## 使用例

~~~cpp
#include "daily/string/BracketWalksAndLiteralAssembly.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    DynamicDyckWalkOnWord walk("()()");
    assert(walk.possible());
    assert(sum_balancing_costs_by_rotations_or_insertions("())")==6);
    assert(shortest_by_equal_pair_repaint_merge("abbaa",'x').length==1);
    assert(erase_chosen_letters_first_occurrences("abac","bac"));
}
~~~
