---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/palindrome_deque.cpp
    title: tests/palindrome_deque.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-string/yosupo-palindromes-in-deque.test.cpp
    title: verify/verify-yosupo-string/yosupo-palindromes-in-deque.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/string/PalindromeDeque.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/string/PalindromeDeque.hpp
  bundledCode: "#line 2 \"fast/string/PalindromeDeque.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/string/PalindromeDeque.hpp.html\n\
    \n#include <algorithm>\n#include <array>\n#include <climits>\n#include <deque>\n\
    #include <stdexcept>\n\nnamespace eez::fast {\n\n// Double-ended palindromic tree.\
    \ End 0 reads from the back, 1 from the front.\n// A surface is not a proper prefix\
    \ or suffix of any longer palindrome occurrence.\ntemplate<int Sigma = 26>\nclass\
    \ PalindromeDeque {\n    static_assert(1 <= Sigma && Sigma <= 256);\n\n    struct\
    \ Node {\n        std::array<int, Sigma> child{}, quick{};\n        int length\
    \ = 0, link = 0, inner = 0, depth = 0;\n        int heads = 0, incoming = 0;\n\
    \    };\n    struct Cell {\n        int c;\n        int surface[2]{};\n    };\n\
    \n    // 0 = empty, 1 = imaginary root, also the fallback for quick links.\n \
    \   std::deque<Node> tree_;\n    std::deque<Cell> text_;\n    std::deque<int>\
    \ freq_{0};\n    long long occurrences_ = 0;\n    int free_ = 0, distinct_ = 0,\
    \ longest_ = 0;\n\n    Cell& at(int i, int end) { return text_[end ? i : size()-1-i];\
    \ }\n    int outer(int end) const {\n        if (text_.empty()) return 0;\n  \
    \      return (end ? text_.front() : text_.back()).surface[end];\n    }\n    int\
    \ allocate() {\n        if (!free_) {\n            tree_.emplace_back();\n   \
    \         return int(tree_.size())-1;\n        }\n        int x = free_;\n   \
    \     free_ = tree_[x].inner;\n        tree_[x] = Node{};\n        return x;\n\
    \    }\n\n    void push(int c, int end) {\n        if (c < 0 || c >= Sigma) throw\
    \ std::out_of_range(\"PalindromeDeque character\");\n        if (size() >= INT_MAX-2)\
    \ throw std::length_error(\"PalindromeDeque size\");\n        int t = outer(end);\n\
    \        int k = tree_[t].length;\n        if (k == size() || at(k,end).c != c)\
    \ t = tree_[t].quick[c];\n        if (size()+1 == int(freq_.size())) freq_.push_back(0);\n\
    \        if (end) text_.push_front(Cell{c});\n        else text_.push_back(Cell{c});\n\
    \        int x = tree_[t].child[c];\n        if (!x) {\n            try {\n  \
    \              x = allocate();\n            } catch (...) {\n                if\
    \ (end) text_.pop_front();\n                else text_.pop_back();\n         \
    \       throw;\n            }\n            Node& q = tree_[x];\n            tree_[t].child[c]\
    \ = x;\n            q.inner = t;\n            q.length = tree_[t].length + 2;\n\
    \            int p = q.length == 1 ? 0 : tree_[tree_[t].quick[c]].child[c];\n\
    \            q.link = p;\n            q.depth = tree_[p].depth + 1;\n        \
    \    // Longest proper palindromic suffix with predecessor c, for each c.\n  \
    \          q.quick = tree_[p].quick;\n            q.quick[at(tree_[p].length,end).c]\
    \ = p;\n            ++tree_[p].incoming;\n            ++distinct_;\n         \
    \   ++freq_[q.length];\n            longest_ = std::max(longest_, q.length);\n\
    \        }\n        Node& q = tree_[x];\n        ++q.heads;\n        occurrences_\
    \ += q.depth;\n        int p = q.link, l = tree_[p].length;\n        // Only the\
    \ longest proper border at the far end can lose surface status.\n        if (l\
    \ && at(q.length-l,end).surface[end] == p)\n            at(q.length-l,end).surface[end]\
    \ = 0;\n        at(q.length-1,end).surface[1-end] = x;\n        at(0,end).surface[end]\
    \ = x;\n    }\n    void pop(int end) {\n        if (text_.empty()) throw std::out_of_range(\"\
    PalindromeDeque empty\");\n        int x = outer(end), c = at(0,end).c;\n    \
    \    Node& q = tree_[x];\n        int p = q.link, l = tree_[p].length;\n     \
    \   int& far = at(q.length-1,end).surface[1-end];\n        if (l && !at(q.length-l,end).surface[end])\
    \ {\n            far = p;\n            at(q.length-l,end).surface[end] = p;\n\
    \        } else far = 0;\n        if (end) text_.pop_front();\n        else text_.pop_back();\n\
    \        occurrences_ -= q.depth;\n        // Occurrences = sum of heads in the\
    \ suffix-link subtree, in either direction.\n        if (--q.heads == 0 && !q.incoming)\
    \ {\n            --tree_[p].incoming;\n            tree_[q.inner].child[c] = 0;\n\
    \            --distinct_;\n            --freq_[q.length];\n            while (longest_\
    \ && !freq_[longest_]) --longest_; // interior survives\n            q.inner =\
    \ free_;\n            free_ = x;\n        }\n    }\n\npublic:\n    PalindromeDeque()\
    \ : tree_(2) {\n        tree_[1].length = -1;\n        tree_[0].quick.fill(1);\n\
    \        tree_[1].quick.fill(1);\n    }\n    void push_back(int c) { push(c,0);\
    \ }\n    void push_front(int c) { push(c,1); }\n    void pop_back() { pop(0);\
    \ }\n    void pop_front() { pop(1); }\n    int size() const { return int(text_.size());\
    \ }\n    int distinct() const { return distinct_; }\n    int longest() const {\
    \ return longest_; }\n    int prefix() const { return tree_[outer(1)].length;\
    \ }\n    int suffix() const { return tree_[outer(0)].length; }\n    int prefix_count()\
    \ const { return tree_[outer(1)].depth; }\n    int suffix_count() const { return\
    \ tree_[outer(0)].depth; }\n    long long occurrences() const { return occurrences_;\
    \ }\n};\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/string/PalindromeDeque.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/string/PalindromeDeque.hpp.html\n\n\
    #include <algorithm>\n#include <array>\n#include <climits>\n#include <deque>\n\
    #include <stdexcept>\n\nnamespace eez::fast {\n\n// Double-ended palindromic tree.\
    \ End 0 reads from the back, 1 from the front.\n// A surface is not a proper prefix\
    \ or suffix of any longer palindrome occurrence.\ntemplate<int Sigma = 26>\nclass\
    \ PalindromeDeque {\n    static_assert(1 <= Sigma && Sigma <= 256);\n\n    struct\
    \ Node {\n        std::array<int, Sigma> child{}, quick{};\n        int length\
    \ = 0, link = 0, inner = 0, depth = 0;\n        int heads = 0, incoming = 0;\n\
    \    };\n    struct Cell {\n        int c;\n        int surface[2]{};\n    };\n\
    \n    // 0 = empty, 1 = imaginary root, also the fallback for quick links.\n \
    \   std::deque<Node> tree_;\n    std::deque<Cell> text_;\n    std::deque<int>\
    \ freq_{0};\n    long long occurrences_ = 0;\n    int free_ = 0, distinct_ = 0,\
    \ longest_ = 0;\n\n    Cell& at(int i, int end) { return text_[end ? i : size()-1-i];\
    \ }\n    int outer(int end) const {\n        if (text_.empty()) return 0;\n  \
    \      return (end ? text_.front() : text_.back()).surface[end];\n    }\n    int\
    \ allocate() {\n        if (!free_) {\n            tree_.emplace_back();\n   \
    \         return int(tree_.size())-1;\n        }\n        int x = free_;\n   \
    \     free_ = tree_[x].inner;\n        tree_[x] = Node{};\n        return x;\n\
    \    }\n\n    void push(int c, int end) {\n        if (c < 0 || c >= Sigma) throw\
    \ std::out_of_range(\"PalindromeDeque character\");\n        if (size() >= INT_MAX-2)\
    \ throw std::length_error(\"PalindromeDeque size\");\n        int t = outer(end);\n\
    \        int k = tree_[t].length;\n        if (k == size() || at(k,end).c != c)\
    \ t = tree_[t].quick[c];\n        if (size()+1 == int(freq_.size())) freq_.push_back(0);\n\
    \        if (end) text_.push_front(Cell{c});\n        else text_.push_back(Cell{c});\n\
    \        int x = tree_[t].child[c];\n        if (!x) {\n            try {\n  \
    \              x = allocate();\n            } catch (...) {\n                if\
    \ (end) text_.pop_front();\n                else text_.pop_back();\n         \
    \       throw;\n            }\n            Node& q = tree_[x];\n            tree_[t].child[c]\
    \ = x;\n            q.inner = t;\n            q.length = tree_[t].length + 2;\n\
    \            int p = q.length == 1 ? 0 : tree_[tree_[t].quick[c]].child[c];\n\
    \            q.link = p;\n            q.depth = tree_[p].depth + 1;\n        \
    \    // Longest proper palindromic suffix with predecessor c, for each c.\n  \
    \          q.quick = tree_[p].quick;\n            q.quick[at(tree_[p].length,end).c]\
    \ = p;\n            ++tree_[p].incoming;\n            ++distinct_;\n         \
    \   ++freq_[q.length];\n            longest_ = std::max(longest_, q.length);\n\
    \        }\n        Node& q = tree_[x];\n        ++q.heads;\n        occurrences_\
    \ += q.depth;\n        int p = q.link, l = tree_[p].length;\n        // Only the\
    \ longest proper border at the far end can lose surface status.\n        if (l\
    \ && at(q.length-l,end).surface[end] == p)\n            at(q.length-l,end).surface[end]\
    \ = 0;\n        at(q.length-1,end).surface[1-end] = x;\n        at(0,end).surface[end]\
    \ = x;\n    }\n    void pop(int end) {\n        if (text_.empty()) throw std::out_of_range(\"\
    PalindromeDeque empty\");\n        int x = outer(end), c = at(0,end).c;\n    \
    \    Node& q = tree_[x];\n        int p = q.link, l = tree_[p].length;\n     \
    \   int& far = at(q.length-1,end).surface[1-end];\n        if (l && !at(q.length-l,end).surface[end])\
    \ {\n            far = p;\n            at(q.length-l,end).surface[end] = p;\n\
    \        } else far = 0;\n        if (end) text_.pop_front();\n        else text_.pop_back();\n\
    \        occurrences_ -= q.depth;\n        // Occurrences = sum of heads in the\
    \ suffix-link subtree, in either direction.\n        if (--q.heads == 0 && !q.incoming)\
    \ {\n            --tree_[p].incoming;\n            tree_[q.inner].child[c] = 0;\n\
    \            --distinct_;\n            --freq_[q.length];\n            while (longest_\
    \ && !freq_[longest_]) --longest_; // interior survives\n            q.inner =\
    \ free_;\n            free_ = x;\n        }\n    }\n\npublic:\n    PalindromeDeque()\
    \ : tree_(2) {\n        tree_[1].length = -1;\n        tree_[0].quick.fill(1);\n\
    \        tree_[1].quick.fill(1);\n    }\n    void push_back(int c) { push(c,0);\
    \ }\n    void push_front(int c) { push(c,1); }\n    void pop_back() { pop(0);\
    \ }\n    void pop_front() { pop(1); }\n    int size() const { return int(text_.size());\
    \ }\n    int distinct() const { return distinct_; }\n    int longest() const {\
    \ return longest_; }\n    int prefix() const { return tree_[outer(1)].length;\
    \ }\n    int suffix() const { return tree_[outer(0)].length; }\n    int prefix_count()\
    \ const { return tree_[outer(1)].depth; }\n    int suffix_count() const { return\
    \ tree_[outer(0)].depth; }\n    long long occurrences() const { return occurrences_;\
    \ }\n};\n\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/string/PalindromeDeque.hpp
  requiredBy:
  - tests/palindrome_deque.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-string/yosupo-palindromes-in-deque.test.cpp
