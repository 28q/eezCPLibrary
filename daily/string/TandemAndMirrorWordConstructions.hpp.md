---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/ZAlgorithm.hpp
    title: "\u5404\u4F4D\u7F6E\u3068\u63A5\u982D\u8F9E\u306E\u6700\u9577\u4E00\u81F4\
      \uFF08Z \u30A2\u30EB\u30B4\u30EA\u30BA\u30E0\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_36.cpp
    title: tests/sequence_text2_36.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_36_samples.cpp
    title: tests/sequence_text2_36_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/TandemAndMirrorWordConstructions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/TandemAndMirrorWordConstructions.hpp
  bundledCode: "#line 2 \"daily/string/TandemAndMirrorWordConstructions.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/string/TandemAndMirrorWordConstructions.hpp.html\n\
    #line 2 \"daily/string/ZAlgorithm.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ZAlgorithm.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Seq>\nstd::vector<std::size_t> z_algorithm(const Seq& s)\
    \ {\n    const std::size_t n = s.size();\n    std::vector<std::size_t> z(n);\n\
    \    if (!n) return z;\n    z[0] = n;\n    for (std::size_t i = 1, l = 0, r =\
    \ 0; i < n; ++i) {\n        if (i < r) z[i] = std::min(r - i, z[i - l]);\n   \
    \     while (z[i] < n - i && s[z[i]] == s[i + z[i]]) ++z[i];\n        if (i +\
    \ z[i] > r) {\n            l = i;\n            r = i + z[i];\n        }\n    }\n\
    \    return z;\n}\n\n} // namespace eez::daily\n#line 5 \"daily/string/TandemAndMirrorWordConstructions.hpp\"\
    \n#include <array>\n#line 7 \"daily/string/TandemAndMirrorWordConstructions.hpp\"\
    \n#include <cstdint>\n#include <limits>\n#include <optional>\n#include <set>\n\
    #include <stdexcept>\n#include <string>\n#include <string_view>\n#include <utility>\n\
    #line 16 \"daily/string/TandemAndMirrorWordConstructions.hpp\"\nnamespace eez::daily\
    \ {\nstruct TwoOfThreeSuperword{std::string word;int first,second;};\ninline TwoOfThreeSuperword\
    \ bounded_superword_for_two_of_three_binary_words(const std::array<std::string,3>&\
    \ w){\n    auto n=w[0].size();if(n%2)throw std::invalid_argument(\"even length\"\
    );\n    for(auto& s:w)if(s.size()!=n||s.find_first_not_of(\"01\")!=s.npos)throw\
    \ std::invalid_argument(\"equal binary lengths\");\n    for(char c:std::string_view(\"\
    01\"))for(int i=0;i<3;++i)for(int j=i+1;j<3;++j)if(std::size_t(std::count(w[i].begin(),w[i].end(),c))>=n/2&&std::size_t(std::count(w[j].begin(),w[j].end(),c))>=n/2){\n\
    \        auto& a=w[i];auto& b=w[j];std::string s;std::size_t l=0,r=0;while(l<n&&r<n){\n\
    \            if(a[l]==c&&b[r]==c){s+=c;++l;++r;}else if(a[l]!=c)s+=a[l++];else\
    \ s+=b[r++];}\n        s+=a.substr(l);s+=b.substr(r);return {std::move(s),i,j};\n\
    \    }\n    throw std::logic_error(\"majority\");\n}\ninline bool tile_with_prescribed_oriented_digraphs(std::string_view\
    \ s,std::size_t a,std::size_t b,std::size_t ab,std::size_t ba){\n    if(s.find_first_not_of(\"\
    AB\")!=s.npos)throw std::invalid_argument(\"AB\");\n    auto na=std::size_t(std::count(s.begin(),s.end(),'A')),nb=s.size()-na;\n\
    \    if(a>na||ab>na-a||ba!=na-a-ab||b>nb||ab>nb-b||ba!=nb-b-ab)return false;\n\
    \    std::array<std::vector<std::size_t>,2> fixed;std::size_t flex=0;\n    for(std::size_t\
    \ l=0,r;l<s.size();l=r){r=l+1;while(r<s.size()&&s[r-1]!=s[r])++r;auto n=r-l;if(n%2)flex+=n/2;else\
    \ fixed[s[l]=='B'].push_back(n/2);}\n    for(int rev=0;rev<2;++rev){auto& need=rev?ba:ab;auto&\
    \ f=fixed[rev];std::sort(f.begin(),f.end());for(auto v:f){if(need>=v)need-=v;else\
    \ flex+=v-1;}}\n    return ab<=flex&&ba<=flex-ab;\n}\ninline std::optional<std::string>\
    \ avoid_a_literal_in_double_length_dyck_word(std::string_view s){\n    if(s.find_first_not_of(\"\
    ()\")!=s.npos)throw std::invalid_argument(\"brackets\");\n    if(s.size()>std::string{}.max_size()/2)throw\
    \ std::length_error(\"word\");\n    auto n=s.size();std::string t(n,'(');t.append(n,')');if(t.find(s)==t.npos)return\
    \ t;\n    for(std::size_t i=0;i<n;++i){t[2*i]='(';t[2*i+1]=')';}if(t.find(s)==t.npos)return\
    \ t;return {};\n}\ninline std::string least_bidirectional_anagram_ceiling(std::string\
    \ s){\n    std::array<std::size_t,256> f{};for(unsigned char c:s)++f[c];std::string\
    \ left,right;\n    for(int c=0;c<256;++c){auto p=f[c]/2;left.append(p,char(c));right.append(p,char(c));if(f[c]%2==0)continue;\n\
    \        int kinds=0,last=-1;for(int d=c+1;d<256;++d)if(f[d]){++kinds;last=d;}\n\
    \        if(!kinds)left+=char(c);\n        else if(kinds==1){left.append((f[last]+1)/2,char(last));left+=char(c);left.append(f[last]/2,char(last));}\n\
    \        else{for(int d=c+1;d<256;++d)left.append(f[d],char(d));left+=char(c);}\n\
    \        break;\n    }left.append(right.rbegin(),right.rend());return left;\n\
    }\ninline std::string word_with_only_odd_substring_multiplicities(std::size_t\
    \ n){\n    if(n<2)return std::string(n,'a');\n    auto h=n/2;std::string out(h,'a');out+='b';if(n%2)out+='c';out.append(h-1,'a');return\
    \ out;\n}\nstruct WildTandemRange{std::size_t l,r;std::string half;};\ninline\
    \ WildTandemRange longest_wildcard_tandem_factor(std::string_view s,char wild='?',char\
    \ fill='a'){\n    if(wild==fill)throw std::invalid_argument(\"literal fill\");\n\
    \    for(auto d=s.size()/2;d>0;--d){std::size_t run=0;for(std::size_t j=0;j<s.size()-d;++j){\n\
    \        if(s[j]!=s[j+d]&&s[j]!=wild&&s[j+d]!=wild){run=0;continue;}\n       \
    \ if(++run==d){std::size_t l=j+1-d;std::string half;for(auto i=l;i<l+d;++i)half+=s[i]!=wild?s[i]:s[i+d]!=wild?s[i+d]:fill;return\
    \ {l,l+2*d,std::move(half)};}}}\n    return {0,0,\"\"};\n}\ninline std::string\
    \ shortest_period_after_one_substitution(std::string_view s){\n    if(s.empty())return\
    \ {};\n    std::vector<std::size_t> divisors;for(std::size_t d=1;d<=s.size()/d;++d)if(s.size()%d==0){divisors.push_back(d);if(d!=s.size()/d)divisors.push_back(s.size()/d);}\n\
    \    std::sort(divisors.begin(),divisors.end());for(auto d:divisors){for(std::size_t\
    \ block=0;block<std::min<std::size_t>(2,s.size()/d);++block){auto p=s.substr(block*d,d);int\
    \ bad=0;\n            for(std::size_t i=0;i<s.size()&&bad<=1;++i)bad+=s[i]!=p[i%d];\n\
    \            if(bad<=1)return std::string(p);}}\n    throw std::logic_error(\"\
    whole word\");\n}\ninline std::vector<std::size_t> maximum_common_prefix_for_each_partition_count(std::string_view\
    \ s){\n    const auto n=s.size();auto z=z_algorithm(s);std::vector<std::vector<std::size_t>>\
    \ by(n+1);for(std::size_t i=0;i<n;++i)by[z[i]].push_back(i);\n    std::set<std::size_t>\
    \ starts;std::vector<std::size_t> ans(n+1);\n    for(std::size_t len=n;len>0;--len){starts.insert(by[len].begin(),by[len].end());std::size_t\
    \ count=0;\n        for(auto p=starts.begin();p!=starts.end();p=starts.lower_bound(*p+len))++count;\n\
    \        ans[count]=std::max(ans[count],len);}\n    for(auto k=n;k>1;--k)ans[k-1]=std::max(ans[k-1],ans[k]);\n\
    \    return ans;\n}\ninline std::optional<std::size_t> minimum_swaps_to_derange_mirror_pairs(std::string_view\
    \ s){\n    if(s.size()%2)return {};\n    std::array<std::size_t,256> hist{},bad{};std::size_t\
    \ total=0;for(unsigned char c:s)++hist[c];\n    if(*std::max_element(hist.begin(),hist.end())>s.size()/2)return\
    \ {};\n    for(std::size_t i=0;i<s.size()/2;++i)if(s[i]==s[s.size()-1-i]){++bad[static_cast<unsigned\
    \ char>(s[i])];++total;}\n    return std::max((total+1)/2,*std::max_element(bad.begin(),bad.end()));\n\
    }\ninline std::optional<std::string> common_pattern_with_no_more_stars_than_letters(std::string_view\
    \ a,std::string_view b){\n    if(a.find('*')!=a.npos||b.find('*')!=b.npos)throw\
    \ std::invalid_argument(\"literal word\");\n    if(a.empty()||b.empty()){if(a.empty()&&b.empty())return\
    \ std::string{};return {};}\n    if(a.front()==b.front())return std::string(1,a.front())+\"\
    *\";\n    if(a.back()==b.back())return \"*\"+std::string(1,a.back());\n    std::set<std::pair<char,char>>\
    \ pairs;for(std::size_t i=1;i<a.size();++i)pairs.emplace(a[i-1],a[i]);\n    for(std::size_t\
    \ i=1;i<b.size();++i)if(pairs.contains({b[i-1],b[i]}))return \"*\"+std::string(b.substr(i-1,2))+\"\
    *\";\n    return {};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/TandemAndMirrorWordConstructions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/TandemAndMirrorWordConstructions.hpp.html\n\
    #include \"ZAlgorithm.hpp\"\n#include <algorithm>\n#include <array>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n#include\
    \ <set>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n#include\
    \ <utility>\n#include <vector>\nnamespace eez::daily {\nstruct TwoOfThreeSuperword{std::string\
    \ word;int first,second;};\ninline TwoOfThreeSuperword bounded_superword_for_two_of_three_binary_words(const\
    \ std::array<std::string,3>& w){\n    auto n=w[0].size();if(n%2)throw std::invalid_argument(\"\
    even length\");\n    for(auto& s:w)if(s.size()!=n||s.find_first_not_of(\"01\"\
    )!=s.npos)throw std::invalid_argument(\"equal binary lengths\");\n    for(char\
    \ c:std::string_view(\"01\"))for(int i=0;i<3;++i)for(int j=i+1;j<3;++j)if(std::size_t(std::count(w[i].begin(),w[i].end(),c))>=n/2&&std::size_t(std::count(w[j].begin(),w[j].end(),c))>=n/2){\n\
    \        auto& a=w[i];auto& b=w[j];std::string s;std::size_t l=0,r=0;while(l<n&&r<n){\n\
    \            if(a[l]==c&&b[r]==c){s+=c;++l;++r;}else if(a[l]!=c)s+=a[l++];else\
    \ s+=b[r++];}\n        s+=a.substr(l);s+=b.substr(r);return {std::move(s),i,j};\n\
    \    }\n    throw std::logic_error(\"majority\");\n}\ninline bool tile_with_prescribed_oriented_digraphs(std::string_view\
    \ s,std::size_t a,std::size_t b,std::size_t ab,std::size_t ba){\n    if(s.find_first_not_of(\"\
    AB\")!=s.npos)throw std::invalid_argument(\"AB\");\n    auto na=std::size_t(std::count(s.begin(),s.end(),'A')),nb=s.size()-na;\n\
    \    if(a>na||ab>na-a||ba!=na-a-ab||b>nb||ab>nb-b||ba!=nb-b-ab)return false;\n\
    \    std::array<std::vector<std::size_t>,2> fixed;std::size_t flex=0;\n    for(std::size_t\
    \ l=0,r;l<s.size();l=r){r=l+1;while(r<s.size()&&s[r-1]!=s[r])++r;auto n=r-l;if(n%2)flex+=n/2;else\
    \ fixed[s[l]=='B'].push_back(n/2);}\n    for(int rev=0;rev<2;++rev){auto& need=rev?ba:ab;auto&\
    \ f=fixed[rev];std::sort(f.begin(),f.end());for(auto v:f){if(need>=v)need-=v;else\
    \ flex+=v-1;}}\n    return ab<=flex&&ba<=flex-ab;\n}\ninline std::optional<std::string>\
    \ avoid_a_literal_in_double_length_dyck_word(std::string_view s){\n    if(s.find_first_not_of(\"\
    ()\")!=s.npos)throw std::invalid_argument(\"brackets\");\n    if(s.size()>std::string{}.max_size()/2)throw\
    \ std::length_error(\"word\");\n    auto n=s.size();std::string t(n,'(');t.append(n,')');if(t.find(s)==t.npos)return\
    \ t;\n    for(std::size_t i=0;i<n;++i){t[2*i]='(';t[2*i+1]=')';}if(t.find(s)==t.npos)return\
    \ t;return {};\n}\ninline std::string least_bidirectional_anagram_ceiling(std::string\
    \ s){\n    std::array<std::size_t,256> f{};for(unsigned char c:s)++f[c];std::string\
    \ left,right;\n    for(int c=0;c<256;++c){auto p=f[c]/2;left.append(p,char(c));right.append(p,char(c));if(f[c]%2==0)continue;\n\
    \        int kinds=0,last=-1;for(int d=c+1;d<256;++d)if(f[d]){++kinds;last=d;}\n\
    \        if(!kinds)left+=char(c);\n        else if(kinds==1){left.append((f[last]+1)/2,char(last));left+=char(c);left.append(f[last]/2,char(last));}\n\
    \        else{for(int d=c+1;d<256;++d)left.append(f[d],char(d));left+=char(c);}\n\
    \        break;\n    }left.append(right.rbegin(),right.rend());return left;\n\
    }\ninline std::string word_with_only_odd_substring_multiplicities(std::size_t\
    \ n){\n    if(n<2)return std::string(n,'a');\n    auto h=n/2;std::string out(h,'a');out+='b';if(n%2)out+='c';out.append(h-1,'a');return\
    \ out;\n}\nstruct WildTandemRange{std::size_t l,r;std::string half;};\ninline\
    \ WildTandemRange longest_wildcard_tandem_factor(std::string_view s,char wild='?',char\
    \ fill='a'){\n    if(wild==fill)throw std::invalid_argument(\"literal fill\");\n\
    \    for(auto d=s.size()/2;d>0;--d){std::size_t run=0;for(std::size_t j=0;j<s.size()-d;++j){\n\
    \        if(s[j]!=s[j+d]&&s[j]!=wild&&s[j+d]!=wild){run=0;continue;}\n       \
    \ if(++run==d){std::size_t l=j+1-d;std::string half;for(auto i=l;i<l+d;++i)half+=s[i]!=wild?s[i]:s[i+d]!=wild?s[i+d]:fill;return\
    \ {l,l+2*d,std::move(half)};}}}\n    return {0,0,\"\"};\n}\ninline std::string\
    \ shortest_period_after_one_substitution(std::string_view s){\n    if(s.empty())return\
    \ {};\n    std::vector<std::size_t> divisors;for(std::size_t d=1;d<=s.size()/d;++d)if(s.size()%d==0){divisors.push_back(d);if(d!=s.size()/d)divisors.push_back(s.size()/d);}\n\
    \    std::sort(divisors.begin(),divisors.end());for(auto d:divisors){for(std::size_t\
    \ block=0;block<std::min<std::size_t>(2,s.size()/d);++block){auto p=s.substr(block*d,d);int\
    \ bad=0;\n            for(std::size_t i=0;i<s.size()&&bad<=1;++i)bad+=s[i]!=p[i%d];\n\
    \            if(bad<=1)return std::string(p);}}\n    throw std::logic_error(\"\
    whole word\");\n}\ninline std::vector<std::size_t> maximum_common_prefix_for_each_partition_count(std::string_view\
    \ s){\n    const auto n=s.size();auto z=z_algorithm(s);std::vector<std::vector<std::size_t>>\
    \ by(n+1);for(std::size_t i=0;i<n;++i)by[z[i]].push_back(i);\n    std::set<std::size_t>\
    \ starts;std::vector<std::size_t> ans(n+1);\n    for(std::size_t len=n;len>0;--len){starts.insert(by[len].begin(),by[len].end());std::size_t\
    \ count=0;\n        for(auto p=starts.begin();p!=starts.end();p=starts.lower_bound(*p+len))++count;\n\
    \        ans[count]=std::max(ans[count],len);}\n    for(auto k=n;k>1;--k)ans[k-1]=std::max(ans[k-1],ans[k]);\n\
    \    return ans;\n}\ninline std::optional<std::size_t> minimum_swaps_to_derange_mirror_pairs(std::string_view\
    \ s){\n    if(s.size()%2)return {};\n    std::array<std::size_t,256> hist{},bad{};std::size_t\
    \ total=0;for(unsigned char c:s)++hist[c];\n    if(*std::max_element(hist.begin(),hist.end())>s.size()/2)return\
    \ {};\n    for(std::size_t i=0;i<s.size()/2;++i)if(s[i]==s[s.size()-1-i]){++bad[static_cast<unsigned\
    \ char>(s[i])];++total;}\n    return std::max((total+1)/2,*std::max_element(bad.begin(),bad.end()));\n\
    }\ninline std::optional<std::string> common_pattern_with_no_more_stars_than_letters(std::string_view\
    \ a,std::string_view b){\n    if(a.find('*')!=a.npos||b.find('*')!=b.npos)throw\
    \ std::invalid_argument(\"literal word\");\n    if(a.empty()||b.empty()){if(a.empty()&&b.empty())return\
    \ std::string{};return {};}\n    if(a.front()==b.front())return std::string(1,a.front())+\"\
    *\";\n    if(a.back()==b.back())return \"*\"+std::string(1,a.back());\n    std::set<std::pair<char,char>>\
    \ pairs;for(std::size_t i=1;i<a.size();++i)pairs.emplace(a[i-1],a[i]);\n    for(std::size_t\
    \ i=1;i<b.size();++i)if(pairs.contains({b[i-1],b[i]}))return \"*\"+std::string(b.substr(i-1,2))+\"\
    *\";\n    return {};\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/ZAlgorithm.hpp
  isVerificationFile: false
  path: daily/string/TandemAndMirrorWordConstructions.hpp
  requiredBy:
  - tests/sequence_text2_36.cpp
  - tests/sequence_text2_36_samples.cpp
  timestamp: '2026-12-27 18:13:23+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/TandemAndMirrorWordConstructions.hpp
