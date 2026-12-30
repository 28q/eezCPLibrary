---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/Manacher.hpp
    title: "\u5404\u4E2D\u5FC3\u306E\u6700\u9577\u56DE\u6587\uFF08Manacher\uFF09"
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
    - https://28q.github.io/eezCPLibrary/daily/string/PalindromeEditOperations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/PalindromeEditOperations.hpp
  bundledCode: "#line 2 \"daily/string/PalindromeEditOperations.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PalindromeEditOperations.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <stdexcept>\n#include <string>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n#line 2 \"daily/string/Manacher.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/Manacher.hpp.html\n#line\
    \ 4 \"daily/string/Manacher.hpp\"\n#include <cassert>\n#line 8 \"daily/string/Manacher.hpp\"\
    \n\nnamespace eez::daily {\n\nclass Manacher {\n    std::vector<std::size_t> odd_,\
    \ even_;\n\n    template<bool Odd, class Seq>\n    static std::vector<std::size_t>\
    \ radii(const Seq& s) {\n        const std::size_t n = s.size();\n        std::vector<std::size_t>\
    \ d(n);\n        for (std::size_t i = 0, l = 0, r = 0; i < n; ++i) {\n       \
    \     // [l,r) is the previously reached rightmost palindrome.\n            auto\
    \ k = i < r ? std::min(r - i, d[l + (r - 1 - i) + !Odd]) : std::size_t{Odd};\n\
    \            while (k < i + Odd && k < n - i && s[i - k - !Odd] == s[i + k]) ++k;\n\
    \            d[i] = k;\n            if (i + k > r) {\n                l = i -\
    \ (k - Odd);\n                r = i + k;\n            }\n        }\n        return\
    \ d;\n    }\n\npublic:\n    template<class Seq>\n    explicit Manacher(const Seq&\
    \ s) : odd_(radii<true>(s)), even_(radii<false>(s)) {}\n\n    const std::vector<std::size_t>&\
    \ odd() const { return odd_; }\n    const std::vector<std::size_t>& even() const\
    \ { return even_; }\n\n    bool is_palindrome(std::size_t l, std::size_t r) const\
    \ {\n        assert(l <= r && r <= odd_.size());\n        const auto len = r -\
    \ l, m = l + len / 2;\n        return !len || (len % 2 ? odd_[m] > len / 2 : even_[m]\
    \ >= len / 2);\n    }\n\n    std::pair<std::size_t, std::size_t> longest() const\
    \ {\n        std::size_t l = 0, r = 0;\n        for (std::size_t i = 0; i < odd_.size();\
    \ ++i) {\n            if (odd_[i] + (odd_[i] - 1) > r - l) {\n               \
    \ l = i - (odd_[i] - 1);\n                r = i + odd_[i];\n            }\n  \
    \          if (even_[i] + even_[i] > r - l) {\n                l = i - even_[i];\n\
    \                r = i + even_[i];\n            }\n        }\n        return {l,\
    \ r};\n    }\n};\n\n} // namespace eez::daily\n#line 15 \"daily/string/PalindromeEditOperations.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct MonoPalindromeErase { unsigned char byte=0;std::vector<std::size_t>\
    \ erased; };\n// Choose ONE literal byte; only occurrences of that byte may be\
    \ deleted.\ninline std::optional<MonoPalindromeErase> mono_palindrome_erase(std::string_view\
    \ s) {\n    auto n=s.size();std::size_t h=0;while(h<n/2&&s[h]==s[n-1-h])++h;\n\
    \    if(h==n/2)return MonoPalindromeErase{};\n    std::optional<MonoPalindromeErase>\
    \ best;\n    for(unsigned char c:{static_cast<unsigned char>(s[h]),static_cast<unsigned\
    \ char>(s[n-1-h])}){\n        MonoPalindromeErase out{c,{}};std::size_t l=0,r=n;\n\
    \        while(r-l>1) {\n            if(s[l]==s[r-1]){++l;--r;}\n            else\
    \ if(static_cast<unsigned char>(s[l])==c)out.erased.push_back(l++);\n        \
    \    else if(static_cast<unsigned char>(s[r-1])==c)out.erased.push_back(--r);\n\
    \            else break;\n        }\n        if(r-l<=1 && (!best||out.erased.size()<best->erased.size()))best=std::move(out);\n\
    \    }\n    return best;\n}\n// Erase any nonempty contiguous palindrome; count\
    \ the fewest erasures to empty.\ninline std::size_t palindrome_block_erases(std::string_view\
    \ s,std::size_t max_n=400){\n    auto n=s.size();if(n>max_n||n==std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"palindrome erase limit\");\n    std::vector<std::vector<std::size_t>>\
    \ d(n+1,std::vector<std::size_t>(n+1));\n    for(auto l=n;l--;)for(auto r=l+1;r<=n;++r){d[l][r]=1+d[l+1][r];\n\
    \        for(auto j=l+1;j<r;++j)if(s[l]==s[j])d[l][r]=std::min(d[l][r],std::max<std::size_t>(1,d[l+1][j])+d[j+1][r]);\n\
    \    }\n    return d[0][n];\n}\nstruct PalindromeParts {std::size_t changes;std::string\
    \ word;std::vector<std::size_t> ends;};\n// Fewest byte substitutions producing\
    \ EXACTLY k nonempty palindromic pieces.\ninline std::optional<PalindromeParts>\
    \ substitute_palindrome_parts(std::string_view s,std::size_t k,std::size_t max_n=360)\
    \ {\n    const auto n=s.size();if(!k||k>n){if(!n&&!k)return PalindromeParts{};return\
    \ std::nullopt;}\n    if(n>max_n||n==std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"palindrome partition limit\");\n    std::vector<std::vector<std::size_t>>\
    \ change(n+1,std::vector<std::size_t>(n+1));\n    for(std::size_t l=n;l--;)for(auto\
    \ r=l+2;r<=n;++r)change[l][r]=change[l+1][r-1]+(s[l]!=s[r-1]);\n    std::vector<std::vector<std::size_t>>\
    \ prev(k+1,std::vector<std::size_t>(n+1));\n    std::vector<std::size_t> d(n+1,n);d[0]=0;\n\
    \    for(std::size_t t=1;t<=k;t++){std::vector<std::size_t> nd(n+1,n);\n     \
    \   for(auto r=t;r<=n;++r)for(auto l=t-1;l<r;++l)if(d[l]<n&&d[l]+change[l][r]<nd[r]){nd[r]=d[l]+change[l][r];prev[t][r]=l;}\n\
    \        d.swap(nd);\n    }\n    PalindromeParts out{d[n],std::string(s),std::vector<std::size_t>(k)};\n\
    \    for(auto r=n,t=k;t;--t){const auto l=prev[t][r];out.ends[t-1]=r;\n      \
    \  for(std::size_t j=0;j<(r-l)/2;j++)out.word[r-1-j]=out.word[l+j];\n        r=l;\n\
    \    }return out;\n}\n// Delete one shortest [l,r) so the others, WITHOUT reordering,\
    \ read as a palindrome.\ninline std::pair<std::size_t,std::size_t> palindrome_gap_erase(std::string_view\
    \ s) {\n    const auto n=s.size();std::size_t h=0;while(h<n/2&&s[h]==s[n-1-h])++h;\n\
    \    if(h==n/2)return {0,0};\n    Manacher pal(s);std::pair<std::size_t,std::size_t>\
    \ best{0,n};\n    auto take=[&](std::size_t l,std::size_t r){if(r-l<best.second-best.first)best={l,r};};\n\
    \    auto check=[&](std::size_t a,std::size_t b){\n        // The untouched inner\
    \ palindrome is [a,b); compare its center against the original center.\n     \
    \   if(a<=n-b && a<=h)take(b,n-a);\n        if(n-b<=a && n-b<=h)take(n-b,a);\n\
    \    };\n    for(std::size_t i=0;i<n;i++){auto u=pal.odd()[i],v=pal.even()[i];check(i-(u-1),i+u);check(i-v,i+v);}\n\
    \    return best;\n}\n// Merge all occurrences of x into y in one move; goal is\
    \ ANY palindrome.\ninline std::vector<std::pair<unsigned char,unsigned char>>\
    \ palindrome_letter_merges(std::string_view s){\n    std::array<unsigned,256>\
    \ par;std::iota(par.begin(),par.end(),0u);\n    auto root=[&](unsigned c){while(par[c]!=c){par[c]=par[par[c]];c=par[c];}return\
    \ c;};\n    std::vector<std::pair<unsigned char,unsigned char>> out;\n    for(std::size_t\
    \ i=0;i<s.size()/2;i++){\n        auto a=root(static_cast<unsigned char>(s[i])),b=root(static_cast<unsigned\
    \ char>(s[s.size()-1-i]));\n        if(a!=b){auto hi=std::max(a,b),lo=std::min(a,b);par[hi]=lo;\n\
    \            out.emplace_back(static_cast<unsigned char>(hi),static_cast<unsigned\
    \ char>(lo));}\n    }return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/PalindromeEditOperations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/PalindromeEditOperations.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <stdexcept>\n#include <string>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n#include \"Manacher.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct MonoPalindromeErase { unsigned char byte=0;std::vector<std::size_t>\
    \ erased; };\n// Choose ONE literal byte; only occurrences of that byte may be\
    \ deleted.\ninline std::optional<MonoPalindromeErase> mono_palindrome_erase(std::string_view\
    \ s) {\n    auto n=s.size();std::size_t h=0;while(h<n/2&&s[h]==s[n-1-h])++h;\n\
    \    if(h==n/2)return MonoPalindromeErase{};\n    std::optional<MonoPalindromeErase>\
    \ best;\n    for(unsigned char c:{static_cast<unsigned char>(s[h]),static_cast<unsigned\
    \ char>(s[n-1-h])}){\n        MonoPalindromeErase out{c,{}};std::size_t l=0,r=n;\n\
    \        while(r-l>1) {\n            if(s[l]==s[r-1]){++l;--r;}\n            else\
    \ if(static_cast<unsigned char>(s[l])==c)out.erased.push_back(l++);\n        \
    \    else if(static_cast<unsigned char>(s[r-1])==c)out.erased.push_back(--r);\n\
    \            else break;\n        }\n        if(r-l<=1 && (!best||out.erased.size()<best->erased.size()))best=std::move(out);\n\
    \    }\n    return best;\n}\n// Erase any nonempty contiguous palindrome; count\
    \ the fewest erasures to empty.\ninline std::size_t palindrome_block_erases(std::string_view\
    \ s,std::size_t max_n=400){\n    auto n=s.size();if(n>max_n||n==std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"palindrome erase limit\");\n    std::vector<std::vector<std::size_t>>\
    \ d(n+1,std::vector<std::size_t>(n+1));\n    for(auto l=n;l--;)for(auto r=l+1;r<=n;++r){d[l][r]=1+d[l+1][r];\n\
    \        for(auto j=l+1;j<r;++j)if(s[l]==s[j])d[l][r]=std::min(d[l][r],std::max<std::size_t>(1,d[l+1][j])+d[j+1][r]);\n\
    \    }\n    return d[0][n];\n}\nstruct PalindromeParts {std::size_t changes;std::string\
    \ word;std::vector<std::size_t> ends;};\n// Fewest byte substitutions producing\
    \ EXACTLY k nonempty palindromic pieces.\ninline std::optional<PalindromeParts>\
    \ substitute_palindrome_parts(std::string_view s,std::size_t k,std::size_t max_n=360)\
    \ {\n    const auto n=s.size();if(!k||k>n){if(!n&&!k)return PalindromeParts{};return\
    \ std::nullopt;}\n    if(n>max_n||n==std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"palindrome partition limit\");\n    std::vector<std::vector<std::size_t>>\
    \ change(n+1,std::vector<std::size_t>(n+1));\n    for(std::size_t l=n;l--;)for(auto\
    \ r=l+2;r<=n;++r)change[l][r]=change[l+1][r-1]+(s[l]!=s[r-1]);\n    std::vector<std::vector<std::size_t>>\
    \ prev(k+1,std::vector<std::size_t>(n+1));\n    std::vector<std::size_t> d(n+1,n);d[0]=0;\n\
    \    for(std::size_t t=1;t<=k;t++){std::vector<std::size_t> nd(n+1,n);\n     \
    \   for(auto r=t;r<=n;++r)for(auto l=t-1;l<r;++l)if(d[l]<n&&d[l]+change[l][r]<nd[r]){nd[r]=d[l]+change[l][r];prev[t][r]=l;}\n\
    \        d.swap(nd);\n    }\n    PalindromeParts out{d[n],std::string(s),std::vector<std::size_t>(k)};\n\
    \    for(auto r=n,t=k;t;--t){const auto l=prev[t][r];out.ends[t-1]=r;\n      \
    \  for(std::size_t j=0;j<(r-l)/2;j++)out.word[r-1-j]=out.word[l+j];\n        r=l;\n\
    \    }return out;\n}\n// Delete one shortest [l,r) so the others, WITHOUT reordering,\
    \ read as a palindrome.\ninline std::pair<std::size_t,std::size_t> palindrome_gap_erase(std::string_view\
    \ s) {\n    const auto n=s.size();std::size_t h=0;while(h<n/2&&s[h]==s[n-1-h])++h;\n\
    \    if(h==n/2)return {0,0};\n    Manacher pal(s);std::pair<std::size_t,std::size_t>\
    \ best{0,n};\n    auto take=[&](std::size_t l,std::size_t r){if(r-l<best.second-best.first)best={l,r};};\n\
    \    auto check=[&](std::size_t a,std::size_t b){\n        // The untouched inner\
    \ palindrome is [a,b); compare its center against the original center.\n     \
    \   if(a<=n-b && a<=h)take(b,n-a);\n        if(n-b<=a && n-b<=h)take(n-b,a);\n\
    \    };\n    for(std::size_t i=0;i<n;i++){auto u=pal.odd()[i],v=pal.even()[i];check(i-(u-1),i+u);check(i-v,i+v);}\n\
    \    return best;\n}\n// Merge all occurrences of x into y in one move; goal is\
    \ ANY palindrome.\ninline std::vector<std::pair<unsigned char,unsigned char>>\
    \ palindrome_letter_merges(std::string_view s){\n    std::array<unsigned,256>\
    \ par;std::iota(par.begin(),par.end(),0u);\n    auto root=[&](unsigned c){while(par[c]!=c){par[c]=par[par[c]];c=par[c];}return\
    \ c;};\n    std::vector<std::pair<unsigned char,unsigned char>> out;\n    for(std::size_t\
    \ i=0;i<s.size()/2;i++){\n        auto a=root(static_cast<unsigned char>(s[i])),b=root(static_cast<unsigned\
    \ char>(s[s.size()-1-i]));\n        if(a!=b){auto hi=std::max(a,b),lo=std::min(a,b);par[hi]=lo;\n\
    \            out.emplace_back(static_cast<unsigned char>(hi),static_cast<unsigned\
    \ char>(lo));}\n    }return out;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/Manacher.hpp
  isVerificationFile: false
  path: daily/string/PalindromeEditOperations.hpp
  requiredBy:
  - tests/fixed_string_operations_03.cpp
  timestamp: '2026-12-25 01:54:58+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/PalindromeEditOperations.hpp
