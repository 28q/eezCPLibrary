---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/fixed_string_operations_03.cpp
    title: tests/fixed_string_operations_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/BracketEditOperations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/BracketEditOperations.hpp
  bundledCode: "#line 2 \"daily/string/BracketEditOperations.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/BracketEditOperations.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <string>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct BracketSlides {std::size_t\
    \ swaps=0; std::vector<std::pair<std::size_t,std::size_t>> left_moves;};\n// Pull\
    \ '(' at from to position to via consecutive adjacent swaps. Indices are current.\n\
    inline std::optional<BracketSlides> balance_bracket_slides(std::string_view s)\
    \ {\n    BracketSlides out;std::size_t opens=0;\n    for(std::size_t i=0;i<s.size();++i)\
    \ {\n        if(s[i]==')')continue;\n        if(s[i]!='(')return std::nullopt;\n\
    \        if(opens<s.size()/2 && i>2*opens){\n            auto to=2*opens,d=i-to;\n\
    \            if(d>std::numeric_limits<std::size_t>::max()-out.swaps)throw std::overflow_error(\"\
    bracket swaps\");\n            out.swaps+=d;out.left_moves.emplace_back(i,to);\n\
    \        }\n        ++opens;\n    }\n    if(s.size()%2||opens!=s.size()/2)return\
    \ std::nullopt;\n    return out;\n}\n// Complete a word on (),[],{} with the fewest\
    \ insertions; original bytes remain a subsequence.\ninline std::optional<std::string>\
    \ typed_bracket_insertions(std::string_view s,std::size_t max_n=300) {\n    auto\
    \ open=[](char c){return c=='('||c=='['||c=='{';};\n    auto mate=[](char c){switch(c){case\
    \ '(':return ')';case '[':return ']';case '{':return '}';case ')':return '(';case\
    \ ']':return '[';default:return '{';}};\n    for(auto c:s)if(!open(c)&&c!=')'&&c!=']'&&c!='}')return\
    \ std::nullopt;\n    auto n=s.size();if(n>max_n || n==std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"typed bracket limit\");\n    std::vector<std::vector<std::size_t>>\
    \ d(n+1,std::vector<std::size_t>(n+1)),k=d;\n    for(std::size_t l=n;l--;)for(auto\
    \ r=l+1;r<=n;++r){\n        d[l][r]=1+d[l+1][r];k[l][r]=r;\n        if(open(s[l]))for(auto\
    \ j=l+1;j<r;++j)if(s[j]==mate(s[l])&&d[l+1][j]+d[j+1][r]<d[l][r]){\n         \
    \   d[l][r]=d[l+1][j]+d[j+1][r];k[l][r]=j;\n        }\n    }\n    std::string\
    \ out;\n    auto emit=[&](auto&& self,std::size_t l,std::size_t r)->void{\n  \
    \      if(l==r)return;\n        auto j=k[l][r];if(j==r){if(open(s[l])){out+=s[l];out+=mate(s[l]);}else{out+=mate(s[l]);out+=s[l];}self(self,l+1,r);}\n\
    \        else{out+=s[l];self(self,l+1,j);out+=s[j];self(self,j+1,r);}\n    };emit(emit,0,n);return\
    \ out;\n}\n// '*' may vanish or become either one bracket. Return actions per\
    \ original byte;\n// '.' denotes an unused wildcard. Minimize the number of nonempty\
    \ wildcard choices.\ninline std::optional<std::string> nullable_bracket_stars(std::string_view\
    \ s) {\n    std::vector<std::size_t> opens,stars;std::string out(s);\n    for(std::size_t\
    \ i=0;i<s.size();++i) {\n        if(s[i]=='(')opens.push_back(i);\n        else\
    \ if(s[i]=='*'){stars.push_back(i);out[i]='.';}\n        else if(s[i]==')'){\n\
    \            if(!opens.empty())opens.pop_back();\n            else if(!stars.empty()){out[stars.back()]='(';stars.pop_back();}\n\
    \            else return std::nullopt;\n        } else return std::nullopt;\n\
    \    }\n    while(!opens.empty()){if(stars.empty()||stars.back()<opens.back())return\
    \ std::nullopt;\n        out[stars.back()]=')';opens.pop_back();stars.pop_back();}\n\
    \    return out;\n}\n// Repeatedly erase an ADJACENT \"()\" from P until reaching\
    \ Q (which need not be balanced).\n// Returns disjoint originally balanced blocks.\
    \ Postorder erasure of each realizes the plan.\ninline std::optional<std::vector<std::pair<std::size_t,std::size_t>>>\
    \ adjacent_bracket_pair_erases(\n        std::string_view p,std::string_view q,std::size_t\
    \ cell_limit=20'000'000) {\n    if(p.find_first_not_of(\"()\")!=p.npos || q.find_first_not_of(\"\
    ()\")!=q.npos || q.size()>p.size()||(p.size()-q.size())%2)return std::nullopt;\n\
    \    if(p==q)return std::vector<std::pair<std::size_t,std::size_t>>{};\n    const\
    \ auto n=p.size(),m=q.size();\n    if(n==std::numeric_limits<std::size_t>::max()\
    \ || (n+1)>cell_limit/(m+1))throw std::length_error(\"bracket erase cell limit\"\
    );\n    std::vector<std::size_t> st,after(n);\n    for(std::size_t i=0;i<n;++i)if(p[i]=='(')st.push_back(i);else\
    \ if(!st.empty()){after[st.back()]=i+1;st.pop_back();}\n    std::vector<char>\
    \ go((n+1)*(m+1));go[n*(m+1)+m]='.';\n    for(auto i=n;i--;)for(std::size_t j=0;j<=m;++j){\n\
    \        if(j<m&&p[i]==q[j]&&go[(i+1)*(m+1)+j+1])go[i*(m+1)+j]='k';\n        else\
    \ if(after[i]&&go[after[i]*(m+1)+j])go[i*(m+1)+j]='e';\n    }\n    if(!go[0])return\
    \ std::nullopt;\n    std::vector<std::pair<std::size_t,std::size_t>> out;\n  \
    \  for(std::size_t i=0,j=0;i<n;)if(go[i*(m+1)+j]=='k'){++i;++j;}else{out.emplace_back(i,after[i]);i=after[i];}\n\
    \    return out;\n}\nstruct BracketInsertion {std::size_t before; char byte; std::size_t\
    \ count;};\n// Each '(' owns a CONSECUTIVE group of k ')' bytes. Insertions restore\
    \ nesting.\n// Runs are inserted before the indicated ORIGINAL index (n means\
    \ append).\ninline std::optional<std::vector<BracketInsertion>> closing_group_insertions(std::string_view\
    \ s,std::size_t k) {\n    if(!k || s.find_first_not_of(\"()\")!=s.npos)return\
    \ std::nullopt;\n    std::vector<BracketInsertion> out;std::size_t depth=0,partial=0;\n\
    \    for(std::size_t i=0;i<s.size();++i) {\n        if(s[i]=='(') {\n        \
    \    if(partial){out.push_back({i,')',k-partial});partial=0;--depth;}\n      \
    \      ++depth;\n        }else{\n            if(!depth){out.push_back({i,'(',1});depth=1;}\n\
    \            if(++partial==k){partial=0;--depth;}\n        }\n    }\n    if(partial){out.push_back({s.size(),')',k-partial});--depth;}\n\
    \    // Split extremely long tails into chunks whose counts fit size_t.\n    const\
    \ auto groups=std::numeric_limits<std::size_t>::max()/k;\n    while(depth){auto\
    \ t=std::min(depth,groups);out.push_back({s.size(),')',t*k});depth-=t;}\n    return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/BracketEditOperations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/BracketEditOperations.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <string>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct BracketSlides {std::size_t\
    \ swaps=0; std::vector<std::pair<std::size_t,std::size_t>> left_moves;};\n// Pull\
    \ '(' at from to position to via consecutive adjacent swaps. Indices are current.\n\
    inline std::optional<BracketSlides> balance_bracket_slides(std::string_view s)\
    \ {\n    BracketSlides out;std::size_t opens=0;\n    for(std::size_t i=0;i<s.size();++i)\
    \ {\n        if(s[i]==')')continue;\n        if(s[i]!='(')return std::nullopt;\n\
    \        if(opens<s.size()/2 && i>2*opens){\n            auto to=2*opens,d=i-to;\n\
    \            if(d>std::numeric_limits<std::size_t>::max()-out.swaps)throw std::overflow_error(\"\
    bracket swaps\");\n            out.swaps+=d;out.left_moves.emplace_back(i,to);\n\
    \        }\n        ++opens;\n    }\n    if(s.size()%2||opens!=s.size()/2)return\
    \ std::nullopt;\n    return out;\n}\n// Complete a word on (),[],{} with the fewest\
    \ insertions; original bytes remain a subsequence.\ninline std::optional<std::string>\
    \ typed_bracket_insertions(std::string_view s,std::size_t max_n=300) {\n    auto\
    \ open=[](char c){return c=='('||c=='['||c=='{';};\n    auto mate=[](char c){switch(c){case\
    \ '(':return ')';case '[':return ']';case '{':return '}';case ')':return '(';case\
    \ ']':return '[';default:return '{';}};\n    for(auto c:s)if(!open(c)&&c!=')'&&c!=']'&&c!='}')return\
    \ std::nullopt;\n    auto n=s.size();if(n>max_n || n==std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"typed bracket limit\");\n    std::vector<std::vector<std::size_t>>\
    \ d(n+1,std::vector<std::size_t>(n+1)),k=d;\n    for(std::size_t l=n;l--;)for(auto\
    \ r=l+1;r<=n;++r){\n        d[l][r]=1+d[l+1][r];k[l][r]=r;\n        if(open(s[l]))for(auto\
    \ j=l+1;j<r;++j)if(s[j]==mate(s[l])&&d[l+1][j]+d[j+1][r]<d[l][r]){\n         \
    \   d[l][r]=d[l+1][j]+d[j+1][r];k[l][r]=j;\n        }\n    }\n    std::string\
    \ out;\n    auto emit=[&](auto&& self,std::size_t l,std::size_t r)->void{\n  \
    \      if(l==r)return;\n        auto j=k[l][r];if(j==r){if(open(s[l])){out+=s[l];out+=mate(s[l]);}else{out+=mate(s[l]);out+=s[l];}self(self,l+1,r);}\n\
    \        else{out+=s[l];self(self,l+1,j);out+=s[j];self(self,j+1,r);}\n    };emit(emit,0,n);return\
    \ out;\n}\n// '*' may vanish or become either one bracket. Return actions per\
    \ original byte;\n// '.' denotes an unused wildcard. Minimize the number of nonempty\
    \ wildcard choices.\ninline std::optional<std::string> nullable_bracket_stars(std::string_view\
    \ s) {\n    std::vector<std::size_t> opens,stars;std::string out(s);\n    for(std::size_t\
    \ i=0;i<s.size();++i) {\n        if(s[i]=='(')opens.push_back(i);\n        else\
    \ if(s[i]=='*'){stars.push_back(i);out[i]='.';}\n        else if(s[i]==')'){\n\
    \            if(!opens.empty())opens.pop_back();\n            else if(!stars.empty()){out[stars.back()]='(';stars.pop_back();}\n\
    \            else return std::nullopt;\n        } else return std::nullopt;\n\
    \    }\n    while(!opens.empty()){if(stars.empty()||stars.back()<opens.back())return\
    \ std::nullopt;\n        out[stars.back()]=')';opens.pop_back();stars.pop_back();}\n\
    \    return out;\n}\n// Repeatedly erase an ADJACENT \"()\" from P until reaching\
    \ Q (which need not be balanced).\n// Returns disjoint originally balanced blocks.\
    \ Postorder erasure of each realizes the plan.\ninline std::optional<std::vector<std::pair<std::size_t,std::size_t>>>\
    \ adjacent_bracket_pair_erases(\n        std::string_view p,std::string_view q,std::size_t\
    \ cell_limit=20'000'000) {\n    if(p.find_first_not_of(\"()\")!=p.npos || q.find_first_not_of(\"\
    ()\")!=q.npos || q.size()>p.size()||(p.size()-q.size())%2)return std::nullopt;\n\
    \    if(p==q)return std::vector<std::pair<std::size_t,std::size_t>>{};\n    const\
    \ auto n=p.size(),m=q.size();\n    if(n==std::numeric_limits<std::size_t>::max()\
    \ || (n+1)>cell_limit/(m+1))throw std::length_error(\"bracket erase cell limit\"\
    );\n    std::vector<std::size_t> st,after(n);\n    for(std::size_t i=0;i<n;++i)if(p[i]=='(')st.push_back(i);else\
    \ if(!st.empty()){after[st.back()]=i+1;st.pop_back();}\n    std::vector<char>\
    \ go((n+1)*(m+1));go[n*(m+1)+m]='.';\n    for(auto i=n;i--;)for(std::size_t j=0;j<=m;++j){\n\
    \        if(j<m&&p[i]==q[j]&&go[(i+1)*(m+1)+j+1])go[i*(m+1)+j]='k';\n        else\
    \ if(after[i]&&go[after[i]*(m+1)+j])go[i*(m+1)+j]='e';\n    }\n    if(!go[0])return\
    \ std::nullopt;\n    std::vector<std::pair<std::size_t,std::size_t>> out;\n  \
    \  for(std::size_t i=0,j=0;i<n;)if(go[i*(m+1)+j]=='k'){++i;++j;}else{out.emplace_back(i,after[i]);i=after[i];}\n\
    \    return out;\n}\nstruct BracketInsertion {std::size_t before; char byte; std::size_t\
    \ count;};\n// Each '(' owns a CONSECUTIVE group of k ')' bytes. Insertions restore\
    \ nesting.\n// Runs are inserted before the indicated ORIGINAL index (n means\
    \ append).\ninline std::optional<std::vector<BracketInsertion>> closing_group_insertions(std::string_view\
    \ s,std::size_t k) {\n    if(!k || s.find_first_not_of(\"()\")!=s.npos)return\
    \ std::nullopt;\n    std::vector<BracketInsertion> out;std::size_t depth=0,partial=0;\n\
    \    for(std::size_t i=0;i<s.size();++i) {\n        if(s[i]=='(') {\n        \
    \    if(partial){out.push_back({i,')',k-partial});partial=0;--depth;}\n      \
    \      ++depth;\n        }else{\n            if(!depth){out.push_back({i,'(',1});depth=1;}\n\
    \            if(++partial==k){partial=0;--depth;}\n        }\n    }\n    if(partial){out.push_back({s.size(),')',k-partial});--depth;}\n\
    \    // Split extremely long tails into chunks whose counts fit size_t.\n    const\
    \ auto groups=std::numeric_limits<std::size_t>::max()/k;\n    while(depth){auto\
    \ t=std::min(depth,groups);out.push_back({s.size(),')',t*k});depth-=t;}\n    return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/BracketEditOperations.hpp
  requiredBy:
  - tests/fixed_string_operations_03.cpp
  timestamp: '2026-12-25 01:54:58+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/BracketEditOperations.hpp
