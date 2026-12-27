---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_42.cpp
    title: tests/sequence_text2_42.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_42_samples.cpp
    title: tests/sequence_text2_42_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/WordQuotaRepairsAndBlockStatistics.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordQuotaRepairsAndBlockStatistics.hpp
  bundledCode: "#line 2 \"daily/string/WordQuotaRepairsAndBlockStatistics.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WordQuotaRepairsAndBlockStatistics.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <charconv>\n#include <cstdint>\n\
    #include <functional>\n#include <limits>\n#include <map>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\nnamespace eez::daily {\nnamespace quota_word_detail\
    \ {\nusing U=std::uint64_t;\ninline int size(std::string_view s){if(s.size()>=std::size_t(std::numeric_limits<int>::max()/2))throw\
    \ std::length_error(\"word too long\");return int(s.size());}\ninline bool upper(char\
    \ c){return c>='A'&&c<='Z';}\ninline bool lower(char c){return c>='a'&&c<='z';}\n\
    inline bool digit(char c){return c>='0'&&c<='9';}\n}\nstruct SingleSwapBalancedFactor\
    \ {int l,r;std::optional<std::pair<int,int>> exchange;};\ninline SingleSwapBalancedFactor\
    \ longest_balanced_factor_after_one_swap(std::string_view s){\n    int n=quota_word_detail::size(s),ones=0;std::vector<int>\
    \ d(n+1);for(int i=0;i<n;++i){if(s[i]!='0'&&s[i]!='1')throw std::invalid_argument(\"\
    not binary\");ones+=s[i]=='1';d[i+1]=d[i]+(s[i]=='1'?1:-1);}\n    int cap=2*std::min(n-ones,ones);std::vector<std::vector<int>>\
    \ at(2*n+1);std::vector<std::size_t> head(2*n+1);SingleSwapBalancedFactor best{0,0,{}};\n\
    \    for(int r=0;r<=n;++r){at[d[r]+n].push_back(r);if(r>cap)++head[d[r-cap-1]+n];\n\
    \        for(int delta:{0,2,-2}){auto v=std::int64_t(d[r])+n+delta;if(v<0||v>2*n||head[std::size_t(v)]==at[std::size_t(v)].size())continue;int\
    \ l=at[std::size_t(v)][head[std::size_t(v)]];if(r-l>best.r-best.l)best={l,r,{}};}\n\
    \    }\n    int bal=d[best.r]-d[best.l];if(bal){char x=bal>0?'1':'0';int in=-1,out=-1;for(int\
    \ i=0;i<n;++i){if(best.l<=i&&i<best.r){if(s[i]==x)in=i;}else if(s[i]!=x)out=i;}best.exchange=std::pair{in,out};}return\
    \ best;\n}\ninline std::uint64_t count_adjacent_factor_pairs_with_equal_diversities(std::string_view\
    \ s){\n    int n=quota_word_detail::size(s);if(n>1000000)throw std::length_error(\"\
    exact triplet count limit\");std::array<std::vector<int>,26> loc;std::array<std::size_t,26>\
    \ head{};std::array<int,26> last;last.fill(-1);\n    for(int i=0;i<n;++i){if(!quota_word_detail::lower(s[i]))throw\
    \ std::invalid_argument(\"expected lowercase\");loc[s[i]-'a'].push_back(i);}\n\
    \    std::uint64_t ans=0;for(int cut=1;cut<n;++cut){int c=s[cut-1]-'a';last[c]=cut-1;++head[c];auto\
    \ a=last;std::array<int,26> b;\n        for(int j=0;j<26;++j)b[j]=head[j]==loc[j].size()?n:loc[j][head[j]];\n\
    \        std::sort(a.begin(),a.end(),std::greater<>());std::sort(b.begin(),b.end());\n\
    \        for(int j=0;j<26&&a[j]>=0&&b[j]<n;++j)ans+=std::uint64_t(a[j]-(j+1==26?-1:a[j+1]))*((j+1==26?n:b[j+1])-b[j]);\n\
    \    }return ans;\n}\ninline std::uint64_t count_five_digit_palindrome_extractions(std::string_view\
    \ s){\n    constexpr std::uint64_t mod=1000000007;std::array<std::uint64_t,10>\
    \ l{},r{};std::array<std::array<std::uint64_t,10>,10>L{},R{};\n    for(char ch:s){if(!quota_word_detail::digit(ch))throw\
    \ std::invalid_argument(\"expected digits\");int c=ch-'0';for(int a=0;a<10;++a)R[a][c]=(R[a][c]+r[a])%mod;r[c]=(r[c]+1)%mod;}\n\
    \    std::uint64_t ans=0;for(char ch:s){int c=ch-'0';r[c]=(r[c]+mod-1)%mod;for(int\
    \ b=0;b<10;++b)R[c][b]=(R[c][b]+mod-r[b])%mod;\n        for(int a=0;a<10;++a)for(int\
    \ b=0;b<10;++b)ans=(ans+L[a][b]*R[b][a])%mod;\n        for(int a=0;a<10;++a)L[a][c]=(L[a][c]+l[a])%mod;\n\
    \        l[c]=(l[c]+1)%mod;\n    }return ans;\n}\ninline std::optional<std::pair<std::size_t,std::size_t>>\
    \ least_word_predecessor_interval(std::string_view s){\n    for(char c:s)if(!quota_word_detail::lower(c))throw\
    \ std::invalid_argument(\"expected lowercase\");\n    if(s.empty())return {};\n\
    \    auto l=s.find_first_not_of('a');if(l==s.npos)return std::pair{s.size()-1,s.size()};auto\
    \ r=s.find('a',l);return std::pair{l,r==s.npos?s.size():r};\n}\ntemplate<class\
    \ Emit>void enumerate_distinct_word_rims(std::span<const std::string> words,Emit\
    \ emit){\n    std::map<std::string,std::size_t> order;for(std::size_t i=0;i<words.size();++i){auto&\
    \ w=words[i];if(w.empty()||w.size()!=words.front().size()||!order.emplace(w,i).second)throw\
    \ std::invalid_argument(\"distinct equal-width words required\");}\n    using\
    \ Z=std::size_t;std::map<std::pair<char,char>,std::vector<Z>> both;std::map<char,std::vector<Z>>\
    \ starts;for(const auto& [w,i]:order){both[{w.front(),w.back()}].push_back(i);starts[w.front()].push_back(i);}\n\
    \    for(const auto& [w,t]:order)for(auto l:starts[w.front()])if(l!=t)for(auto\
    \ r:starts[w.back()])if(r!=t&&r!=l){\n        auto it=both.find({words[l].back(),words[r].back()});if(it==both.end())continue;for(auto\
    \ b:it->second)if(b!=t&&b!=l&&b!=r)emit(std::array<Z,4>{t,l,r,b});\n    }\n}\n\
    template<class Emit>void enumerate_cost_limited_nonadjacent_one_words(int n,int\
    \ cap,Emit emit){\n    if(n<0||n>64||cap<0)throw std::invalid_argument(\"invalid\
    \ length or cost\");\n    std::string w(n,'0');auto dfs=[&](auto&& self,int i,int\
    \ used)->void{if(i==n){emit(std::string_view(w));return;}\n        w[i]='0';self(self,i+1,used);if((!i||w[i-1]=='0')&&i<=cap-used){w[i]='1';self(self,i+1,used+i);w[i]='0';}\n\
    \    };dfs(dfs,0,0);\n}\ninline std::vector<std::pair<char,std::uint64_t>> greatest_word_from_adjacent_double_promotions(std::uint64_t\
    \ copies){\n    std::vector<std::pair<char,std::uint64_t>> out;for(int i=25;i>=0;--i){auto\
    \ block=std::uint64_t(1)<<i;auto count=copies/block;if(count)out.emplace_back(char('a'+i),count);copies%=block;}return\
    \ out;\n}\ninline std::map<std::string,std::uint64_t> count_symbols_in_grouped_formula(std::string_view\
    \ s){\n    using namespace quota_word_detail;if(s.empty())throw std::invalid_argument(\"\
    empty formula\");\n    struct Frame{U parent;bool child;};std::vector<Frame> stack;U\
    \ active=1;std::map<std::string,U> counts;std::size_t i=s.size();\n    while(i){auto\
    \ end=i;while(i&&digit(s[i-1]))--i;U factor=1;if(i<end){if(s[i]=='0'||std::from_chars(s.data()+i,s.data()+end,factor).ec!=std::errc{})throw\
    \ std::invalid_argument(\"invalid multiplier\");}\n        if(!i)throw std::invalid_argument(\"\
    missing symbol\");\n        if(s[i-1]=='('){if(i!=end||stack.empty()||!stack.back().child)throw\
    \ std::invalid_argument(\"invalid group\");active=stack.back().parent;stack.pop_back();if(!stack.empty())stack.back().child=true;--i;continue;}\n\
    \        if(active>std::numeric_limits<U>::max()/factor)throw std::overflow_error(\"\
    formula multiplier\");\n        U weight=active*factor;if(s[i-1]==')'){stack.push_back({active,false});active=weight;--i;continue;}auto\
    \ token_end=i;while(i&&lower(s[i-1]))--i;if(!i||!upper(s[i-1]))throw std::invalid_argument(\"\
    invalid symbol\");--i;\n        auto& v=counts[std::string(s.substr(i,token_end-i))];if(v>std::numeric_limits<U>::max()-weight)throw\
    \ std::overflow_error(\"symbol count\");v+=weight;if(!stack.empty())stack.back().child=true;\n\
    \    }\n    if(!stack.empty())throw std::invalid_argument(\"unclosed group\");\n\
    \    return counts;\n}\ninline std::uint64_t count_positive_decimals_using_digits_at_most(std::uint64_t\
    \ bound,std::string_view digits){\n    using U=std::uint64_t;std::array<bool,10>\
    \ allowed{};for(char c:digits){if(!quota_word_detail::digit(c))throw std::invalid_argument(\"\
    expected digits\");allowed[c-'0']=true;}\n    auto s=std::to_string(bound);U less=0,equal=0;\n\
    \    for(std::size_t i=0;i<s.size();++i){int cap=s[i]-'0';U a=0,b=0;for(int d=0;d<10;++d){if(allowed[d]){\n\
    \        a+=less;if(d<cap)a+=equal;else if(d==cap)b+=equal;\n        if(d==0)continue;\n\
    \        if(i||d<cap)++a;else if(d==cap)++b;\n    }}\n        less=a;equal=b;\n\
    \    }return less+equal;\n}\ninline int minimum_ascii_word_policy_edits(std::string_view\
    \ s){\n    int n=quota_word_detail::size(s);bool lo=false,up=false,dig=false;for(char\
    \ c:s){lo|=quota_word_detail::lower(c);up|=quota_word_detail::upper(c);dig|=quota_word_detail::digit(c);}int\
    \ missing=!lo+!up+!dig;\n    if(n<6)return std::max(6-n,missing);\n    int replace=0,zero=0,one=0;for(int\
    \ l=0;l<n;){int r=l+1;while(r<n&&s[r]==s[l])++r;int len=r-l;if(len>=3){replace+=len/3;zero+=len%3==0;one+=len%3==1;}l=r;}\n\
    \    auto del=std::max(0,n-20),left=del;int d=std::min(left,zero);left-=d;replace-=d;d=std::min(left/2,one);left-=2*d;replace-=d;replace=std::max(0,replace-left/3);return\
    \ del+std::max(missing,replace);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordQuotaRepairsAndBlockStatistics.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WordQuotaRepairsAndBlockStatistics.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <charconv>\n#include <cstdint>\n\
    #include <functional>\n#include <limits>\n#include <map>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\nnamespace eez::daily {\nnamespace quota_word_detail\
    \ {\nusing U=std::uint64_t;\ninline int size(std::string_view s){if(s.size()>=std::size_t(std::numeric_limits<int>::max()/2))throw\
    \ std::length_error(\"word too long\");return int(s.size());}\ninline bool upper(char\
    \ c){return c>='A'&&c<='Z';}\ninline bool lower(char c){return c>='a'&&c<='z';}\n\
    inline bool digit(char c){return c>='0'&&c<='9';}\n}\nstruct SingleSwapBalancedFactor\
    \ {int l,r;std::optional<std::pair<int,int>> exchange;};\ninline SingleSwapBalancedFactor\
    \ longest_balanced_factor_after_one_swap(std::string_view s){\n    int n=quota_word_detail::size(s),ones=0;std::vector<int>\
    \ d(n+1);for(int i=0;i<n;++i){if(s[i]!='0'&&s[i]!='1')throw std::invalid_argument(\"\
    not binary\");ones+=s[i]=='1';d[i+1]=d[i]+(s[i]=='1'?1:-1);}\n    int cap=2*std::min(n-ones,ones);std::vector<std::vector<int>>\
    \ at(2*n+1);std::vector<std::size_t> head(2*n+1);SingleSwapBalancedFactor best{0,0,{}};\n\
    \    for(int r=0;r<=n;++r){at[d[r]+n].push_back(r);if(r>cap)++head[d[r-cap-1]+n];\n\
    \        for(int delta:{0,2,-2}){auto v=std::int64_t(d[r])+n+delta;if(v<0||v>2*n||head[std::size_t(v)]==at[std::size_t(v)].size())continue;int\
    \ l=at[std::size_t(v)][head[std::size_t(v)]];if(r-l>best.r-best.l)best={l,r,{}};}\n\
    \    }\n    int bal=d[best.r]-d[best.l];if(bal){char x=bal>0?'1':'0';int in=-1,out=-1;for(int\
    \ i=0;i<n;++i){if(best.l<=i&&i<best.r){if(s[i]==x)in=i;}else if(s[i]!=x)out=i;}best.exchange=std::pair{in,out};}return\
    \ best;\n}\ninline std::uint64_t count_adjacent_factor_pairs_with_equal_diversities(std::string_view\
    \ s){\n    int n=quota_word_detail::size(s);if(n>1000000)throw std::length_error(\"\
    exact triplet count limit\");std::array<std::vector<int>,26> loc;std::array<std::size_t,26>\
    \ head{};std::array<int,26> last;last.fill(-1);\n    for(int i=0;i<n;++i){if(!quota_word_detail::lower(s[i]))throw\
    \ std::invalid_argument(\"expected lowercase\");loc[s[i]-'a'].push_back(i);}\n\
    \    std::uint64_t ans=0;for(int cut=1;cut<n;++cut){int c=s[cut-1]-'a';last[c]=cut-1;++head[c];auto\
    \ a=last;std::array<int,26> b;\n        for(int j=0;j<26;++j)b[j]=head[j]==loc[j].size()?n:loc[j][head[j]];\n\
    \        std::sort(a.begin(),a.end(),std::greater<>());std::sort(b.begin(),b.end());\n\
    \        for(int j=0;j<26&&a[j]>=0&&b[j]<n;++j)ans+=std::uint64_t(a[j]-(j+1==26?-1:a[j+1]))*((j+1==26?n:b[j+1])-b[j]);\n\
    \    }return ans;\n}\ninline std::uint64_t count_five_digit_palindrome_extractions(std::string_view\
    \ s){\n    constexpr std::uint64_t mod=1000000007;std::array<std::uint64_t,10>\
    \ l{},r{};std::array<std::array<std::uint64_t,10>,10>L{},R{};\n    for(char ch:s){if(!quota_word_detail::digit(ch))throw\
    \ std::invalid_argument(\"expected digits\");int c=ch-'0';for(int a=0;a<10;++a)R[a][c]=(R[a][c]+r[a])%mod;r[c]=(r[c]+1)%mod;}\n\
    \    std::uint64_t ans=0;for(char ch:s){int c=ch-'0';r[c]=(r[c]+mod-1)%mod;for(int\
    \ b=0;b<10;++b)R[c][b]=(R[c][b]+mod-r[b])%mod;\n        for(int a=0;a<10;++a)for(int\
    \ b=0;b<10;++b)ans=(ans+L[a][b]*R[b][a])%mod;\n        for(int a=0;a<10;++a)L[a][c]=(L[a][c]+l[a])%mod;\n\
    \        l[c]=(l[c]+1)%mod;\n    }return ans;\n}\ninline std::optional<std::pair<std::size_t,std::size_t>>\
    \ least_word_predecessor_interval(std::string_view s){\n    for(char c:s)if(!quota_word_detail::lower(c))throw\
    \ std::invalid_argument(\"expected lowercase\");\n    if(s.empty())return {};\n\
    \    auto l=s.find_first_not_of('a');if(l==s.npos)return std::pair{s.size()-1,s.size()};auto\
    \ r=s.find('a',l);return std::pair{l,r==s.npos?s.size():r};\n}\ntemplate<class\
    \ Emit>void enumerate_distinct_word_rims(std::span<const std::string> words,Emit\
    \ emit){\n    std::map<std::string,std::size_t> order;for(std::size_t i=0;i<words.size();++i){auto&\
    \ w=words[i];if(w.empty()||w.size()!=words.front().size()||!order.emplace(w,i).second)throw\
    \ std::invalid_argument(\"distinct equal-width words required\");}\n    using\
    \ Z=std::size_t;std::map<std::pair<char,char>,std::vector<Z>> both;std::map<char,std::vector<Z>>\
    \ starts;for(const auto& [w,i]:order){both[{w.front(),w.back()}].push_back(i);starts[w.front()].push_back(i);}\n\
    \    for(const auto& [w,t]:order)for(auto l:starts[w.front()])if(l!=t)for(auto\
    \ r:starts[w.back()])if(r!=t&&r!=l){\n        auto it=both.find({words[l].back(),words[r].back()});if(it==both.end())continue;for(auto\
    \ b:it->second)if(b!=t&&b!=l&&b!=r)emit(std::array<Z,4>{t,l,r,b});\n    }\n}\n\
    template<class Emit>void enumerate_cost_limited_nonadjacent_one_words(int n,int\
    \ cap,Emit emit){\n    if(n<0||n>64||cap<0)throw std::invalid_argument(\"invalid\
    \ length or cost\");\n    std::string w(n,'0');auto dfs=[&](auto&& self,int i,int\
    \ used)->void{if(i==n){emit(std::string_view(w));return;}\n        w[i]='0';self(self,i+1,used);if((!i||w[i-1]=='0')&&i<=cap-used){w[i]='1';self(self,i+1,used+i);w[i]='0';}\n\
    \    };dfs(dfs,0,0);\n}\ninline std::vector<std::pair<char,std::uint64_t>> greatest_word_from_adjacent_double_promotions(std::uint64_t\
    \ copies){\n    std::vector<std::pair<char,std::uint64_t>> out;for(int i=25;i>=0;--i){auto\
    \ block=std::uint64_t(1)<<i;auto count=copies/block;if(count)out.emplace_back(char('a'+i),count);copies%=block;}return\
    \ out;\n}\ninline std::map<std::string,std::uint64_t> count_symbols_in_grouped_formula(std::string_view\
    \ s){\n    using namespace quota_word_detail;if(s.empty())throw std::invalid_argument(\"\
    empty formula\");\n    struct Frame{U parent;bool child;};std::vector<Frame> stack;U\
    \ active=1;std::map<std::string,U> counts;std::size_t i=s.size();\n    while(i){auto\
    \ end=i;while(i&&digit(s[i-1]))--i;U factor=1;if(i<end){if(s[i]=='0'||std::from_chars(s.data()+i,s.data()+end,factor).ec!=std::errc{})throw\
    \ std::invalid_argument(\"invalid multiplier\");}\n        if(!i)throw std::invalid_argument(\"\
    missing symbol\");\n        if(s[i-1]=='('){if(i!=end||stack.empty()||!stack.back().child)throw\
    \ std::invalid_argument(\"invalid group\");active=stack.back().parent;stack.pop_back();if(!stack.empty())stack.back().child=true;--i;continue;}\n\
    \        if(active>std::numeric_limits<U>::max()/factor)throw std::overflow_error(\"\
    formula multiplier\");\n        U weight=active*factor;if(s[i-1]==')'){stack.push_back({active,false});active=weight;--i;continue;}auto\
    \ token_end=i;while(i&&lower(s[i-1]))--i;if(!i||!upper(s[i-1]))throw std::invalid_argument(\"\
    invalid symbol\");--i;\n        auto& v=counts[std::string(s.substr(i,token_end-i))];if(v>std::numeric_limits<U>::max()-weight)throw\
    \ std::overflow_error(\"symbol count\");v+=weight;if(!stack.empty())stack.back().child=true;\n\
    \    }\n    if(!stack.empty())throw std::invalid_argument(\"unclosed group\");\n\
    \    return counts;\n}\ninline std::uint64_t count_positive_decimals_using_digits_at_most(std::uint64_t\
    \ bound,std::string_view digits){\n    using U=std::uint64_t;std::array<bool,10>\
    \ allowed{};for(char c:digits){if(!quota_word_detail::digit(c))throw std::invalid_argument(\"\
    expected digits\");allowed[c-'0']=true;}\n    auto s=std::to_string(bound);U less=0,equal=0;\n\
    \    for(std::size_t i=0;i<s.size();++i){int cap=s[i]-'0';U a=0,b=0;for(int d=0;d<10;++d){if(allowed[d]){\n\
    \        a+=less;if(d<cap)a+=equal;else if(d==cap)b+=equal;\n        if(d==0)continue;\n\
    \        if(i||d<cap)++a;else if(d==cap)++b;\n    }}\n        less=a;equal=b;\n\
    \    }return less+equal;\n}\ninline int minimum_ascii_word_policy_edits(std::string_view\
    \ s){\n    int n=quota_word_detail::size(s);bool lo=false,up=false,dig=false;for(char\
    \ c:s){lo|=quota_word_detail::lower(c);up|=quota_word_detail::upper(c);dig|=quota_word_detail::digit(c);}int\
    \ missing=!lo+!up+!dig;\n    if(n<6)return std::max(6-n,missing);\n    int replace=0,zero=0,one=0;for(int\
    \ l=0;l<n;){int r=l+1;while(r<n&&s[r]==s[l])++r;int len=r-l;if(len>=3){replace+=len/3;zero+=len%3==0;one+=len%3==1;}l=r;}\n\
    \    auto del=std::max(0,n-20),left=del;int d=std::min(left,zero);left-=d;replace-=d;d=std::min(left/2,one);left-=2*d;replace-=d;replace=std::max(0,replace-left/3);return\
    \ del+std::max(missing,replace);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/WordQuotaRepairsAndBlockStatistics.hpp
  requiredBy:
  - tests/sequence_text2_42.cpp
  - tests/sequence_text2_42_samples.cpp
  timestamp: '2026-12-27 18:41:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/WordQuotaRepairsAndBlockStatistics.hpp