layout: document
title: "\u56DE\u6587\u3078\u5909\u63DB\u3059\u308B\u56FA\u5B9A\u64CD\u4F5C"
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="single-byte-deletions-to-palindrome"></a>

## 1種類の文字だけを削って回文にする

削除可能な文字の値を 1 種類選び、$P$ を回文にする。選択を含めて削除数を最小化する。

- **API:** `mono_palindrome_erase(P)`。`MonoPalindromeErase{byte,erased}`。最初から回文なら空手順で `byte=0`。不可能なら `nullopt`。
- **根拠:** 左右が初めて異なる位置では、どちらかにある値を消すしかない。その 2 候補ごとにポインタを走らせ、一致する両端を残し、不一致なら選択文字側だけを削る。同値の両端を両方残しても不利にならない。
- **計算量:** 時間 $O(N)$、領域 $O(N)$。

<a id="erase-palindromic-substrings-to-empty"></a>

## 回文部分文字列の削除で空にする

現在の列から空でない連続した回文を 1 つ選んで削除できる。列を空にする最少回数を求める。

- **API:** `palindrome_block_erases(P,max_n=400)`。回数だけを返す。長さ上限超過は `length_error`。部分列削除とは異なり飛び飛びの文字は一緒に消せない。
- **根拠:** 左端を単独で消すか、最後に同時に消える右端 $j$ と組にする。内側が非空ならその最後の回文削除に同じ両端を加えられる。内側が空なら 1 手。$j$ より右は独立し、これらの最小を区間 DP に取る。
- **計算量:** 時間 $O(N^3)$、領域 $O(N^2)$。

