---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_40.cpp
    title: tests/sequence_text2_40.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_40_samples.cpp
    title: tests/sequence_text2_40_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/ConstrainedAnagramsAndWordFactorQueries.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/ConstrainedAnagramsAndWordFactorQueries.hpp
  bundledCode: "#line 2 \"daily/string/ConstrainedAnagramsAndWordFactorQueries.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/ConstrainedAnagramsAndWordFactorQueries.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <set>\n#include <span>\n#include <stdexcept>\n#include\
    \ <string>\n#include <string_view>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\nnamespace word_factor_detail {\ninline unsigned lower(char\
    \ c){if(c<'a'||c>'z')throw std::invalid_argument(\"expected lowercase\");return\
    \ unsigned(c-'a');}\ninline int digit(char c){if(c<'0'||c>'9')throw std::invalid_argument(\"\
    expected digit\");return c-'0';}\ninline void small(std::size_t n){if(n>=static_cast<std::size_t>(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"word too long\");}\n}\n\ninline std::optional<std::string>\
    \ anagram_equal_on_prime_multiples(std::string_view s) {\n    const auto n=s.size();std::array<std::size_t,256>\
    \ count{};\n    for(unsigned char c:s)++count[c];\n    std::vector<bool> prime(n+1,true),tied(n);\n\
    \    for(std::size_t p=2;p<=n/p;++p)if(prime[p]){\n        for(auto i=p*p;i<=n;i+=p)prime[i]=false;\n\
    \    }\n    std::size_t need=0;\n    for(std::size_t i=2;i<=n;++i)if(!prime[i]||i<=n/2){tied[i-1]=true;++need;}\n\
    \    auto key=std::size_t(std::max_element(count.begin(),count.end())-count.begin());\n\
    \    if(count[key]<need)return {};\n    count[key]-=need;std::string out(n,char(key));std::size_t\
    \ next=0;\n    for(std::size_t i=0;i<n;++i)if(!tied[i]){\n        while(count[next]==0)++next;\n\
    \        --count[next];out[i]=char(next);\n    }\n    return out;\n}\ninline std::string\
    \ least_lowercase_anagram_avoiding_abc_permutation(std::string_view s,std::string_view\
    \ pattern) {\n    std::string t(pattern);std::sort(t.begin(),t.end());if(t!=\"\
    abc\")throw std::invalid_argument(\"expected permutation of abc\");\n    std::array<std::size_t,26>\
    \ freq{};for(char c:s)++freq[word_factor_detail::lower(c)];\n    std::string alphabet=\"\
    abcdefghijklmnopqrstuvwxyz\";\n    if(pattern==\"abc\"&&freq[0]&&freq[1]&&freq[2])std::swap(alphabet[1],alphabet[2]);\n\
    \    std::string out;out.reserve(s.size());for(char c:alphabet)out.append(freq[c-'a'],c);\n\
    \    return out;\n}\ninline bool can_sort_factors_and_erase_to_word(std::string_view\
    \ s,std::string_view t) {\n    std::array<std::vector<std::size_t>,26> pos;std::array<std::size_t,26>\
    \ head{};\n    for(std::size_t i=0;i<s.size();++i)pos[word_factor_detail::lower(s[i])].push_back(i);\n\
    \    for(char a:t)(void)word_factor_detail::lower(a);\n    for(char a:t){\n  \
    \      auto c=unsigned(a-'a');if(head[c]==pos[c].size())return false;auto index=pos[c][head[c]++];\n\
    \        for(unsigned d=0;d<c;++d)while(head[d]<pos[d].size()&&pos[d][head[d]]<index)++head[d];\n\
    \    }\n    return true;\n}\ninline std::optional<std::string> absent_subsequence_with_digit_ranges(std::string_view\
    \ s,std::string_view lo,std::string_view hi) {\n    if(lo.size()!=hi.size())throw\
    \ std::invalid_argument(\"unequal digit ranges\");\n    for(std::size_t i=0;i<lo.size();++i)if(word_factor_detail::digit(lo[i])>word_factor_detail::digit(hi[i]))throw\
    \ std::invalid_argument(\"empty digit range\");\n    std::array<std::vector<std::size_t>,10>\
    \ pos;\n    for(std::size_t i=0;i<s.size();++i)pos[word_factor_detail::digit(s[i])].push_back(i);\n\
    \    std::array<std::size_t,10> ptr{};std::size_t start=0;std::string w(lo);\n\
    \    for(std::size_t i=0;i<w.size();++i){\n        std::size_t far=0;for(int c=lo[i]-'0';c<=hi[i]-'0';++c){\n\
    \            while(ptr[c]<pos[c].size()&&pos[c][ptr[c]]<start)++ptr[c];\n    \
    \        if(ptr[c]==pos[c].size()){w[i]=char(c+'0');return w;}\n            if(pos[c][ptr[c]]>=far){far=pos[c][ptr[c]];w[i]=char(c+'0');}\n\
    \        }\n        start=far+1;\n    }\n    return {};\n}\nstruct AlternatingTowerSplit\
    \ {std::size_t moves,left_size;};\ninline std::optional<AlternatingTowerSplit>\
    \ nearest_alternating_tower_split(std::string_view a,std::string_view b) {\n \
    \   std::string w(a);w.append(b.rbegin(),b.rend());std::optional<std::size_t>\
    \ forced;\n    for(std::size_t i=1;i<w.size();++i)if(w[i]==w[i-1]){\n        if(forced)return\
    \ {};\n        forced=i;\n    }\n    auto k=forced.value_or(a.size());return AlternatingTowerSplit{k>a.size()?k-a.size():a.size()-k,k};\n\
    }\ninline std::string lexicographically_mark_mirror_pairs(std::size_t width,std::span<const\
    \ std::size_t> marks) {\n    std::string result(width,'B');for(auto i:marks){\n\
    \        if(i>=width)throw std::out_of_range(\"mirror slot\");\n        auto j=width-1-i;if(j<i)std::swap(i,j);result[result[i]=='B'?i:j]='A';\n\
    \    }\n    return result;\n}\nstruct FrequentArithmeticStepWord {std::uint64_t\
    \ count;std::string word;};\ninline FrequentArithmeticStepWord most_frequent_arithmetic_step_word(std::string_view\
    \ s) {\n    word_factor_detail::small(s.size());std::array<std::uint64_t,26> freq{};std::array<std::array<std::uint64_t,26>,26>\
    \ pairs{};\n    for(char c:s){auto b=word_factor_detail::lower(c);for(unsigned\
    \ a=0;a<26;++a)pairs[a][b]+=freq[a];++freq[b];}\n    FrequentArithmeticStepWord\
    \ best{0,{}};for(unsigned a=0;a<26;++a){\n        if(freq[a]>best.count)best={freq[a],std::string(1,char('a'+a))};\n\
    \        for(unsigned b=0;b<26;++b)if(pairs[a][b]>best.count)best={pairs[a][b],std::string{char('a'+a),char('a'+b)}};\n\
    \    }\n    return best;\n}\nclass GappedFactorEmbeddingIndex {\n    std::string\
    \ s_;std::array<std::set<std::size_t>,256> loc_;\npublic:\n    explicit GappedFactorEmbeddingIndex(std::string\
    \ s):s_(std::move(s)){\n        for(std::size_t i=0;i<s_.size();++i)loc_[static_cast<unsigned\
    \ char>(s_[i])].insert(i);\n    }\n    void set(std::size_t i,char c){\n     \
    \   if(i>=s_.size())throw std::out_of_range(\"character\");\n        loc_[static_cast<unsigned\
    \ char>(s_[i])].erase(i);s_[i]=c;loc_[static_cast<unsigned char>(c)].insert(i);\n\
    \    }\n    // Optional replacement of one endpoint: (position in original factor,\
    \ position to use).\n    std::optional<std::pair<std::size_t,std::size_t>> move_endpoint(std::size_t\
    \ l,std::size_t r) const{\n        if(l>r||r>s_.size())throw std::out_of_range(\"\
    factor range\");\n        if(r-l<2)return {};\n        auto first=*loc_[static_cast<unsigned\
    \ char>(s_[l])].begin();if(first<l)return std::pair{l,first};\n        auto last=*loc_[static_cast<unsigned\
    \ char>(s_[r-1])].rbegin();if(last>=r)return std::pair{r-1,last};return {};\n\
    \    }\n};\ninline std::optional<std::vector<std::size_t>> split_cv_cvc_syllables(std::string_view\
    \ s,std::string_view vowels=\"ae\",std::string_view consonants=\"bcd\") {\n  \
    \  std::array<int,256> type{};for(unsigned char c:vowels)type[c]=1;\n    for(unsigned\
    \ char c:consonants){if(type[c]==1)throw std::invalid_argument(\"letter classes\
    \ intersect\");type[c]=2;}\n    auto get=[&](std::size_t i){return type[static_cast<unsigned\
    \ char>(s[i])];};\n    std::size_t i=s.size();std::vector<std::size_t> ends;\n\
    \    while(i){auto len=get(i-1)==1?2u:3u;if(i<len||get(i-len)!=2||get(i-len+1)!=1||(len==3&&get(i-1)!=2))return\
    \ {};\n        ends.push_back(i);i-=len;\n    }\n    std::reverse(ends.begin(),ends.end());return\
    \ ends;\n}\ninline std::uint64_t count_repeatable_word_with_neutral_fill(std::string_view\
    \ s,char neutral='a') {\n    word_factor_detail::small(s.size());int n=int(s.size());std::vector<int>\
    \ loc;\n    for(int i=0;i<n;++i)if(s[i]!=neutral)loc.push_back(i);\n    auto q=int(loc.size());if(!q)return\
    \ n?std::uint64_t(n-1):0;\n    auto tri=[](std::int64_t t)->std::int64_t{return\
    \ t<0?0:(t+1)*(t+2)/2;};\n    std::uint64_t ans=0;int left=loc.front(),right=n-1-loc.back();\n\
    \    for(int k=1;k<=q;++k)if(q%k==0){\n        auto a=loc.front(),len=loc[k-1]-a+1;auto\
    \ core=s.substr(a,len);bool ok=true;int gap=left+right;\n        for(int off=k;off<q;off+=k){int\
    \ x=loc[off];if(loc[off+k-1]-x+1!=len||s.substr(x,len)!=core){ok=false;break;}\n\
    \            gap=std::min(gap,x-loc[off-1]-1);\n        }\n        if(ok){std::int64_t\
    \ g=gap;ans+=std::uint64_t(tri(g)-tri(g-left-1)-tri(g-right-1)+tri(g-left-right-2));}\n\
    \    }\n    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ConstrainedAnagramsAndWordFactorQueries.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/ConstrainedAnagramsAndWordFactorQueries.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <set>\n#include <span>\n#include <stdexcept>\n#include\
    \ <string>\n#include <string_view>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\nnamespace word_factor_detail {\ninline unsigned lower(char\
    \ c){if(c<'a'||c>'z')throw std::invalid_argument(\"expected lowercase\");return\
    \ unsigned(c-'a');}\ninline int digit(char c){if(c<'0'||c>'9')throw std::invalid_argument(\"\
    expected digit\");return c-'0';}\ninline void small(std::size_t n){if(n>=static_cast<std::size_t>(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"word too long\");}\n}\n\ninline std::optional<std::string>\
    \ anagram_equal_on_prime_multiples(std::string_view s) {\n    const auto n=s.size();std::array<std::size_t,256>\
    \ count{};\n    for(unsigned char c:s)++count[c];\n    std::vector<bool> prime(n+1,true),tied(n);\n\
    \    for(std::size_t p=2;p<=n/p;++p)if(prime[p]){\n        for(auto i=p*p;i<=n;i+=p)prime[i]=false;\n\
    \    }\n    std::size_t need=0;\n    for(std::size_t i=2;i<=n;++i)if(!prime[i]||i<=n/2){tied[i-1]=true;++need;}\n\
    \    auto key=std::size_t(std::max_element(count.begin(),count.end())-count.begin());\n\
    \    if(count[key]<need)return {};\n    count[key]-=need;std::string out(n,char(key));std::size_t\
    \ next=0;\n    for(std::size_t i=0;i<n;++i)if(!tied[i]){\n        while(count[next]==0)++next;\n\
    \        --count[next];out[i]=char(next);\n    }\n    return out;\n}\ninline std::string\
    \ least_lowercase_anagram_avoiding_abc_permutation(std::string_view s,std::string_view\
    \ pattern) {\n    std::string t(pattern);std::sort(t.begin(),t.end());if(t!=\"\
    abc\")throw std::invalid_argument(\"expected permutation of abc\");\n    std::array<std::size_t,26>\
    \ freq{};for(char c:s)++freq[word_factor_detail::lower(c)];\n    std::string alphabet=\"\
    abcdefghijklmnopqrstuvwxyz\";\n    if(pattern==\"abc\"&&freq[0]&&freq[1]&&freq[2])std::swap(alphabet[1],alphabet[2]);\n\
    \    std::string out;out.reserve(s.size());for(char c:alphabet)out.append(freq[c-'a'],c);\n\
    \    return out;\n}\ninline bool can_sort_factors_and_erase_to_word(std::string_view\
    \ s,std::string_view t) {\n    std::array<std::vector<std::size_t>,26> pos;std::array<std::size_t,26>\
    \ head{};\n    for(std::size_t i=0;i<s.size();++i)pos[word_factor_detail::lower(s[i])].push_back(i);\n\
    \    for(char a:t)(void)word_factor_detail::lower(a);\n    for(char a:t){\n  \
    \      auto c=unsigned(a-'a');if(head[c]==pos[c].size())return false;auto index=pos[c][head[c]++];\n\
    \        for(unsigned d=0;d<c;++d)while(head[d]<pos[d].size()&&pos[d][head[d]]<index)++head[d];\n\
    \    }\n    return true;\n}\ninline std::optional<std::string> absent_subsequence_with_digit_ranges(std::string_view\
    \ s,std::string_view lo,std::string_view hi) {\n    if(lo.size()!=hi.size())throw\
    \ std::invalid_argument(\"unequal digit ranges\");\n    for(std::size_t i=0;i<lo.size();++i)if(word_factor_detail::digit(lo[i])>word_factor_detail::digit(hi[i]))throw\
    \ std::invalid_argument(\"empty digit range\");\n    std::array<std::vector<std::size_t>,10>\
    \ pos;\n    for(std::size_t i=0;i<s.size();++i)pos[word_factor_detail::digit(s[i])].push_back(i);\n\
    \    std::array<std::size_t,10> ptr{};std::size_t start=0;std::string w(lo);\n\
    \    for(std::size_t i=0;i<w.size();++i){\n        std::size_t far=0;for(int c=lo[i]-'0';c<=hi[i]-'0';++c){\n\
    \            while(ptr[c]<pos[c].size()&&pos[c][ptr[c]]<start)++ptr[c];\n    \
    \        if(ptr[c]==pos[c].size()){w[i]=char(c+'0');return w;}\n            if(pos[c][ptr[c]]>=far){far=pos[c][ptr[c]];w[i]=char(c+'0');}\n\
    \        }\n        start=far+1;\n    }\n    return {};\n}\nstruct AlternatingTowerSplit\
    \ {std::size_t moves,left_size;};\ninline std::optional<AlternatingTowerSplit>\
    \ nearest_alternating_tower_split(std::string_view a,std::string_view b) {\n \
    \   std::string w(a);w.append(b.rbegin(),b.rend());std::optional<std::size_t>\
    \ forced;\n    for(std::size_t i=1;i<w.size();++i)if(w[i]==w[i-1]){\n        if(forced)return\
    \ {};\n        forced=i;\n    }\n    auto k=forced.value_or(a.size());return AlternatingTowerSplit{k>a.size()?k-a.size():a.size()-k,k};\n\
    }\ninline std::string lexicographically_mark_mirror_pairs(std::size_t width,std::span<const\
    \ std::size_t> marks) {\n    std::string result(width,'B');for(auto i:marks){\n\
    \        if(i>=width)throw std::out_of_range(\"mirror slot\");\n        auto j=width-1-i;if(j<i)std::swap(i,j);result[result[i]=='B'?i:j]='A';\n\
    \    }\n    return result;\n}\nstruct FrequentArithmeticStepWord {std::uint64_t\
    \ count;std::string word;};\ninline FrequentArithmeticStepWord most_frequent_arithmetic_step_word(std::string_view\
    \ s) {\n    word_factor_detail::small(s.size());std::array<std::uint64_t,26> freq{};std::array<std::array<std::uint64_t,26>,26>\
    \ pairs{};\n    for(char c:s){auto b=word_factor_detail::lower(c);for(unsigned\
    \ a=0;a<26;++a)pairs[a][b]+=freq[a];++freq[b];}\n    FrequentArithmeticStepWord\
    \ best{0,{}};for(unsigned a=0;a<26;++a){\n        if(freq[a]>best.count)best={freq[a],std::string(1,char('a'+a))};\n\
    \        for(unsigned b=0;b<26;++b)if(pairs[a][b]>best.count)best={pairs[a][b],std::string{char('a'+a),char('a'+b)}};\n\
    \    }\n    return best;\n}\nclass GappedFactorEmbeddingIndex {\n    std::string\
    \ s_;std::array<std::set<std::size_t>,256> loc_;\npublic:\n    explicit GappedFactorEmbeddingIndex(std::string\
    \ s):s_(std::move(s)){\n        for(std::size_t i=0;i<s_.size();++i)loc_[static_cast<unsigned\
    \ char>(s_[i])].insert(i);\n    }\n    void set(std::size_t i,char c){\n     \
    \   if(i>=s_.size())throw std::out_of_range(\"character\");\n        loc_[static_cast<unsigned\
    \ char>(s_[i])].erase(i);s_[i]=c;loc_[static_cast<unsigned char>(c)].insert(i);\n\
    \    }\n    // Optional replacement of one endpoint: (position in original factor,\
    \ position to use).\n    std::optional<std::pair<std::size_t,std::size_t>> move_endpoint(std::size_t\
    \ l,std::size_t r) const{\n        if(l>r||r>s_.size())throw std::out_of_range(\"\
    factor range\");\n        if(r-l<2)return {};\n        auto first=*loc_[static_cast<unsigned\
    \ char>(s_[l])].begin();if(first<l)return std::pair{l,first};\n        auto last=*loc_[static_cast<unsigned\
    \ char>(s_[r-1])].rbegin();if(last>=r)return std::pair{r-1,last};return {};\n\
    \    }\n};\ninline std::optional<std::vector<std::size_t>> split_cv_cvc_syllables(std::string_view\
    \ s,std::string_view vowels=\"ae\",std::string_view consonants=\"bcd\") {\n  \
    \  std::array<int,256> type{};for(unsigned char c:vowels)type[c]=1;\n    for(unsigned\
    \ char c:consonants){if(type[c]==1)throw std::invalid_argument(\"letter classes\
    \ intersect\");type[c]=2;}\n    auto get=[&](std::size_t i){return type[static_cast<unsigned\
    \ char>(s[i])];};\n    std::size_t i=s.size();std::vector<std::size_t> ends;\n\
    \    while(i){auto len=get(i-1)==1?2u:3u;if(i<len||get(i-len)!=2||get(i-len+1)!=1||(len==3&&get(i-1)!=2))return\
    \ {};\n        ends.push_back(i);i-=len;\n    }\n    std::reverse(ends.begin(),ends.end());return\
    \ ends;\n}\ninline std::uint64_t count_repeatable_word_with_neutral_fill(std::string_view\
    \ s,char neutral='a') {\n    word_factor_detail::small(s.size());int n=int(s.size());std::vector<int>\
    \ loc;\n    for(int i=0;i<n;++i)if(s[i]!=neutral)loc.push_back(i);\n    auto q=int(loc.size());if(!q)return\
    \ n?std::uint64_t(n-1):0;\n    auto tri=[](std::int64_t t)->std::int64_t{return\
    \ t<0?0:(t+1)*(t+2)/2;};\n    std::uint64_t ans=0;int left=loc.front(),right=n-1-loc.back();\n\
    \    for(int k=1;k<=q;++k)if(q%k==0){\n        auto a=loc.front(),len=loc[k-1]-a+1;auto\
    \ core=s.substr(a,len);bool ok=true;int gap=left+right;\n        for(int off=k;off<q;off+=k){int\
    \ x=loc[off];if(loc[off+k-1]-x+1!=len||s.substr(x,len)!=core){ok=false;break;}\n\
    \            gap=std::min(gap,x-loc[off-1]-1);\n        }\n        if(ok){std::int64_t\
    \ g=gap;ans+=std::uint64_t(tri(g)-tri(g-left-1)-tri(g-right-1)+tri(g-left-right-2));}\n\
    \    }\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/ConstrainedAnagramsAndWordFactorQueries.hpp
  requiredBy:
  - tests/sequence_text2_40.cpp
  - tests/sequence_text2_40_samples.cpp
  timestamp: '2026-12-27 18:13:23+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/ConstrainedAnagramsAndWordFactorQueries.hpp
