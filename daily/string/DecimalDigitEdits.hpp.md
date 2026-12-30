---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RangeExtremumIndex.hpp
    title: "\u9759\u7684\u306A\u533A\u9593\u306E\u6700\u5C0F\u30FB\u6700\u5927\u4F4D\
      \u7F6E"
  - icon: ':warning:'
    path: daily/string/LexicographicSubsequence.hpp
    title: "\u9577\u3055\u6307\u5B9A\u306E\u8F9E\u66F8\u9806\u6700\u5C0F\u30FB\u6700\
      \u5927\u90E8\u5206\u5217"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/fixed_string_operations_07.cpp
    title: tests/fixed_string_operations_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/DecimalDigitEdits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/DecimalDigitEdits.hpp
  bundledCode: "#line 2 \"daily/string/DecimalDigitEdits.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/DecimalDigitEdits.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <queue>\n#include <stdexcept>\n\
    #include <string>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    #line 2 \"daily/string/LexicographicSubsequence.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/LexicographicSubsequence.hpp.html\n\
    #line 2 \"daily/data-structure/RangeExtremumIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeExtremumIndex.hpp.html\n\
    // Owning O(1) static arg-extremum with stable ties.\n\n#line 6 \"daily/data-structure/RangeExtremumIndex.hpp\"\
    \n#include <bit>\n#line 8 \"daily/data-structure/RangeExtremumIndex.hpp\"\n#include\
    \ <functional>\n#line 11 \"daily/data-structure/RangeExtremumIndex.hpp\"\n#include\
    \ <span>\n#line 13 \"daily/data-structure/RangeExtremumIndex.hpp\"\n#include <type_traits>\n\
    #line 16 \"daily/data-structure/RangeExtremumIndex.hpp\"\n\nnamespace eez::daily\
    \ {\n\nenum class ExtremumTie { earliest, latest };\n\ntemplate<class T, class\
    \ Compare = std::less<T>, ExtremumTie Tie = ExtremumTie::earliest>\nclass RangeExtremumIndex\
    \ {\n    static_assert(!std::is_same_v<T, bool>, \"use a byte type instead of\
    \ vector<bool>\");\n    static constexpr int block = 64;\n    std::vector<T> values_;\n\
    \    [[no_unique_address]] Compare compare_;\n    std::vector<std::uint64_t> masks_;\n\
    \    std::vector<std::vector<int>> top_;\n\n    // If equivalent, wins from the\
    \ first/second range give the requested stable tie,\n    // even when two sparse\
    \ intervals overlap: the common part selects identically.\n    int pick(int a,\
    \ int b) const {\n        if constexpr (Tie == ExtremumTie::earliest)\n      \
    \      return compare_(values_[b],values_[a]) ? b : a;\n        else\n       \
    \     return compare_(values_[a],values_[b]) ? a : b;\n    }\n    int partial(int\
    \ l, int r) const {\n        const auto mask = masks_[r] & (~std::uint64_t(0)\
    \ << (l % block));\n        return r-r%block+std::countr_zero(mask);\n    }\n\n\
    public:\n    explicit RangeExtremumIndex(std::vector<T> values = {}, Compare compare\
    \ = Compare{})\n        : values_(std::move(values)), compare_(std::move(compare))\
    \ {\n        if (values_.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"range extremum index too large\");\n  \
    \      const int n = size();\n        masks_.resize(n);\n        if (n == 0) return;\n\
    \        std::vector<int> bottom;\n        bottom.reserve((n-1)/block+1);\n  \
    \      for (int l = 0; l < n;) {\n            const int end = l + std::min(block,n-l);\n\
    \            std::uint64_t stack = 0;\n            for (int i=l;i<end;++i) {\n\
    \                while (stack) {\n                    const int j = std::bit_width(stack)-1;\n\
    \                    if (pick(l+j,i) == l+j) break;\n                    stack\
    \ ^= std::uint64_t(1) << j;\n                }\n                stack |= std::uint64_t(1)\
    \ << (i-l);\n                masks_[i] = stack;\n            }\n            bottom.push_back(partial(l,end-1));\n\
    \            l=end;\n        }\n        const int blocks = int(bottom.size());\n\
    \        top_.push_back(std::move(bottom));\n        for (int h=1;h<=blocks/2;h*=2)\
    \ {\n            const auto& prev = top_.back();\n            std::vector<int>\
    \ row(blocks-2*h+1);\n            for (int i=0;i<int(row.size());++i) row[i]=pick(prev[i],prev[i+h]);\n\
    \            top_.push_back(std::move(row));\n        }\n    }\n\n    int size()\
    \ const { return int(values_.size()); }\n    std::span<const T> values() const\
    \ { return values_; }\n\n    [[nodiscard]] std::optional<int> arg_extremum(int\
    \ l, int r) const {\n        return search(l,r,[](int i){return i;},[&](int a,int\
    \ b){return pick(a,b);});\n    }\n\n    [[nodiscard]] const T* extremum(int l,\
    \ int r) const {\n        return search(l,r,[&](int i){return &values_[i];},[&](const\
    \ T* a,const T* b) {\n            if constexpr (Tie == ExtremumTie::earliest)\n\
    \                return compare_(*b,*a) ? b : a;\n            else\n         \
    \       return compare_(*a,*b) ? a : b;\n        }).value_or(nullptr);\n    }\n\
    \nprivate:\n    template<class Lift,class Choose>\n    auto search(int l,int r,Lift\
    \ lift,Choose choose) const -> std::optional<decltype(lift(0))> {\n        if\
    \ (l < 0 || l > r || r > size()) throw std::out_of_range(\"invalid extremum range\"\
    );\n        if (l == r) return std::nullopt;\n        --r;\n        const int\
    \ a=l/block, b=r/block;\n        if (a == b) return lift(partial(l,r));\n    \
    \    auto first=lift(partial(l,(a+1)*block-1)), last=lift(partial(b*block,r));\n\
    \        if (a+1 < b) {\n            const int k=std::bit_width(unsigned(b-a-1))-1;\n\
    \            const auto mid=choose(lift(top_[k][a+1]),lift(top_[k][b-(1<<k)]));\n\
    \            first=choose(first,mid);\n        }\n        return choose(first,last);\n\
    \    }\n};\n} // namespace eez::daily\n#line 9 \"daily/string/LexicographicSubsequence.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class Seq, class Less = std::less<>>\n\
    std::optional<std::vector<std::size_t>> lexicographic_subsequence_indices(\n \
    \   const Seq& s, std::size_t k, Less less = {}) {\n    const std::size_t n =\
    \ s.size();\n    if (k > n) return std::nullopt;\n    std::vector<std::size_t>\
    \ chosen;\n    chosen.reserve(k);\n    for (std::size_t i = 0; i < n; ++i) {\n\
    \        while (!chosen.empty() && k - chosen.size() < n - i && less(s[i], s[chosen.back()]))\n\
    \            chosen.pop_back();\n        if (chosen.size() < k) chosen.push_back(i);\n\
    \    }\n    return chosen;\n}\n\ntemplate<class T, class Less = std::less<T>>\n\
    class LexicographicSubsequenceIndex {\n    RangeExtremumIndex<T, Less> extrema_;\n\
    \npublic:\n    explicit LexicographicSubsequenceIndex(std::vector<T> s, Less less\
    \ = {})\n        : extrema_(std::move(s), std::move(less)) {}\n\n    int size()\
    \ const { return extrema_.size(); }\n\n    std::optional<std::vector<int>> choose(int\
    \ l, int r, int k) const {\n        if (l < 0 || l > r || r > size() || k < 0\
    \ || k > r - l) return std::nullopt;\n        std::vector<int> out;\n        out.reserve(k);\n\
    \        for (; k > 0; --k) {\n            const int pos = *extrema_.arg_extremum(l,\
    \ r - k + 1);\n            out.push_back(pos);\n            l = pos + 1;\n   \
    \     }\n        return out;\n    }\n};\n\n} // namespace eez::daily\n#line 16\
    \ \"daily/string/DecimalDigitEdits.hpp\"\n\nnamespace eez::daily {\n\n// Keep\
    \ a canonical nonnegative decimal subsequence (zero must be just \"0\").\ninline\
    \ std::optional<std::size_t> erase_digits_to_multiple(std::string_view p,unsigned\
    \ m,std::size_t work=50'000'000){\n    if(!m||p.find_first_not_of(\"0123456789\"\
    )!=p.npos)throw std::invalid_argument(\"digits or modulus\");\n    if(m>1'000'000||p.size()>work/m)throw\
    \ std::length_error(\"remainder DP cap\");\n    std::vector<std::size_t>d(m);bool\
    \ zero=false;\n    for(char c:p){unsigned x=c-'0';auto nx=d;if(x)nx[x%m]=std::max<std::size_t>(1,nx[x%m]);else\
    \ zero=true;\n        for(unsigned r=0;r<m;r++){if(d[r]){auto t=(10*r+x)%m;nx[t]=std::max(nx[t],d[r]+1);}}\
    \ d.swap(nx);}\n    auto best=std::max(d[0],std::size_t(zero));if(!best)return\
    \ std::nullopt;return p.size()-best;\n}\n// Apply the supplied single digit map\
    \ to every byte of at most ONE contiguous interval.\nstruct DigitPatch {std::string\
    \ value;std::size_t begin,end;};\ninline DigitPatch maximize_digit_mapping_patch(std::string_view\
    \ p,std::string_view map){\n    if(map.size()!=10||map.find_first_not_of(\"0123456789\"\
    )!=map.npos||p.find_first_not_of(\"0123456789\")!=p.npos)throw std::invalid_argument(\"\
    digit map\");\n    DigitPatch out{std::string(p),0,0};std::size_t i=0;while(i<p.size()&&map[p[i]-'0']<=p[i])++i;\n\
    \    if(i==p.size())return out;\n    out.begin=i;while(i<p.size()&&map[p[i]-'0']>=p[i]){out.value[i]=map[p[i]-'0'];++i;}out.end=i;return\
    \ out;\n}\n// Insert one decimal digit into a canonical positive/negative text\
    \ to maximize its numerical value.\n// Zero padding is allowed in THE RESULT;\
    \ sign is kept. Return the maximizing literal text.\ninline std::string maximize_signed_digit_insert(std::string_view\
    \ p,char digit){\n    const bool neg=!p.empty()&&p[0]=='-';auto start=std::size_t(neg);\n\
    \    if(digit<'0'||digit>'9'||p.size()==start||p.substr(start).find_first_not_of(\"\
    0123456789\")!=p.npos)throw std::invalid_argument(\"signed decimal text\");\n\
    \    std::size_t i=start;while(i<p.size()&&(neg?p[i]<=digit:p[i]>=digit))++i;\n\
    \    std::string out(p);out.insert(i,1,digit);return out;\n}\n// Phases 0..9 cyclically,\
    \ replace each adjacent d,(d+1)%10 by (d+2)%10,\n// exhausting that digit before\
    \ advancing. Stop when a whole cycle does nothing.\ninline std::string silly_digit_substitutions(std::string_view\
    \ p){\n    if(p.find_first_not_of(\"0123456789\")!=p.npos)throw std::invalid_argument(\"\
    not digits\");\n    auto n=p.size();std::string s(p);std::vector<std::size_t>\
    \ before(n),after(n);std::array<std::vector<std::size_t>,10>b;\n    for(std::size_t\
    \ i=0;i<n;++i){before[i]=i?i-1:n;after[i]=i+1;}\n    auto notify=[&](std::size_t\
    \ i){if(i<n&&s[i]!='#'&&after[i]<n){auto c=s[i]-'0';if(s[after[i]]-'0'==(c+1)%10)b[c].push_back(i);}};\n\
    \    for(std::size_t i=0;i<n;i++)notify(i);\n    bool changed=true;while(changed){changed=false;for(int\
    \ c=0;c<10;c++)while(!b[c].empty()){\n        auto i=b[c].back();b[c].pop_back();auto\
    \ j=after[i];if(s[i]-'0'!=c||j==n||s[j]-'0'!=(c+1)%10)continue;\n        s[i]=char('0'+(c+2)%10);s[j]='#';after[i]=after[j];if(after[i]<n)before[after[i]]=i;\n\
    \        notify(before[i]);notify(i);changed=true;\n    }}\n    std::string ans;for(std::size_t\
    \ i=0;i<n;i=after[i])ans+=s[i];return ans;\n}\n// Lexicographically smallest shortest\
    \ allowed-digit suffix making the whole text divisible.\ninline std::optional<std::string>\
    \ append_digits_to_multiple(std::string_view p,unsigned m,std::string_view allowed){\n\
    \    if(!m||p.empty()||p.find_first_not_of(\"0123456789\")!=p.npos||allowed.find_first_not_of(\"\
    0123456789\")!=allowed.npos)throw std::invalid_argument(\"digits/modulus\");\n\
    \    if(m>1'000'000)throw std::length_error(\"remainder BFS cap\");\n    std::array<bool,10>\
    \ has{};for(char c:allowed)has[c-'0']=true;unsigned start=0;for(char c:p)start=(10*start+unsigned(c-'0'))%m;\n\
    \    std::vector<int> prev(m,-1);std::vector<char> by(m);std::queue<unsigned>\
    \ work;prev[start]=int(start);work.push(start);\n    while(prev[0]<0&&!work.empty()){auto\
    \ r=work.front();work.pop();for(unsigned x=0;x<=9;x++)if(has[x]){auto t=(10*r+x)%m;\n\
    \        if(prev[t]<0){prev[t]=int(r);by[t]=char('0'+x);work.push(t);}}}\n   \
    \ if(prev[0]<0)return std::nullopt;\n    std::string suffix;for(auto r=0u;r!=start;r=unsigned(prev[r]))suffix.push_back(by[r]);std::reverse(suffix.begin(),suffix.end());return\
    \ suffix;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DecimalDigitEdits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/DecimalDigitEdits.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <queue>\n#include <stdexcept>\n\
    #include <string>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    #include \"LexicographicSubsequence.hpp\"\n\nnamespace eez::daily {\n\n// Keep\
    \ a canonical nonnegative decimal subsequence (zero must be just \"0\").\ninline\
    \ std::optional<std::size_t> erase_digits_to_multiple(std::string_view p,unsigned\
    \ m,std::size_t work=50'000'000){\n    if(!m||p.find_first_not_of(\"0123456789\"\
    )!=p.npos)throw std::invalid_argument(\"digits or modulus\");\n    if(m>1'000'000||p.size()>work/m)throw\
    \ std::length_error(\"remainder DP cap\");\n    std::vector<std::size_t>d(m);bool\
    \ zero=false;\n    for(char c:p){unsigned x=c-'0';auto nx=d;if(x)nx[x%m]=std::max<std::size_t>(1,nx[x%m]);else\
    \ zero=true;\n        for(unsigned r=0;r<m;r++){if(d[r]){auto t=(10*r+x)%m;nx[t]=std::max(nx[t],d[r]+1);}}\
    \ d.swap(nx);}\n    auto best=std::max(d[0],std::size_t(zero));if(!best)return\
    \ std::nullopt;return p.size()-best;\n}\n// Apply the supplied single digit map\
    \ to every byte of at most ONE contiguous interval.\nstruct DigitPatch {std::string\
    \ value;std::size_t begin,end;};\ninline DigitPatch maximize_digit_mapping_patch(std::string_view\
    \ p,std::string_view map){\n    if(map.size()!=10||map.find_first_not_of(\"0123456789\"\
    )!=map.npos||p.find_first_not_of(\"0123456789\")!=p.npos)throw std::invalid_argument(\"\
    digit map\");\n    DigitPatch out{std::string(p),0,0};std::size_t i=0;while(i<p.size()&&map[p[i]-'0']<=p[i])++i;\n\
    \    if(i==p.size())return out;\n    out.begin=i;while(i<p.size()&&map[p[i]-'0']>=p[i]){out.value[i]=map[p[i]-'0'];++i;}out.end=i;return\
    \ out;\n}\n// Insert one decimal digit into a canonical positive/negative text\
    \ to maximize its numerical value.\n// Zero padding is allowed in THE RESULT;\
    \ sign is kept. Return the maximizing literal text.\ninline std::string maximize_signed_digit_insert(std::string_view\
    \ p,char digit){\n    const bool neg=!p.empty()&&p[0]=='-';auto start=std::size_t(neg);\n\
    \    if(digit<'0'||digit>'9'||p.size()==start||p.substr(start).find_first_not_of(\"\
    0123456789\")!=p.npos)throw std::invalid_argument(\"signed decimal text\");\n\
    \    std::size_t i=start;while(i<p.size()&&(neg?p[i]<=digit:p[i]>=digit))++i;\n\
    \    std::string out(p);out.insert(i,1,digit);return out;\n}\n// Phases 0..9 cyclically,\
    \ replace each adjacent d,(d+1)%10 by (d+2)%10,\n// exhausting that digit before\
    \ advancing. Stop when a whole cycle does nothing.\ninline std::string silly_digit_substitutions(std::string_view\
    \ p){\n    if(p.find_first_not_of(\"0123456789\")!=p.npos)throw std::invalid_argument(\"\
    not digits\");\n    auto n=p.size();std::string s(p);std::vector<std::size_t>\
    \ before(n),after(n);std::array<std::vector<std::size_t>,10>b;\n    for(std::size_t\
    \ i=0;i<n;++i){before[i]=i?i-1:n;after[i]=i+1;}\n    auto notify=[&](std::size_t\
    \ i){if(i<n&&s[i]!='#'&&after[i]<n){auto c=s[i]-'0';if(s[after[i]]-'0'==(c+1)%10)b[c].push_back(i);}};\n\
    \    for(std::size_t i=0;i<n;i++)notify(i);\n    bool changed=true;while(changed){changed=false;for(int\
    \ c=0;c<10;c++)while(!b[c].empty()){\n        auto i=b[c].back();b[c].pop_back();auto\
    \ j=after[i];if(s[i]-'0'!=c||j==n||s[j]-'0'!=(c+1)%10)continue;\n        s[i]=char('0'+(c+2)%10);s[j]='#';after[i]=after[j];if(after[i]<n)before[after[i]]=i;\n\
    \        notify(before[i]);notify(i);changed=true;\n    }}\n    std::string ans;for(std::size_t\
    \ i=0;i<n;i=after[i])ans+=s[i];return ans;\n}\n// Lexicographically smallest shortest\
    \ allowed-digit suffix making the whole text divisible.\ninline std::optional<std::string>\
    \ append_digits_to_multiple(std::string_view p,unsigned m,std::string_view allowed){\n\
    \    if(!m||p.empty()||p.find_first_not_of(\"0123456789\")!=p.npos||allowed.find_first_not_of(\"\
    0123456789\")!=allowed.npos)throw std::invalid_argument(\"digits/modulus\");\n\
    \    if(m>1'000'000)throw std::length_error(\"remainder BFS cap\");\n    std::array<bool,10>\
    \ has{};for(char c:allowed)has[c-'0']=true;unsigned start=0;for(char c:p)start=(10*start+unsigned(c-'0'))%m;\n\
    \    std::vector<int> prev(m,-1);std::vector<char> by(m);std::queue<unsigned>\
    \ work;prev[start]=int(start);work.push(start);\n    while(prev[0]<0&&!work.empty()){auto\
    \ r=work.front();work.pop();for(unsigned x=0;x<=9;x++)if(has[x]){auto t=(10*r+x)%m;\n\
    \        if(prev[t]<0){prev[t]=int(r);by[t]=char('0'+x);work.push(t);}}}\n   \
    \ if(prev[0]<0)return std::nullopt;\n    std::string suffix;for(auto r=0u;r!=start;r=unsigned(prev[r]))suffix.push_back(by[r]);std::reverse(suffix.begin(),suffix.end());return\
    \ suffix;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/LexicographicSubsequence.hpp
  - daily/data-structure/RangeExtremumIndex.hpp
  isVerificationFile: false
  path: daily/string/DecimalDigitEdits.hpp
  requiredBy:
  - tests/fixed_string_operations_07.cpp
  timestamp: '2026-12-25 02:09:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/DecimalDigitEdits.hpp