<a id="substitute-into-k-palindromes"></a>

## 文字を置換してちょうど K 個の回文に区切る

1 文字置換を許し、$P$ を空でない $K$ 個の回文の連結にする。置換数を最小化する。

- **API:** `substitute_palindrome_parts(P,K,max_n=360)`。`PalindromeParts{changes,word,ends}`、終端は exclusive。要素数と $K$ が矛盾すれば `nullopt`。空列は $K=0$ のみ可。長さ上限超過は `length_error`。
- **根拠:** 固定区間を回文にする最小費用は、鏡位置の不一致数。区間長順にこれを計算し、最後の切れ目を試す分割 DP により置換数と復元用の境界を決める。
- **計算量:** 時間 $O(KN^2)$、領域 $O(N^2)$。

<a id="single-gap-erasure-to-palindrome"></a>

## 1区間だけ削って回文にする

$P$ から半開区間 1 つを消して回文にする。削除文字数を最小化する。

- **API:** `palindrome_gap_erase(P)`。空区間を許し、既に回文なら `[0,0)`。異なる最適解のどれを返してもよい。
- **根拠:** 元の両端で一致する最大の枠幅を $h$ とする。削除区間の外側で左右を相殺すると、残りの中央は元の連続した回文 $[a,b)$。左の枠が短いなら $a\le h,\ a\le N-b$ が必要で、削除長は $N-a-b$。逆なら $N-b\le h$ で削除長は $a+b-N$。同じ中心では $a+b$ が一定なので、最大半径だけを調べれば条件を最も満たしやすい。Manacher の全中心を走査する。
- **計算量:** 時間・領域 $O(N)$。

