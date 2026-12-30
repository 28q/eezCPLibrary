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
    - https://28q.github.io/eezCPLibrary/daily/string/LiteralExpansionOperations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/LiteralExpansionOperations.hpp
  bundledCode: "#line 2 \"daily/string/LiteralExpansionOperations.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/LiteralExpansionOperations.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <set>\n#include\
    \ <stdexcept>\n#include <string>\n#include <string_view>\n#include <vector>\n\n\
    namespace eez::daily {\n\n// Delete at most k bytes; minimize decimal run-length\
    \ encoding length, omitting a count of 1.\ninline std::size_t shortest_rle_after_deletions(std::string_view\
    \ s,std::size_t k,std::size_t max_n=400){\n    const auto n=s.size();if(k>=n)return\
    \ 0;\n    if(n>max_n||n==std::numeric_limits<std::size_t>::max())throw std::length_error(\"\
    RLE length limit\");\n    std::vector<std::size_t> run(n+1);for(std::size_t i=1;i<=n;++i)run[i]=1+(i>1?std::to_string(i).size():0);\n\
    \    std::vector<std::vector<std::size_t>> d(n+1,std::vector<std::size_t>(k+1));\n\
    \    for(auto i=n;i--;)for(std::size_t b=0;b<=k;++b){\n        std::size_t best=b\
    \ ? d[i+1][b-1] : n,count=0,removed=0;\n        for(auto j=i;j<n;++j){if(s[j]==s[i])++count;else\
    \ if(++removed>b)break;\n            best=std::min(best,run[count]+d[j+1][b-removed]);}\n\
    \        d[i][b]=best;\n    }\n    return d[0][k];\n}\n// Remove a block of c\
    \ equal adjacent bytes for c*c points. Maximize total points.\ninline std::size_t\
    \ square_run_removal_score(std::string_view s,std::size_t max_n=90){\n    const\
    \ auto n=s.size();if(!n)return 0;auto lim=std::numeric_limits<std::size_t>::max();\n\
    \    if(n>max_n||n>lim/n/n)throw std::length_error(\"remove boxes table limit\"\
    );\n    std::vector<std::size_t> memo(n*n*n);\n    auto solve=[&](auto&& self,std::size_t\
    \ l,std::size_t r,std::size_t carry)->std::size_t{\n        if(l==r)return 0;\n\
    \        while(r>l+1&&s[r-1]==s[r-2]){--r;++carry;}\n        auto& v=memo[(l*n+(r-1))*n+carry];if(v)return\
    \ v;\n        auto group=carry+1;v=self(self,l,r-1,0)+group*group;\n        for(auto\
    \ j=l;j+1<r;++j)if(s[j]==s[r-1])v=std::max(v,self(self,j+1,r-1,0)+self(self,l,j+1,group));\n\
    \        return v;\n    };return solve(solve,0,n,0);\n}\n// Positive digit runs\
    \ have length <=3 and may be split into several decimal lengths;\n// each length\
    \ represents that many arbitrary lowercase letters.\ninline bool abbreviated_words_intersect(std::string_view\
    \ p,std::string_view q,std::size_t visit_limit=2'000'000){\n    auto digit=[](char\
    \ c){return c>='1'&&c<='9';};\n    auto validate=[&](std::string_view s){unsigned\
    \ k=0;for(char c:s)if(digit(c)){if(++k>3)throw std::invalid_argument(\"digit run\
    \ longer than three\");}\n        else{if(c<'a'||c>'z')throw std::invalid_argument(\"\
    invalid abbreviation\");k=0;}};\n    validate(p);validate(q);const auto n=p.size(),m=q.size(),max=std::numeric_limits<std::size_t>::max();\n\
    \    if(n==max||m==max||n+1>visit_limit/(m+1))throw std::length_error(\"abbreviation\
    \ table limit\");\n    std::vector<std::set<int>> states((n+1)*(m+1));states[0].insert(0);std::size_t\
    \ visits=1;\n    auto add=[&](std::size_t i,std::size_t j,int d){if(states[i*(m+1)+j].insert(d).second\
    \ && ++visits>visit_limit)throw std::length_error(\"abbreviation state limit\"\
    );};\n    for(std::size_t i=0;i<=n;++i)for(std::size_t j=0;j<=m;++j)for(auto d:states[i*(m+1)+j]){\n\
    \        if(d<=0&&i<n&&digit(p[i])){int x=0;for(auto h=i;h<n&&digit(p[h]);++h){x=x*10+(p[h]-'0');add(h+1,j,d+x);}}\n\
    \        if(d>=0&&j<m&&digit(q[j])){int x=0;for(auto h=j;h<m&&digit(q[h]);++h){x=x*10+(q[h]-'0');add(i,h+1,d-x);}}\n\
    \        if(d<0&&i<n&&!digit(p[i]))add(i+1,j,d+1);\n        if(d>0&&j<m&&!digit(q[j]))add(i,j+1,d-1);\n\
    \        if(d==0&&i<n&&j<m&&!digit(p[i])&&p[i]==q[j])add(i+1,j+1,0);\n    }\n\
    \    return states.back().count(0)!=0;\n}\n// At every generation A->BC, B->CA,\
    \ C->AB simultaneously. Query without expansion.\nclass TernaryExpansionWord {\n\
    \    std::string base_;\npublic:\n    explicit TernaryExpansionWord(std::string_view\
    \ p):base_(p){\n        if(p.find_first_not_of(\"ABC\")!=p.npos)throw std::invalid_argument(\"\
    not an ABC word\");\n    }\n    std::optional<char> at(std::uint64_t t,std::uint64_t\
    \ i) const {\n        const auto parent=t>=64?0:i>>t;if(parent>=base_.size())return\
    \ std::nullopt;\n        auto bits=t>=64?i:i&((std::uint64_t(1)<<t)-1);\n    \
    \    unsigned delta=unsigned(t%3)+std::popcount(bits);\n        return char('A'+(base_[std::size_t(parent)]-'A'+delta)%3);\n\
    \    }\n};\n// Insert a full copy of literal W at any current boundary, starting\
    \ from empty.\n// Exact even when W overlaps with itself (a leftmost greedy erase\
    \ is NOT assumed).\ninline bool nested_literal_insertions(std::string_view s,std::string_view\
    \ w,std::size_t max_n=150){\n    if(w.empty())throw std::invalid_argument(\"empty\
    \ inserted word\");\n    const auto n=s.size(),m=w.size();if(!n)return true;if(n%m)return\
    \ false;\n    if(n>max_n||n==std::numeric_limits<std::size_t>::max())throw std::length_error(\"\
    literal insertion length\");\n    if(m==1)return s.find_first_not_of(w)==s.npos;\n\
    \    if((n+1)>std::numeric_limits<std::size_t>::max()/(n+1)/m)throw std::length_error(\"\
    literal insertion table\");\n    const auto width=n+1;std::vector<char> t(m*width*width);\n\
    \    auto id=[&](std::size_t j,std::size_t l,std::size_t r){return (j*width+l)*width+r;};\n\
    \    auto g=[&](std::size_t l,std::size_t r){return l==r||t[id(0,l,r)];};\n  \
    \  for(std::size_t len=1;len<=n;++len)for(std::size_t l=0;l<=n-len;++l){const\
    \ auto r=l+len;\n        const auto j=(m-(len%m))%m;\n        if(s[l]!=w[j])continue;\n\
    \        if(j+1==m){t[id(j,l,r)]=g(l+1,r);continue;}\n        for(auto u=l+1;u<r;u+=m)if(g(l+1,u)&&t[id(j+1,u,r)]){t[id(j,l,r)]=true;break;}\n\
    \    }\n    return g(0,n);\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/LiteralExpansionOperations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/LiteralExpansionOperations.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <set>\n#include\
    \ <stdexcept>\n#include <string>\n#include <string_view>\n#include <vector>\n\n\
    namespace eez::daily {\n\n// Delete at most k bytes; minimize decimal run-length\
    \ encoding length, omitting a count of 1.\ninline std::size_t shortest_rle_after_deletions(std::string_view\
    \ s,std::size_t k,std::size_t max_n=400){\n    const auto n=s.size();if(k>=n)return\
    \ 0;\n    if(n>max_n||n==std::numeric_limits<std::size_t>::max())throw std::length_error(\"\
    RLE length limit\");\n    std::vector<std::size_t> run(n+1);for(std::size_t i=1;i<=n;++i)run[i]=1+(i>1?std::to_string(i).size():0);\n\
    \    std::vector<std::vector<std::size_t>> d(n+1,std::vector<std::size_t>(k+1));\n\
    \    for(auto i=n;i--;)for(std::size_t b=0;b<=k;++b){\n        std::size_t best=b\
    \ ? d[i+1][b-1] : n,count=0,removed=0;\n        for(auto j=i;j<n;++j){if(s[j]==s[i])++count;else\
    \ if(++removed>b)break;\n            best=std::min(best,run[count]+d[j+1][b-removed]);}\n\
    \        d[i][b]=best;\n    }\n    return d[0][k];\n}\n// Remove a block of c\
    \ equal adjacent bytes for c*c points. Maximize total points.\ninline std::size_t\
    \ square_run_removal_score(std::string_view s,std::size_t max_n=90){\n    const\
    \ auto n=s.size();if(!n)return 0;auto lim=std::numeric_limits<std::size_t>::max();\n\
    \    if(n>max_n||n>lim/n/n)throw std::length_error(\"remove boxes table limit\"\
    );\n    std::vector<std::size_t> memo(n*n*n);\n    auto solve=[&](auto&& self,std::size_t\
    \ l,std::size_t r,std::size_t carry)->std::size_t{\n        if(l==r)return 0;\n\
    \        while(r>l+1&&s[r-1]==s[r-2]){--r;++carry;}\n        auto& v=memo[(l*n+(r-1))*n+carry];if(v)return\
    \ v;\n        auto group=carry+1;v=self(self,l,r-1,0)+group*group;\n        for(auto\
    \ j=l;j+1<r;++j)if(s[j]==s[r-1])v=std::max(v,self(self,j+1,r-1,0)+self(self,l,j+1,group));\n\
    \        return v;\n    };return solve(solve,0,n,0);\n}\n// Positive digit runs\
    \ have length <=3 and may be split into several decimal lengths;\n// each length\
    \ represents that many arbitrary lowercase letters.\ninline bool abbreviated_words_intersect(std::string_view\
    \ p,std::string_view q,std::size_t visit_limit=2'000'000){\n    auto digit=[](char\
    \ c){return c>='1'&&c<='9';};\n    auto validate=[&](std::string_view s){unsigned\
    \ k=0;for(char c:s)if(digit(c)){if(++k>3)throw std::invalid_argument(\"digit run\
    \ longer than three\");}\n        else{if(c<'a'||c>'z')throw std::invalid_argument(\"\
    invalid abbreviation\");k=0;}};\n    validate(p);validate(q);const auto n=p.size(),m=q.size(),max=std::numeric_limits<std::size_t>::max();\n\
    \    if(n==max||m==max||n+1>visit_limit/(m+1))throw std::length_error(\"abbreviation\
    \ table limit\");\n    std::vector<std::set<int>> states((n+1)*(m+1));states[0].insert(0);std::size_t\
    \ visits=1;\n    auto add=[&](std::size_t i,std::size_t j,int d){if(states[i*(m+1)+j].insert(d).second\
    \ && ++visits>visit_limit)throw std::length_error(\"abbreviation state limit\"\
    );};\n    for(std::size_t i=0;i<=n;++i)for(std::size_t j=0;j<=m;++j)for(auto d:states[i*(m+1)+j]){\n\
    \        if(d<=0&&i<n&&digit(p[i])){int x=0;for(auto h=i;h<n&&digit(p[h]);++h){x=x*10+(p[h]-'0');add(h+1,j,d+x);}}\n\
    \        if(d>=0&&j<m&&digit(q[j])){int x=0;for(auto h=j;h<m&&digit(q[h]);++h){x=x*10+(q[h]-'0');add(i,h+1,d-x);}}\n\
    \        if(d<0&&i<n&&!digit(p[i]))add(i+1,j,d+1);\n        if(d>0&&j<m&&!digit(q[j]))add(i,j+1,d-1);\n\
    \        if(d==0&&i<n&&j<m&&!digit(p[i])&&p[i]==q[j])add(i+1,j+1,0);\n    }\n\
    \    return states.back().count(0)!=0;\n}\n// At every generation A->BC, B->CA,\
    \ C->AB simultaneously. Query without expansion.\nclass TernaryExpansionWord {\n\
    \    std::string base_;\npublic:\n    explicit TernaryExpansionWord(std::string_view\
    \ p):base_(p){\n        if(p.find_first_not_of(\"ABC\")!=p.npos)throw std::invalid_argument(\"\
    not an ABC word\");\n    }\n    std::optional<char> at(std::uint64_t t,std::uint64_t\
    \ i) const {\n        const auto parent=t>=64?0:i>>t;if(parent>=base_.size())return\
    \ std::nullopt;\n        auto bits=t>=64?i:i&((std::uint64_t(1)<<t)-1);\n    \
    \    unsigned delta=unsigned(t%3)+std::popcount(bits);\n        return char('A'+(base_[std::size_t(parent)]-'A'+delta)%3);\n\
    \    }\n};\n// Insert a full copy of literal W at any current boundary, starting\
    \ from empty.\n// Exact even when W overlaps with itself (a leftmost greedy erase\
    \ is NOT assumed).\ninline bool nested_literal_insertions(std::string_view s,std::string_view\
    \ w,std::size_t max_n=150){\n    if(w.empty())throw std::invalid_argument(\"empty\
    \ inserted word\");\n    const auto n=s.size(),m=w.size();if(!n)return true;if(n%m)return\
    \ false;\n    if(n>max_n||n==std::numeric_limits<std::size_t>::max())throw std::length_error(\"\
    literal insertion length\");\n    if(m==1)return s.find_first_not_of(w)==s.npos;\n\
    \    if((n+1)>std::numeric_limits<std::size_t>::max()/(n+1)/m)throw std::length_error(\"\
    literal insertion table\");\n    const auto width=n+1;std::vector<char> t(m*width*width);\n\
    \    auto id=[&](std::size_t j,std::size_t l,std::size_t r){return (j*width+l)*width+r;};\n\
    \    auto g=[&](std::size_t l,std::size_t r){return l==r||t[id(0,l,r)];};\n  \
    \  for(std::size_t len=1;len<=n;++len)for(std::size_t l=0;l<=n-len;++l){const\
    \ auto r=l+len;\n        const auto j=(m-(len%m))%m;\n        if(s[l]!=w[j])continue;\n\
    \        if(j+1==m){t[id(j,l,r)]=g(l+1,r);continue;}\n        for(auto u=l+1;u<r;u+=m)if(g(l+1,u)&&t[id(j+1,u,r)]){t[id(j,l,r)]=true;break;}\n\
    \    }\n    return g(0,n);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/LiteralExpansionOperations.hpp
  requiredBy:
  - tests/fixed_string_operations_04.cpp
  timestamp: '2026-12-25 02:09:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/LiteralExpansionOperations.hpp
