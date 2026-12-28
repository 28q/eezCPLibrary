---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_perm2_17.cpp
    title: tests/sequence_perm2_17.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_17_samples.cpp
    title: tests/sequence_perm2_17_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CircularCardRankProcesses.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularCardRankProcesses.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CircularCardRankProcesses.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/CircularCardRankProcesses.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularCardRankProcesses.hpp\n\
    #pragma once\n#include \"../data-structure/FenwickTree.hpp\"\n#include <cstdint>\n\
    #include <numeric>\n\nnamespace eez::daily::arrangement {\nenum class RevealRule\
    \ { count_top, rotate_then_reveal };\n// Values are 1..n. Other public functions\
    \ use zero-based positions and players.\ninline std::vector<int> ranked_circular_reveal_deck(int\
    \ n,RevealRule rule=RevealRule::count_top) {\n    if(n<0||n>100000000) throw std::invalid_argument(\"\
    invalid deck size\");\n    FenwickTree<int> live(std::vector<int>(n,1)); std::vector<int>\
    \ a(n); int pos=0;\n    for(int v=1;v<=n;++v){\n        pos=(pos+v-(rule==RevealRule::count_top))%(n-v+1);\n\
    \        auto i=live.lower_bound(pos+1); a[i]=v; live.add(i,-1);\n    }\n    return\
    \ a;\n}\ninline std::vector<std::pair<int,int>> two_cursor_ring_selection(int\
    \ n,std::uint64_t k,std::uint64_t m) {\n    if(n<0||n>100000000||!k||!m) throw\
    \ std::invalid_argument(\"invalid circular selection\");\n    FenwickTree<int>\
    \ live(std::vector<int>(n,1)); std::vector<std::pair<int,int>> result;\n    int\
    \ start=0,end=n;\n    for(int size=n;size>0;){\n        int i=(live.prefix_sum(start)+int((k-1)%size))%size;\n\
    \        int j=(live.prefix_sum(end)+size-1-int((m-1)%size))%size;\n        int\
    \ x=int(live.lower_bound(i+1)),y=int(live.lower_bound(j+1));\n        result.emplace_back(x,y);live.add(x,-1);--size;\n\
    \        if(x!=y){live.add(y,-1);--size;}\n        start=x+1;end=y;\n    }\n \
    \   return result;\n}\ninline int start_for_ring_replacement_survivor(int n,std::uint64_t\
    \ step,int desired=0){\n    if(n<1||n>100000000||!step||desired<0||desired>=n)\
    \ throw std::invalid_argument(\"invalid replacement circle\");\n    FenwickTree<int>\
    \ live(std::vector<int>(n,1)); std::vector<int> label(n);std::iota(label.begin(),label.end(),0);\n\
    \    int start=0;\n    for(int size=n;size>1;--size){\n        int v=(live.prefix_sum(start)+int((step-1)%size))%size;\n\
    \        int seat=int(live.lower_bound(v+1));live.add(seat,-1);\n        int w=(live.prefix_sum(seat)+int((step-1)%(size-1)))%(size-1);\n\
    \        int other=int(live.lower_bound(w+1));label[seat]=label[other];\n    \
    \    live.add(other,-1);live.add(seat,1);start=seat+1;\n    }\n    return (desired-label[live.lower_bound(1)]+n)%n;\n\
    }\ninline int split_hand_circle_winner(int n,std::uint64_t syllables){\n    if(n<1||n>10000000||!syllables)\
    \ throw std::invalid_argument(\"invalid hand circle\");\n    std::vector<int>\
    \ initial(2*n);for(int i=0;i<n;++i)initial[2*i]=1;\n    FenwickTree<int> live(std::move(initial));std::vector<unsigned\
    \ char> phase(2*n),hands(n,1);\n    int count=n,players=n,start=0;\n    while(players>1){\n\
    \        int rank=(live.prefix_sum(start)+int((syllables-1)%count))%count;\n \
    \       int i=int(live.lower_bound(rank+1));start=i+1;\n        if(phase[i]==0){phase[i]=phase[i+1]=1;live.add(i+1,1);++count;++hands[i/2];start=i;}\n\
    \        else if(phase[i]==1)phase[i]=2;\n        else{live.add(i,-1);--count;if(!--hands[i/2])--players;}\n\
    \    }\n    return int(live.lower_bound(1))/2;\n}\n} // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/algorithm/CircularCardRankProcesses.hpp
  requiredBy:
  - tests/sequence_perm2_17_samples.cpp
  - tests/sequence_perm2_17.cpp
  timestamp: '2026-12-28 17:48:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CircularCardRankProcesses.hpp
layout: document
title: "\u5186\u74B0\u3067\u672D\u3092\u6570\u3048\u3066\u914D\u7F6E\u30FB\u9664\u53BB\
  \u3059\u308B"
---

名前空間は `eez::daily::arrangement`。添字・座席・順列値は記載のない限り0始まり。

<a id="ranked-circular-reveal-deck"></a>

## 増加する数え上げで順番に開く初期の札列を構成する

円環の札を先頭から回し、第 $i$ 回に $i$ 番目の札を除く。取り出し順が $1,2,\ldots,N$ となる初期配置を求める。

- **API:** `ranked_circular_reveal_deck(n,rule=RevealRule::count_top)`。値1..Nのデッキ。第i回にi枚回してから次の札を開く規則も指定できる。後者はRevealRule::rotate_then_reveal。
- **根拠:** 空き席の順位をFenwick木で引く。第i回に使う席は生存順で先頭から数えて一意で、その席へのiの記入・除去の後、次席が先頭になる。
- **計算量:** $O(N\log N)$ 時間・$O(N)$ 空間。
- **出典:** [GCJ2008 Mousetrap](https://github.com/google/coding-competitions-archive/tree/main/codejam/2008/round_1b/mousetrap)。

<a id="two-cursors-simultaneous-ring-selection"></a>

## 逆向きの二つのカーソルによる同時選択順を求める

円環上の生存席から順向きの第K席と逆向きの第M席を同時に除く。同一なら一席だけ除く。各手で選んだ席を求める。

- **API:** `two_cursor_ring_selection(n,k,m)`。順向き・逆向きの席の対を選択順に返す。初手は0とN−1から数え、以降は各自が選んだ席の先から数える。歩数は正の64ビット整数。
- **根拠:** 各カーソルを最初の席までの生存数で表し、同一の生存順位表上で両方の席を確定してから除く。
- **計算量:** $O(N\log N)$ 時間・$O(N)$ 空間。
- **出典:** [UVa133](https://onlinejudge.org/external/1/133.pdf)。

<a id="ring-replacement-survivor-position"></a>

## 脱落位置を次の選択者で埋める円環で開始点を求める

第K番のラベルを除き、続く第K番の生存ラベルをその空席に移す。移動先の次から数え直すとき、指定ラベルが最後に残る開始席を求める。

- **API:** `start_for_ring_replacement_survivor(n,step,desired=0)`。開始席の番号。非空円環・正の歩数。
- **根拠:** 席0から始めた生存者が分かれば全開始席の生存者は回転で求まる。空席を一時的に順位表から除いて補充元を選び、ラベルを移す。
- **計算量:** $O(N\log N)$ 時間・$O(N)$ 空間。
- **出典:** [UVa130](https://onlinejudge.org/external/1/130.pdf)。

<a id="split-hand-circular-last-player"></a>

## 二枚に分かれてから裏返る手札の巡回ゲームで勝者を求める

選択された閉じ札は二枚に分かれ、表の札は裏返り、裏の札は除かれる。毎回S番目を選ぶ円環で最後に残る参加者を求める。

- **API:** `split_hand_circle_winner(n,syllables)`。0始まりの勝者。分裂直後は新しい一枚目、それ以外は次の札から数える。
- **根拠:** 一人が占める二席をあらかじめ確保し、分裂までは後者を空席とする。札の各段階は一回しか通らない。
- **計算量:** $O(N\log N)$ 時間・$O(N)$ 空間。
- **出典:** [Kattis coconut](https://open.kattis.com/problems/coconut)。

## 使用例

~~~cpp
#include "daily/algorithm/CircularCardRankProcesses.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::arrangement;
    assert(ranked_circular_reveal_deck(4)==std::vector<int>({1,4,2,3}));
    auto round=two_cursor_ring_selection(10,4,3).front();
    assert(round.first==3 && round.second==7);
    assert(start_for_ring_replacement_survivor(5,2)==2);
}
~~~