documentation_of: fast/string/PalindromeDeque.hpp
layout: document
title: "\u4E21\u7AEF\u8FFD\u52A0\u30FB\u524A\u9664\u4ED8\u304D\u6700\u9577\u56DE\u6587\
  \u90E8\u5206\u6587\u5B57\u5217\uFF08\u56DE\u6587\u6728\uFF09"
---

編集中の列の両端から文字を追加・削除し、現在の回文を集計する。例えば両端を動かす窓で、異なる回文の個数や端から始まる回文の個数を逐次管理できる。

## API

`eez::fast::PalindromeDeque<Sigma>`（既定 `Sigma=26`、コンパイル時に 1〜256）を空で構築する。文字は `[0,Sigma)` の整数に変換して渡す。

- `push_front(c)`, `push_back(c)`: 文字を追加。不正な文字は `std::out_of_range`、長さがすでに `INT_MAX-2` なら `std::length_error`。
- `pop_front()`, `pop_back()`: 文字を削除。空なら `std::out_of_range`。
- `size()`, `distinct()`: 長さ、異なる非空回文の個数。
- `prefix()`, `suffix()`, `longest()`: それぞれ最長の回文接頭辞、回文接尾辞、任意の回文部分文字列の長さ。
- `prefix_count()`, `suffix_count()`: 非空回文接頭辞・接尾辞の個数。
- `occurrences()`: 非空回文の出現総数。同じ文字列も異なる区間なら数える。型は `long long`、長さ上限から最大でも `n(n+1)/2 < 2^61`。