layout: document
title: "\u56FA\u5B9A\u8A9E\u306E\u5C55\u958B\u30FB\u633F\u5165\u3068\u524A\u9664\u5F97\
  \u70B9"
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="delete-before-run-length-encoding"></a>

## 高々 K 文字削除後のラン長符号の最小長

$P$ から高々 $K$ 文字を消し、残った列のラン長符号の長さを最小化する。1 個のランは文字のみ、それ以外は文字と十進個数で表す。

- **API:** `shortest_rle_after_deletions(P,K,max_n=400)`。長さ上限を超える一般探索には `length_error`。$K\ge N$ なら 0。
- **根拠:** 接尾辞の先頭を削るか、それを次のランに残すかを分ける。後者ではランの終点候補を伸ばしながら同一文字数と、異なるため消すべき文字数を数える。同字をあえて消す必要があれば、同じラン内の後の同字と入れ替えて終点を前にずらせる。
- **計算量:** $K>0$ なら時間 $O(N^2 K)$、領域 $O(NK)$。$K=0$ でも実装は時間 $O(N^2)$、領域 $O(N)$。

<a id="square-score-equal-run-removal"></a>

## 同字連続区間の削除長の二乗和最大化

現在隣接する同じ文字 $c$ 個を消すと $c^2$ 点を得る。どの順で列を空にすれば総得点が最大になるかを値として求める。