layout: document
title: "\u93E1\u6620\u3068\u53CD\u5468\u671F\u30FB\u4E8C\u8A9E\u306E\u5171\u6709\u30FB\
  \u4EA4\u4E92\u8A9E\u7247\u306E\u69CB\u6210"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-short-common-superword-of-two-of-three-binaries"></a>

## 三つの二進語のうち二つを含む短い上位列を作る

長さ $2N$ の二進語が三つ与えられる。うち二つを部分列として含む長さ $3N$ 以下の語を作る。

- **API:** `bounded_superword_for_two_of_three_binary_words(words)`。偶数長・等長。これは最短化問題ではない。
- **根拠:** 各語はどちらかのビットをN個以上含む。多数派が共通の二語を選び、そのビット同士を出現順に重ね、間の文字は全て書く。少なくともN回の重ね合わせで上限を満たす。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-exact-tiling-by-oriented-ab-and-singletons"></a>

## 指定数のA・B・AB・BAで元の語を分割できるか判定する

二文字語を区切り、一文字のA,Bおよび向き付き二文字AB,BAの個数を、与えられた四つの値に正確に一致させられるか判定する。

- **API:** `tile_with_prescribed_oriented_digraphs(s,a,b,ab,ba)`。非負個数。文字総数が合わなければ不可。
- **根拠:** 極大交互区間の長さが奇数なら床半分個まで両向きを任意配分できる。偶数長2hは先頭の向きだけならh個、混ぜるならh−1個まで。利得1の専用区間をhの小さい順に取り、残りを自由枠で満たす。
- **計算量:** $O(N\log N)$ 時間、$O(N)$ 空間。