layout: document
title: "\u5358\u4EA4\u63DB\u306E\u533A\u9593\u30FB\u8A9E\u306E\u56DB\u8FBA\u3068\u6587\
  \u5B57\u898F\u7D04\u306E\u7DE8\u96C6"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-longest-balanced-binary-factor-after-a-global-swap"></a>

## 一度の任意交換後に0と1が同数となる最長区間を求める

二進列の任意二位置を高々一度交換できる。交換後に0と1が同数になる連続区間の最大長と交換位置を求める。

- **API:** `longest_balanced_factor_after_one_swap(s)`。先に交換し、その後に区間を選ぶ。交換不要なら添字対なし。
- **根拠:** 区間の1と0の差は0または±2が必要。差が2なら区間の外に不足側の字が1個あればよい。これは長さが全体の少数側の個数の二倍以下である条件と同値。この長さ制限内の同差・差2の最古の接頭和を使う。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-count-adjacent-word-pieces-with-matching-alphabet-sizes"></a>

## 隣接する二つの語片が同じ種類数の文字を持つ切り方を数える

左端、切れ目、右端を選ぶ。両側の非空な連続部分に現れる文字の種類数が等しくなる三点の組を数える。

- **API:** `count_adjacent_factor_pairs_with_equal_diversities(s)`。英小文字、長さ100万以下。
- **根拠:** 切れ目の左にある各字の最後の位置を降順、右で最初の位置を昇順に並べる。連続順位の位置差は、ちょうどその順位個の種類を含む端点数を与える。同じ種類数で左右の端点数の積を足す。
- **計算量:** 文字種A=26として $O(NA\log A)$ 時間、$O(N+A)$ 空間。

