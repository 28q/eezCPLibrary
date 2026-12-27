---
title: 固定形式の構文木・文字位置の移動と記録の再生
documentation_of: ../../daily/string/FixedTextParsersAndReplay.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-scan-nested-groups-with-cancellable-garbage-runs"></a>

## 取消し付きの雑音を含む入れ子グループを数える

波括弧のグループはコンマ区切りの子グループまたは山括弧の雑音を含む。雑音中の感嘆符は次の一字を無効にする。グループ総数・深さの和・実際の雑音文字数を求める。

- **API:** `scan_groups_with_cancelled_garbage(s)`。単独の根グループを要求。空の項目・不整合な区切りは例外。長さ10億以下。
- **根拠:** 雑音の内側と外側で括弧の役割を切り替え、取消しは必ず次の一字だけ消費する。外側のスタックには次に子を置けるかを保持し、開く度にその深さを加える。
- **計算量:** $O(N)$ 時間、深さDで $O(D)$ 空間。

<a id="text-compare-nested-integer-packets-with-singleton-promotion"></a>

## 整数を一要素リストに昇格させる規則で入れ子列を比較する

非負整数またはそれらの入れ子リスト二つを与える。整数同士は数値順、リスト同士は辞書順、型が異なるとき整数を一要素リストとして昇格した比較結果を求める。

- **API:** `compare_nested_integer_packets(a,b)`。空白なし、深さ256以下。整数の桁数に固定幅制限はない。
- **根拠:** 構文を木に読み、一方の整数が他方のリストと比較される間だけ仮想一要素列と見る。最初の非等価な子が全体を決め、全て共通なら長さの大小で決まる。
- **計算量:** 両入力の総長Nで $O(N)$ 時間・空間。

<a id="text-decode-and-requote-literal-hexadecimal-byte-escapes"></a>

## 引用符付きバイト列を復元し元のソース自体を再引用する

二重引用符の内部で、引用符・逆斜線のエスケープと2桁16進エスケープだけを許す。実際のバイト列と、元ソース全体を値として表す新たなソースを求める。

- **API:** `measure_and_requote_hex_byte_literal(s)`。不完全な16進数や未対応エスケープは例外。NULもデータとして返す。
- **根拠:** 各通常字または完全なエスケープは一つのバイトに対応し、前から一意に消費できる。再引用は元表記の引用符と逆斜線を一字ずつ保護して外側の引用符を足す。
- **計算量:** $O(N)$ 時間・出力空間。

<a id="text-measure-expansion-of-length-delimited-source-markers"></a>

## 元の文字数を指定する繰り返し印の展開長を展開せず求める

入力中の(AxB)は次のA個の元文字をB回繰り返す。対象区間をそのまま使う形式と、その中も解釈する再帰形式の展開長を求める。

- **API:** `expanded_size_of_source_span_markers(input,recursive)`。空白を除いたソース文字数が幅。A,Bは非負64ビット。幅が親区間を越えれば例外。
- **根拠:** 再帰形式では元文字の終了位置ごとにフレームを積み、子区間の展開長に倍率を掛けて親へ戻す。区間が指数長に展開しても内容は一度だけ走査し、0倍の中の長さ超過は外に伝えない。
- **計算量:** $O(N)$ 時間、空白を除いた入力とスタックに $O(N)$ 空間。

<a id="text-aggregate-directory-sizes-from-repeated-textual-listings"></a>

## 同じファイルを重複計上せず一覧記録からディレクトリ容量を集計する

現在位置の移動と、ファイル・ディレクトリの一覧記録を与える。同じ内容の再掲を一度だけ数え、各部分木のファイル容量合計を求める。

- **API:** `LiteralDirectoryListing l; l.to_root(); l.up(); l.enter(name); l.directory(name); l.file(name,bytes); l.totals()`。実ファイルにはアクセスしない。親と名前で識別し、同一ファイルの矛盾したサイズ・同名衝突・総量超過は例外。
- **根拠:** 親ごとに名前の表を持ち、既存項目を再加算しない。子の登録番号は親より後なので、逆順に直接容量を親へ加えれば子孫を一度ずつ集約する。
- **計算量:** 記録数Q、登録数V、最大名長Lで入力操作 $O(QL\log(V+1))$、集約 $O(V)$ と名称の複写。

<a id="text-translate-decimal-digits-to-and-from-braille-cells"></a>