layout: document
title: "\u5341\u9032\u306E\u6841\u3092\u8FFD\u52A0\u30FB\u524A\u9664\u30FB\u7C21\u7D04\
  \u3059\u308B\u64CD\u4F5C"
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="delete-digits-to-positive-modulus"></a>

## 最少個の桁を消して倍数を残す

十進列 P から何桁か消し、先頭ゼロのない非負の M の倍数を残す。数 0 は1桁で表す。

- **API:** `erase_digits_to_multiple(P,M,work=50000000)`。数字以外・法0は invalid_argument。法100万または作業量上限を超えると length_error。空列は有効な数ではない。
- **根拠:** 先頭は非ゼロのみで開始し、余りごとの最長部分列を更新する。単独の0は別候補にして、0から桁を継ぎ足した非標準表記を排除する。
- **計算量:** 時間 $O(NM)$、領域 $O(M)$。

<a id="one-contiguous-digit-map"></a>

## 1区間に桁写像を適用して文字列を最大化する

数字ごとの置換先を与え、P の高々1つの区間の全桁を指定通りに置換できる。辞書順最大の結果を求める。

- **API:** `maximize_digit_mapping_patch(P,map)`。map の長さは10。DigitPatch が value,begin,end を返す。空操作も可。不正な桁や写像は invalid_argument。
- **根拠:** 最初に改善できる位置まで待ち、そこから悪化しない限り区間を伸ばす。途中の等値は後ろの改善を妨げない。最左の相違桁で大小が決まる。
- **計算量:** 時間 $O(N)$、出力以外 $O(1)$。

