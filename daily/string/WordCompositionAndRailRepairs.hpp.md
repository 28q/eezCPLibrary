---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_31.cpp
    title: tests/sequence_text2_31.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_31_samples.cpp
    title: tests/sequence_text2_31_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/WordCompositionAndRailRepairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordCompositionAndRailRepairs.hpp
  bundledCode: "#line 2 \"daily/string/WordCompositionAndRailRepairs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WordCompositionAndRailRepairs.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <optional>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\nnamespace eez::daily {\nstruct UniformRunGuarantee\
    \ {std::size_t width;std::string word;};\ninline UniformRunGuarantee maximize_smallest_monochromatic_letter_run(std::string\
    \ s,int k){\n    if(k<1||k>18)throw std::invalid_argument(\"1..18 letters\");\n\
    \    for(char c:s)if(c!='?'&&(c<'a'||c>='a'+k))throw std::invalid_argument(\"\
    invalid alphabet\");\n    auto n=s.size();unsigned states=1u<<k;\n    auto trial=[&](std::size_t\
    \ width,bool write){std::vector<std::vector<std::size_t>> end(k,std::vector<std::size_t>(n+1,n+1));\n\
    \        for(int c=0;c<k;++c){std::size_t run=0;for(auto i=n;i-- >0;){run=s[i]=='?'||s[i]==char('a'+c)?run+1:0;end[c][i]=run>=width?i+width:end[c][i+1];}}\n\
    \        std::vector<std::size_t> dp(states,n+1);std::vector<int> last(states,-1);dp[0]=0;\n\
    \        for(unsigned mask=0;mask<states;++mask)if(dp[mask]<=n)for(int c=0;c<k;++c)if(!(mask&(1u<<c))){auto\
    \ t=mask|(1u<<c);auto r=end[c][dp[mask]];if(r<dp[t]){dp[t]=r;last[t]=c;}}\n  \
    \      if(dp.back()>n)return false;\n        if(write){for(unsigned m=states-1;m;){auto\
    \ c=last[m];for(std::size_t i=dp[m]-width;i<dp[m];++i)s[i]=char('a'+c);m^=1u<<c;}}return\
    \ true;};\n    std::size_t lo=0,hi=n/k+1;while(hi-lo>1){auto m=lo+(hi-lo)/2;if(trial(m,false))lo=m;else\
    \ hi=m;}\n    if(lo)trial(lo,true);\n    std::replace(s.begin(),s.end(),'?','a');return\
    \ {lo,s};\n}\ninline std::optional<std::string> equal_rows_by_prefix_suffix_exchange(std::string_view\
    \ a,std::string_view b){\n    if(a.size()!=b.size())return {};\n    std::array<std::array<std::size_t,26>,26>\
    \ h{};for(std::size_t i=0;i<a.size();++i){char x=a[i],y=b[b.size()-1-i];\n   \
    \     if(x<'a'||x>'z'||y<'a'||y>'z')throw std::invalid_argument(\"lowercase\"\
    );\n        if(x>y)std::swap(x,y);\n        ++h[x-'a'][y-'a'];}\n    std::string\
    \ result(a.size(),' ');std::size_t pos=0;bool center=false;\n    for(int x=0;x<26;++x)for(int\
    \ y=x;y<26;++y){auto freq=h[x][y];if(freq%2){if(x!=y||center)return {};center=true;result[a.size()/2]=char('a'+x);}\n\
    \        for(std::size_t j=0;j<freq/2;++j){result[pos]=char('a'+x);result[a.size()-1-pos]=char('a'+y);++pos;}}\n\
    \    return result;\n}\ninline std::optional<std::size_t> order_of_unit_arrow_type(std::string_view\
    \ s){\n    struct Frame{std::size_t left=0,term=0;bool atom=false;};std::vector<Frame>\
    \ frames(1);\n    for(std::size_t i=0;i<s.size();){auto& f=frames.back();if(s[i]=='('&&!f.atom){++i;if(i<s.size()&&s[i]==')'){++i;f.term=0;f.atom=true;}else\
    \ frames.emplace_back();}\n        else if(s[i]==')'&&f.atom&&frames.size()>1){auto\
    \ v=std::max(f.term,f.left);frames.pop_back();frames.back().term=v;frames.back().atom=true;++i;}\n\
    \        else if(s[i]=='-'&&i+1<s.size()&&s[i+1]=='>'&&f.atom){f.left=std::max(f.left,f.term+1);f.atom=false;i+=2;}else\
    \ return {};}\n    if(frames.size()!=1||!frames[0].atom)return {};\n    return\
    \ std::max(frames[0].left,frames[0].term);\n}\ninline std::optional<std::array<std::size_t,25>>\
    \ adjacent_reordering_with_equal_batch_promotions(std::string_view s,std::string_view\
    \ t,std::size_t k){\n    if(!k)throw std::invalid_argument(\"positive batch\"\
    );\n    if(s.size()!=t.size())return {};\n    std::array<std::size_t,26>a{},b{};for(char\
    \ c:s){if(c<'a'||c>'z')throw std::invalid_argument(\"lowercase\");++a[c-'a'];}\n\
    \    for(char c:t){if(c<'a'||c>'z')throw std::invalid_argument(\"lowercase\");++b[c-'a'];}\n\
    \    std::array<std::size_t,25> plan{};for(int j=0;j<25;++j){if(a[j]<b[j]||(a[j]-b[j])%k)return\
    \ {};auto pass=a[j]-b[j];plan[j]=pass/k;a[j+1]+=pass;}\n    return a[25]==b[25]?std::optional{plan}:std::nullopt;\n\
    }\nstruct WordDequeBuild{std::string word;std::vector<bool> prepend;};\ninline\
    \ WordDequeBuild least_word_by_ordered_whole_piece_end_inserts(const std::vector<std::string>&\
    \ pieces){\n    WordDequeBuild a;for(auto& w:pieces){auto f=w+a.word,b=a.word+w;bool\
    \ use=f<b;a.prepend.push_back(use);a.word=use?std::move(f):std::move(b);}return\
    \ a;\n}\ninline std::optional<std::pair<std::size_t,std::string>> force_equal_nearest_marker_distances(std::string\
    \ s,char mark='s',char other='u'){\n    if(mark==other)throw std::invalid_argument(\"\
    two distinct symbols\");\n    for(char c:s)if(c!=mark&&c!=other)throw std::invalid_argument(\"\
    outside alphabet\");\n    if(s.size()<2)return {};\n    std::size_t mutations=0;auto\
    \ make=[&](std::size_t i){if(s[i]!=mark){++mutations;s[i]=mark;}};make(0);make(s.size()-1);\n\
    \    for(std::size_t i=1;i<s.size();++i)if(s[i-1]==other&&s[i]==other)make(i);\n\
    \    return std::pair{mutations,s};\n}\ninline std::optional<std::string> letter_template_accepting_two_rejecting_third(std::string_view\
    \ a,std::string_view b,std::string_view c){\n    if(a.size()!=b.size()||a.size()!=c.size())return\
    \ {};\n    for(auto s:{a,b,c})if(s.find_first_not_of(\"abcdefghijklmnopqrstuvwxyz\"\
    )!=s.npos)throw std::invalid_argument(\"lowercase\");\n    std::string w;bool\
    \ denied=false;for(std::size_t i=0;i<a.size();++i){if(c[i]!=a[i]&&c[i]!=b[i]){w+=char(c[i]-'a'+'A');denied=true;}\n\
    \        else if(a[i]==b[i])w+=a[i];else{char z='a';while(z==a[i]||z==b[i])++z;w+=char(z-'a'+'A');}}\n\
    \    return denied?std::optional{w}:std::nullopt;\n}\nstruct UniformLiteralExpansionCount{bool\
    \ infinite;std::size_t power_of_two;};\ninline UniformLiteralExpansionCount count_a_replacements_from_uniform_source(std::size_t\
    \ source_length,std::string_view replacement){\n    if(replacement.empty())throw\
    \ std::invalid_argument(\"nonempty replacement\");\n    if(!source_length||replacement==\"\
    a\")return {false,0};\n    return replacement.find('a')==replacement.npos?UniformLiteralExpansionCount{false,source_length}:UniformLiteralExpansionCount{true,0};\n\
    }\ninline std::vector<std::string> fewest_equal_length_palindromes_from_character_bag(std::string_view\
    \ s){\n    if(s.empty())return {};\n    std::array<std::size_t,256> counts{};for(unsigned\
    \ char c:s)++counts[c];std::size_t odd=0;for(auto n:counts)odd+=n%2;\n    std::size_t\
    \ pieces=1;for(;pieces<s.size();++pieces)if(s.size()%pieces==0&&((s.size()/pieces)%2?odd<=pieces:!odd))break;\n\
    \    auto len=s.size()/pieces;std::vector<std::string> p(pieces,std::string(len,'\
    \ '));\n    if(len%2){std::size_t j=0;for(std::size_t c=0;c<256;++c)if(counts[c]%2){p[j++][len/2]=static_cast<char>(c);--counts[c];}\n\
    \        for(std::size_t c=0;c<256&&j<pieces;++c)while(j<pieces&&counts[c]>=2){p[j++][len/2]=static_cast<char>(c);p[j++][len/2]=static_cast<char>(c);counts[c]-=2;}}\n\
    \    std::size_t c=0;for(auto& w:p)for(std::size_t i=0;i<len/2;++i){while(!counts[c])++c;w[i]=w[len-i-1]=static_cast<char>(c);counts[c]-=2;}return\
    \ p;\n}\nstruct EqualBinarySubsequencesPlan{std::vector<std::size_t> rotate_right,first,second;};\n\
    inline std::optional<EqualBinarySubsequencesPlan> rotate_one_subsequence_to_create_binary_twins(std::string_view\
    \ s){\n    if(s.find_first_not_of(\"01\")!=s.npos)throw std::invalid_argument(\"\
    binary\");\n    if(s.size()%2||std::count(s.begin(),s.end(),'1')%2)return {};\n\
    \    EqualBinarySubsequencesPlan p;char take='0';for(std::size_t i=0;i<s.size();i+=2){p.first.push_back(i);p.second.push_back(i+1);if(s[i]!=s[i+1]){p.rotate_right.push_back(s[i]==take?i:i+1);take=take=='0'?'1':'0';}}\n\
    \    return p;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordCompositionAndRailRepairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WordCompositionAndRailRepairs.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <optional>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\nnamespace eez::daily {\nstruct UniformRunGuarantee\
    \ {std::size_t width;std::string word;};\ninline UniformRunGuarantee maximize_smallest_monochromatic_letter_run(std::string\
    \ s,int k){\n    if(k<1||k>18)throw std::invalid_argument(\"1..18 letters\");\n\
    \    for(char c:s)if(c!='?'&&(c<'a'||c>='a'+k))throw std::invalid_argument(\"\
    invalid alphabet\");\n    auto n=s.size();unsigned states=1u<<k;\n    auto trial=[&](std::size_t\
    \ width,bool write){std::vector<std::vector<std::size_t>> end(k,std::vector<std::size_t>(n+1,n+1));\n\
    \        for(int c=0;c<k;++c){std::size_t run=0;for(auto i=n;i-- >0;){run=s[i]=='?'||s[i]==char('a'+c)?run+1:0;end[c][i]=run>=width?i+width:end[c][i+1];}}\n\
    \        std::vector<std::size_t> dp(states,n+1);std::vector<int> last(states,-1);dp[0]=0;\n\
    \        for(unsigned mask=0;mask<states;++mask)if(dp[mask]<=n)for(int c=0;c<k;++c)if(!(mask&(1u<<c))){auto\
    \ t=mask|(1u<<c);auto r=end[c][dp[mask]];if(r<dp[t]){dp[t]=r;last[t]=c;}}\n  \
    \      if(dp.back()>n)return false;\n        if(write){for(unsigned m=states-1;m;){auto\
    \ c=last[m];for(std::size_t i=dp[m]-width;i<dp[m];++i)s[i]=char('a'+c);m^=1u<<c;}}return\
    \ true;};\n    std::size_t lo=0,hi=n/k+1;while(hi-lo>1){auto m=lo+(hi-lo)/2;if(trial(m,false))lo=m;else\
    \ hi=m;}\n    if(lo)trial(lo,true);\n    std::replace(s.begin(),s.end(),'?','a');return\
    \ {lo,s};\n}\ninline std::optional<std::string> equal_rows_by_prefix_suffix_exchange(std::string_view\
    \ a,std::string_view b){\n    if(a.size()!=b.size())return {};\n    std::array<std::array<std::size_t,26>,26>\
    \ h{};for(std::size_t i=0;i<a.size();++i){char x=a[i],y=b[b.size()-1-i];\n   \
    \     if(x<'a'||x>'z'||y<'a'||y>'z')throw std::invalid_argument(\"lowercase\"\
    );\n        if(x>y)std::swap(x,y);\n        ++h[x-'a'][y-'a'];}\n    std::string\
    \ result(a.size(),' ');std::size_t pos=0;bool center=false;\n    for(int x=0;x<26;++x)for(int\
    \ y=x;y<26;++y){auto freq=h[x][y];if(freq%2){if(x!=y||center)return {};center=true;result[a.size()/2]=char('a'+x);}\n\
    \        for(std::size_t j=0;j<freq/2;++j){result[pos]=char('a'+x);result[a.size()-1-pos]=char('a'+y);++pos;}}\n\
    \    return result;\n}\ninline std::optional<std::size_t> order_of_unit_arrow_type(std::string_view\
    \ s){\n    struct Frame{std::size_t left=0,term=0;bool atom=false;};std::vector<Frame>\
    \ frames(1);\n    for(std::size_t i=0;i<s.size();){auto& f=frames.back();if(s[i]=='('&&!f.atom){++i;if(i<s.size()&&s[i]==')'){++i;f.term=0;f.atom=true;}else\
    \ frames.emplace_back();}\n        else if(s[i]==')'&&f.atom&&frames.size()>1){auto\
    \ v=std::max(f.term,f.left);frames.pop_back();frames.back().term=v;frames.back().atom=true;++i;}\n\
    \        else if(s[i]=='-'&&i+1<s.size()&&s[i+1]=='>'&&f.atom){f.left=std::max(f.left,f.term+1);f.atom=false;i+=2;}else\
    \ return {};}\n    if(frames.size()!=1||!frames[0].atom)return {};\n    return\
    \ std::max(frames[0].left,frames[0].term);\n}\ninline std::optional<std::array<std::size_t,25>>\
    \ adjacent_reordering_with_equal_batch_promotions(std::string_view s,std::string_view\
    \ t,std::size_t k){\n    if(!k)throw std::invalid_argument(\"positive batch\"\
    );\n    if(s.size()!=t.size())return {};\n    std::array<std::size_t,26>a{},b{};for(char\
    \ c:s){if(c<'a'||c>'z')throw std::invalid_argument(\"lowercase\");++a[c-'a'];}\n\
    \    for(char c:t){if(c<'a'||c>'z')throw std::invalid_argument(\"lowercase\");++b[c-'a'];}\n\
    \    std::array<std::size_t,25> plan{};for(int j=0;j<25;++j){if(a[j]<b[j]||(a[j]-b[j])%k)return\
    \ {};auto pass=a[j]-b[j];plan[j]=pass/k;a[j+1]+=pass;}\n    return a[25]==b[25]?std::optional{plan}:std::nullopt;\n\
    }\nstruct WordDequeBuild{std::string word;std::vector<bool> prepend;};\ninline\
    \ WordDequeBuild least_word_by_ordered_whole_piece_end_inserts(const std::vector<std::string>&\
    \ pieces){\n    WordDequeBuild a;for(auto& w:pieces){auto f=w+a.word,b=a.word+w;bool\
    \ use=f<b;a.prepend.push_back(use);a.word=use?std::move(f):std::move(b);}return\
    \ a;\n}\ninline std::optional<std::pair<std::size_t,std::string>> force_equal_nearest_marker_distances(std::string\
    \ s,char mark='s',char other='u'){\n    if(mark==other)throw std::invalid_argument(\"\
    two distinct symbols\");\n    for(char c:s)if(c!=mark&&c!=other)throw std::invalid_argument(\"\
    outside alphabet\");\n    if(s.size()<2)return {};\n    std::size_t mutations=0;auto\
    \ make=[&](std::size_t i){if(s[i]!=mark){++mutations;s[i]=mark;}};make(0);make(s.size()-1);\n\
    \    for(std::size_t i=1;i<s.size();++i)if(s[i-1]==other&&s[i]==other)make(i);\n\
    \    return std::pair{mutations,s};\n}\ninline std::optional<std::string> letter_template_accepting_two_rejecting_third(std::string_view\
    \ a,std::string_view b,std::string_view c){\n    if(a.size()!=b.size()||a.size()!=c.size())return\
    \ {};\n    for(auto s:{a,b,c})if(s.find_first_not_of(\"abcdefghijklmnopqrstuvwxyz\"\
    )!=s.npos)throw std::invalid_argument(\"lowercase\");\n    std::string w;bool\
    \ denied=false;for(std::size_t i=0;i<a.size();++i){if(c[i]!=a[i]&&c[i]!=b[i]){w+=char(c[i]-'a'+'A');denied=true;}\n\
    \        else if(a[i]==b[i])w+=a[i];else{char z='a';while(z==a[i]||z==b[i])++z;w+=char(z-'a'+'A');}}\n\
    \    return denied?std::optional{w}:std::nullopt;\n}\nstruct UniformLiteralExpansionCount{bool\
    \ infinite;std::size_t power_of_two;};\ninline UniformLiteralExpansionCount count_a_replacements_from_uniform_source(std::size_t\
    \ source_length,std::string_view replacement){\n    if(replacement.empty())throw\
    \ std::invalid_argument(\"nonempty replacement\");\n    if(!source_length||replacement==\"\
    a\")return {false,0};\n    return replacement.find('a')==replacement.npos?UniformLiteralExpansionCount{false,source_length}:UniformLiteralExpansionCount{true,0};\n\
    }\ninline std::vector<std::string> fewest_equal_length_palindromes_from_character_bag(std::string_view\
    \ s){\n    if(s.empty())return {};\n    std::array<std::size_t,256> counts{};for(unsigned\
    \ char c:s)++counts[c];std::size_t odd=0;for(auto n:counts)odd+=n%2;\n    std::size_t\
    \ pieces=1;for(;pieces<s.size();++pieces)if(s.size()%pieces==0&&((s.size()/pieces)%2?odd<=pieces:!odd))break;\n\
    \    auto len=s.size()/pieces;std::vector<std::string> p(pieces,std::string(len,'\
    \ '));\n    if(len%2){std::size_t j=0;for(std::size_t c=0;c<256;++c)if(counts[c]%2){p[j++][len/2]=static_cast<char>(c);--counts[c];}\n\
    \        for(std::size_t c=0;c<256&&j<pieces;++c)while(j<pieces&&counts[c]>=2){p[j++][len/2]=static_cast<char>(c);p[j++][len/2]=static_cast<char>(c);counts[c]-=2;}}\n\
    \    std::size_t c=0;for(auto& w:p)for(std::size_t i=0;i<len/2;++i){while(!counts[c])++c;w[i]=w[len-i-1]=static_cast<char>(c);counts[c]-=2;}return\
    \ p;\n}\nstruct EqualBinarySubsequencesPlan{std::vector<std::size_t> rotate_right,first,second;};\n\
    inline std::optional<EqualBinarySubsequencesPlan> rotate_one_subsequence_to_create_binary_twins(std::string_view\
    \ s){\n    if(s.find_first_not_of(\"01\")!=s.npos)throw std::invalid_argument(\"\
    binary\");\n    if(s.size()%2||std::count(s.begin(),s.end(),'1')%2)return {};\n\
    \    EqualBinarySubsequencesPlan p;char take='0';for(std::size_t i=0;i<s.size();i+=2){p.first.push_back(i);p.second.push_back(i+1);if(s[i]!=s[i+1]){p.rotate_right.push_back(s[i]==take?i:i+1);take=take=='0'?'1':'0';}}\n\
    \    return p;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/WordCompositionAndRailRepairs.hpp
  requiredBy:
  - tests/sequence_text2_31.cpp
  - tests/sequence_text2_31_samples.cpp
  timestamp: '2026-12-27 17:58:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/WordCompositionAndRailRepairs.hpp
