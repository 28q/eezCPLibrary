---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/fixed_string_operations_04.cpp
    title: tests/fixed_string_operations_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/KeyboardSpellingOperations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/KeyboardSpellingOperations.hpp
  bundledCode: "#line 2 \"daily/string/KeyboardSpellingOperations.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/KeyboardSpellingOperations.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <string_view>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ninline std::optional<std::size_t>\
    \ spelling_walk_turns(std::string_view tape,std::string_view q,\n            \
    \                    int first=0,std::size_t work=50'000'000){\n    if(first <\
    \ -1 || first>1)throw std::invalid_argument(\"first must be -1, 0, or +1\");\n\
    \    if(q.empty())return 0;\n    auto n=tape.size(),m=q.size();if(!n)return std::nullopt;\n\
    \    if(m>work/n)throw std::length_error(\"walk work limit\");\n    const auto\
    \ inf=std::numeric_limits<std::size_t>::max();\n    std::vector<std::array<std::size_t,2>>\
    \ d(n,{inf,inf}),next=d;\n    for(std::size_t i=0;i<n;++i)if(tape[i]==q[0])d[i]={0,0};\n\
    \    for(std::size_t j=1;j<m;++j){\n        std::fill(next.begin(),next.end(),std::array<std::size_t,2>{inf,inf});\n\
    \        for(std::size_t i=0;i<n;++i)if(tape[i]==q[j])for(int v=0;v<2;++v){\n\
    \            if((j==1 && first && first!=2*v-1)||(v && i==0)||(!v && i+1==n))continue;\n\
    \            const auto& prev=d[v?i-1:i+1];\n            next[i][v]=std::min(prev[v],prev[1-v]==inf?inf:prev[1-v]+1);\n\
    \        }\n        d.swap(next);\n    }\n    auto best=inf;for(const auto& v:d)best=std::min({best,v[0],v[1]});\n\
    \    if(best==inf)return std::nullopt;\n    return best;\n}\n// Dial starts at\
    \ index 0; each step rotates one position or presses the current key.\ninline\
    \ std::optional<std::size_t> ring_dial_spelling(std::string_view ring,std::string_view\
    \ q,\n                                                  std::size_t work=50'000'000){\n\
    \    if(q.empty())return 0;\n    const auto n=ring.size();if(!n)return std::nullopt;\n\
    \    if(q.size()>work/n)throw std::length_error(\"dial work limit\");\n    const\
    \ auto inf=std::numeric_limits<std::size_t>::max();\n    std::vector<std::size_t>d(n,inf);d[0]=0;\n\
    \    for(char c:q){\n        auto relax=[&](std::size_t i,std::size_t j){if(d[i]!=inf)d[j]=std::min(d[j],d[i]+1);};\n\
    \        for(int sweep=0;sweep<2;sweep++)for(std::size_t i=0;i<n;++i)relax(i,i+1==n?0:i+1);\n\
    \        for(int sweep=0;sweep<2;sweep++)for(auto i=n;i--;)relax(i,i?i-1:n-1);\n\
    \        for(std::size_t i=0;i<n;++i)if(ring[i]==c&&d[i]!=inf){\n            if(d[i]==inf-1)throw\
    \ std::overflow_error(\"dial steps\");\n            ++d[i];\n        }else d[i]=inf;\n\
    \    }\n    auto x=*std::min_element(d.begin(),d.end());if(x==inf)return std::nullopt;return\
    \ x;\n}\nstruct SpellingPass {bool backwards;std::size_t end;};\n// Each fresh\
    \ pass scans all of P in a freely chosen direction, emitting a subsequence.\n\
    inline std::optional<std::vector<SpellingPass>> bidirectional_spelling_passes(std::string_view\
    \ p,std::string_view q){\n    std::array<std::vector<std::size_t>,256> at;\n \
    \   for(std::size_t i=0;i<p.size();++i)at[static_cast<unsigned char>(p[i])].push_back(i);\n\
    \    std::vector<SpellingPass> out;\n    for(std::size_t start=0;start<q.size();){\n\
    \        std::size_t f=start,b=start,left=0,right=p.size();\n        while(f<q.size()){const\
    \ auto& v=at[static_cast<unsigned char>(q[f])];\n            auto it=std::lower_bound(v.begin(),v.end(),left);if(it==v.end())break;left=*it+1;++f;}\n\
    \        while(b<q.size()){const auto& v=at[static_cast<unsigned char>(q[b])];\n\
    \            auto it=std::lower_bound(v.begin(),v.end(),right);if(it==v.begin())break;right=*--it;++b;}\n\
    \        if(f==start&&b==start)return std::nullopt;\n        start=std::max(f,b);out.push_back({b>f,start});\n\
    \    }\n    return out;\n}\n// Cover a target by unlimited copies of named literal\
    \ stickers; letters on a\n// sticker can be cut apart and reordered, unused letters\
    \ may be discarded.\ninline std::optional<std::vector<std::size_t>> sticker_spelling(std::span<const\
    \ std::string_view> stickers,\n        std::string_view q,std::size_t max_letters=18,std::size_t\
    \ work=150'000'000){\n    const auto m=q.size();if(!m)return std::vector<std::size_t>{};\n\
    \    if(stickers.empty())return std::nullopt;\n    if(m>max_letters||m>=std::numeric_limits<std::size_t>::digits)throw\
    \ std::length_error(\"sticker mask limit\");\n    const std::size_t states=std::size_t(1)<<m;\n\
    \    if(states>work/m/stickers.size())throw std::length_error(\"sticker work limit\"\
    );\n    std::vector<std::array<std::size_t,256>> cnt(stickers.size());\n    for(std::size_t\
    \ i=0;i<stickers.size();++i)for(unsigned char c:stickers[i])++cnt[i][c];\n   \
    \ std::array<int,256> compressed{};compressed.fill(-1);int a=0;\n    std::vector<unsigned>\
    \ key;for(unsigned char c:q){if(compressed[c]<0)compressed[c]=a++;key.push_back(unsigned(compressed[c]));}\n\
    \    std::vector<std::size_t> d(states,m+1),prev(states),who(states);d[0]=0;\n\
    \    for(std::size_t mask=0;mask+1<states;++mask)if(d[mask]<=m) {\n        std::size_t\
    \ first=0;while(mask&(std::size_t(1)<<first))++first;\n        for(std::size_t\
    \ id=0;id<stickers.size();++id){\n            if(!cnt[id][static_cast<unsigned\
    \ char>(q[first])])continue;\n            std::array<std::size_t,256> used{};\n\
    \            auto t=mask;for(std::size_t j=first;j<m;++j)if(!(t&(std::size_t(1)<<j))){\n\
    \                auto c=static_cast<unsigned char>(q[j]);if(used[key[j]]<cnt[id][c]){++used[key[j]];t|=std::size_t(1)<<j;}\n\
    \            }\n            if(d[t]>d[mask]+1){d[t]=d[mask]+1;prev[t]=mask;who[t]=id;}\n\
    \        }\n    }\n    if(d.back()>m)return std::nullopt;\n    std::vector<std::size_t>\
    \ out;for(auto t=states-1;t;t=prev[t])out.push_back(who[t]);\n    std::reverse(out.begin(),out.end());return\
    \ out;\n}\n// Two initially unplaced fingers on the row-major A..Z keyboard of\
    \ the stated width.\ninline std::optional<std::size_t> two_finger_spelling(std::string_view\
    \ q,unsigned width=6){\n    if(!width||width>26||q.find_first_not_of(\"ABCDEFGHIJKLMNOPQRSTUVWXYZ\"\
    )!=q.npos)return std::nullopt;\n    if(q.empty())return 0;\n    auto dist=[&](unsigned\
    \ a,unsigned b)->unsigned{if(a==26)return 0;return std::max(a/width,b/width)-std::min(a/width,b/width)+std::max(a%width,b%width)-std::min(a%width,b%width);};\n\
    \    const auto inf=std::numeric_limits<std::size_t>::max();\n    std::array<std::size_t,27>\
    \ d{};d.fill(inf);d[26]=0;unsigned last=q[0]-'A';\n    for(std::size_t j=1;j<q.size();++j){unsigned\
    \ next=q[j]-'A';std::array<std::size_t,27> nd;nd.fill(inf);\n        auto upd=[&](std::size_t\
    \ &v,std::size_t x,unsigned dx){if(x<inf-dx)v=std::min(v,x+dx);};\n        for(unsigned\
    \ idle=0;idle<=26;++idle)if(d[idle]!=inf){upd(nd[idle],d[idle],dist(last,next));upd(nd[last],d[idle],dist(idle,next));}\n\
    \        d=nd;last=next;\n    }\n    auto best=*std::min_element(d.begin(),d.end());if(best==inf)throw\
    \ std::overflow_error(\"keyboard distance\");\n    return best;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/KeyboardSpellingOperations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/KeyboardSpellingOperations.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <string_view>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ninline std::optional<std::size_t>\
    \ spelling_walk_turns(std::string_view tape,std::string_view q,\n            \
    \                    int first=0,std::size_t work=50'000'000){\n    if(first <\
    \ -1 || first>1)throw std::invalid_argument(\"first must be -1, 0, or +1\");\n\
    \    if(q.empty())return 0;\n    auto n=tape.size(),m=q.size();if(!n)return std::nullopt;\n\
    \    if(m>work/n)throw std::length_error(\"walk work limit\");\n    const auto\
    \ inf=std::numeric_limits<std::size_t>::max();\n    std::vector<std::array<std::size_t,2>>\
    \ d(n,{inf,inf}),next=d;\n    for(std::size_t i=0;i<n;++i)if(tape[i]==q[0])d[i]={0,0};\n\
    \    for(std::size_t j=1;j<m;++j){\n        std::fill(next.begin(),next.end(),std::array<std::size_t,2>{inf,inf});\n\
    \        for(std::size_t i=0;i<n;++i)if(tape[i]==q[j])for(int v=0;v<2;++v){\n\
    \            if((j==1 && first && first!=2*v-1)||(v && i==0)||(!v && i+1==n))continue;\n\
    \            const auto& prev=d[v?i-1:i+1];\n            next[i][v]=std::min(prev[v],prev[1-v]==inf?inf:prev[1-v]+1);\n\
    \        }\n        d.swap(next);\n    }\n    auto best=inf;for(const auto& v:d)best=std::min({best,v[0],v[1]});\n\
    \    if(best==inf)return std::nullopt;\n    return best;\n}\n// Dial starts at\
    \ index 0; each step rotates one position or presses the current key.\ninline\
    \ std::optional<std::size_t> ring_dial_spelling(std::string_view ring,std::string_view\
    \ q,\n                                                  std::size_t work=50'000'000){\n\
    \    if(q.empty())return 0;\n    const auto n=ring.size();if(!n)return std::nullopt;\n\
    \    if(q.size()>work/n)throw std::length_error(\"dial work limit\");\n    const\
    \ auto inf=std::numeric_limits<std::size_t>::max();\n    std::vector<std::size_t>d(n,inf);d[0]=0;\n\
    \    for(char c:q){\n        auto relax=[&](std::size_t i,std::size_t j){if(d[i]!=inf)d[j]=std::min(d[j],d[i]+1);};\n\
    \        for(int sweep=0;sweep<2;sweep++)for(std::size_t i=0;i<n;++i)relax(i,i+1==n?0:i+1);\n\
    \        for(int sweep=0;sweep<2;sweep++)for(auto i=n;i--;)relax(i,i?i-1:n-1);\n\
    \        for(std::size_t i=0;i<n;++i)if(ring[i]==c&&d[i]!=inf){\n            if(d[i]==inf-1)throw\
    \ std::overflow_error(\"dial steps\");\n            ++d[i];\n        }else d[i]=inf;\n\
    \    }\n    auto x=*std::min_element(d.begin(),d.end());if(x==inf)return std::nullopt;return\
    \ x;\n}\nstruct SpellingPass {bool backwards;std::size_t end;};\n// Each fresh\
    \ pass scans all of P in a freely chosen direction, emitting a subsequence.\n\
    inline std::optional<std::vector<SpellingPass>> bidirectional_spelling_passes(std::string_view\
    \ p,std::string_view q){\n    std::array<std::vector<std::size_t>,256> at;\n \
    \   for(std::size_t i=0;i<p.size();++i)at[static_cast<unsigned char>(p[i])].push_back(i);\n\
    \    std::vector<SpellingPass> out;\n    for(std::size_t start=0;start<q.size();){\n\
    \        std::size_t f=start,b=start,left=0,right=p.size();\n        while(f<q.size()){const\
    \ auto& v=at[static_cast<unsigned char>(q[f])];\n            auto it=std::lower_bound(v.begin(),v.end(),left);if(it==v.end())break;left=*it+1;++f;}\n\
    \        while(b<q.size()){const auto& v=at[static_cast<unsigned char>(q[b])];\n\
    \            auto it=std::lower_bound(v.begin(),v.end(),right);if(it==v.begin())break;right=*--it;++b;}\n\
    \        if(f==start&&b==start)return std::nullopt;\n        start=std::max(f,b);out.push_back({b>f,start});\n\
    \    }\n    return out;\n}\n// Cover a target by unlimited copies of named literal\
    \ stickers; letters on a\n// sticker can be cut apart and reordered, unused letters\
    \ may be discarded.\ninline std::optional<std::vector<std::size_t>> sticker_spelling(std::span<const\
    \ std::string_view> stickers,\n        std::string_view q,std::size_t max_letters=18,std::size_t\
    \ work=150'000'000){\n    const auto m=q.size();if(!m)return std::vector<std::size_t>{};\n\
    \    if(stickers.empty())return std::nullopt;\n    if(m>max_letters||m>=std::numeric_limits<std::size_t>::digits)throw\
    \ std::length_error(\"sticker mask limit\");\n    const std::size_t states=std::size_t(1)<<m;\n\
    \    if(states>work/m/stickers.size())throw std::length_error(\"sticker work limit\"\
    );\n    std::vector<std::array<std::size_t,256>> cnt(stickers.size());\n    for(std::size_t\
    \ i=0;i<stickers.size();++i)for(unsigned char c:stickers[i])++cnt[i][c];\n   \
    \ std::array<int,256> compressed{};compressed.fill(-1);int a=0;\n    std::vector<unsigned>\
    \ key;for(unsigned char c:q){if(compressed[c]<0)compressed[c]=a++;key.push_back(unsigned(compressed[c]));}\n\
    \    std::vector<std::size_t> d(states,m+1),prev(states),who(states);d[0]=0;\n\
    \    for(std::size_t mask=0;mask+1<states;++mask)if(d[mask]<=m) {\n        std::size_t\
    \ first=0;while(mask&(std::size_t(1)<<first))++first;\n        for(std::size_t\
    \ id=0;id<stickers.size();++id){\n            if(!cnt[id][static_cast<unsigned\
    \ char>(q[first])])continue;\n            std::array<std::size_t,256> used{};\n\
    \            auto t=mask;for(std::size_t j=first;j<m;++j)if(!(t&(std::size_t(1)<<j))){\n\
    \                auto c=static_cast<unsigned char>(q[j]);if(used[key[j]]<cnt[id][c]){++used[key[j]];t|=std::size_t(1)<<j;}\n\
    \            }\n            if(d[t]>d[mask]+1){d[t]=d[mask]+1;prev[t]=mask;who[t]=id;}\n\
    \        }\n    }\n    if(d.back()>m)return std::nullopt;\n    std::vector<std::size_t>\
    \ out;for(auto t=states-1;t;t=prev[t])out.push_back(who[t]);\n    std::reverse(out.begin(),out.end());return\
    \ out;\n}\n// Two initially unplaced fingers on the row-major A..Z keyboard of\
    \ the stated width.\ninline std::optional<std::size_t> two_finger_spelling(std::string_view\
    \ q,unsigned width=6){\n    if(!width||width>26||q.find_first_not_of(\"ABCDEFGHIJKLMNOPQRSTUVWXYZ\"\
    )!=q.npos)return std::nullopt;\n    if(q.empty())return 0;\n    auto dist=[&](unsigned\
    \ a,unsigned b)->unsigned{if(a==26)return 0;return std::max(a/width,b/width)-std::min(a/width,b/width)+std::max(a%width,b%width)-std::min(a%width,b%width);};\n\
    \    const auto inf=std::numeric_limits<std::size_t>::max();\n    std::array<std::size_t,27>\
    \ d{};d.fill(inf);d[26]=0;unsigned last=q[0]-'A';\n    for(std::size_t j=1;j<q.size();++j){unsigned\
    \ next=q[j]-'A';std::array<std::size_t,27> nd;nd.fill(inf);\n        auto upd=[&](std::size_t\
    \ &v,std::size_t x,unsigned dx){if(x<inf-dx)v=std::min(v,x+dx);};\n        for(unsigned\
    \ idle=0;idle<=26;++idle)if(d[idle]!=inf){upd(nd[idle],d[idle],dist(last,next));upd(nd[last],d[idle],dist(idle,next));}\n\
    \        d=nd;last=next;\n    }\n    auto best=*std::min_element(d.begin(),d.end());if(best==inf)throw\
    \ std::overflow_error(\"keyboard distance\");\n    return best;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/KeyboardSpellingOperations.hpp
  requiredBy:
  - tests/fixed_string_operations_04.cpp
  timestamp: '2026-12-25 02:09:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/KeyboardSpellingOperations.hpp