layout: document
title: "\u5236\u7D04\u4ED8\u304D\u30A2\u30CA\u30B0\u30E9\u30E0\u30FB\u6587\u5B57\u533A\
  \u9593\u3068\u53CD\u5FA9\u306E\u7167\u4F1A"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-anagram-equal-at-prime-multiple-slots"></a>

## 各素数の倍数位置を同字にする並べ替えを求める

語の文字を全て一度ずつ使う。各素数pについて、1始まりのpの倍数位置がいずれも同じ文字になる並べ方を一つ求める。

- **API:** `anagram_equal_on_prime_multiples(s)`。任意のバイト語。同じ文字数のまま並べ替える。
- **根拠:** Nの半分以下の素数pは共通の倍数2pで2と結ばれ、全ての合成数もその最小素因数を介して結ばれる。他は自由位置。この一成分を埋められる文字があれば十分。
- **計算量:** $O(N\log\log N)$ 時間、$O(N)$ 空間。

<a id="text-least-anagram-avoiding-an-abc-order-as-subsequence"></a>

## 指定順の3文字を部分列に持たない辞書順最小アナグラムを求める

英小文字の語とabcのある順列Tに対して、Tを部分列として含まない並べ替えのうち辞書順最小の語を求める。

- **API:** `least_lowercase_anagram_avoiding_abc_permutation(s,pattern)`。Tはa,b,cを各一度含む。
- **根拠:** 通常は整列語がそのまま最小。例外はTがabcで3文字とも存在する場合。最小化にはaを全て先頭に置くのが最善で、その後はどのbよりも前に全てのcが必要。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-sort-factors-and-delete-to-target-word"></a>