layout: document
title: "\u6587\u5B57\u5217\u306E\u9023\u7D50\u30FB\u4E8C\u5217\u4EA4\u63DB\u30FB\u540C\
  \u5B57\u9023\u7D9A\u9577\u306E\u6700\u5927\u5316"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-maximize-minimum-letter-run-in-wildcard-word"></a>

## 各文字の最長連続長の最小値を最大化するワイルドカード補完

K 種類の文字とワイルドカード ? からなる列が与えられる。各 ? に一文字を割り当て、各文字の最長同字連続区間長の最小値を最大化する。

- **API:** `maximize_smallest_monochromatic_letter_run(s,k)`。aから始まる $1\le K\le18$ 種。現れない字の最長ランは0。
- **根拠:** 幅を固定すると各字1本ずつの互いに素な適合区間を取れることが必要十分。使用済みの字集合ごとに最小の終了位置を持ち、次の字の最早適合区間を割り当てる。幅について単調なので二分探索し、最後に親から配置を戻す。
- **計算量:** $O((KN+K2^K)\log(N+2))$ 時間、$O(KN+2^K)$ 空間。

<a id="text-equal-rows-through-prefix-suffix-swaps"></a>

## 先頭列の接頭辞と次列の接尾辞を同長交換して二列を一致させる