<a id="text-dyck-word-avoiding-one-bracket-literal"></a>

## 指定された括弧列を含まない倍長の正しい括弧列を作る

長さ $N$ の括弧語を部分文字列として含まない、長さ $2N$ の正しい括弧列を一つ求める。

- **API:** `avoid_a_literal_in_double_length_dyck_word(s)`。空の禁止語は全語に含まれるので不可。
- **根拠:** 全開き後に全閉じの語と、開閉交互の語を試す。両方の連続部分語は長さ2以下（交互で同時に非増減の切替は高々一度）。長さ2で共通の ()、長さ1の各字は全ての非空の正しい括弧列に必ず現れる。
- **計算量:** $O(N)$ 空間、標準文字列検索込み最悪 $O(N^2)$ 時間。

<a id="text-least-possible-bidirectional-anagram-ceiling"></a>

## 正順と逆順のうち大きい方が最小となる並べ替えを求める

文字袋を並べ替え、得た語とその逆転語の辞書順最大値をできるだけ小さくする。その最小値を求める。

- **API:** `least_bidirectional_anagram_ceiling(s)`。符号なしバイト順、空語を許す。
- **根拠:** 最小字の対は両端に置くのが最善。最小字が一つ余り、他に二種類以上あれば次の最小字を大きい側の先頭へ全て寄せ、残りを昇順、余りを末尾にするのが最善。一種類だけなら余りを中央に近付け、逆読みで遠い側を返す。
- **計算量:** $O(N+256)$ 時間・空間。