## 区間の昇順整列と削除で目標語に一致するか判定する

元の語で任意区間の昇順整列と任意1字削除を何度でも行える。目標語との一致可否を求める。

- **API:** `can_sort_factors_and_erase_to_word(s,t)`。ともに英小文字。
- **根拠:** 区間整列は隣接逆転解消の列と同値。次に必要なcの最左の出現は、それより前の大きい文字は越せるが小さい文字は越せない。これら小さい文字を捨て、cを確定する。遅いcを選んでも捨てる文字を減らせない。
- **計算量:** $O(N+26M)$ 時間、$O(N)$ 空間（Mは目標長）。

<a id="text-choose-ranged-digits-absent-as-subsequence"></a>

## 桁ごとの候補範囲から本文に部分列として出ない語を求める

各位置の下限・上限の間の数字を一つずつ選ぶ。できた語が本文の部分列ではないものを一つ求める。

- **API:** `absent_subsequence_with_digit_ranges(s,lo,hi)`。10進数字。範囲は閉区間で、上下限は等長。
- **根拠:** 選んだ語の最左埋め込み終点が最も遅くなるように次の数字を選ぶ。開始位置が遅いほど後続候補は減るため、この一状態が他の候補を支配する。出現がなければ残りは各下限でよい。
- **計算量:** $O(N+10M)$ 時間、$O(N+M)$ 空間。