等長の英小文字列 $A,B$ で、$A$ の先頭と $B$ の末尾を同じ長さだけ交換できる。到達可能な共通語を一つ求める。

- **API:** `equal_rows_by_prefix_suffix_exchange(a,b)`。各切片内部の順序は交換で保たれる。
- **根拠:** 各 $i$ を $(A_i,B_{N-1-i})$ の向き付き対とみると操作は対列の接頭辞を逆順にし、各対を反転する。これは任意の並べ替え・向き選択が可能（末尾へ置く対を先頭へ運び、長さ1で向きを調整して所定位置へ反転）。共通語には鏡位置の対が逆向きに揃い、奇数個の型は中心の同字対だけであることが必要十分。
- **計算量:** $O(N+26^2)$ 時間、出力以外 $O(26^2)$ 空間。

<a id="text-compute-right-associative-unit-arrow-order"></a>

## 単位型と右結合の関数型から型の階数を求める

単位型 ()、括弧、矢印 -> から成る記法に対し、単位型の階数を0、関数型を $\max(\mathrm{ord}(A)+1,\mathrm{ord}(B))$ とした階数を求める。

- **API:** `order_of_unit_arrow_type(s)`。空白を含まない固定文法。任意の式評価・型推論はしない。
- **根拠:** 同じ括弧深さの矢印列では、最後の項以外の階数だけ1増やした値と最後の項の最大が答え。括弧でフレームを積み、閉じた値を外側の1項として受け取る。
- **計算量:** $O(N)$ 時間、括弧深さに比例する空間。

