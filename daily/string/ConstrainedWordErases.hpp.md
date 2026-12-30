---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/fixed_string_operations_02.cpp
    title: tests/fixed_string_operations_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/ConstrainedWordErases.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/ConstrainedWordErases.hpp
  bundledCode: "#line 2 \"daily/string/ConstrainedWordErases.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ConstrainedWordErases.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <optional>\n#include <set>\n#include <stdexcept>\n#include <string>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Minimum unit deletions making a SINGLE prescribed word cease to be a\
    \ subsequence.\n// Updating only states whose literal equals P[i] also works when\
    \ Q has repeated bytes.\ninline std::optional<std::size_t> break_literal_subsequence(std::string_view\
    \ p,std::string_view q) {\n    if(q.empty())return std::nullopt;\n    if(p.size()<q.size())return\
    \ 0;\n    std::array<std::vector<std::size_t>,256> states;\n    for(std::size_t\
    \ j=0;j<q.size();++j)states[static_cast<unsigned char>(q[j])].push_back(j);\n\
    \    const auto inf=std::numeric_limits<std::size_t>::max();\n    std::vector<std::size_t>\
    \ dp(q.size(),inf);dp[0]=0;\n    for(unsigned char c:p){\n        for(auto it=states[c].rbegin();it!=states[c].rend();++it)\
    \ {\n            const auto j=*it;\n            if(dp[j]==inf)continue;\n    \
    \        if(j+1<q.size())dp[j+1]=std::min(dp[j+1],dp[j]);\n            ++dp[j];\
    \ // forbid the match by deleting P[i]\n        }\n    }\n    return *std::min_element(dp.begin(),dp.end());\n\
    }\nstruct HistogramPatch {std::size_t left;std::string replacement;};\n// Replace\
    \ one interval by an equally long literal to match Q's histogram.\ninline std::optional<HistogramPatch>\
    \ histogram_patch(std::string_view p,std::string_view q) {\n    if(p.size()!=q.size())return\
    \ std::nullopt;\n    std::array<std::size_t,256> a{},b{};\n    for(unsigned char\
    \ c:p)++a[c];\n    for(unsigned char c:q)++b[c];\n    std::size_t over=0;\n  \
    \  for(unsigned c=0;c<256;++c)over+=a[c]>b[c];\n    if(!over)return HistogramPatch{0,{}};\n\
    \    std::size_t lo=0,start=0,len=p.size();\n    for(std::size_t r=0;r<p.size();++r)\
    \ {\n        auto c=static_cast<unsigned char>(p[r]);\n        if(--a[c]==b[c])--over;\n\
    \        while(!over) {\n            if(r-lo+1<len){start=lo;len=r-lo+1;}\n  \
    \          auto d=static_cast<unsigned char>(p[lo++]);\n            if(a[d]++==b[d])++over;\n\
    \        }\n    }\n    a.fill(0);\n    for(std::size_t i=0;i<p.size();++i)if(i<start||i>=start+len)++a[static_cast<unsigned\
    \ char>(p[i])];\n    std::string replacement;\n    for(unsigned c=0;c<256;++c)replacement.append(b[c]-a[c],static_cast<char>(c));\n\
    \    return HistogramPatch{start,std::move(replacement)};\n}\n// One move removes\
    \ a nonempty uniform prefix and nonempty uniform suffix of the\n// SAME byte.\
    \ They cannot overlap. Returns an interval of minimum residual length.\ninline\
    \ std::pair<std::size_t,std::size_t> equal_end_peel(std::string_view p) {\n  \
    \  std::size_t l=0,r=p.size();\n    while(r-l>=2 && p[l]==p[r-1]){\n        char\
    \ c=p[l];\n        while(l<r && p[l]==c)++l;\n        while(l<r && p[r-1]==c)--r;\n\
    \    }\n    return {l,r};\n}\n// In one move erase any TWO surviving positions\
    \ carrying DIFFERENT bytes.\n// Pair indices refer to the original P; each appears\
    \ at most once.\ninline std::optional<std::vector<std::pair<std::size_t,std::size_t>>>\
    \ erase_unlike_pairs(\n        std::string_view p,std::string_view q) {\n    if(p.size()<q.size()\
    \ || (p.size()-q.size())%2)return std::nullopt;\n    std::array<std::vector<std::size_t>,256>\
    \ buckets;\n    std::size_t j=0,n=(p.size()-q.size())/2;\n    for(std::size_t\
    \ i=0;i<p.size();++i) {\n        if(j<q.size() && p[i]==q[j])++j;\n        else\
    \ buckets[static_cast<unsigned char>(p[i])].push_back(i);\n    }\n    if(j!=q.size())return\
    \ std::nullopt;\n    std::vector<std::size_t> flat;\n    for(const auto& b:buckets)\
    \ {\n        if(b.size()>n)return std::nullopt;\n        flat.insert(flat.end(),b.begin(),b.end());\n\
    \    }\n    std::vector<std::pair<std::size_t,std::size_t>> out;\n    for(std::size_t\
    \ i=0;i<n;++i)out.emplace_back(flat[i],flat[i+n]);\n    return out;\n}\nstruct\
    \ StarErase {std::string word; std::vector<std::size_t> erased;};\n// At each\
    \ '*' erase it and an occurrence of the smallest byte to its left.\n// Choose\
    \ ties to obtain the lexicographically smallest final byte string.\ninline std::optional<StarErase>\
    \ star_erase_minimum(std::string_view p) {\n    std::array<std::vector<std::size_t>,256>\
    \ loc;\n    std::set<unsigned> active;\n    std::vector<bool> dead(p.size());\n\
    \    StarErase out;\n    for(std::size_t i=0;i<p.size();i++){\n        unsigned\
    \ char c=p[i];\n        if(c!='*'){if(loc[c].empty())active.insert(c);loc[c].push_back(i);continue;}\n\
    \        if(active.empty())return std::nullopt;\n        auto it=active.begin();auto&\
    \ xs=loc[*it];\n        dead[i]=dead[xs.back()]=true;out.erased.push_back(xs.back());xs.pop_back();\n\
    \        if(xs.empty())active.erase(it);\n    }\n    for(std::size_t i=0;i<p.size();++i)if(!dead[i])out.word.push_back(p[i]);\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ConstrainedWordErases.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/ConstrainedWordErases.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <optional>\n#include <set>\n#include <stdexcept>\n#include <string>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Minimum unit deletions making a SINGLE prescribed word cease to be a\
    \ subsequence.\n// Updating only states whose literal equals P[i] also works when\
    \ Q has repeated bytes.\ninline std::optional<std::size_t> break_literal_subsequence(std::string_view\
    \ p,std::string_view q) {\n    if(q.empty())return std::nullopt;\n    if(p.size()<q.size())return\
    \ 0;\n    std::array<std::vector<std::size_t>,256> states;\n    for(std::size_t\
    \ j=0;j<q.size();++j)states[static_cast<unsigned char>(q[j])].push_back(j);\n\
    \    const auto inf=std::numeric_limits<std::size_t>::max();\n    std::vector<std::size_t>\
    \ dp(q.size(),inf);dp[0]=0;\n    for(unsigned char c:p){\n        for(auto it=states[c].rbegin();it!=states[c].rend();++it)\
    \ {\n            const auto j=*it;\n            if(dp[j]==inf)continue;\n    \
    \        if(j+1<q.size())dp[j+1]=std::min(dp[j+1],dp[j]);\n            ++dp[j];\
    \ // forbid the match by deleting P[i]\n        }\n    }\n    return *std::min_element(dp.begin(),dp.end());\n\
    }\nstruct HistogramPatch {std::size_t left;std::string replacement;};\n// Replace\
    \ one interval by an equally long literal to match Q's histogram.\ninline std::optional<HistogramPatch>\
    \ histogram_patch(std::string_view p,std::string_view q) {\n    if(p.size()!=q.size())return\
    \ std::nullopt;\n    std::array<std::size_t,256> a{},b{};\n    for(unsigned char\
    \ c:p)++a[c];\n    for(unsigned char c:q)++b[c];\n    std::size_t over=0;\n  \
    \  for(unsigned c=0;c<256;++c)over+=a[c]>b[c];\n    if(!over)return HistogramPatch{0,{}};\n\
    \    std::size_t lo=0,start=0,len=p.size();\n    for(std::size_t r=0;r<p.size();++r)\
    \ {\n        auto c=static_cast<unsigned char>(p[r]);\n        if(--a[c]==b[c])--over;\n\
    \        while(!over) {\n            if(r-lo+1<len){start=lo;len=r-lo+1;}\n  \
    \          auto d=static_cast<unsigned char>(p[lo++]);\n            if(a[d]++==b[d])++over;\n\
    \        }\n    }\n    a.fill(0);\n    for(std::size_t i=0;i<p.size();++i)if(i<start||i>=start+len)++a[static_cast<unsigned\
    \ char>(p[i])];\n    std::string replacement;\n    for(unsigned c=0;c<256;++c)replacement.append(b[c]-a[c],static_cast<char>(c));\n\
    \    return HistogramPatch{start,std::move(replacement)};\n}\n// One move removes\
    \ a nonempty uniform prefix and nonempty uniform suffix of the\n// SAME byte.\
    \ They cannot overlap. Returns an interval of minimum residual length.\ninline\
    \ std::pair<std::size_t,std::size_t> equal_end_peel(std::string_view p) {\n  \
    \  std::size_t l=0,r=p.size();\n    while(r-l>=2 && p[l]==p[r-1]){\n        char\
    \ c=p[l];\n        while(l<r && p[l]==c)++l;\n        while(l<r && p[r-1]==c)--r;\n\
    \    }\n    return {l,r};\n}\n// In one move erase any TWO surviving positions\
    \ carrying DIFFERENT bytes.\n// Pair indices refer to the original P; each appears\
    \ at most once.\ninline std::optional<std::vector<std::pair<std::size_t,std::size_t>>>\
    \ erase_unlike_pairs(\n        std::string_view p,std::string_view q) {\n    if(p.size()<q.size()\
    \ || (p.size()-q.size())%2)return std::nullopt;\n    std::array<std::vector<std::size_t>,256>\
    \ buckets;\n    std::size_t j=0,n=(p.size()-q.size())/2;\n    for(std::size_t\
    \ i=0;i<p.size();++i) {\n        if(j<q.size() && p[i]==q[j])++j;\n        else\
    \ buckets[static_cast<unsigned char>(p[i])].push_back(i);\n    }\n    if(j!=q.size())return\
    \ std::nullopt;\n    std::vector<std::size_t> flat;\n    for(const auto& b:buckets)\
    \ {\n        if(b.size()>n)return std::nullopt;\n        flat.insert(flat.end(),b.begin(),b.end());\n\
    \    }\n    std::vector<std::pair<std::size_t,std::size_t>> out;\n    for(std::size_t\
    \ i=0;i<n;++i)out.emplace_back(flat[i],flat[i+n]);\n    return out;\n}\nstruct\
    \ StarErase {std::string word; std::vector<std::size_t> erased;};\n// At each\
    \ '*' erase it and an occurrence of the smallest byte to its left.\n// Choose\
    \ ties to obtain the lexicographically smallest final byte string.\ninline std::optional<StarErase>\
    \ star_erase_minimum(std::string_view p) {\n    std::array<std::vector<std::size_t>,256>\
    \ loc;\n    std::set<unsigned> active;\n    std::vector<bool> dead(p.size());\n\
    \    StarErase out;\n    for(std::size_t i=0;i<p.size();i++){\n        unsigned\
    \ char c=p[i];\n        if(c!='*'){if(loc[c].empty())active.insert(c);loc[c].push_back(i);continue;}\n\
    \        if(active.empty())return std::nullopt;\n        auto it=active.begin();auto&\
    \ xs=loc[*it];\n        dead[i]=dead[xs.back()]=true;out.erased.push_back(xs.back());xs.pop_back();\n\
    \        if(xs.empty())active.erase(it);\n    }\n    for(std::size_t i=0;i<p.size();++i)if(!dead[i])out.word.push_back(p[i]);\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/ConstrainedWordErases.hpp
  requiredBy:
  - tests/fixed_string_operations_02.cpp
  timestamp: '2026-12-25 01:49:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/ConstrainedWordErases.hpp