layout: document
title: "\u96A3\u63A5\u79FB\u52D5\u30FB\u5186\u74B0\u30B7\u30D5\u30C8\u30FB\u6587\u5B57\
  \u591A\u91CD\u96C6\u5408\u306E\u69CB\u6210"
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="neighbor-key-spelling-turns"></a>

## 一次元文字列の隣接位置への歩行で目標文字列を読む最小方向転換数

一次元に並んだ文字列 P 上の好きな位置から始め、毎回左右の隣へ1歩移って次の文字を読む。目標文字列 Q を読む最少方向転換数を求める。

- **API:** `spelling_walk_turns(P,Q,first=0,work=50000000)`。最初の移動を左・自由・右に制限する値はそれぞれ `-1,0,+1`。空語の答えは 0。不可能は `nullopt`、不正方向は `invalid_argument`、積 $NM$ の上限超過は `length_error`。
- **根拠:** 直前に読んだ位置と最後の向きだけを状態とし、左右の隣から同じ向きなら 0、逆向きなら 1 を加えて移る。
- **計算量:** 時間 $O(NM)$、領域 $O(N)$。

<a id="rotating-dial-word-spelling"></a>

## 円環文字列の隣接移動と現在要素取得による最小構成回数

円環文字列 P の位置0から始める。隣接位置への移動または現在文字の出力を1操作として、目標文字列 Q を出力する最小操作回数を求める。

