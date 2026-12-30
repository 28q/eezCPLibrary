---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/fixed_string_operations_06.cpp
    title: tests/fixed_string_operations_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/WordAssemblyPuzzles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordAssemblyPuzzles.hpp
  bundledCode: "#line 2 \"daily/string/WordAssemblyPuzzles.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WordAssemblyPuzzles.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <queue>\n#include <set>\n#include\
    \ <span>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n#include\
    \ <tuple>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n\
    enum class WordSearchStatus {found,impossible,limit};\nstruct WordSquareResult\
    \ {WordSearchStatus status;std::vector<std::size_t> rows;};\n// Select an n-by-n\
    \ symmetric word square from n-byte dictionary entries. Reuse is allowed.\ninline\
    \ WordSquareResult dictionary_word_square(std::size_t n,std::span<const std::string_view>\
    \ words,std::size_t visits=100000){\n    for(auto s:words)if(s.size()!=n)throw\
    \ std::invalid_argument(\"wrong word square width\");\n    std::vector<std::size_t>\
    \ rows;\n    if(!n)return {WordSearchStatus::found,{}};\n    if(words.empty())return\
    \ {WordSearchStatus::impossible,{}};\n    std::vector<std::size_t> next(n);std::size_t\
    \ r=0;\n    while(true){\n        if(next[r]==words.size()){next[r]=0;if(!r)return\
    \ {WordSearchStatus::impossible,{}};--r;rows.pop_back();continue;}\n        if(!visits)return\
    \ {WordSearchStatus::limit,{}};\n        --visits;auto id=next[r]++;bool ok=true;\n\
    \        for(std::size_t j=0;j<r;j++)if(words[id][j]!=words[rows[j]][r]){ok=false;break;}\n\
    \        if(!ok)continue;\n        rows.push_back(id);if(++r==n)return {WordSearchStatus::found,std::move(rows)};\n\
    \    }\n}\nstruct ZumaMove {std::size_t before;char byte;};\nstruct ZumaHandResult\
    \ {WordSearchStatus status;std::vector<ZumaMove> moves;};\n// A stable board has\
    \ no run of >=3 equal bytes. Insert ONE available hand byte;\n// delete all newly\
    \ formed runs of length >=3 until the board is stable.\ninline ZumaHandResult\
    \ zuma_hand_clear(std::string_view board,std::string_view hand,std::size_t states=100000){\n\
    \    auto settle=[](std::string s){for(;;){std::string t;for(std::size_t l=0;l<s.size();){auto\
    \ r=l+1;while(r<s.size()&&s[r]==s[l])++r;\n        if(r-l<3){t.append(s,l,r-l);}\
    \ l=r;}if(t.size()==s.size())return s;s=std::move(t);}};\n    if(settle(std::string(board))!=board)throw\
    \ std::invalid_argument(\"initial board is not stable\");\n    if(board.empty())return\
    \ {WordSearchStatus::found,{}};\n    if(!states)return {WordSearchStatus::limit,{}};\n\
    \    struct Node{std::string board,hand;std::size_t pred;ZumaMove move;};\n  \
    \  std::string h(hand);std::sort(h.begin(),h.end());\n    std::vector<Node> nodes{{std::string(board),h,0,{0,0}}};std::set<std::pair<std::string,std::string>>\
    \ seen{{std::string(board),h}};\n    for(std::size_t id=0;id<nodes.size();++id){const\
    \ auto s=nodes[id].board,stock=nodes[id].hand;\n        for(std::size_t j=0;j<stock.size();j++){char\
    \ c=stock[j];if(j&&c==stock[j-1])continue;\n            auto rem=stock;rem.erase(j,1);\n\
    \            for(std::size_t i=0;i<=s.size();++i){if(i&&s[i-1]==c)continue;\n\
    \                auto t=s;t.insert(i,1,c);t=settle(std::move(t));\n          \
    \      if(t.empty()){std::vector<ZumaMove> moves{{i,c}};for(auto u=id;u;u=nodes[u].pred)moves.push_back(nodes[u].move);\n\
    \                    std::reverse(moves.begin(),moves.end());return {WordSearchStatus::found,std::move(moves)};}\n\
    \                if(seen.count({t,rem}))continue;\n                if(nodes.size()>=states)return\
    \ {WordSearchStatus::limit,{}};\n                seen.emplace(t,rem);nodes.push_back({std::move(t),rem,id,{i,c}});\n\
    \            }\n        }\n    }return {WordSearchStatus::impossible,{}};\n}\n\
    // Add each next NONEMPTY word to either end; fuse exactly one equal boundary\
    \ byte.\n// Lowercase ASCII. Return minimum final length.\ninline std::size_t\
    \ boundary_fusion_length(std::span<const std::string_view> words){\n    if(words.empty())return\
    \ 0;\n    auto inf=std::numeric_limits<std::size_t>::max();std::size_t total=0;\n\
    \    for(auto s:words){if(s.empty()||s.find_first_not_of(\"abcdefghijklmnopqrstuvwxyz\"\
    )!=s.npos)throw std::invalid_argument(\"expected lowercase word\");\n        if(s.size()>inf-total){throw\
    \ std::length_error(\"combined length\");} total+=s.size();}\n    std::array<std::size_t,26*26>d;d.fill(inf);auto\
    \ idx=[](char c){return int(c-'a');};\n    d[26*idx(words[0].front())+idx(words[0].back())]=words[0].size();\n\
    \    for(std::size_t i=1;i<words.size();++i){int a=idx(words[i].front()),b=idx(words[i].back());std::array<std::size_t,26*26>\
    \ next;next.fill(inf);\n        for(int l=0;l<26;l++)for(int r=0;r<26;r++)if(d[26*l+r]!=inf){auto\
    \ size=d[26*l+r]+words[i].size();\n            next[26*l+b]=std::min(next[26*l+b],size-(r==a));next[26*a+r]=std::min(next[26*a+r],size-(l==b));}\n\
    \        d=next;\n    }return *std::min_element(d.begin(),d.end());\n}\nenum class\
    \ WordBagStatus {recovered,impossible,undetermined};\nstruct WordBagResult {WordBagStatus\
    \ status;std::vector<std::size_t> count;};\n// Exact recovery with UNIQUE-LITERAL\
    \ elimination only. Unresolved nonempty residue\n// is not classified as impossible.\
    \ Empty dictionary words are not allowed.\ninline WordBagResult recover_pivot_word_bag(std::string_view\
    \ shuffled,std::span<const std::string_view> words){\n    std::array<std::size_t,256>\
    \ left{},owners{};for(unsigned char c:shuffled)++left[c];\n    std::vector<std::array<std::size_t,256>>\
    \ hist(words.size());std::vector<std::vector<unsigned>> letters(words.size());\n\
    \    std::array<std::size_t,256> xor_ids{};std::vector<bool> live(words.size(),true);\n\
    \    for(std::size_t i=0;i<words.size();++i){if(words[i].empty())throw std::invalid_argument(\"\
    empty bag word\");\n        for(unsigned char c:words[i])if(hist[i][c]++==0){++owners[c];xor_ids[c]^=i;letters[i].push_back(c);}}\n\
    \    std::vector<std::size_t> count(words.size());\n    auto remove=[&](std::size_t\
    \ id,std::size_t cnt){for(auto c:letters[id])if(cnt>left[c]/hist[id][c])return\
    \ false;\n        for(auto c:letters[id]){left[c]-=cnt*hist[id][c];--owners[c];xor_ids[c]^=id;}live[id]=false;count[id]=cnt;return\
    \ true;};\n    while(true){bool changed=false;\n        for(unsigned c=0;c<256;c++){if(left[c]&&!owners[c])return\
    \ {WordBagStatus::impossible,{}};\n            if(owners[c]==1){auto id=xor_ids[c];auto\
    \ h=hist[id][c];\n                if(left[c]%h||!remove(id,left[c]/h))return {WordBagStatus::impossible,{}};\n\
    \                changed=true;}}\n        if(changed)continue;\n        // A missing\
    \ letter also forbids EVERY remaining word using it, even shared.\n        for(std::size_t\
    \ i=0;i<words.size();i++)if(live[i]){bool zero=false;for(auto c:letters[i])if(!left[c])zero=true;\n\
    \            if(zero){remove(i,0);changed=true;}}\n        if(!changed)break;\n\
    \    }\n    for(auto n:left)if(n)return {WordBagStatus::undetermined,{}};\n  \
    \  return {WordBagStatus::recovered,std::move(count)};\n}\n// In a subsequence\
    \ of supplied word IDs, adjacent groups differ and adjacent\n// words of equal\
    \ length differ in EXACTLY one byte. Return a longest chain.\ninline std::vector<std::size_t>\
    \ grouped_one_letter_chain(std::span<const std::string_view> w,std::span<const\
    \ int> group) {\n    if(group.size()!=w.size())throw std::invalid_argument(\"\
    group length\");\n    const auto n=w.size();std::vector<std::size_t>d(n,1),prev(n,n);auto\
    \ last=n;\n    for(std::size_t i=0;i<n;++i){for(std::size_t j=0;j<i;++j)if(group[j]!=group[i]&&w[j].size()==w[i].size()&&d[j]+1>d[i]){\n\
    \        unsigned diff=0;for(std::size_t k=0;k<w[i].size()&&diff<=1;++k)diff+=w[j][k]!=w[i][k];\n\
    \        if(diff==1){d[i]=d[j]+1;prev[i]=j;}}\n        if(last==n||d[i]>d[last])last=i;\n\
    \    }std::vector<std::size_t> out;while(last!=n){out.push_back(last);last=prev[last];}std::reverse(out.begin(),out.end());return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordAssemblyPuzzles.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WordAssemblyPuzzles.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <queue>\n#include <set>\n#include\
    \ <span>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n#include\
    \ <tuple>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n\
    enum class WordSearchStatus {found,impossible,limit};\nstruct WordSquareResult\
    \ {WordSearchStatus status;std::vector<std::size_t> rows;};\n// Select an n-by-n\
    \ symmetric word square from n-byte dictionary entries. Reuse is allowed.\ninline\
    \ WordSquareResult dictionary_word_square(std::size_t n,std::span<const std::string_view>\
    \ words,std::size_t visits=100000){\n    for(auto s:words)if(s.size()!=n)throw\
    \ std::invalid_argument(\"wrong word square width\");\n    std::vector<std::size_t>\
    \ rows;\n    if(!n)return {WordSearchStatus::found,{}};\n    if(words.empty())return\
    \ {WordSearchStatus::impossible,{}};\n    std::vector<std::size_t> next(n);std::size_t\
    \ r=0;\n    while(true){\n        if(next[r]==words.size()){next[r]=0;if(!r)return\
    \ {WordSearchStatus::impossible,{}};--r;rows.pop_back();continue;}\n        if(!visits)return\
    \ {WordSearchStatus::limit,{}};\n        --visits;auto id=next[r]++;bool ok=true;\n\
    \        for(std::size_t j=0;j<r;j++)if(words[id][j]!=words[rows[j]][r]){ok=false;break;}\n\
    \        if(!ok)continue;\n        rows.push_back(id);if(++r==n)return {WordSearchStatus::found,std::move(rows)};\n\
    \    }\n}\nstruct ZumaMove {std::size_t before;char byte;};\nstruct ZumaHandResult\
    \ {WordSearchStatus status;std::vector<ZumaMove> moves;};\n// A stable board has\
    \ no run of >=3 equal bytes. Insert ONE available hand byte;\n// delete all newly\
    \ formed runs of length >=3 until the board is stable.\ninline ZumaHandResult\
    \ zuma_hand_clear(std::string_view board,std::string_view hand,std::size_t states=100000){\n\
    \    auto settle=[](std::string s){for(;;){std::string t;for(std::size_t l=0;l<s.size();){auto\
    \ r=l+1;while(r<s.size()&&s[r]==s[l])++r;\n        if(r-l<3){t.append(s,l,r-l);}\
    \ l=r;}if(t.size()==s.size())return s;s=std::move(t);}};\n    if(settle(std::string(board))!=board)throw\
    \ std::invalid_argument(\"initial board is not stable\");\n    if(board.empty())return\
    \ {WordSearchStatus::found,{}};\n    if(!states)return {WordSearchStatus::limit,{}};\n\
    \    struct Node{std::string board,hand;std::size_t pred;ZumaMove move;};\n  \
    \  std::string h(hand);std::sort(h.begin(),h.end());\n    std::vector<Node> nodes{{std::string(board),h,0,{0,0}}};std::set<std::pair<std::string,std::string>>\
    \ seen{{std::string(board),h}};\n    for(std::size_t id=0;id<nodes.size();++id){const\
    \ auto s=nodes[id].board,stock=nodes[id].hand;\n        for(std::size_t j=0;j<stock.size();j++){char\
    \ c=stock[j];if(j&&c==stock[j-1])continue;\n            auto rem=stock;rem.erase(j,1);\n\
    \            for(std::size_t i=0;i<=s.size();++i){if(i&&s[i-1]==c)continue;\n\
    \                auto t=s;t.insert(i,1,c);t=settle(std::move(t));\n          \
    \      if(t.empty()){std::vector<ZumaMove> moves{{i,c}};for(auto u=id;u;u=nodes[u].pred)moves.push_back(nodes[u].move);\n\
    \                    std::reverse(moves.begin(),moves.end());return {WordSearchStatus::found,std::move(moves)};}\n\
    \                if(seen.count({t,rem}))continue;\n                if(nodes.size()>=states)return\
    \ {WordSearchStatus::limit,{}};\n                seen.emplace(t,rem);nodes.push_back({std::move(t),rem,id,{i,c}});\n\
    \            }\n        }\n    }return {WordSearchStatus::impossible,{}};\n}\n\
    // Add each next NONEMPTY word to either end; fuse exactly one equal boundary\
    \ byte.\n// Lowercase ASCII. Return minimum final length.\ninline std::size_t\
    \ boundary_fusion_length(std::span<const std::string_view> words){\n    if(words.empty())return\
    \ 0;\n    auto inf=std::numeric_limits<std::size_t>::max();std::size_t total=0;\n\
    \    for(auto s:words){if(s.empty()||s.find_first_not_of(\"abcdefghijklmnopqrstuvwxyz\"\
    )!=s.npos)throw std::invalid_argument(\"expected lowercase word\");\n        if(s.size()>inf-total){throw\
    \ std::length_error(\"combined length\");} total+=s.size();}\n    std::array<std::size_t,26*26>d;d.fill(inf);auto\
    \ idx=[](char c){return int(c-'a');};\n    d[26*idx(words[0].front())+idx(words[0].back())]=words[0].size();\n\
    \    for(std::size_t i=1;i<words.size();++i){int a=idx(words[i].front()),b=idx(words[i].back());std::array<std::size_t,26*26>\
    \ next;next.fill(inf);\n        for(int l=0;l<26;l++)for(int r=0;r<26;r++)if(d[26*l+r]!=inf){auto\
    \ size=d[26*l+r]+words[i].size();\n            next[26*l+b]=std::min(next[26*l+b],size-(r==a));next[26*a+r]=std::min(next[26*a+r],size-(l==b));}\n\
    \        d=next;\n    }return *std::min_element(d.begin(),d.end());\n}\nenum class\
    \ WordBagStatus {recovered,impossible,undetermined};\nstruct WordBagResult {WordBagStatus\
    \ status;std::vector<std::size_t> count;};\n// Exact recovery with UNIQUE-LITERAL\
    \ elimination only. Unresolved nonempty residue\n// is not classified as impossible.\
    \ Empty dictionary words are not allowed.\ninline WordBagResult recover_pivot_word_bag(std::string_view\
    \ shuffled,std::span<const std::string_view> words){\n    std::array<std::size_t,256>\
    \ left{},owners{};for(unsigned char c:shuffled)++left[c];\n    std::vector<std::array<std::size_t,256>>\
    \ hist(words.size());std::vector<std::vector<unsigned>> letters(words.size());\n\
    \    std::array<std::size_t,256> xor_ids{};std::vector<bool> live(words.size(),true);\n\
    \    for(std::size_t i=0;i<words.size();++i){if(words[i].empty())throw std::invalid_argument(\"\
    empty bag word\");\n        for(unsigned char c:words[i])if(hist[i][c]++==0){++owners[c];xor_ids[c]^=i;letters[i].push_back(c);}}\n\
    \    std::vector<std::size_t> count(words.size());\n    auto remove=[&](std::size_t\
    \ id,std::size_t cnt){for(auto c:letters[id])if(cnt>left[c]/hist[id][c])return\
    \ false;\n        for(auto c:letters[id]){left[c]-=cnt*hist[id][c];--owners[c];xor_ids[c]^=id;}live[id]=false;count[id]=cnt;return\
    \ true;};\n    while(true){bool changed=false;\n        for(unsigned c=0;c<256;c++){if(left[c]&&!owners[c])return\
    \ {WordBagStatus::impossible,{}};\n            if(owners[c]==1){auto id=xor_ids[c];auto\
    \ h=hist[id][c];\n                if(left[c]%h||!remove(id,left[c]/h))return {WordBagStatus::impossible,{}};\n\
    \                changed=true;}}\n        if(changed)continue;\n        // A missing\
    \ letter also forbids EVERY remaining word using it, even shared.\n        for(std::size_t\
    \ i=0;i<words.size();i++)if(live[i]){bool zero=false;for(auto c:letters[i])if(!left[c])zero=true;\n\
    \            if(zero){remove(i,0);changed=true;}}\n        if(!changed)break;\n\
    \    }\n    for(auto n:left)if(n)return {WordBagStatus::undetermined,{}};\n  \
    \  return {WordBagStatus::recovered,std::move(count)};\n}\n// In a subsequence\
    \ of supplied word IDs, adjacent groups differ and adjacent\n// words of equal\
    \ length differ in EXACTLY one byte. Return a longest chain.\ninline std::vector<std::size_t>\
    \ grouped_one_letter_chain(std::span<const std::string_view> w,std::span<const\
    \ int> group) {\n    if(group.size()!=w.size())throw std::invalid_argument(\"\
    group length\");\n    const auto n=w.size();std::vector<std::size_t>d(n,1),prev(n,n);auto\
    \ last=n;\n    for(std::size_t i=0;i<n;++i){for(std::size_t j=0;j<i;++j)if(group[j]!=group[i]&&w[j].size()==w[i].size()&&d[j]+1>d[i]){\n\
    \        unsigned diff=0;for(std::size_t k=0;k<w[i].size()&&diff<=1;++k)diff+=w[j][k]!=w[i][k];\n\
    \        if(diff==1){d[i]=d[j]+1;prev[i]=j;}}\n        if(last==n||d[i]>d[last])last=i;\n\
    \    }std::vector<std::size_t> out;while(last!=n){out.push_back(last);last=prev[last];}std::reverse(out.begin(),out.end());return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/WordAssemblyPuzzles.hpp
  requiredBy:
  - tests/fixed_string_operations_06.cpp
  timestamp: '2026-12-25 02:09:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/WordAssemblyPuzzles.hpp
