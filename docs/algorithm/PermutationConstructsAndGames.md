---
title: ピボット交換・条件付き構成・対戦ゲーム
documentation_of: ../../daily/algorithm/PermutationConstructsAndGames.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationConstructsAndGames.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(permutation_from_complete_pair_order({ {0,1},{1,0} })==std::vector<int>({0,1}));
    assert(lex_max_stack_sortable_completion(5,{2,1,0})==std::vector<int>({2,1,0,4,3}));
    assert(maximize_alternating_and_or_fold(8).value==15);
    assert(minimum_excluded_pivot_sort_plan({1,0,2,4,3}).size()==1);
}
~~~

<a id="synchronous-pivot-block-swap-sort-two-permutations"></a>

## L x R→R x L を同時適用して二順列を恒等置換にする手順

長さN,Mの置換 P,Q に対し、各列で独立にピボットxを選び L x R を R x L に変え、両列を必ず同時に操作する。両方を恒等置換にする手順を求める。

`synchronous_pivot_block_swap_sort(a,b)`：各手の2ピボット添字または nullopt（不可能）。最少手数は要求しない。

列の前に番兵を置いた円環を考えると、ピボット操作は番兵と選択値の交換後に番兵の次から読むことに等しい。番兵と任意値の交換で、未確定位置のサイクルを1つずつ処理すれば線形手数で各列を整列できる。逆操作を足して2手ずつ延長可能。奇数長の列なら左単位回転を長さ回行うことで奇数手延長も可。偶数長では1手が奇置換なので、両方偶数長かつ元置換の符号が異なる場合のみ不可。時間・空間 $O(N+M)$。[CF1882 E1](https://codeforces.com/problemset/problem/1882/E1)。

<a id="permutation-from-complete-pair-order-matrix"></a>

## 値対の出現順を符号化した行列から置換

相異値0,…,N−1の全ペアについて、小さい方が置換中で先に現れるかを対称0/1行列で指定する。整合する置換を構成する。

`permutation_from_complete_pair_order(edge)`：具体的な置換または nullopt。行列は対称、対角0。

各値について先行する他値の数を全ペア比較から集計する。その個数が置換内位置であり、一意の0,…,N−1になれば全比較が整合する。完全有向比較グラフの入次数が相異なる場合は入次数0の頂点が全てに先行し、除去して帰納的に全順序となる。時間 $O(N^2)$、追加空間 $O(N)$。[CF2056 B](https://codeforces.com/problemset/problem/2056/B)。

<a id="ascending-versus-descending-unlock-permutation-game"></a>

## 位置固定解除ゲームの昇順対降順の勝敗

置換 P の全位置を最初に固定する。各手で1位置の固定を解除、解除済み位置だけ自由に再配置、または手をパスできる。先手は昇順、後手は降順を完成させれば勝ち。最適プレイの勝敗・引分を求める。

`ascending_descending_unlock_game(p)`：ascending, descending, draw のいずれか。初期が既に目標ならその側が勝ち。

昇順だけで誤位置の数をa、降順だけをb、両方をcとする。先手はa+c≤bなら必要解除を全て自分で済ませ、後手が専用b位置を解除・再配置する前に勝つ。後手はb+c<aなら対称に勝つ。それ以外の各手番は自分専用位置の解除だけを先に進めることで、相手が共通cまで解除して勝とうとすると自分も先に完成できる。よって両者勝利を防げ、引分。時間 $O(N)$、空間 $O(N)$（置換検査込み）。[CF1772 E](https://codeforces.com/problemset/problem/1772/E)。

<a id="parity-pair-copy-sort-plan"></a>

## 和の偶奇で片方の値をコピーする整列手順

整数列 A に対して i<j を選び、和が奇数なら右項を左項の値に、偶数なら左項を右項の値に代入する。高々N手で非減少になる操作列を求める。

`parity_pair_copy_sort_plan(a)`：具体的な(i,j)列（最少手数は要求しない）。

両端を1手で等値にする。その間の任意値xが端値と同じ偶奇なら右端との偶数和操作、異なるなら左端との奇数和操作で、端値を変えずxを等値化できる。全要素が同じになり整列。操作数高々N−1。時間・空間 $O(N)$。[CF1733 C](https://codeforces.com/problemset/problem/1733/C)。

<a id="permutation-with-few-pairwise-coprime-triples"></a>

## 相互素な連続3項が高々6個の置換

長さNの置換で、連続3値のすべての2値が互いに素となる区間を高々6個にする配置を求める。

`permutation_with_few_coprime_triples(n)`：置換（API値に1を足して条件を確認）。1≤N≤200000。

偶数は共通因子2、奇数は最小素因子ごとにまとめる。2個以上の群はそのまま連結でき、各群内および2群境界の長さ3窓には同群の2値が含まれる。孤立素数と1は偶数2個ずつの間に1個ずつ入れる。孤立群数は1+√Nより大きい素数の個数以下。N≥3000なら210と互いに素な剰余類48個による上界 $48N/210+53$ が偶数ペア数以下、N<3000の有限範囲は篩で孤立数が偶数ペア数+3以下と検査できる。余る高々3個を隣接させても境界の悪い窓は高々6個。時間 $O(N\log\log N)$、空間 $O(N)$。[CF2171 E](https://codeforces.com/problemset/problem/2171/E)。

<a id="lex-max-stack-sortable-prefix-completion"></a>

## 固定接頭辞から辞書最大のスタック整列可能置換

長さNの置換の接頭辞が完全指定されている。入力先頭をスタックに積む、最上段を出力する操作で昇順出力可能な置換へ、接尾辞を辞書順最大に補完する。

`lex_max_stack_sortable_completion(n,prefix)`：具体的な置換または nullopt。

出力可能な最小値は毎回すぐ取り出してよい。残るスタックは下から厳密降順でなければならず、その上に置ける次値は最上段より小さい未使用値に限られる。従ってその最大値を選ぶ。空スタックなら全未使用値中最大。各段階で未使用の最小値は必要なら最上段未満に存在するので、この降順不変条件を維持して最後まで補完できる。順序付き集合で実装。時間 $O(N\log N)$、空間 $O(N)$。[CF911 E](https://codeforces.com/problemset/problem/911/E)。

<a id="construct-permutation-with-two-allowed-cycle-lengths"></a>

## 各サイクル長が指定2種類の置換を構成

N と正整数A,B に対し、全ての置換サイクル長がAまたはBとなる置換を求める。

`permutation_cycles_of_two_lengths(n,a,b)`：置換または nullopt。

存在条件は非負整数x,yが $Ax+By=N$ を満たすこと。xを0,…,N/Aで列挙し、残りがBで割り切れる場合に対応する長さの連続ブロックごとに単位循環を作る。時間 $O(N)$、出力空間 $O(N)$。[CF932 C](https://codeforces.com/problemset/problem/932/C)。

<a id="maximize-alternating-and-or-permutation-fold"></a>

## AND/OR交互畳み込み最大置換

1,…,N の置換を順に読み、初期値0へ奇数番手はビットAND、偶数番手はビットORする。最終値を最大化する置換を求める。

`maximize_alternating_and_or_fold(n)`：最大値と達成置換（値1始まり）。

Nが奇数なら最後はANDなので上限N、末尾3,1,N−1,Nでその値を達成する。Nが偶数なら $H=2^{\lfloor\log_2 N\rfloor}$ として上限2H−1。N>Hなら末尾H+1,H,H−1、N=Hなら末尾3,1,N−2,N−1,Nで達成。残る値は任意順で先頭に置ける。N≤4のみ全探索。時間・空間 $O(N)$。[CF2035 C](https://codeforces.com/problemset/problem/2035/C)。

<a id="geometric-scaling-increasing-window-count-profile"></a>

## 等比スケールで増加する全窓幅別個数

整数列Aの各幅kの窓について、窓内相対位置jの値に正整数Rのj乗を掛けた列が狭義増加になる窓の数を求める。

`geometric_increasing_window_counts(a,ratio)`：各幅1,…,Nの個数。R既定2。

隣接比較は共通正因子を消せて $A_i<R A_{i+1}$ と同値。この条件を満たす極大連続ブロックの長さLを数える。幅kには max(L−k+1,0) 個寄与するため、長さヒストグラムの接尾辞和を2回計算する。累乗の巨大値は生成不要。時間・空間 $O(N)$。[CF1692 G](https://codeforces.com/problemset/problem/1692/G)。

<a id="construct-longest-xor-step-gray-permutation"></a>

## 許可XOR差で全2冪連続値を巡る最大置換

非負整数集合 S に対し、隣接値XORが必ずSに属する0,…,2^B−1の置換で最大のBと配置を求める。

`longest_allowed_xor_gray_permutation(allowed,max_bits)`：最大域の配置。出力ビット上限は既定20、最大24（必要域が上限超なら例外）。

Bビット領域内の移動に使えるのはSの2^B未満の値だけ。全域へ行ける必要条件はそれらのGF(2)基底階数がB。逆に独立な元許可値B個を通常の反射Grayコードの各ビットへ割り当ててXOR合成すれば、隣接差は1基底値で全域が一度ずつ現れる。ビット長ごとに基底へ追加し、階数が長さと一致する最大Bの基底を選ぶ。時間 $O(WN+2^B)$、空間 $O(N+2^B)$（W≤32）。[CF1163 E](https://codeforces.com/problemset/problem/1163/E)。

<a id="minimum-sort-around-excluded-pivot"></a>

## 指定1点以外の左右を同時sortする最少手

N≥3 の置換 P に対し、ピボットkを選んでその位置を除く左側・右側をそれぞれ昇順整列する。全体を整列する最少回数を求める。

`minimum_excluded_pivot_sort_plan(p)`：選ぶピボットの列（長さが最少回数）。

恒等なら0手。1手で可能なのはP[k]=kかつ左最大がk−1の場合。そうでなければ先頭値が最大でないなら先頭→末尾を軸、末尾値が最小でないなら末尾→先頭を軸とする2手で可。両端が逆極値なら、1手目のどの軸でも2手目の正位置かつ左右分離条件を達成できない。先頭→末尾→先頭の3手で整列できる。時間・空間 $O(N)$（置換検査込み）。[ARC181 A](https://atcoder.jp/contests/arc181/tasks/arc181_a)。