<a id="insert-digit-maximize-signed-value"></a>

## 1桁を挿入して符号付き数を最大化する

符号を保ったまま与えた十進1桁を P の数字部分に挿入し、値が最大の表記を求める。

- **API:** `maximize_signed_digit_insert(P,digit)`。符号は省略または -。桁数が同じ候補を数値比較するので、出力の先頭0も許す。桁数0や非数字は invalid_argument。
- **根拠:** 正数では挿入桁より小さい最初の桁の前に置く。負数では絶対値を最小にするので比較が逆。該当しないなら末尾。
- **計算量:** 時間 $O(N)$、出力以外 $O(1)$。

<a id="silly-substitution-phases"></a>

## d(d+1)→d+2 (mod 10) の巡回順反復縮約後の文字列

0から9の相を巡回し、相 d では隣接する d,(d+1) mod 10 を (d+2) mod 10 に縮める。1周で変化しなくなった列を求める。

- **API:** `silly_digit_substitutions(P)`。同じ相で一致する対は重ならない。非数字は invalid_argument。異なる相を自由な順に簡約する問題ではない。
- **根拠:** 生きた桁を双方向リンクでつなぎ、対の開始候補を数字別に持つ。消去後に新たな対が生じ得るのは融合点とその左隣だけ。古い候補は取り出す時に真偽を再確認する。
- **計算量:** 時間・領域 $O(N)$。