layout: document
title: "\u5BFE\u79F0\u6587\u5B57\u5217\u884C\u5217\u30FB\u9023\u9396\u524A\u9664\u30FB\
  \u6587\u5B57\u5217\u306E\u69CB\u6210"
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="assemble-symmetric-word-square"></a>

## 辞書語を行に置いて対称な語方陣を作る

長さ N の辞書語を N 行選び、行 i と列 i が同じになる方陣を1つ求める。同じ語を複数行で再使用できる。

- **API:** `dictionary_word_square(N,words,visits=100000)`。WordSquareResult の rows は元の語ID。status は found/impossible/limit。幅不一致は invalid_argument。
- **根拠:** 次行の既に決まった接頭辞は過去の行の該当列から一意。合わない語を直ちに枝刈りし、残りを明示スタックで尽くす。上限打ち切りを不可能とはしない。
- **計算量:** 検査した候補数 V に対し時間 $O(VN+T)$、探索領域 $O(N)$。最悪候補数は指数的。

<a id="finite-hand-zuma-insertion"></a>

## 文字の個数上限付き挿入と同字3連以上の連鎖削除による最小全削除回数

安定な文字列に、与えられた多重集合から文字を1個挿入する。3個以上連続した同じ文字を削除し、安定するまで繰り返す。空列にする最小挿入回数と手順を求める。