<a id="text-construct-word-with-odd-substring-occurrences"></a>

## 現れるどの部分語も出現数が奇数になる語を作る

長さ $N$ を与える。非空の異なる各部分文字列の出現回数が全て奇数である語を構成する。

- **API:** `word_with_only_odd_substring_multiplicities(n)`。空入力には空語。
- **根拠:** 長さhとh−1のa列を一つまたは二つの固有文字で区切る。固有文字を含む部分語は一意。aのみの部分語は二つのランの寄与の和が奇数で、長い方にのみ収まる最大長も1回。
- **計算量:** $O(N)$ 時間・出力空間。

<a id="text-wildcard-tandem-maximal-factor-completion"></a>

## ワイルドカードを埋めてタンデム反復になる最長区間を求める

一文字ワイルドカードを含む語に対して、同じ語を二回つないだ形にできる最長の連続区間を求め、反復の片側も構成する。

- **API:** `longest_wildcard_tandem_factor(s,wild,fill)`。各ワイルドカードは独立。fillは両文字未定のとき使用する。
- **根拠:** 半長dを大きい順に調べ、d字ずらした各対が同字または未定かを連続個数で追う。d組連続なら対が重ならずすべて独立に埋められる。
- **計算量:** $O(N^2)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-shortest-periodic-root-after-one-substitution"></a>