layout: document
title: "\u62EC\u5F27\u306E\u633F\u5165\u30FB\u96A3\u63A5\u4EA4\u63DB\u30FB\u6D88\u53BB"
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="adjacent-swaps-to-balanced-parentheses"></a>

## 隣接交換で括弧を正しく並べる

丸括弧列から隣接 2 文字の交換だけで正しい括弧列を作る。

- **API:** `balance_bracket_slides(P)`。`swaps` は最少回数、`left_moves` の各 `(i,j)` は現在位置 $i$ の開き括弧を $j$ まで左へ移す。開閉の数が違うか不正な文字なら `nullopt`、回数の桁あふれは `overflow_error`。
- **根拠:** 0 始まりで $j$ 番目の開き括弧の元位置を $x_j$ とすると、目標位置は $2j$ 以下が必要。$\min(x_j,2j)$ は増加列で全制約を満たす。左から移せば各文字は必要な分だけ移動し、下界を達成する。
- **計算量:** 時間 $O(N)$、出力以外は $O(1)$。

<a id="typed-bracket-insertion-completion"></a>

## 3種類の括弧を最少挿入で補完する

`()[]{}` の文字列に記号を挿入して、対応する種類が正しく入れ子になる列を作る。

- **API:** `typed_bracket_insertions(P,max_n=300)`。不正な文字は `nullopt`、長さ上限超過は `length_error`。元文字の置換・削除は不可。
- **根拠:** 元の左端が挿入文字と組になる場合は、その隣に相方を入れてよい。そうでないときは後ろの対応する閉じ括弧と組にして、間と外を独立に補完する。最適な分割を区間 DP から復元する。
- **計算量:** 時間 $O(N^3)$、領域 $O(N^2)$。