<a id="text-count-palindromic-five-digit-index-extractions"></a>

## 長さ5の回文になる数字添字の選び方を数える

数字列から5箇所を昇順に選び、選ばれた5桁が回文である場合の数を求める。

- **API:** `count_five_digit_palindrome_extractions(s)`。先頭0可。同じ5桁でも添字が違えば別。
- **根拠:** 真ん中の添字を固定し、左の二桁abと右の二桁baの個数の積を足す。中心を一つ動かす際は一桁頻度から対応する二桁頻度だけ更新する。
- **計算量:** $O(10^2N)$ 時間、$O(10^2)$ 空間。

<a id="text-choose-one-interval-of-cyclic-predecessors-for-least-word"></a>

## 一区間の英字を一段ずつ戻し辞書最小にする

英小文字列から非空区間を一つ選び、各字を直前の字に変える（aはz）。結果が辞書順で最小となる区間を求める。

- **API:** `least_word_predecessor_interval(s)`。操作は高々一回ではなく一回必須。
- **根拠:** aは変更すると悪化し、他の字は改善する。先頭のaを飛ばして最初の非aから次のaの直前まで伸ばす。全てaなら最後の一字だけを変える。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-enumerate-four-distinct-dictionary-words-as-frame-edges"></a>

## 辞書語四本で四隅の字が一致する枠を全列挙する