- **API:** `ring_dial_spelling(P,Q,work=50000000)`。同じ文字が複数の位置にあってもよい。綴れなければ `nullopt`、作業量上限超過は `length_error`。
- **根拠:** 前の文字までの各位置の最短費用から、円周距離を加えた最小値を求める。各方向に 2 周の辺緩和で折り返しのない最短円弧を全て扱い、一致位置でだけ確定する。
- **計算量:** 時間 $O(NM)$、領域 $O(N)$。

<a id="bidirectional-subsequence-passes"></a>

## 順方向・逆方向の部分列の反復連結による最小走査回数

毎回 $P$ の左端か右端を選んで一方向に読み、任意の部分列を追記する。$Q$ を作る最少走査回数と走査方向を求める。

- **API:** `bidirectional_spelling_passes(P,Q)`。`SpellingPass{backwards,end}` を返す。各 `end` はその走査後に消費した $Q$ の文字数。作れなければ `nullopt`。
- **根拠:** 左右それぞれの索引から現在の未処理目標を最も長く食べられる向きを選ぶ。走査が生成できる語集合は部分列を取っても閉じるため、他の最適手順のより多くの先頭文字を先に消化しても損をしない。
- **計算量:** 時間 $O(N+M\log(N+2))$、出力を除く領域 $O(N)$。