空の統計はすべて 0。中間位置の編集、文字列復元、各回文の個別頻度は扱わない。

```cpp
#include "fast/string/PalindromeDeque.hpp"
#include <cassert>
int main() {
    eez::fast::PalindromeDeque<2> s;
    s.push_back(1);
    s.push_front(0);
    s.push_back(0); // aba
    assert(s.distinct() == 3 && s.occurrences() == 4);
    assert(s.prefix_count() == 2 && s.longest() == 3);
    s.pop_front(); // ba
    assert(s.prefix() == 1 && s.suffix() == 1);
}
```

## 仕組みと計算量

Qisheng Wang, Ming Yang, Xinrui Zhu, [Double-Ended Palindromic Trees in Linear Time](https://arxiv.org/abs/2210.02292v3) §5.2 の surface 記録法を使う。surface は、同じ端点を共有するより長い回文に接頭辞・接尾辞として含まれない回文の**出現区間**。各位置に左・右端としての surface を高々一つずつ記録する。

追加後の最長の端回文を $$x$$、最長の真回文境界（suffix link）を $$p$$ とする。新しくできる他の端回文は $$x$$ に含まれるため surface ではない。反対側の端で隠れ得る既存の surface は $$p$$ の出現だけである。それより短い境界は既に $$p$$ に含まれている。追加では $$x$$ の両端を登録し、もう一方の重なる記録を必要な場合だけ消す。削除では $$p$$ が非空で、残る区間のその始点・終点（追加に使った向き）に代わりの surface がなければ $$p$$ を両端に復元する。競合記録がある場合は消えた端の記録だけを除去し、空の境界は復元しない。

文字ごとの direct link は「延長に必要な文字を直前に持つ最長の真回文接尾辞」を記録し、候補がなければ長さ −1 の仮想根を指す。suffix link 先の表をコピーし、その先自身に対応する一文字だけ上書きする。これで延長候補を定数回の参照で得られる。

片方向を固定すると、各端点で最長回文を一度数え、その suffix link の祖先がその端点の全回文になる。各頂点の出現数から直下の suffix link 子の出現数を引いた値が `heads`（最長として数えられた出現数）である。この差分は左右どちらで端点を数えても同じ。したがって `heads` と生存する link 子の個数がともに 0 になった頂点だけを削除する。各編集で総出現数は最長端回文の link 深さ分だけ増減し、異なる非空回文の増減は高々一つ。最長回文が消える場合も内部の長さ $$L-2$$ の回文は残るので、長さ表の後退は高々 2。

新規頂点の文字表コピーがあるため追加 $$O(\Sigma)$$、削除・参照 $$O(1)$$（deque の端操作・ランダムアクセスを定数とみなす）。削除済み頂点の枠は再利用するが、頂点表と長さ表は縮めない。過去の最大長を $$H$$ として記憶量 $$O((H+1)\Sigma)$$。

## 実測・verify

Linux / GCC 14.2 / C++20 `-O3 -mno-avx -mno-avx2`、3 試行の中央値。ランダムな 1.5 万回編集で 8 統計を毎回検証した。初期長 128・2 文字では 1.72 ms（中心展開で再集計 105 ms）、初期長 256・26 文字では 1.14 ms（106 ms）。一方、長さを 1〜4 に保つ 20 万編集では固定長作業領域の中心展開 11.5 ms、この実装 40.6 ms。

同一文字・長さ 20 万・26 文字設定では、構築 47.1 ms・反対側からの取り出しと追加 20 万組 45.4 ms、ピーク RSS 約 52 MiB。256 文字設定では、2 種類の交互列でも長さ 10 万で約 203 MiB。大きなアルファベットを指定すると実際に使う文字が少なくても表が大きくなる。時間とメモリは測定環境・入力による。

[Library Checker: Palindromes in Deque](https://judge.yosupo.jp/problem/palindromes_in_deque) の公式 24 ケースをローカルで確認（異なる回文数・最長回文接頭辞と接尾辞）。他の統計は独立の全区間照合で検証する。