等長で異なる辞書語から上・左・右・下に置く相異なる四語を選ぶ。左右辺は上から下、上下辺は左から右に読み、各隅の二文字が一致する全配置を求める。

- **API:** `enumerate_distinct_word_rims(words,emit)`。語長は非零。配置の内部は空で、行と列全体の一致を要求しない。
- **根拠:** 先頭字で分類した候補から左辺と右辺を選ぶと、下辺の最初と最後の字が決まる。この二字の対で分類した辞書から既使用語を除いて列挙する。
- **計算量:** D語・語長W・出力Tとして $O(DW\log D+D^3+T)$ 時間、$O(DW)$ 補助空間（バイト種数固定）。

<a id="text-enumerate-nonadjacent-one-words-under-index-sum-budget"></a>

## 1が隣接せず1の添字和が予算内の二進語を列挙する

長さNの二進語を、1が隣接せず1の全添字の和が指定上限を超えないように構成し、全て列挙する。

- **API:** `enumerate_cost_limited_nonadjacent_one_words(n,cap,emit)`。0始まり添字、N≤64。通知されるビューはコールバック中だけ有効。
- **根拠:** 構成した接頭辞に0を加えることは常に可能。1は直前が0または先頭で、残予算が現在の添字以上のときだけ選べる。各合法接頭辞は少なくとも一つ完成する。
- **計算量:** 出力数Tとして $O(NT+1)$ 時間、$O(N)$ 補助空間。