## 十進数字と3行2列の点字セルを相互変換する

十進数字の標準的な数字セル一つ、または隆起点の配置を与える。対応する3行2列の点字または十進数字を求める。

- **API:** `decimal_braille_cell(c); read_decimal_braille_cell(cell)`。競技問題の数字セルのみ。数符や文章の点訳は対象外。
- **根拠:** 十種の異なるセルと数字を一対一に表で対応付け、逆向きは配置全体の一致を検査する。
- **計算量:** 1セル $O(1)$ 時間・空間。

<a id="text-make-palindrome-by-mirroring-interior-end-segments"></a>

## 端の一字を除いた鏡写し追記で任意の語を三手以内で回文にする

長さ3以上の語に対し、内部位置を一つ選び、左端または右端そのものを含めず選択位置までの部分を逆順でその側に足せる。三手以内で回文にする位置と側を求める。

- **API:** `make_palindrome_with_inner_endpoint_mirrors(s); apply_endpoint_mirror_step(s,step)`。各手の添字はその時点の0始まりで両端そのものは選べない。最少手数とは限らない。
- **根拠:** すでに回文なら空手順。その他は1始まりでR(N−1),L(N),L(2)を順に使う。元語をa・U・z・bと書けば最初にzが末尾に加わり、次にb・z・rev(U)が先頭に、最後にzが先頭に加わるので中央aの両側が逆順で一致する。
- **計算量:** 手順決定 $O(N)$ 時間・$O(1)$ 補助空間、3手の再生と出力も $O(N)$。

<a id="text-repair-decimal-sum-equality-by-relocating-one-digit"></a>

## 加減算の等式を数字一字の移動で修復する

非負十進整数を加減算した二辺を等号で結んだ式を与える。既に成立するか、数字一字を別の位置に移して正しい構文と等値を得られるかを求める。

- **API:** `repair_sum_equality_by_one_digit_move(line)`。全長100以下、各整数1..10桁、0以外の先頭0禁止、単項符号や括弧はない。
- **根拠:** 各数字の削除元を選び、取り除いた後の全ての隙間に戻すと許された各移動を網羅する。左右を正確に読み直し、不完全な式・先頭0・桁数超過を棄却してから和を比較する。
- **計算量:** $O(N^3)$ 時間、$O(N)$ 補助空間。

<a id="text-sum-well-formed-short-multiply-tokens-in-noise"></a>

## 雑音文字列から短い乗算トークンだけを拾い合計する

任意の文字列から、二つの1..3桁の十進数を持つ完全一致のmul命令だけを読み、積の総和を求める。任意で有効・無効を切る二つの固定目印を使う。

- **API:** `sum_embedded_short_multiplications(s,honor_switches=false)`。空白や括弧不足を補完しない。切替はdo()とdon't()。任意コードは実行しない。
- **根拠:** 各開始位置から固定文法だけを照合する。失敗時は一字だけ進むので途中から現れる正規トークンを落とさず、成功時の内部には新たな開始語がない。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。超過は例外。

<a id="text-replay-ordered-batch-moves-of-labeled-text-stacks"></a>

## 文字ラベルの山を個別または一括で動かす記録を再生する

底から上の順の文字列で表した複数の山と、指定元から指定先へ上のK個を移す記録を与える。1個ずつ動かす場合と順序を保って一括移動する場合の最終状態を求める。

- **API:** `replay_labeled_batch_stack_moves(stacks,moves,preserve_order)`。指示は事前に与えられ、計画探索はしない。同じ山への移動は無変化、個数が足りなければ例外。
- **根拠:** 元の末尾K字が動く項目そのもの。一括ならそのまま、単品なら逆順に先の末尾へ付け、元を短くする。各手でラベルの順序を正確に保つ。
- **計算量:** 入力ラベル数L・記録数Q・動いた個数の和Tで償却 $O(L+Q+T)$ 時間、状態と出力 $O(L)$ 空間。

## 使用例

~~~cpp
#include "daily/string/FixedTextParsersAndReplay.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(compare_nested_integer_packets("[[2]]","2")==0);
    assert(expanded_size_of_source_span_markers("X(8x2)(3x3)ABCY",true)==20);
    const auto r=repair_sum_equality_by_one_digit_move("24=55-13");
    assert(r.status==DigitMoveEquationStatus::repaired);
}
~~~