- **API:** `square_run_removal_score(P,max_n=90)`。長さ上限または表のサイズ上限超過は `length_error`。同字区間を最少手数で消す問題とは異なる目的関数。
- **根拠:** 右端に右側から同じ文字が何個つながったかも DP に持つ。右端グループを今消すか、間を先に消して左の同じ文字と合流させるかが全て。二乗得点は同一の連続グループを分割しない方が有利。
- **計算量:** 時間 $O(N^4)$、領域 $O(N^3)$。

<a id="intersect-digit-abbreviated-words"></a>

## 数値で任意長部分文字列を表す二パターンの共通展開判定

英小文字と数字 1..9 からなる二つの省略表記に、共通の展開文字列があるかを判定する。連続数字は最大 3 桁で、任意に区切った各十進数はその長さの自由な文字列を表す。

- **API:** `abbreviated_words_intersect(P,Q,visit_limit=2000000)`。不正な文法は `invalid_argument`、表や到達状態数の予算超過は `length_error`。長さを丸めて `false` にはしない。
- **根拠:** 両方の読み位置と、片方に残る自由文字の長さの符号付き差を持つ。進み過ぎた側の新たな数字展開は相手が追いつくまで遅らせられる。差が 0 なら実文字同士を一致させるか、数字の各分割を試す。
- **計算量:** 到達状態数 $S$、差の種類数 $D\le1999$ として時間 $O(NM+S\log(D+2))$、領域 $O(NM+S)$（空列の表枠を除く）。