<a id="text-greatest-word-under-equal-neighbor-promotions"></a>

## 同じ隣接文字の合成で得る辞書最大の語を圧縮して求める

aをX個並べる。同じ隣接文字二つを次の英字一つに置き換えられる（zは不可）。得られる辞書最大語を求める。

- **API:** `greatest_word_from_adjacent_double_promotions(copies)`。Xはuint64。元の語や大量のzを展開しない。
- **根拠:** i段階上の字は元のaをちょうど2のi乗個必要とし、その個数の連続ブロックを二分木で合成すれば得られる。最も大きな字を先頭に置けるだけ置くことが、後続の文字に優先する。
- **計算量:** $O(26)$ 時間・空間。

<a id="text-count-cased-symbols-in-nested-multiplier-formula"></a>

## 括弧と後置倍率で表したラベル列の個数を集計する

大文字で始まり小文字を続けられるラベル、非空の括弧群、正整数の後置倍率からなる表記を与える。各ラベルの展開後の総数を展開せず求める。

- **API:** `count_symbols_in_grouped_formula(s)`。不正な括弧・ゼロ・先頭ゼロは拒否し、個数や積がuint64を超えれば例外。
- **根拠:** 右から読むと各ラベルや閉じ括弧の倍率が先に分かる。閉じ括弧で外側倍率を積み、開き括弧で以前の積に戻す。その時点の積がラベルの寄与。
- **計算量:** ラベル種類D・最大名長Wとして $O(N+NW\log(D+1))$ 時間、$O(N)$ 空間。

