---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  - icon: ':warning:'
    path: daily/algorithm/PermutationArrangementCounting.hpp
    title: "\u4EFB\u610F\u4EA4\u63DB\u30FB\u96A3\u63A5\u4EA4\u63DB\u30FB\u4F4D\u7F6E\
      \u5909\u4F4D\u5236\u7D04\u306E\u9806\u5217\u6570"
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_perm2_09.cpp
    title: tests/sequence_perm2_09.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_09_samples.cpp
    title: tests/sequence_perm2_09_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationTwoTrackProcesses.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationTwoTrackProcesses.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationTwoTrackProcesses.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationTwoTrackProcesses.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationTwoTrackProcesses.hpp\n\
    #pragma once\n#include \"PermutationArrangementCounting.hpp\"\n#include <functional>\n\
    #include <map>\n#include <queue>\nnamespace eez::daily::arrangement {\nstruct\
    \ IdenticalPermutationColoring {int length{};std::vector<int> color;}; // 0 not\
    \ used; 1 first; 2 second\ninline IdenticalPermutationColoring longest_initial_label_double_permutation(const\
    \ std::vector<int>& a){\n    int n=detail::size(a.size());std::vector<int> cnt(n/2+2),st(cnt.size()),en(cnt.size());\n\
    \    for(int i=0;i<n;++i){int x=a[i];if(x<=0)throw std::invalid_argument(\"labels\
    \ must be positive\");\n        if(x>=int(cnt.size()))continue;\n        if(!cnt[x]++)st[x]=i;else\
    \ en[x]=i;\n    }\n    IdenticalPermutationColoring ans;ans.color.resize(n);std::map<int,int>\
    \ ends;\n    for(int x=1;x<int(cnt.size());++x) {\n        if(cnt[x]!=2)break;\n\
    \        auto it=ends.lower_bound(st[x]);\n        if(it!=ends.end()&&en[x]>it->second)break;\n\
    \        if(it!=ends.begin()&&en[x]<std::prev(it)->second)break;\n        ends.emplace(st[x],en[x]);ans.color[st[x]]=1;ans.color[en[x]]=2;ans.length=x;\n\
    \    }\n    return ans;\n}\ninline std::vector<int> lucky_misere_left_smaller_positions(const\
    \ std::vector<int>& p) {\n    detail::permutation(p);int n=int(p.size()),mn=n,bad=n;std::vector<int>\
    \ ans;\n    for(int i=0;i<n;++i){if(mn<p[i]&&bad>p[i]){ans.push_back(i);bad=p[i];}mn=std::min(mn,p[i]);}\n\
    \    return ans;\n}\n\n// Choose a label i and fix that same label at position\
    \ i in both arrays.\ninline std::vector<int> minimum_synchronous_two_permutation_fixes(const\
    \ std::vector<int>& a,const std::vector<int>& b) {\n    detail::permutation(a);detail::permutation(b);\n\
    \    int n=int(a.size());if(b.size()!=a.size())throw std::invalid_argument(\"\
    permutation size mismatch\");\n    auto cycles=[&](const auto& p){std::vector<int>\
    \ g(n,-1);int c=0;\n        for(int i=0;i<n;++i)if(g[i]==-1){for(int j=i;g[j]==-1;j=p[j])g[j]=c;++c;}\n\
    \        return std::pair(g,c);\n    };\n    auto [l,L]=cycles(a);auto [r,R]=cycles(b);\n\
    \    std::vector<std::vector<std::pair<int,int>>> edges(L);\n    for(int i=0;i<n;++i)edges[l[i]].push_back({r[i],i});\n\
    \    std::vector<int> lm(L,-1),rm(R,-1),label(L,-1),dist(L),cur(L);\n    for(;;){\n\
    \        std::queue<int> q;std::fill(dist.begin(),dist.end(),-1);\n        for(int\
    \ u=0;u<L;++u)if(lm[u]==-1){dist[u]=0;q.push(u);}\n        int sink=L+1;\n   \
    \     while(!q.empty()){int u=q.front();q.pop();if(dist[u]+1>sink)continue;\n\
    \            for(auto [v,i]:edges[u]){(void)i;int w=rm[v];\n                if(w==-1)sink=dist[u]+1;\n\
    \                else if(dist[w]==-1&&dist[u]+1<sink){dist[w]=dist[u]+1;q.push(w);}\n\
    \            }\n        }\n        if(sink==L+1)break;\n        std::fill(cur.begin(),cur.end(),0);\n\
    \        // Iterative alternating-path DFS avoids recursion depth.\n        for(int\
    \ start=0;start<L;++start)if(lm[start]==-1&&dist[start]==0) {\n            std::vector<int>\
    \ path{start},right,id;\n            bool found=false;\n            while(!path.empty()&&!found){int\
    \ u=path.back();bool down=false;\n                while(cur[u]<int(edges[u].size())){\n\
    \                    auto [v,i]=edges[u][cur[u]++];int w=rm[v];\n            \
    \        if(w==-1&&dist[u]+1==sink){\n                        right.push_back(v);id.push_back(i);\n\
    \                        for(int s=0;s<int(path.size());++s){lm[path[s]]=right[s];rm[right[s]]=path[s];label[path[s]]=id[s];}\n\
    \                        found=true;break;\n                    }\n          \
    \          if(w!=-1&&dist[w]==dist[u]+1&&dist[w]<sink){right.push_back(v);id.push_back(i);path.push_back(w);down=true;break;}\n\
    \                }\n                if(!found&&!down){dist[u]=-1;path.pop_back();if(!right.empty()){right.pop_back();id.pop_back();}}\n\
    \            }\n        }\n    }\n    std::vector<char> skip(n);for(int i:label)if(i>=0)skip[i]=1;\n\
    \    std::vector<int> out;for(int i=0;i<n;++i)if(!skip[i])out.push_back(i);return\
    \ out;\n}\n// At step i, swap two labels in [i,i+s], allowing no-op. target -1\
    \ means unspecified.\ninline std::uint32_t count_expiring_label_swap_targets(const\
    \ std::vector<int>& a,\n        const std::vector<int>& target,int s,std::uint32_t\
    \ mod=998244353) {\n    using namespace counting_detail;require_mod(mod);detail::permutation(a);int\
    \ n=int(a.size());\n    if(target.size()!=a.size()||s<0)throw std::invalid_argument(\"\
    target/strength\");\n    s=std::min(s,n);std::vector<char> used(n),source(n);\n\
    \    for(int i=0;i<n;++i){int x=target[i];if(x==-1){source[a[i]]=1;continue;}\n\
    \        if(x<0||x>=n||used[x]||a[i]>x+s)return 0;\n        used[x]=1;\n    }\n\
    \    int ptr=0,open=0;M ways=1%mod;\n    for(int x=0;x<n;++x)if(!used[x]){\n \
    \       while(ptr<n&&ptr<=x+s)open+=source[ptr++];\n        if(open==0)return\
    \ 0;\n        ways=mul(ways,open--,mod);\n    }\n    return ways;\n}\ninline std::vector<int>\
    \ lex_max_mountain_relabel(int n,int k) {\n    if(k<1||n<k||n-k>=k)throw std::invalid_argument(\"\
    mountain length\");\n    detail::size(k);std::vector<int> p(k);std::iota(p.begin(),p.end(),0);\n\
    \    std::reverse(p.begin()+2*k-n-1,p.end());return p;\n}\n// Move individual\
    \ items to the right end until each color forms one block.\ninline int min_single_tail_moves_to_color_blocks(const\
    \ std::vector<int>& a) {\n    int n=detail::size(a.size());std::map<int,int> id;std::vector<int>\
    \ first,last,freq,groups(n);\n    for(int i=0;i<n;++i){auto [it,newid]=id.try_emplace(a[i],int(id.size()));int\
    \ c=it->second;groups[i]=c;\n        if(newid){first.push_back(i);last.push_back(i);freq.push_back(0);}\n\
    \        last[c]=i;++freq[c];\n    }\n    std::vector<int> dp(n+1),remaining=freq;int\
    \ keep=0;\n    for(int i=0;i<n;++i){int c=groups[i];keep=std::max(keep,dp[i]+remaining[c]);--remaining[c];dp[i+1]=dp[i];\n\
    \        if(i==last[c])dp[i+1]=std::max(dp[i+1],dp[first[c]]+freq[c]);}\n    return\
    \ n-std::max(keep,dp[n]);\n}\ninline std::vector<char> permutation_value_multiple_jump_wins(const\
    \ std::vector<int>& p) {\n    detail::permutation(p);int n=int(p.size());std::vector<int>\
    \ pos(n);std::vector<char> win(n);\n    for(int i=0;i<n;++i)pos[p[i]]=i;\n   \
    \ for(int x=n-1;x>=0;--x){int i=pos[x],d=x+1;\n        for(int j=i-d;j>=0;j-=d)if(p[j]>x&&!win[j]){win[i]=1;break;}\n\
    \        for(int j=i+d;j<n&&!win[i];j+=d)if(p[j]>x&&!win[j])win[i]=1;\n    }\n\
    \    return win;\n}\nstruct StayOrCycleReward {std::int64_t score{};int advance_steps{};};\n\
    inline StayOrCycleReward maximum_stay_or_cycle_reward(const std::vector<int>&\
    \ p,const std::vector<int>& reward,int start,std::uint64_t k){\n    detail::permutation(p);int\
    \ n=int(p.size());\n    if(reward.size()!=p.size()||start<0||start>=n||k>1000000000)throw\
    \ std::invalid_argument(\"cycle reward inputs\");\n    if(!k)return {};\n    StayOrCycleReward\
    \ ans{std::numeric_limits<std::int64_t>::min(),0};std::int64_t sum=0;int v=start;\n\
    \    for(int j=0;j<n&&std::uint64_t(j)<k;++j){\n        auto value=sum+std::int64_t(k-j)*reward[v];if(value>ans.score)ans={value,j};sum+=reward[v];v=p[v];if(v==start)break;\n\
    \    }\n    return ans;\n}\ninline bool first_decrement_and_swap_wins(const std::vector<int>&\
    \ a) {\n    if(a.size()<2||*std::min_element(a.begin(),a.end())<0)throw std::invalid_argument(\"\
    decrement-swap game input\");\n    return a[0]>*std::min_element(a.begin()+1,a.end());\n\
    }\n}\n"
  dependsOn:
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationTwoTrackProcesses.hpp
  requiredBy:
  - tests/sequence_perm2_09.cpp
  - tests/sequence_perm2_09_samples.cpp
  timestamp: '2026-12-27 18:30:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationTwoTrackProcesses.hpp
layout: document
title: "\u540C\u6642\u30E9\u30D9\u30EB\u78BA\u5B9A\u30FB\u4E8C\u5217\u5206\u5272\u30FB\
  \u7F6E\u63DB\u30B2\u30FC\u30E0"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationTwoTrackProcesses.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto a=longest_initial_label_double_permutation({1,2,1,2});
    assert(a.length==2);
    assert(minimum_synchronous_two_permutation_fixes({0,2,1},{1,0,2})==std::vector<int>({1}));
    assert(min_single_tail_moves_to_color_blocks({1,2,2,1,3})==2);
}
~~~

<a id="longest-initial-label-double-identical-permutation"></a>

## 全出現を二つの同一順列に色分け

正整数ラベル列 A に対し、1,…,Kのラベルの全出現を赤・緑に分け、それぞれが同じ長さKの置換を元の出現順に形成する最大Kを求める。

`longest_initial_label_double_permutation(a)`：最大Kと各位置の色（0未使用、1赤、2緑）。

各対象ラベルの出現数は2でなければならない。2ラベルの出現区間が包含関係にあると、どのように2色に分けても両色で同じ順序にならない。それ以外では初出位置順と2回目位置順は一致するので、初出を赤とすればよい。ラベル順に区間を挿入し、初出順の前後の終点だけ比較する。時間 $O(N\log N)$、空間 $O(N)$。[CF1211 E](https://codeforces.com/problemset/problem/1211/E)。

<a id="misere-left-smaller-permutation-game"></a>

## 左小値へ移るミゼールゲームの負け位置

置換 P 上で現在位置iより左で値が小さい位置へ駒を移す。合法手がない側が勝つとき、現在手番が負ける全開始位置を求める。

`lucky_misere_left_smaller_positions(p)`：負け位置の昇順添字列。

左に小値が存在しなければその場で勝つ。存在する場合には、左に負け位置かつ小値があればそこへ移動して勝てる。従って走査中の全値最小・負け位置最小だけで負け判定できる。時間・空間 $O(N)$。[CF1860 C](https://codeforces.com/problemset/problem/1860/C)。

<a id="minimum-synchronous-value-fixing-two-permutations"></a>

## 同じ値を固定点にする二順列同時交換の最小回数

置換 A,B が与えられる。1回でラベル i を選び、AとBのそれぞれにおいて i が正位置になるよう交換する。両方を恒等置換にする最少の選択列を求める。

`minimum_synchronous_two_permutation_fixes(a,b)`：選ぶラベルの列（長さが最少手数）。

単一置換では各元サイクルにつき高々1ラベルだけ選択せずに済み、他を選べば任意順で整列できる。両置換で省略するラベルはそれぞれのサイクルに高々1個。各ラベルを2置換のサイクル間の辺とする二部グラフの最大マッチングで省略数を最大化する。Hopcroft–Karp を反復実装。時間 $O(N\sqrt N)$、空間 $O(N)$。[CF1783 F](https://codeforces.com/problemset/problem/1783/F)。

<a id="count-permutations-under-expiring-label-swap-strength"></a>

## 時刻 i の交換値を [i,i+S] に制限した部分順列完成数

初期置換 A と部分指定の目標 B（未指定は−1）、強さ S に対し、時刻 i=0,…,N−1 には値域[i,i+S]内の2ラベルだけを交換できる（同一値を選んでもよい）。到達可能な B の完成数を求める。

`count_expiring_label_swap_targets(a,target,s,mod)`：個数 mod（合成数も可）。

目標ラベル x の元位置にあった値 y が x+S より大きければ、その位置は時刻xまで動かせず不可。逆に全位置で $y\le x+S$ なら、小さいxから正位置に交換していける。既定部分の条件を確認後、欠損のxを昇順に処理して元値yが閾値以下の未使用位置を数え、選択数を掛ける。時間・空間 $O(N)$。[CF1698 E](https://codeforces.com/problemset/problem/1698/E)。

<a id="lex-maximum-mountain-relabel-without-extra-inversions"></a>

## 転倒数を増やさず山型列の値に順列を適用した辞書順最大列

列1,2,…,K,K−1,…,2K−N（K≤N<2K）の全ラベルを同じ置換で再割当する。転倒数を増やさず辞書順最大にする割当を求める。

`lex_max_mountain_relabel(n,k)`：再割当置換（API値0始まり）。

山の下降部にも現れるラベル同士、およびそれらと頂上Kとの転倒寄与は大小を入れ替えても一定。一度だけ左部に現れる他ラベルを昇順かつそれらより小さく割り当てれば元の転倒数を達成し、そうでない場合は増加する。よって末尾N−K+1ラベルだけを逆順にすれば辞書最大。時間・空間 $O(K)$。[CF1473 C](https://codeforces.com/problemset/problem/1473/C)。

<a id="minimum-single-item-tail-moves-for-contiguous-colors"></a>

## 要素の末尾移動で各値の出現を連続区間にする最小回数

整数色ラベル列 A から任意の1要素を抜き、末尾へ動かす。各色が1つの連続区間に集まる最少回数を求める（色の並び順は任意）。

`min_single_tail_moves_to_color_blocks(a)`：最少操作回数。

動かさずに残る要素は、完成列の接頭辞をなす。最終色以外の残す色は全出現を未移動にする必要があり、元の全出現区間は互いに分離している。区間の重みを出現個数にした最大重み区間DPで確定色の数を最大化し、最終色については走査時点以降の残り出現数を足す候補を全位置で検査する。時間 $O(N\log N)$、空間 $O(N)$。[CF1481 E](https://codeforces.com/problemset/problem/1481/E)。

<a id="permutation-value-multiple-jump-normal-game"></a>

## 値が増加し距離が現在値+1の倍数の移動ゲームの勝敗

長さNの置換 P 上で、現在位置iから距離がP[i]+1の正の整数倍かつ値が大きい位置だけへ移れる。手がない側が負けるゲームの全開始位置の勝敗を求める。

`permutation_value_multiple_jump_wins(p)`：各開始位置が必勝かの真偽配列。

値が大きい位置へのみ進むDAG。値を降順に処理すると候補位置の勝敗は全て確定しており、負け位置へ1手で移れれば勝ち。各値xに対して候補は O(N/(x+1)) 個なので、時間 $O(N\log N)$、空間 $O(N)$。[CF1033 C](https://codeforces.com/problemset/problem/1033/C)。

<a id="maximum-stay-or-cycle-step-reward"></a>

## 置換写像または自己ループを K 回辿る最大報酬

置換 P、各位置の整数報酬 A、開始位置 s と手数 K が与えられる。各手で現在位置の報酬を得て、同じ位置に停留かP[i]へ進む。ちょうどK手の最大得点を求める。

`maximum_stay_or_cycle_reward(p,reward,start,k)`：最大得点と、最初に何歩進んで以後停留するか。K≤10^9。

移動する経路順は固定のサイクル。移動前に滞在した手数は経路内最大報酬位置での滞在にまとめても悪化しない。サイクルを超えて移動する手も、既訪問の最大報酬位置の停留に置き換えられる。各初訪問位置まで直進し残り全手をそこに費やす候補を比較する。時間 $O(N)$（置換チェック込み）、空間 $O(N)$。[CF1968 D](https://codeforces.com/problemset/problem/1968/D)。

<a id="first-decrement-and-swap-normal-game"></a>

## 先頭を1減らして任意の添字と交換するゲームの勝敗

非負整数列 A（長さ2以上）で、先頭が0なら手番負け。そうでなければ先頭を1減らし任意の他位置と交換する。先手の勝敗を求める。

`first_decrement_and_swap_wins(a)`：先手必勝なら true。

先頭が全体最小なら（0では即負け）減算した値は次手番の先頭より厳密に小さくなる。逆に先頭が全体最小でないなら最小値を先頭へ交換でき、他の値は減算後もそれ以上。全要素和を減らす帰納法から、先頭が他位置最小より大きいことが先手必勝の必要十分条件。時間 $O(N)$、追加空間 $O(1)$。[CF1747 C](https://codeforces.com/problemset/problem/1747/C)。