layout: document
title: "\u9078\u3079\u308B\u4F4D\u7F6E\u306B\u5236\u7D04\u306E\u3042\u308B\u6587\u5B57\
  \u524A\u9664\u30FB\u7F6E\u63DB"
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="break-literal-subsequence"></a>

## 指定語が部分列でなくなる最少文字削除

$P$ から何文字かを消し、空でない指定語 $Q$ が部分列としても現れないようにする。必要な削除数の最小値を求める。

- **API:** `break_literal_subsequence(P,Q)`。`optional<size_t>`。$Q$ が空なら `nullopt`、最初から含まなければ 0。
- **根拠:** 貪欲な部分列照合で進んだ文字数を状態とし、全文字一致だけ禁止する。次に必要な文字と違う場合は保持が有利。一致する状態だけ、消すか進めるかの更新を逆順で行う。これは出現組数が少ないとき、汎用オートマトン DP の全状態走査より軽い。
- **計算量:** 時間 $O(N+M+H)$、領域 $O(M)$。$H$ は $P_i=Q_j$ となる添字組数。

<a id="histogram-interval-patch"></a>

## 1区間の書換えで文字頻度を一致させる最短区間

$P$ の 1 区間を同じ長さの任意文字列に書き換え、各文字の個数を $Q$ と一致させる。最短の書き換え区間と置換内容を求める。

