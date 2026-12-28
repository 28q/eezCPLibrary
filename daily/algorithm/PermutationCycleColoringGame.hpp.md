---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_perm2_03.cpp
    title: tests/sequence_perm2_03.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_03_samples.cpp
    title: tests/sequence_perm2_03_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationCycleColoringGame.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationCycleColoringGame.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationCycleColoringGame.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationCycleColoringGame.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationCycleColoringGame.hpp\n\
    #pragma once\n#include \"detail/PermutationInput.hpp\"\n#include <algorithm>\n\
    #include <vector>\nnamespace eez::daily::arrangement {\n// Two players alternately\
    \ color 1..k uncolored vertices all red or all blue.\n// First player wins exactly\
    \ if each permutation cycle is monochromatic at the end.\ninline bool permutation_cycle_coloring_game_first_wins(const\
    \ std::vector<int>& p,int k){\n    detail::permutation(p);int n=detail::size(p.size());\n\
    \    if(k<1||k>20)throw std::invalid_argument(\"1<=K<=20 required\");\n    if(!n)return\
    \ true;\n    std::vector<unsigned char> used(n);std::vector<int> dp(k+1,-1);dp[0]=0;\n\
    \    int defect=0,cost_large=0,singletons=0,nontrivial_cost=0,big_count=0,max_size=0;bool\
    \ any_affordable=false;\n    for(int i=0;i<n;++i)if(!used[i]){\n        int s=0;for(int\
    \ j=i;!used[j];j=p[j]){used[j]=1;++s;}\n        defect+=s-1;if(s>=3)cost_large+=s;\n\
    \        if(s==1)++singletons;else nontrivial_cost+=s;\n        if(s>k)++big_count;\n\
    \        max_size=std::max(max_size,s);\n        if(s<=k){any_affordable=true;for(int\
    \ c=k;c>=s;--c)if(dp[c-s]>=0)dp[c]=std::max(dp[c],dp[c-s]+s-1);}\n    }\n    if(!any_affordable)return\
    \ false;\n    if(big_count){\n        if(max_size>k+1)return false;\n        if(k==1)return\
    \ singletons%2==1;\n        if(big_count!=1)return false;\n        int mandatory=nontrivial_cost-(k+1);\n\
    \        for(int singles=0;singles<=singletons&&mandatory+singles<=k;++singles){\n\
    \            if(mandatory+singles>0&&(singletons-singles)%(k+1)==0)return true;\n\
    \        }\n        return false;\n    }\n    if(cost_large<=k)return true; //\
    \ all remaining cycles have length <=2\n    for(int c=1;c<=k;++c)if(dp[c]>=0&&defect-dp[c]<=k)return\
    \ true;\n    return false;\n}\n} // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/detail/PermutationInput.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationCycleColoringGame.hpp
  requiredBy:
  - tests/sequence_perm2_03_samples.cpp
  - tests/sequence_perm2_03.cpp
  timestamp: '2026-12-28 18:10:26+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationCycleColoringGame.hpp
layout: document
title: "\u7F6E\u63DB\u306E\u30B5\u30A4\u30AF\u30EB\u3092\u4E00\u8272\u306B\u3059\u308B\
  \u7740\u8272\u30B2\u30FC\u30E0"
---

名前空間 `eez::daily::arrangement`、置換は0始まり。

~~~cpp
#include "daily/algorithm/PermutationCycleColoringGame.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(!permutation_cycle_coloring_game_first_wins({1,0},1));
    assert(permutation_cycle_coloring_game_first_wins({1,0,2},1));
}
~~~

<a id="permutation-cycle-coloring-game"></a>

## 同色交換で置換整列できる着色をめぐる二人ゲーム

置換Pと正整数Kが与えられる。2人が交互に未着色の1〜K要素を選び、その全てを赤または青の一色に塗る。最後に同色要素同士の任意交換で置換を整列できると先手勝ち、それ以外は後手勝ち。両者最善のときの勝者を求める。

`permutation_cycle_coloring_game_first_wins(p,k)`：先手勝利なら true。$1\le K\le20$。

整列可否は全置換サイクルが単色であることと同値。先手最初の操作は完全なサイクル群を一色にする必要がある。部分的に着色したサイクルを残すと、後手が残りの一点を逆色にして即座に不可能にできる。

その後、後手が異なるサイクルを1点ずつ塗ると、先手が同じ手番で全未完サイクルを補完する必要がある。必要数の最大は未着色サイクルの長さsに対するs−1の上位K個の和。これがK以下であることが安全条件。安全なら補完の度にサイクルが減るので安全条件は保たれる。全サイクルの長さがK以下なら、後手が完全なサイクルだけを塗った場合も先手は別の完全なサイクルを選べる。長さ2以下のサイクルだけなら常に安全であり、それ以外は残りのs−1総和がK以下であることと同値。

全サイクル長がK以下なら、先手は容量K内で非空の完全サイクル群を取り除き、長さ3以上のサイクルを全て消すか、残りのs−1総和をK以下にできれば勝てる。後者はサイズを費用、s−1を価値とするナップサックで判定する。長さK+2以上があれば後手勝ち。K≥2で長さK+1が残る場合、安全にするには他の非自明なサイクルを先手最初の操作で全て消さねばならない。以降後手が大サイクルを部分着色すれば先手は補完して勝てるので、双方は残る長さ1サイクルを1〜K個ずつ消し、どちらが大サイクルへ触るかの取り合いになる。従って先手の初手後に残る長さ1サイクル数がK+1の倍数なら勝ち。K=1で長さ2サイクルがある場合も同様に、長さ1サイクル数の初期偶奇で決まる。時間 $O(NK)$、空間 $O(N+K)$。[CF 2276 F](https://codeforces.com/problemset/problem/2276/F)。