<a id="text-adjacent-reorder-equal-letter-batch-promotions"></a>

## 隣接交換と長さ K の同字区間の一段増加による列変換

英小文字列2本と幅 $k$ に対し、任意の隣接交換と同字が並ぶ幅 $k$ 区間の1段昇格で、一方を他方へ変えられるかを求める。

- **API:** `adjacent_reordering_with_equal_batch_promotions(s,t,k)`。$k>0$、zは昇格できない。返す数には交換手数を含まない。
- **根拠:** 交換が自由なので位置は頻度調整後に合わせられる。aから順に目標個数を確保し、余りが非負かつ $k$ の倍数ならその全てを次字へ渡す必要があり、同字を連続させれば実行できる。
- **計算量:** $O(N+26)$ 時間、$O(26)$ 空間。

<a id="text-least-deque-word-by-fixed-order-block-insertion"></a>

## 順番に来る単語を一つずつ両端のどちらかへ挿し最小語を作る

語片列に対し、入力順で各片全体を現在語の先頭または末尾に置いたときの辞書順最小の最終語を求める。

- **API:** `least_word_by_ordered_whole_piece_end_inserts(pieces)`。各片の文字順・処理順は固定。空片可。
- **根拠:** 同一段階の途中語は全て同長で、より小さい途中語へ同じ片を前または後に加えても大小は逆転しない。従って前段最小から2つの連結候補を比較するだけでよい。
- **計算量:** 各段階の総長を $L_i$ として $O(M+\sum_i L_i)$ 時間、最終長と片数に比例する空間。