<a id="nullable-star-bracket-expansion"></a>

## * を空・(・) に置換する正則括弧列補完

丸括弧と星印の列を、星印を空文字または括弧 1 文字にして正しい括弧列にする。

- **API:** `nullable_bracket_stars(P)`。返す文字列の `.` は消す星印。元の括弧は変えない。成立しない入力は `nullopt`。
- **根拠:** 実在する開き括弧で閉じ括弧を優先的に満たす。足りなければ直前までの星印を開きにする。最後に残った開きは、それより右の星印を閉じにする必要がある。元の括弧同士を最大数組にした分だけ星印の使用が少ない。
- **計算量:** 時間・領域 $O(N)$。

<a id="adjacent-bracket-pair-erasure"></a>

## 隣接する () だけを消して目標列を残す

丸括弧列 $P$ の隣接する `()` を反復削除し、指定した $Q$ を残せるか判定する。$Q$ 自体は正しい括弧列でなくてよい。

- **API:** `adjacent_bracket_pair_erases(P,Q,cell_limit=20000000)`。半開区間の列を返す。各区間の内側から対応組を消すと再生できる。不可能・不正は `nullopt`。DP 上限超過は `length_error`。手数は $(N-M)/2$。
- **根拠:** 残す文字は途中も消えないので、その間の削除部分は独立した正しい括弧列が必要十分。左端を保存して目標を 1 文字進めるか、スタックが対応づけた閉じ括弧までまとめて削るかを DP する。
- **計算量:** 非空の目標では時間・領域 $O(NM)$。空の目標では $O(N)$。