<a id="abc-simultaneous-doubling"></a>

## A→BC、B→CA、C→AB の同時置換後の文字を読む

$P$ の全文字へ固定の倍化規則を同時に $t$ 回適用する。巨大な結果を展開せず、位置 $i$ の文字を求める。

- **API:** `TernaryExpansionWord(P).at(t,i)`。`t,i` は `uint64_t`、親語はコンストラクタで保持する。不正な元文字は `invalid_argument`。範囲外は `nullopt`。
- **根拠:** 親位置は $\lfloor i/2^t\rfloor$。左の子は文字番号に 1、右の子は 2 を足すため、ずれは $t$ に下位 $t$ ビットの 1 の数を足した値を 3 で割った余り。64 以上のシフトを実行しない。
- **計算量:** 前処理・領域 $O(N)$、64ビット範囲の各照会 $O(1)$。

<a id="nested-insertion-of-one-literal"></a>

## 固定文字列の反復挿入で目標文字列を構成できるか

空列から、毎回同じ空でない語 $W$ を現在の任意の隙間に丸ごと挿入できる。目標列 $P$ を作れるかを求める。

- **API:** `nested_literal_insertions(P,W,max_n=150)`。$W$ が空なら `invalid_argument`、一般探索の長さ・表サイズ上限超過は `length_error`。可能な場合の手数は $N/\lvert W\rvert$。
- **根拠:** 完成した語の左端から始まる挿入コピーに注目すると、その文字の間と最後に独立した完成語が入る。これを区間 DP にし、次に合わせる $W$ の添字と区切りを試す。同じ端に後から挿入した複数コピーは連結した兄弟として最後の区間に含まれる。固定長なので区間長の剰余から次の添字は一意。
- **計算量:** 時間 $O(N^3)$、領域 $O(\lvert W\rvert N^2)$。

## 使用例

~~~cpp
#include "daily/string/LiteralExpansionOperations.hpp"
#include <cassert>
int main() {
    { assert(eez::daily::shortest_rle_after_deletions("aaabcccd",2)==4); }
    { assert(eez::daily::square_run_removal_score("aba")==5); }
    { assert(eez::daily::abbreviated_words_intersect("l123e","44")); }
    { eez::daily::TernaryExpansionWord s("A"); assert(s.at(2,0)=='C' && s.at(2,3)=='B'); }
    { assert(eez::daily::nested_literal_insertions("aababb","ab")); }
}
~~~