<a id="text-force-equal-nearest-marker-distances"></a>

## 全ての空点を最寄りの二標識から等距離にする最少追加を求める

二種類の文字から成る列に対し、他方を標識へ置換できる。標識が2個以上あり、各非標識位置から最も近い2標識までの距離が等しくなる最少置換を求める。

- **API:** `force_equal_nearest_marker_distances(s,mark='s',other='u')`。2文字を区別。既存標識の撤去は不可。
- **根拠:** 両端には標識が必要。隣り合う標識の間の非標識は1個以下でなければ中点以外の点が生じる。この条件は十分でもあり、残せる非標識を元の各ランで1個おきに最大数残せばよい。
- **計算量:** $O(N)$ 時間、完成列以外 $O(1)$ 空間。

<a id="text-literal-template-separating-two-from-third"></a>

## 位置別文字制約で A,B に一致し C を除外するパターン構成

等長の英小文字列 $A,B,C$ に対し、各位置で1字の完全一致または特定字以外を指定するテンプレートを作り、前二語を受理し第三語だけを拒否する。

- **API:** `letter_template_accepting_two_rejecting_third(a,b,c)`。小文字はその字、大文字は対応する小文字以外を意味する。
- **根拠:** 第三語を拒否するには少なくとも1位置で第三語の字が前二語のどちらの字とも違う必要がある。その位置で第三語の字を否定し、その他の位置では両語を受理する指定を選べば十分。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-count-words-from-uniform-source-literal-a-replacements"></a>