<a id="merge-alphabet-symbols-to-palindrome"></a>

## 文字の全出現一括置換による最小回文化回数

1 手である文字の全出現を別の 1 文字に置き換える。固定の目標列ではなく任意の回文へ到達する最少手順を求める。

- **API:** `palindrome_letter_merges(P)`。返す `(from,to)` は符号なしバイト値で、列の全出現に順に適用する。
- **根拠:** 対称な各位置の値は最後には同一でなければならない。これらを辺とする連結成分内の全値を同一にするまでに、成分サイズ引く 1 回の併合が必要。異なる代表元だけを併合してこの下界を達成する。
- **計算量:** バイトアルファベット固定で時間 $O(N)$、領域 $O(1)$。

## 使用例

~~~cpp
#include "daily/string/PalindromeEditOperations.hpp"
#include <cassert>
int main() {
    { auto w=eez::daily::mono_palindrome_erase("abca"); assert(w && w->erased.size()==1); }
    { assert(eez::daily::palindrome_block_erases("abcbaq")==2); }
    { auto w=eez::daily::substitute_palindrome_parts("abc",2); assert(w && w->changes==1); }
    { auto [l,r]=eez::daily::palindrome_gap_erase("abca"); assert(r-l==1); }
    { auto w=eez::daily::palindrome_letter_merges("abca"); assert(w.size()==1); }
}
~~~