<a id="text-transfer-two-stack-tops-to-break-equal-neighbors"></a>

## 二つの塔の頂上を移して同色隣接をなくす最少手数を求める

二列それぞれで末尾を頂上とする。一方の末尾をもう一方へ移す操作で、両列が各々同字隣接を持たなくなる最少手数を求める。

- **API:** `nearest_alternating_tower_split(a,b)`。空の塔も許す。色数は任意。
- **根拠:** 左塔と逆順の右塔を連結した語は不変で、一手は切れ目の移動に等しい。等しい隣接対は全て切れ目で分ける必要があるため、0個なら現状のまま、1個なら位置が確定、2個以上なら不可能。
- **計算量:** $O(N+M)$ 時間・空間。

<a id="text-mark-one-of-two-mirrored-slots-lexicographically"></a>

## 鏡像の二位置から毎回一方を塗り辞書順最小にする

Bで埋めたM文字の列と位置列を与える。指定位置か左右対称位置をAで上書きする操作を全て実行し、最小の語を求める。

- **API:** `lexicographically_mark_mirror_pairs(width,marks)`。位置は0始まり。既にAの位置へも書ける。
- **根拠:** 各鏡像対を触る操作は他の対に影響しない。一回以上なら小さい添字から塗り、二回以上なら両方塗るのが常に辞書順で最善。
- **計算量:** $O(M+N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-maximize-word-count-on-arithmetic-index-progressions"></a>

## 等差数列の添字で現れる最頻語の出現数を求める

英小文字列の等差数列の添字を正の公差で読み出す。全ての非空語の中で添字集合としての出現数が最大のものを一つ求める。

- **API:** `most_frequent_arithmetic_step_word(s)`。長さはINT_MAX未満。空入力は0と空語。
- **根拠:** 3字以上の等差出現は最初の2添字から公差が決まり、同じ語の異なる出現は異なる先頭2添字を持つ。従って1字・2字だけで最大を達成できる。左から直前までの各字数を使い全ての二字対を数える。
- **計算量:** $O(26N+26^2)$ 時間、$O(26^2)$ 空間。

<a id="text-detect-gapped-reembedding-of-queried-factor"></a>

## 区間の語を隙間のある部分列として取り直せるか判定する

本文の文字更新と半開区間照会を与える。その区間の語を、選んだ隣接添字の間に少なくとも一つ隙間のある部分列として同じ本文から取り直せるか求める。

- **API:** `GappedFactorEmbeddingIndex(s); set(i,c); move_endpoint(l,r)`。長さが2未満の区間は不可。任意のバイト語。
- **根拠:** 隙間があれば選択範囲の幅は区間長より大きいので、始点が元の左より左か終点が元の右端より右。逆に同字の該当端点だけを移せば実現できる。文字別の位置集合の両端を保存する。
- **計算量:** 構築 $O(N\log N)$、更新 $O(\log N)$、照会 $O(1)$、空間 $O(N)$。

<a id="text-split-into-cv-or-cvc-syllables"></a>

## 子音母音または子音母音子音の音節へ一意に分ける

互いに素な母音・子音のバイト集合と語を与える。全体をCVまたはCVC音節に切る唯一の分割を求める。

- **API:** `split_cv_cvc_syllables(s,vowels,consonants)`。既定の母音ae、子音bcd。集合外の入力字があれば不可能。
- **根拠:** 末尾が母音なら最後はCV、子音ならCVCに限られる。固定した最後の音節を検証して外すことを繰り返すので、得られる分割が一意。
- **計算量:** $O(N)$ 時間、出力に $O(N)$ 空間。

<a id="text-count-core-words-tiling-with-one-neutral-letter"></a>

## 一種類の語片と中立文字だけで全体を覆える語片の種類数を求める

本文と中立文字を与える。同じ非空語片Tを一回以上使い、残りを中立文字一文字ずつにして全文を分割できるTを数える。Tが中立文字一文字そのものの場合は除く。

- **API:** `count_repeatable_word_with_neutral_fill(s,neutral)`。長さはINT_MAX未満。空語は0。
- **根拠:** 非中立字Q個のうち語片の持つ個数kはQの約数。各k字組の先頭から末尾が全て一致するか調べる。残る候補は語片の左右に付ける中立字数で、外側の余白上限と全ての組間の最小隙間が和の上限を与える。この格子点数を三角数の包除で得る。中立字だけの場合は長さ2以上が全て。
- **計算量:** $O(N\tau(Q))$ 時間、$O(Q)$ 空間（$Q>0$、$\tau$ は約数個数）。$Q=0$ は $O(N)$ 時間。

## 使用例

~~~cpp
#include "daily/string/ConstrainedAnagramsAndWordFactorQueries.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(can_sort_factors_and_erase_to_word("cba","ac"));
    assert(nearest_alternating_tower_split("BRBB","RBR")->moves==1);
    GappedFactorEmbeddingIndex idx("aab");
    assert(idx.move_endpoint(1,3)->second==0);
    assert(count_repeatable_word_with_neutral_fill("aaaa")==3);
}
~~~