- **API:** `histogram_patch(P,Q)`。`optional<HistogramPatch{left,replacement}>`。長さ不一致は `nullopt`。既に同じ分布なら空の書き換え。
- **根拠:** 区間外で各文字の個数が目標以下なら、不足分を区間内に書き込むことができ、それ以外は不可能。進む窓の外側で個数超過の文字種数を維持し、各右端で可能な最短窓を比較する。
- **計算量:** 時間 $O(N+A)$、結果を除く領域 $O(A)$。$A=256$。

<a id="uniform-double-ended-peeling"></a>

## 同じ文字からなる接頭辞と接尾辞を同時に消す

同じ 1 種類の文字だけからなる空でない接頭辞と接尾辞を、重ならないように選んで同時に消す。残す文字数を最小化する。

- **API:** `equal_end_peel(P)`。`pair<size_t,size_t>`。両端が違う場合は削れず、長さ 1 の同文字列は空にできない。
- **根拠:** 両端が一致し異なるランなら、片側のランだけを先に尽くすとそこで止まる。両側のランをすべて同時に削る選択が最も短い候補を含む。全体が一つのランで 2 文字以上なら、二つに分割し全削除できる。
- **計算量:** 時間 $O(N)$、補助領域 $O(1)$。
- **関連:** [残す長さだけを返す別API](BoundariesAndLetterWindows.hpp.html#text-erase-uniform-pairs-of-end-blocks)。

<a id="delete-unlike-position-pairs"></a>

## 異なる記号2個の同時削除による目標部分列の構成

$P$ の異なる値をもつ任意の 2 位置を同時に消す。$Q$ を順序通りに残せるかを判定し、できれば消去ペアを列挙する。

- **API:** `erase_unlike_pairs(P,Q)`。`optional<vector<pair<size_t,size_t>>>`。2 位置は隣接していなくてよい。ペアの添字はすべて操作前のもの。
- **根拠:** まず $Q$ を貪欲に埋め込む。どの埋め込みでも残るべき文字の個数は同じ。余りが $2h$ 個で全ての文字数が $h$ 以下であることが必要。余りを文字種ごとに並べ、前半と後半の対応位置を組にすれば同字は距離 $h$ に届かず、十分性も示せる。
- **計算量:** 時間・領域 $O(N+A)$。$A=256$。

<a id="star-erase-lexicographic-tie"></a>

## 各 * と左側残存最小文字の削除による辞書順最小列

左から各星印で、その星と左に残る最小バイト 1 個を削る。同じ値の候補から選択して、最終文字列を辞書順最小にする。

- **API:** `star_erase_minimum(P)`。`optional<StarErase{word,erased}>`。消せる文字がない星印があれば `nullopt`。文字順は符号なしバイト順。
- **根拠:** 消す文字の値は毎回決まるので、位置の選択で後続操作の個数条件は変わらない。最小文字の右端を優先して削れば、同じ値の早い出現を残せる。間の文字はそれ以上であるため辞書順で悪化しない。
- **計算量:** 文字種数 $A\le256$ で時間 $O(N\log(A+2))$、領域 $O(N+A)$。

## 使用例

~~~cpp
#include "daily/string/ConstrainedWordErases.hpp"
#include <cassert>
int main() {
    { assert(eez::daily::break_literal_subsequence("aabb","ab")==2); }
    { auto x=eez::daily::histogram_patch("aaaa","aabb"); assert(x && x->replacement=="bb"); }
    { auto [l,r]=eez::daily::equal_end_peel("aabccbaa"); assert(l==r); }
    { auto x=eez::daily::erase_unlike_pairs("xyabc","abc"); assert(x && x->size()==1); }
    { auto x=eez::daily::star_erase_minimum("aaba*"); assert(x && x->word=="aab"); }
}
~~~