## a→T の反復書換えで到達する相異なる文字列数・非有界判定

aを $N$ 個並べた語で、aの一つを同じ固定の非空語 $T$ に繰り返し置換できる。到達語が無限か、有限なら何通りかを求める。

- **API:** `count_a_replacements_from_uniform_source(n,replacement)`。有限時は $2^{\mathrm{power\\_of\\_two}}$ 通り。N文字の元語を実体化しない。
- **根拠:** 空の元語または置換がaなら不変。置換語にaがあり長さが2以上なら無限に長くなる。aがなければ元の各位置で残すか置換するかのみで、出力中のaと固定長の非a片から選択が一意に読み取れる。
- **計算量:** $O(|T|)$ 時間、$O(1)$ 空間。

<a id="text-fewest-equal-width-palindromes-by-bag-permutation"></a>

## 同じ長さの回文に分けられるよう全文字を並べ替え最少個数を求める

文字列の全ての文字を自由に並べ替え、同じ正の長さの回文だけに分割する。片数を最小にする分割を一つ求める。

- **API:** `fewest_equal_length_palindromes_from_character_bag(s)`。空列の答えは0片。文字はバイト単位。
- **根拠:** 片数は全長の約数。偶数幅には全字が偶数個必要。奇数幅なら奇数個の字種をまず中心に置き、余る中心を同じ字の対を崩して埋めればよいので奇数頻度の字種数が片数以下で十分。残りの全対は各片の左右へ分配できる。
- **計算量:** $O(N+256)$ 時間、$O(N+256)$ 空間。