- **API:** `zuma_hand_clear(board,hand,states=100000)`。ZumaHandResult の moves は現在盤面の挿入位置と文字。status は found/impossible/limit。初期盤面に消去可能ランがある入力は invalid_argument。
- **根拠:** 安定盤面と残り手札の多重集合を組にした幅優先探索。同じ手札文字、同じラン内の同値な挿入位置だけをまとめる。初回の空盤面が最短。
- **計算量:** 状態空間は指数的。状態上限 S、初期盤面長と手札長の和 L に対して保守的に $O(SL^4\log(S+2))$ 時間、$O(SL)$ 領域。

<a id="fuse-boundary-on-word-attachment"></a>

## 両端への文字列連結と等しい境界文字の縮約による最小長

入力順を保って各語を左端か右端に付ける。結合部の2文字が等しければ1文字にする。最終長を最小化する。

- **API:** `boundary_fusion_length(words)`。空でない英小文字の語を使う。空リストは0。空語や非小文字は invalid_argument。
- **根拠:** 次の費用と新しい両端は現在の両端文字だけで決まる。両端の組ごとに最短長を持ち、右・左の追加を試す。
- **計算量:** 語数 T、総長 L、文字種 A=26。時間 $O(L+TA^2)$、領域 $O(A^2)$。

