---
title: 整数ハンドルで編集する双方向リスト
documentation_of: ../../daily/data-structure/IndexedLinkedList.hpp
---

相異なる整数ハンドルを並べた列と、要素の前後への挿入・削除・移動が与えられる。
各操作後に、指定したハンドルの隣接要素や列の順序を求める。

## API

- `IndexedLinkedList(capacity,initial)`：$0$ 以上 `capacity` 未満のハンドルを用意する。`initial` の既定値は空。
- `push_front(i)`、`push_back(i)`、`insert_before(pos,i)`、`insert_after(pos,i)`：未挿入のハンドルを指定箇所へ入れる。
- `erase(i)`：指定ハンドルを取り除く。取り除いたハンドルは再挿入できる。
- `move_before(pos,i)`、`move_after(pos,i)`：リスト内の一要素を指定要素の前後へ移す。
- `reverse()`：全体の見かけの順を反転する。`rotate_to(i)`：循環順は変えずに指定ハンドルを先頭にする。
- `first()`、`last()`、`next(i)`、`previous(i)`：端と隣接ハンドル。端から反対側には循環しない。`reverse` 後は、挿入・移動の前後と回転先も反転した見かけの順序で解釈する。有効だが未挿入のハンドルや端で隣接がなければ `nullopt`。
- `size()`、`empty()`、`contains(i)`、`capacity()`、`materialize()`：長さ、空判定、存在判定、容量、現在の順序の復元。

操作の引数は位置の順位ではなく、移動や再挿入で変わらないハンドル。
挿入・削除・move・rotate_to は順序や所属が変われば真。挿入済みハンドルの再挿入や、挿入位置を指定するハンドル自体が列にない場合などは変更なしで `false`。
自己への移動、すでに目的位置にある移動、先頭への rotate_to も変更なしで false。
範囲外の番号は不在ではなく `std::out_of_range`。二つのハンドルを受け取る操作は、どちらかが未挿入でも両方の番号を検査する。初期列に同じハンドルを複数置くと std::invalid_argument。
[ABC344 E](https://atcoder.jp/contests/abc344/tasks/abc344_e) のように要素の実値が疎な場合、別に値から整数ハンドルへの対応を持つ。

## 計算量

容量 $N$ に対して構築・領域 $O(N+1)$（番兵を一つ使用）。各編集や隣接照会は $O(1)$ で、編集時の動的割り当てはない。
全体の復元は現在長 $M$ に対して時間・出力領域 $O(M+1)$。結果は現在の向きで並ぶ所有配列。
各ハンドルは 32 ビットの前後リンクを二つ持つ。容量は `2^32-1` 未満。超過は `std::length_error`。範囲外のハンドルは例外を投げる。順位による照会は行わない。