<a id="text-rotate-one-subsequence-to-form-identical-binary-twins"></a>

## 一部分列の巡回シフトによる同一二部分列への分割

二進列で増加順に選んだ位置の値だけを右へ1循環させる。その後、全位置を読み取る語が同じになる2本の部分列へ分割する手順を求める。

- **API:** `rotate_one_subsequence_to_create_binary_twins(s)`。空の回転位置列を許す。分割後に順序は変えない。
- **根拠:** 0と1の合計はそれぞれ偶数が必要。隣接2個ずつを組にすると不一致組は偶数個。これらで元の0・1を交互に1つずつ選び右循環すると全て選択ビットが逆になる。全組が一致するので、左右を別の部分列に渡せば十分。
- **計算量:** $O(N)$ 時間、$O(N)$ 出力空間。

## 使用例

~~~cpp
#include "daily/string/WordCompositionAndRailRepairs.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(maximize_smallest_monochromatic_letter_run("?????",2).width==2);
    assert(equal_rows_by_prefix_suffix_exchange("ab","ab"));
    assert(order_of_unit_arrow_type("(()->())->()")==2);
    assert(adjacent_reordering_with_equal_batch_promotions("abba","azza",2));
    assert(least_word_by_ordered_whole_piece_end_inserts({"a","ab","abc"}).word=="aababc");
    assert(force_equal_nearest_marker_distances("uuuu")->first==3);
    assert(letter_template_accepting_two_rejecting_third("a","b","c")=="C");
    assert(count_a_replacements_from_uniform_source(3,"ab").infinite);
    assert(fewest_equal_length_palindromes_from_character_bag("aabaac").size()==2);
    assert(rotate_one_subsequence_to_create_binary_twins("1010"));
}
~~~