<a id="recover-word-counts-by-exclusive-letter"></a>

## 合成文字列の文字多重集合から辞書文字列ごとの個数を復元

辞書内の文字列をいくつか連結した文字の多重集合が与えられる。残存候補中の1文字列にだけ含まれる文字を順に利用し、各辞書文字列の使用個数を復元する。

- **API:** `recover_pivot_word_bag(shuffled,words)`。WordBagStatus は recovered/impossible/undetermined。空語を含む辞書は invalid_argument。未決は解ありとも解なしとも主張しない。
- **根拠:** 固有文字の残数はその語の出現数と1語中の文字数の積である。割り切れなければ矛盾、割り切れれば他の全文字からも引く。残数0の文字を含む語は0個に決まる。正の残数が未解決なら未決を返す。
- **計算量:** 語数 T、総入力長 L、文字種 A=256。時間 $O(L+AT^2)$、領域 $O(AT+A)$。

<a id="ordered-grouped-hamming-one-chain"></a>

## 異なるグループかつハミング距離1の隣接条件付き最長文字列部分列

辞書語とグループ番号の列から、元の順に部分列を選ぶ。隣同士が異なるグループで、かつ1文字置換で一致するような最長鎖を求める。

- **API:** `grouped_one_letter_chain(words,groups)`。グループ数と語数の不一致は invalid_argument。長さが異なる語や完全一致語は隣接できない。
- **根拠:** 最後の語を固定する DP。前にある別グループの語のうち同長でハミング距離がちょうど1のものだけを先行候補とする。
- **計算量:** 語数 T、最大長 W。時間 $O(T^2(W+1))$、領域 $O(T)$。

## 使用例

~~~cpp
#include "daily/string/WordAssemblyPuzzles.hpp"
#include <cassert>
int main() {
    { std::array<std::string_view,2> a{"ab","ba"}; assert(eez::daily::dictionary_word_square(2,a).rows.size()==2); }
    { auto w=eez::daily::zuma_hand_clear("aa","a"); assert(w.status==eez::daily::WordSearchStatus::found && w.moves.size()==1); }
    { std::array<std::string_view,3> a{"aa","ab","bc"}; assert(eez::daily::boundary_fusion_length(a)==4); }
    { std::array<std::string_view,2> a{"ab","bc"}; auto w=eez::daily::recover_pivot_word_bag("abbc",a); assert(w.status==eez::daily::WordBagStatus::recovered); }
    { std::array<std::string_view,3> a{"abc","axc","ayc"}; std::array<int,3> g{0,1,0}; assert(eez::daily::grouped_one_letter_chain(a,g).size()==3); }
}
~~~