## 高々一字を変更し完全反復にしたときの最短の基語を求める

高々一箇所の置換を行い、元語を同じ基語の整数回の繰り返しにする。可能な最短の基語を一つ求める。

- **API:** `shortest_period_after_one_substitution(s)`。基語自体を返す。末尾の半端な反復は許さない。
- **根拠:** 基語長はNの約数。二ブロック以上なら高々一字の不一致が触れないブロックが最初の二個の中にあり、それを基語に選べる。長さ昇順に両候補の総不一致数を検査する。
- **計算量:** 約数個数を $D$ として $O(\sqrt N+DN)$ 時間、$O(D)$ 補助空間。

<a id="text-common-prefix-spectrum-of-contiguous-partitions"></a>

## 連続分割の各個数に対する最長共通接頭辞を求める

文字列をちょうど $k$ 個の非空区間に分割する。分割片全ての共通接頭辞長を最大化した値を、全ての $k$ で求める。

- **API:** `maximum_common_prefix_for_each_partition_count(s)`。空入力では添字0のみ。
- **根拠:** 長さdが可能なのは元語の先頭d字がk回非重複で出現するとき。最初から最早出現を順に選び、隙間を前の片に付ければ分割になる。Z値を閾値以上にしながら位置集合を更新し、各dで最大回数を求めて下のkに伝播する。
- **計算量:** $O(N\log^2 N)$ 時間、$O(N)$ 空間。各dの採用回数の和は調和級数で $O(N\log N)$。

