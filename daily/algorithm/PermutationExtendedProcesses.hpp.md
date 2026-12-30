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
    path: daily/algorithm/PermutationRestrictedMovePlans.hpp
    title: "\u5236\u7D04\u4ED8\u304D\u4EA4\u63DB\u30FB\u533A\u9593\u30BD\u30FC\u30C8\
      \u30FB\u56DE\u8EE2\u306B\u3088\u308B\u9806\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/PermutationWeightedCounting.hpp
    title: "\u90E8\u5206\u7F6E\u63DB\u306E\u88DC\u5B8C\u30FB\u5B89\u5B9A\u30BD\u30FC\
      \u30C8\u64CD\u4F5C\u5217\u30FB\u8EE2\u5012\u6570\u96C6\u8A08"
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_perm2_08.cpp
    title: tests/sequence_perm2_08.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_08_samples.cpp
    title: tests/sequence_perm2_08_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationExtendedProcesses.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationExtendedProcesses.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationExtendedProcesses.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationExtendedProcesses.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationExtendedProcesses.hpp\n\
    #pragma once\n#include \"PermutationArrangementCounting.hpp\"\n#include \"PermutationRestrictedMovePlans.hpp\"\
    \n#include \"PermutationWeightedCounting.hpp\"\n#include <bit>\n#include <map>\n\
    #include <set>\n#include <string>\n\nnamespace eez::daily::arrangement {\n// Repeatedly\
    \ rotate the currently incorrect positions clockwise by one.\n// Return first\
    \ time each position becomes fixed.\ninline std::vector<int> fixation_times_after_unfixed_rotations(const\
    \ std::vector<int>& p){\n    detail::permutation(p);int n=int(p.size());FenwickTree<int>\
    \ bit(std::size_t(n)*2);\n    for(int s=0;s<n;++s)if(p[s]<s)bit.add(p[s],1);\n\
    \    std::vector<int> answer(n);\n    for(int s=0;s<n;++s){\n        int target=p[s]+(p[s]<s?n:0);bit.add(target,1);\n\
    \        if(target!=s)answer[p[s]]=bit.prefix_sum(target+1)-bit.prefix_sum(s+1);\n\
    \    }\n    return answer;\n}\n\n// Given a specified order of forward/backward\
    \ complete bubble sweeps, count\n// inversions before all sweeps and after each\
    \ one. Values must be 0 or 1.\ninline std::vector<std::uint64_t> binary_inversions_after_bubble_sweeps(const\
    \ std::vector<int>& a,const std::string& sweeps){\n    using U=std::uint64_t;std::vector<int>\
    \ height;int ones=0;\n    for(int x:a){if(x==1)++ones;else if(x==0)height.push_back(ones);else\
    \ throw std::invalid_argument(\"binary sweep values\");}\n    std::vector<U> pref(height.size()+1);for(std::size_t\
    \ i=0;i<height.size();++i)pref[i+1]=pref[i]+height[i];\n    int r=int(height.size()),f=0,l=0;std::vector<U>\
    \ out{pref.back()};\n    for(char c:sweeps){\n        if(c=='1'){if(f<ones)++f;}\n\
    \        else if(c=='0'){if(r)--r;}\n        else throw std::invalid_argument(\"\
    binary sweep direction\");\n        while(l<r&&height[l]<=f)++l;\n        out.push_back(l>=r?0:pref[r]-pref[l]-U(r-l)*f);\n\
    \    }\n    return out;\n}\n\n// 2^B entries. A query swaps every pair of positions\
    \ differing in bit k;\n// return max subarray sum, allowing empty, after persistent\
    \ queries.\nclass GlobalXorSwapMaxSubarray {\n    struct Node{std::int64_t sum=0,prefix=0,suffix=0,best=0;};\n\
    \    static Node merge(Node a,Node b){return {a.sum+b.sum,std::max(a.prefix,a.sum+b.prefix),std::max(b.suffix,b.sum+a.suffix),std::max({a.best,b.best,a.suffix+b.prefix})};}\n\
    \    std::vector<std::int64_t> answers_;unsigned bits_;std::size_t mask_=0;\n\
    public:\n    explicit GlobalXorSwapMaxSubarray(const std::vector<int>& a,int bit_limit=18):bits_(std::bit_width(a.size())?std::bit_width(a.size())-1:0){\n\
    \        if(a.empty()||!std::has_single_bit(a.size())||bit_limit<0||bits_>unsigned(bit_limit)||bits_>24)throw\
    \ std::invalid_argument(\"xor max-subarray power-of-two size/limit\");\n     \
    \   auto solve=[&](auto&&self,std::size_t l,std::size_t r)->std::vector<Node>{\n\
    \            if(r-l==1){auto x=std::int64_t(a[l]),m=std::max(std::int64_t(0),x);return\
    \ {{x,m,m,m}};}\n            std::size_t m=(l+r)/2;auto left=self(self,l,m),right=self(self,m,r);std::vector<Node>\
    \ out(r-l);\n            for(std::size_t i=0;i<m-l;++i){out[i]=merge(left[i],right[i]);out[i+m-l]=merge(right[i],left[i]);}\n\
    \            return out;\n        };\n        auto nodes=solve(solve,0,a.size());answers_.reserve(nodes.size());for(auto\
    \ x:nodes)answers_.push_back(x.best);\n    }\n    std::int64_t maximum_sum()const{return\
    \ answers_[mask_];}\n    std::int64_t flip(int k){if(k<0||unsigned(k)>=bits_)throw\
    \ std::out_of_range(\"xor swap bit\");mask_^=std::size_t(1)<<k;return maximum_sum();}\n\
    \    std::int64_t maximum_for_mask(std::size_t mask)const{return answers_.at(mask);}\n\
    };\n\nstruct WholeLabelEndMove {int label;bool to_front;};\n// Move ALL occurrences\
    \ of one chosen value to one end per operation.\ninline std::vector<WholeLabelEndMove>\
    \ minimum_whole_label_end_sort_plan(const std::vector<int>& a){\n    std::map<int,Swap>\
    \ span;\n    for(int i=0;i<int(a.size());++i){auto [it,new_entry]=span.try_emplace(a[i],i,i);(void)new_entry;it->second.second=i;}\n\
    \    if(span.empty())return {};\n    std::vector<int> labels;int l=0,best_l=0,best_r=1,last=-1;\n\
    \    for(auto [x,interval]:span){int i=int(labels.size());labels.push_back(x);if(interval.first<=last)l=i;\n\
    \        if(i+1-l>best_r-best_l){best_l=l;best_r=i+1;}last=interval.second;}\n\
    \    std::vector<WholeLabelEndMove> plan;for(int i=best_l-1;i>=0;--i)plan.push_back({labels[i],true});\n\
    \    for(int i=best_r;i<int(labels.size());++i)plan.push_back({labels[i],false});\n\
    \    return plan;\n}\n\n// Choose any nonincreasing binary subsequence and sort\
    \ it as one move. A move\n// must change the sequence. Return a winning first\
    \ move, nullopt if losing.\ninline std::optional<std::vector<int>> binary_descending_subsequence_sort_game(const\
    \ std::vector<int>& a){\n    int n=detail::size(a.size()),zeros=0;for(int x:a){if(x!=0&&x!=1)throw\
    \ std::invalid_argument(\"binary game value\");zeros+=x==0;}\n    std::vector<int>\
    \ move;for(int i=0;i<n;++i)if(a[i]!=(i>=zeros))move.push_back(i);\n    if(move.empty())return\
    \ std::nullopt;\n    return move;\n}\n} // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/PermutationRestrictedMovePlans.hpp
  - daily/algorithm/PermutationWeightedCounting.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationExtendedProcesses.hpp
  requiredBy:
  - tests/sequence_perm2_08_samples.cpp
  - tests/sequence_perm2_08.cpp
  timestamp: '2026-12-27 17:50:59+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationExtendedProcesses.hpp
layout: document
title: "\u56FA\u5B9A\u4F4D\u7F6E\u5FAA\u74B0\u30FB\u5168\u65B9\u5411\u30D0\u30D6\u30EB\
  \u30FB\u30E9\u30D9\u30EB\u79FB\u52D5"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationExtendedProcesses.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(fixation_times_after_unfixed_rotations({1,0,2})==std::vector<int>({1,1,0}));
    assert(binary_inversions_after_bubble_sweeps({1,1,0,0},"10")==std::vector<std::uint64_t>({4,2,1}));
    GlobalXorSwapMaxSubarray q({-1,2});
    assert(q.flip(0)==2);
}
~~~

<a id="fixation-times-under-unfixed-index-rotation"></a>

## 非固定点の値だけを巡回シフトする各添字の固定時刻

置換 P で P[i]=i でない全位置を並べ、各時刻でその位置列の値を同時に右へ単位循環させる。一度正位置になれば以後は固定し、各位置が初めて確定する時刻を求める。

`fixation_times_after_unfixed_rotations(p)`：各位置の固定時刻（最初から固定なら0）。

円環を2倍に展開する。位置sの値は目標t（s以上の最初のt）まで移動するが、途中の位置jが先に固定されればその位置を飛ばす。未固定値同士の順序は追い越されないため、jの値の元位置をj以前へ展開したuがsより後ろならjが先に固定される。従って時刻は区間 $(s,t]$ で $u\le s$ となる点数。sを昇順に走査してBITへ点を追加する。時間 $O(N\log N)$、空間 $O(N)$。[CF1896 E](https://codeforces.com/problemset/problem/1896/E)。

<a id="binary-inversion-profile-under-bidirectional-bubble-sweeps"></a>

## 左右指定の全列バブル掃引の各段階転倒数

二値列 A と方向列 S が与えられる。1なら左から右、0なら右から左へ全隣接辺を1回ずつ走査し、逆転対を交換する。初期と各全列掃引後の転倒数を求める。

`binary_inversions_after_bubble_sweeps(a,sweeps)`：Q+1 個の転倒数（64ビット）。

各0より前にある1の個数を非減少列cとして表す。左からの掃引では各正のcが1減り、右からの掃引ではc全体が右へ1ずれて先頭に0が入る。これらは可換。左掃引f回、右掃引g回後の転倒数はcの先頭 $Z-g$ 項の $\max(c_i-f,0)$ の和。非減少性を利用して正項の左端と右端を動かし、接頭辞和で計算する。時間 $O(N+Q)$、空間 $O(N+Q)$。[CF2259 F](https://codeforces.com/problemset/problem/2259/F)。

<a id="max-subarray-after-global-index-xor-swaps"></a>

## 添字XORの全対応交換後の最大区間和

長さ 2^B の整数列 A に対し、各クエリで指定ビット k の異なる位置 i と i xor 2^k を全て同時交換する。各時点の空区間を許した最大連続区間和を求める。

`GlobalXorSwapMaxSubarray(a,bit_limit=18); flip(k); maximum_sum(); maximum_for_mask(mask)`：初期・更新後の最大和または任意XOR maskの照会。既定B≤18、上限24。

位置置換はmaskのXOR合成で表される。各二分区間で下位ビットmaskごとの総和・最大接頭辞和・最大接尾辞和・最大区間和を保持する。上位ビットの有無に応じて左右の要約を正順または逆順で連結する。各深さの要約数はN個なので構築 $O(N\log N)$、空間 $O(N)$、更新と照会 $O(1)$。[CF1716 E](https://codeforces.com/problemset/problem/1716/E)。

<a id="minimum-whole-label-moves-to-ends-sort"></a>

## 同じ値の全出現を先頭か末尾へ動かす最小整列

整数列 A でラベル x を選び、その全出現をまとめて先頭または末尾へ移す。非減少整列に必要な最小手数を求める。

`minimum_whole_label_end_sort_plan(a)`：最小操作列。各操作は値と前後方向。

最後まで移動しないラベルは、整列後に連続する値クラスの区間をなし、その元出現もラベル昇順で完全に分離している必要がある。値ごとの最初・最後位置を求め、隣接値クラス間で前最大位置<後最小位置となる最長連続列を残す。外側の低値を降順で先頭、高値を昇順で末尾へ動かせば最小手数。時間 $O(N\log N)$、空間 $O(N)$。[CF1223 D](https://codeforces.com/problemset/problem/1223/D)。

<a id="binary-nonincreasing-subsequence-sorting-game"></a>

## 非増加部分列を整列する二値列ゲームの勝ち手

二値列 A で、先手から交互に非増加部分列を選びその値を昇順化する。列を厳密に変化させる手のみ合法とし、動けない側が負ける。勝者と先手の勝ち手を求める。

`binary_descending_subsequence_sort_game(a)`：先手必勝なら選ぶ添字列、後手必勝なら nullopt。

既に整列済みなら合法手がない。そうでなければ0の個数Zを用いて、先頭Z位置にある1とそれ以降にある0の全添字を同時に選ぶ。選ばれた値列は1群から0群への非増加列であり、両群同数なので昇順化すると全列が整列する。その1手で先手必勝。時間・空間 $O(N)$。[CF2190 A](https://codeforces.com/problemset/problem/2190/A)。