<a id="text-count-positive-decimal-words-from-allowed-digits-below-bound"></a>

## 指定した数字だけで表せる上界以下の正整数を数える

10進数字の集合とuint64の上界を与える。先頭ゼロのない通常表記で、指定数字だけを使う1以上の整数の個数を求める。

- **API:** `count_positive_decimals_using_digits_at_most(bound,digits)`。0は許容できるが、単独の0および先頭ゼロは対象外。重複指定可。
- **根拠:** 上界の桁と同じ、既に小さい、まだ数字が始まっていない、に分けて各桁を伸ばす。未開始は結果に数えないためuint64最大値の全桁許容でも正しく収まる。
- **計算量:** 上界の桁数Lとして $O(10L)$ 時間、$O(1)$ 補助空間（uint64）。

<a id="text-minimum-fixed-ascii-format-and-run-repair-edits"></a>

## 文字種・長さ・連続制限を全て満たす最少編集数を求める

文字列に挿入、削除、置換を1手で行える。長さ6～20、小文字・大文字・数字を各一つ以上含み、同字が三連続しないという固定規約を全て満たすまでの最少手数を求める。

- **API:** `minimum_ascii_word_policy_edits(s)`。ASCIIで規約適合を評価する固定の編集距離。実在の認証情報や認証サービスは扱わない。
- **根拠:** 長さが適正なら各ランの長さを3で割った商の和だけ置換すればよく、不足する文字種も同じ置換で補える。短い場合は必要な挿入を兼用。長い場合は必須削除を、長さを3で割った余りが0のランに1回、1のランに2回、残りには3回ずつの順に使うと置換削減量が最大。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/string/WordQuotaRepairsAndBlockStatistics.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto h=longest_balanced_factor_after_one_swap("100001"); assert(h.r-h.l==4);
    assert(count_adjacent_factor_pairs_with_equal_diversities("aba")==2);
    auto symbols=count_symbols_in_grouped_formula("K4(ON(SO3)2)2");
    assert(symbols.at("O")==14);
    assert(count_positive_decimals_using_digits_at_most(100,"1357")==20);
}
~~~