<a id="consecutive-closing-group-insertions"></a>

## 各開き括弧に連続 K 個の閉じ括弧が対応する最小挿入数

各開き括弧に対し、閉じ側が連続した $K$ 個の `)` である正しい入れ子にする。入力に足す括弧数を最小化する。

- **API:** `closing_group_insertions(P,K)`。`BracketInsertion{before,byte,count}` を列の順に元位置 `before` の直前に足す。末尾は $N$。$K=0$ または不正文字は `nullopt`。圧縮出力なので $NK$ 文字を生成しない。
- **根拠:** 閉じグループの途中で開きが来れば不足分の閉じを先に補う必要がある。開きなしで閉じが来れば開きを 1 個補う。残った開きには末尾で不足分のみを補う。途中の不完全グループを早く閉じても後の閉じの連続は利用できず、有利にならない。
- **計算量:** 時間 $O(N)$、圧縮出力以外 $O(1)$。

## 使用例

~~~cpp
#include "daily/string/BracketEditOperations.hpp"
#include <cassert>
int main() {
    { auto w=eez::daily::balance_bracket_slides("))(("); assert(w && w->swaps==3); }
    { auto w=eez::daily::typed_bracket_insertions("([)"); assert(w && w->size()==4); }
    { auto w=eez::daily::nullable_bracket_stars("(*)"); assert(w && *w=="(.)"); }
    { auto w=eez::daily::adjacent_bracket_pair_erases("(()))",")"); assert(w && w->size()==1); }
    { auto w=eez::daily::closing_group_insertions("(()))",2); assert(w && w->size()==1 && (*w)[0].count==1); }
}
~~~