<a id="cut-stickers-to-spell-target"></a>

## 使い放題の文字多重集合から目標文字頻度を満たす最小個数

複数種類の文字多重集合を任意個使用できる。そこから取り出した文字を自由に並べて目標文字列 Q を得るのに必要な最小使用個数を求める。

- **API:** `sticker_spelling(stickers,Q,max_letters=18,work=150000000)`。`stickers` は `span<const string_view>`。不能は `nullopt`。目標長・予算・ビット幅を超える厳密探索は `length_error` で、不能とは区別する。
- **根拠:** 被覆済みの目標位置をビット集合にする。シールを使う順は交換できるので、最初の未被覆位置に効くシールだけを試せばよい。同じ文字は互換なので、そのシールが埋められる未被覆位置をすべて埋めてよい。
- **計算量:** シール数 $T$、総文字数 $L$、固定バイト種で時間 $O(L+2^M T M)$、領域 $O(2^M+T+M)$。

<a id="two-finger-keyboard-spelling"></a>

## 格子上の2点による目標文字列の読み出し最小マンハッタン距離

幅 W の格子上に A,…,Z を行順に配置する。初期位置が自由な二点から片方ずつ選んで目標文字を持つ座標へ移動し、目標順に文字を取得する最小総マンハッタン距離を求める。

- **API:** `two_finger_spelling(Q,width=6)`。幅は 1..26。大文字以外・不正幅は `nullopt`。押す行為自体の費用は 0、同じキーに両指があってよい。
- **根拠:** 直前に打った指は直前の文字にいるので、もう一方の位置（または未使用）だけを記憶する。次にどちらの指を使うかの 2 通りで DP を更新する。
- **計算量:** 固定26文字では時間 $O(M)$、領域 $O(1)$。

## 使用例

~~~cpp
#include "daily/string/KeyboardSpellingOperations.hpp"
#include <cassert>
int main() {
    { assert(eez::daily::spelling_walk_turns("abc","abcb",1)==1); }
    { assert(eez::daily::ring_dial_spelling("godding","gd")==4); }
    { auto w=eez::daily::bidirectional_spelling_passes("abc","cbac"); assert(w && w->size()==2 && w->front().backwards); }
    { std::array<std::string_view,2> s{"ab","cc"}; auto w=eez::daily::sticker_spelling(s,"abbc"); assert(w && w->size()==3); }
    { assert(eez::daily::two_finger_spelling("CAKE")==3); }
}
~~~