<a id="append-allowed-digits-to-multiple"></a>

## 許可桁を末尾に足して倍数にする

非空の十進表記 P へ許可された桁だけを追記して M の倍数にする。最短で、同じ長さなら辞書順最小の接尾辞を求める。

- **API:** `append_digits_to_multiple(P,M,allowed)`。初めから倍数なら空語。法0や非数字は invalid_argument、法100万超は length_error。元の0や追記の0は許す。
- **根拠:** 現在の余りだけで次の余りが決まる。元の余りから幅優先探索し、許可桁を昇順に調べることで同じ手数なら辞書順最小になる。
- **計算量:** 時間 $O(N+10M+L)$、領域 $O(M)$。L は許可桁リスト長。

## 使用例

~~~cpp
#include "daily/string/DecimalDigitEdits.hpp"
#include <cassert>
int main() {
    { assert(eez::daily::erase_digits_to_multiple("7135",5)==0); }
    { auto w=eez::daily::maximize_digit_mapping_patch("0123","9223456789"); assert(w.value=="9223"); }
    { assert(eez::daily::maximize_signed_digit_insert("-321",'2')=="-2321"); }
    { assert(eez::daily::silly_digit_substitutions("012")=="22"); }
    { assert(eez::daily::append_digits_to_multiple("1",3,"12").value()=="2"); }
}
~~~