<a id="text-minimum-arbitrary-swaps-to-avoid-all-mirror-equalities"></a>

## 全ての鏡位置を異字にする任意交換の最少回数を求める

任意の二文字を交換できる。全ての位置で向かい側の文字と異なる語にする最少交換回数を求める。

- **API:** `minimum_swaps_to_derange_mirror_pairs(s)`。奇数長と最大頻度が半長を超える場合は不可。
- **根拠:** 同字の不良対をL個、最多種類をM個とする。一手で直せるのは二対、同じ種類なら一対まで。異なる種類の不良対を交換で同時に直し、最後に残った一種類にはその字を含まない良好対を使う。頻度上限から十分あるので最大値 $\max(\lceil L/2\rceil,M)$ が達成される。
- **計算量:** $O(N+256)$ 時間、$O(256)$ 空間。

<a id="text-common-glob-with-bounded-star-literal-ratio"></a>

## 二語に共通して一致し星の数が文字数以下の型を作る

二語に一致するワイルドカード型で、任意長記号の星がリテラルの個数以下であるものを一つ求める。

- **API:** `common_pattern_with_no_more_stars_than_letters(a,b)`。入力は星を含まない。星は空語にも一致。
- **根拠:** 先頭または末尾が共通なら一字を固定できる。どちらも違うと型の両端は星で、リテラルが全て孤立すると星が一個多くなる。従って共通の二連字が必要十分であり、その両側を星にする。
- **計算量:** 総長N、異なる二連字数Dとして $O(N\log(D+1))$ 時間、$O(D)$ 空間。

## 使用例

~~~cpp
#include "daily/string/TandemAndMirrorWordConstructions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(least_bidirectional_anagram_ceiling("abbb")=="bbab");
    assert(minimum_swaps_to_derange_mirror_pairs("abba")==1);
    assert(shortest_period_after_one_substitution("abaaa")=="a");
    assert(tile_with_prescribed_oriented_digraphs("ABAB",1,1,0,1));
}
~~~
