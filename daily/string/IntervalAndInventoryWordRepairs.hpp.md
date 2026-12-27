---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_37.cpp
    title: tests/sequence_text2_37.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_37_samples.cpp
    title: tests/sequence_text2_37_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/IntervalAndInventoryWordRepairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/IntervalAndInventoryWordRepairs.hpp
  bundledCode: "#line 2 \"daily/string/IntervalAndInventoryWordRepairs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/IntervalAndInventoryWordRepairs.hpp.html\n\
    #line 2 \"daily/string/PrefixFunction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PrefixFunction.hpp.html\n\
    #include <cstddef>\n#include <numeric>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Seq>\nstd::vector<std::size_t> prefix_function(const Seq&\
    \ s) {\n    const std::size_t n = s.size();\n    std::vector<std::size_t> pi(n);\n\
    \    for (std::size_t i = 1; i < n; ++i) {\n        auto k = pi[i - 1];\n    \
    \    while (k && !(s[i] == s[k])) k = pi[k - 1];\n        if (s[i] == s[k]) ++k;\n\
    \        pi[i] = k;\n    }\n    return pi;\n}\n\ntemplate<class Text, class Pattern>\n\
    std::vector<std::size_t> kmp_occurrences(const Text& text, const Pattern& pattern)\
    \ {\n    const std::size_t n = text.size(), m = pattern.size();\n    if (!m) {\n\
    \        std::vector<std::size_t> out(n + 1);\n        std::iota(out.begin(),\
    \ out.end(), std::size_t{0});\n        return out;\n    }\n    if (m > n) return\
    \ {};\n    const auto pi = eez::daily::prefix_function(pattern);\n    std::vector<std::size_t>\
    \ out;\n    for (std::size_t i = 0, k = 0; i < n; ++i) {\n        while (k &&\
    \ !(text[i] == pattern[k])) k = pi[k - 1];\n        if (text[i] == pattern[k])\
    \ ++k;\n        if (k == m) {\n            out.push_back(i + 1 - m);\n       \
    \     k = pi[k - 1];\n        }\n    }\n    return out;\n}\n\n} // namespace eez::daily\n\
    #line 4 \"daily/string/IntervalAndInventoryWordRepairs.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cstdint>\n#include <limits>\n#include <map>\n#include\
    \ <optional>\n#include <set>\n#include <span>\n#include <stdexcept>\n#include\
    \ <string>\n#include <string_view>\n#include <utility>\n#line 17 \"daily/string/IntervalAndInventoryWordRepairs.hpp\"\
    \nnamespace eez::daily {\nnamespace interval_word_detail{\ninline int size(std::size_t\
    \ n){if(n>std::size_t(std::numeric_limits<int>::max()/2-1))throw std::length_error(\"\
    word index\");return int(n);}\n}\ninline std::optional<std::pair<std::size_t,std::size_t>>\
    \ nonempty_binary_flip_to_palindrome(std::string_view s){\n    if(s.find_first_not_of(\"\
    01\")!=s.npos)throw std::invalid_argument(\"binary\");\n    if(s.empty())return\
    \ {};\n    auto n=s.size(),l=n,r=n;for(std::size_t i=0;i<n/2;++i)if(s[i]!=s[n-1-i]){if(l==n)l=i;else\
    \ if(r!=i)return {};r=i+1;}\n    if(l==n)return std::pair<std::size_t,std::size_t>{0,n};\n\
    \    return std::pair{l,r};\n}\ninline std::pair<int,int> shortest_erase_to_balance_two_letters(std::string_view\
    \ s,char plus='a',char minus='b'){\n    int n=interval_word_detail::size(s.size());if(plus==minus)throw\
    \ std::invalid_argument(\"distinct\");\n    int total=0;for(char c:s){if(c==plus)++total;else\
    \ if(c==minus)--total;else throw std::invalid_argument(\"unexpected symbol\");}\n\
    \    if(!total)return {0,0};\n    std::map<int,int> last{{0,0}};std::pair<int,int>\
    \ best{0,n};int v=0;for(int r=1;r<=n;++r){v+=s[r-1]==plus?1:-1;\n        auto\
    \ p=last.find(v-total);if(p!=last.end()&&r-p->second<best.second-best.first)best={p->second,r};last[v]=r;\n\
    \    }return best;\n}\ninline int count_anagrams_with_single_parity_per_letter(std::span<const\
    \ int> counts){\n    constexpr int mod=998244353;int n=0;for(int c:counts){if(c<0)throw\
    \ std::invalid_argument(\"negative count\");if(c>=mod-n)throw std::length_error(\"\
    factorials\");n+=c;}\n    int half=n/2;std::vector<int> ways(half+1);ways[0]=1;\n\
    \    for(int c:counts)if(c)for(int i=half;i>=c;--i){ways[i]+=ways[i-c];if(ways[i]>=mod)ways[i]-=mod;}\n\
    \    std::vector<int> fac(n+1,1);for(int i=2;i<=n;++i)fac[i]=int(std::int64_t(fac[i-1])*i%mod);\n\
    \    std::int64_t den=1;for(int c:counts)den=den*fac[c]%mod;std::int64_t ans=std::int64_t(ways[half])*fac[half]%mod*fac[n-half]%mod;\n\
    \    for(int e=mod-2;e;e/=2){if(e%2)ans=ans*den%mod;den=den*den%mod;}return int(ans);\n\
    }\nclass DynamicOrderedIntervalWordMaximum{\n    std::string s_;std::vector<int>\
    \ rank_,bit_;int ones_=0,covered_=0;\n    void add(int p,int x){for(++p;p<int(bit_.size());p+=p&-p)bit_[p]+=x;}\n\
    public:\n    DynamicOrderedIntervalWordMaximum(std::string s,std::span<const std::pair<int,int>>\
    \ intervals):s_(std::move(s)),rank_(s_.size(),-1){\n        int n=interval_word_detail::size(s_.size());if(s_.find_first_not_of(\"\
    01\")!=s_.npos)throw std::invalid_argument(\"binary\");\n        std::set<int>\
    \ unseen;for(int i=0;i<n;++i)unseen.insert(i);\n        for(auto [l,r]:intervals){if(l<0||l>r||r>n)throw\
    \ std::out_of_range(\"interval\");for(auto it=unseen.lower_bound(l);it!=unseen.end()&&*it<r;){rank_[*it]=covered_++;it=unseen.erase(it);}}\n\
    \        bit_.resize(covered_+1);for(int i=0;i<n;++i)if(s_[i]=='1'){++ones_;if(rank_[i]>=0)add(rank_[i],1);}\n\
    \    }\n    int swaps()const{int m=std::min(covered_,ones_),missing=m;while(m){missing-=bit_[m];m-=m&-m;}return\
    \ missing;}\n    int flip(std::size_t i){auto& c=s_.at(i);int delta=c=='0'?1:-1;c=c=='0'?'1':'0';ones_+=delta;if(rank_[i]>=0)add(rank_[i],delta);return\
    \ swaps();}\n};\ninline std::uint64_t count_pairs_with_palindromic_concatenation_anagrams(const\
    \ std::vector<std::string>& ws){\n    interval_word_detail::size(ws.size());std::map<unsigned,int>\
    \ seen;std::uint64_t ans=0;\n    for(auto& w:ws){unsigned mask=0;for(char c:w){if(c<'a'||c>'z')throw\
    \ std::invalid_argument(\"lowercase\");mask^=1u<<(c-'a');}\n        auto add=[&](unsigned\
    \ k){auto it=seen.find(k);if(it!=seen.end())ans+=it->second;};add(mask);for(int\
    \ j=0;j<26;++j)add(mask^(1u<<j));++seen[mask];}return ans;\n}\ninline std::vector<std::string>\
    \ common_single_insertion_completions(std::string_view a,std::string_view b){\n\
    \    if(a.size()!=b.size()||a==b)throw std::invalid_argument(\"distinct words\
    \ of equal length\");\n    std::size_t l=0;while(a[l]==b[l])++l;std::vector<std::string>\
    \ out;\n    for(int rev:{0,1}){auto x=rev?b:a,y=rev?a:b;std::string v(x.substr(0,l));v+=y[l];v+=x.substr(l);\n\
    \        std::size_t k=0;for(char c:v)if(k<y.size()&&y[k]==c)++k;if(k==y.size())out.push_back(std::move(v));}\n\
    \    return out;\n}\ninline int count_disjoint_factor_families_containing_literal(std::string_view\
    \ text,std::string_view pattern){\n    if(pattern.empty())throw std::invalid_argument(\"\
    nonempty literal\");\n    constexpr int mod=1000000007;auto n=text.size();auto\
    \ hits=kmp_occurrences(text,pattern);std::size_t j=0;std::vector<int> prefix(n+1);int\
    \ total=1;prefix[0]=1;\n    for(std::size_t r=1;r<=n;++r){while(j<hits.size()&&hits[j]+pattern.size()<=r)++j;if(j)total=(total+prefix[hits[j-1]])%mod;prefix[r]=(prefix[r-1]+total)%mod;}\n\
    \    return (total+mod-1)%mod;\n}\ninline std::vector<int> maximum_nonoverlapping_occurrences_by_exact_deletions(std::string_view\
    \ s,std::string_view p){\n    int n=interval_word_detail::size(s.size());if(p.empty())throw\
    \ std::invalid_argument(\"nonempty pattern\");\n    if(p.size()>s.size())return\
    \ std::vector<int>(n+1);\n    int m=int(p.size());std::vector<int> stop(n,-1);for(int\
    \ i=0;i<n;++i)if(s[i]==p[0]){int h=1,j=i+1;while(j<n&&h<m){if(s[j]==p[h])++h;++j;}if(h==m)stop[i]=j;}\n\
    \    std::vector<std::vector<int>> d(n+1,std::vector<int>(n+1,-1));d[0][0]=0;\n\
    \    for(int i=0;i<n;++i)for(int x=0;x<=i;++x)if(d[i][x]>=0){int v=d[i][x];d[i+1][x]=std::max(d[i+1][x],v);d[i+1][x+1]=std::max(d[i+1][x+1],v);\n\
    \        if(stop[i]>=0){int& z=d[stop[i]][x+stop[i]-i-m];z=std::max(z,v+1);}}\n\
    \    return d[n];\n}\nstruct DigitConcentrationRepair{std::string word;std::uint64_t\
    \ cost;};\ninline std::optional<DigitConcentrationRepair> least_cost_to_repeat_a_digit(std::string_view\
    \ s,std::size_t k){\n    if(s.find_first_not_of(\"0123456789\")!=s.npos)throw\
    \ std::invalid_argument(\"decimal\");\n    if(k>s.size())return {};\n    std::optional<DigitConcentrationRepair>\
    \ best;for(int d=0;d<=9;++d){std::string w(s);auto count=std::size_t(std::count(w.begin(),w.end(),char('0'+d)));std::uint64_t\
    \ cost=0;\n        for(int diff=1;diff<=9&&count<k;++diff){for(std::size_t i=0;i<w.size()&&count<k;++i)if(w[i]-'0'==d+diff){w[i]=char('0'+d);cost+=diff;++count;}\n\
    \            for(auto i=w.size();i>0&&count<k;--i)if(w[i-1]-'0'==d-diff){w[i-1]=char('0'+d);cost+=diff;++count;}}\n\
    \        if(!best||cost<best->cost||(cost==best->cost&&w<best->word))best=DigitConcentrationRepair{std::move(w),cost};\n\
    \    }return best;\n}\ninline std::optional<std::pair<std::size_t,std::size_t>>\
    \ factor_with_even_distinct_substring_count(std::string_view s){\n    for(std::size_t\
    \ i=1;i<s.size();++i){if(s[i]==s[i-1])return std::pair{i-1,i+1};if(i>=2&&s[i]!=s[i-2]&&s[i-2]!=s[i-1])return\
    \ std::pair{i-2,i+1};}return {};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/IntervalAndInventoryWordRepairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/IntervalAndInventoryWordRepairs.hpp.html\n\
    #include \"PrefixFunction.hpp\"\n#include <algorithm>\n#include <array>\n#include\
    \ <cstdint>\n#include <limits>\n#include <map>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\nnamespace eez::daily {\nnamespace interval_word_detail{\n\
    inline int size(std::size_t n){if(n>std::size_t(std::numeric_limits<int>::max()/2-1))throw\
    \ std::length_error(\"word index\");return int(n);}\n}\ninline std::optional<std::pair<std::size_t,std::size_t>>\
    \ nonempty_binary_flip_to_palindrome(std::string_view s){\n    if(s.find_first_not_of(\"\
    01\")!=s.npos)throw std::invalid_argument(\"binary\");\n    if(s.empty())return\
    \ {};\n    auto n=s.size(),l=n,r=n;for(std::size_t i=0;i<n/2;++i)if(s[i]!=s[n-1-i]){if(l==n)l=i;else\
    \ if(r!=i)return {};r=i+1;}\n    if(l==n)return std::pair<std::size_t,std::size_t>{0,n};\n\
    \    return std::pair{l,r};\n}\ninline std::pair<int,int> shortest_erase_to_balance_two_letters(std::string_view\
    \ s,char plus='a',char minus='b'){\n    int n=interval_word_detail::size(s.size());if(plus==minus)throw\
    \ std::invalid_argument(\"distinct\");\n    int total=0;for(char c:s){if(c==plus)++total;else\
    \ if(c==minus)--total;else throw std::invalid_argument(\"unexpected symbol\");}\n\
    \    if(!total)return {0,0};\n    std::map<int,int> last{{0,0}};std::pair<int,int>\
    \ best{0,n};int v=0;for(int r=1;r<=n;++r){v+=s[r-1]==plus?1:-1;\n        auto\
    \ p=last.find(v-total);if(p!=last.end()&&r-p->second<best.second-best.first)best={p->second,r};last[v]=r;\n\
    \    }return best;\n}\ninline int count_anagrams_with_single_parity_per_letter(std::span<const\
    \ int> counts){\n    constexpr int mod=998244353;int n=0;for(int c:counts){if(c<0)throw\
    \ std::invalid_argument(\"negative count\");if(c>=mod-n)throw std::length_error(\"\
    factorials\");n+=c;}\n    int half=n/2;std::vector<int> ways(half+1);ways[0]=1;\n\
    \    for(int c:counts)if(c)for(int i=half;i>=c;--i){ways[i]+=ways[i-c];if(ways[i]>=mod)ways[i]-=mod;}\n\
    \    std::vector<int> fac(n+1,1);for(int i=2;i<=n;++i)fac[i]=int(std::int64_t(fac[i-1])*i%mod);\n\
    \    std::int64_t den=1;for(int c:counts)den=den*fac[c]%mod;std::int64_t ans=std::int64_t(ways[half])*fac[half]%mod*fac[n-half]%mod;\n\
    \    for(int e=mod-2;e;e/=2){if(e%2)ans=ans*den%mod;den=den*den%mod;}return int(ans);\n\
    }\nclass DynamicOrderedIntervalWordMaximum{\n    std::string s_;std::vector<int>\
    \ rank_,bit_;int ones_=0,covered_=0;\n    void add(int p,int x){for(++p;p<int(bit_.size());p+=p&-p)bit_[p]+=x;}\n\
    public:\n    DynamicOrderedIntervalWordMaximum(std::string s,std::span<const std::pair<int,int>>\
    \ intervals):s_(std::move(s)),rank_(s_.size(),-1){\n        int n=interval_word_detail::size(s_.size());if(s_.find_first_not_of(\"\
    01\")!=s_.npos)throw std::invalid_argument(\"binary\");\n        std::set<int>\
    \ unseen;for(int i=0;i<n;++i)unseen.insert(i);\n        for(auto [l,r]:intervals){if(l<0||l>r||r>n)throw\
    \ std::out_of_range(\"interval\");for(auto it=unseen.lower_bound(l);it!=unseen.end()&&*it<r;){rank_[*it]=covered_++;it=unseen.erase(it);}}\n\
    \        bit_.resize(covered_+1);for(int i=0;i<n;++i)if(s_[i]=='1'){++ones_;if(rank_[i]>=0)add(rank_[i],1);}\n\
    \    }\n    int swaps()const{int m=std::min(covered_,ones_),missing=m;while(m){missing-=bit_[m];m-=m&-m;}return\
    \ missing;}\n    int flip(std::size_t i){auto& c=s_.at(i);int delta=c=='0'?1:-1;c=c=='0'?'1':'0';ones_+=delta;if(rank_[i]>=0)add(rank_[i],delta);return\
    \ swaps();}\n};\ninline std::uint64_t count_pairs_with_palindromic_concatenation_anagrams(const\
    \ std::vector<std::string>& ws){\n    interval_word_detail::size(ws.size());std::map<unsigned,int>\
    \ seen;std::uint64_t ans=0;\n    for(auto& w:ws){unsigned mask=0;for(char c:w){if(c<'a'||c>'z')throw\
    \ std::invalid_argument(\"lowercase\");mask^=1u<<(c-'a');}\n        auto add=[&](unsigned\
    \ k){auto it=seen.find(k);if(it!=seen.end())ans+=it->second;};add(mask);for(int\
    \ j=0;j<26;++j)add(mask^(1u<<j));++seen[mask];}return ans;\n}\ninline std::vector<std::string>\
    \ common_single_insertion_completions(std::string_view a,std::string_view b){\n\
    \    if(a.size()!=b.size()||a==b)throw std::invalid_argument(\"distinct words\
    \ of equal length\");\n    std::size_t l=0;while(a[l]==b[l])++l;std::vector<std::string>\
    \ out;\n    for(int rev:{0,1}){auto x=rev?b:a,y=rev?a:b;std::string v(x.substr(0,l));v+=y[l];v+=x.substr(l);\n\
    \        std::size_t k=0;for(char c:v)if(k<y.size()&&y[k]==c)++k;if(k==y.size())out.push_back(std::move(v));}\n\
    \    return out;\n}\ninline int count_disjoint_factor_families_containing_literal(std::string_view\
    \ text,std::string_view pattern){\n    if(pattern.empty())throw std::invalid_argument(\"\
    nonempty literal\");\n    constexpr int mod=1000000007;auto n=text.size();auto\
    \ hits=kmp_occurrences(text,pattern);std::size_t j=0;std::vector<int> prefix(n+1);int\
    \ total=1;prefix[0]=1;\n    for(std::size_t r=1;r<=n;++r){while(j<hits.size()&&hits[j]+pattern.size()<=r)++j;if(j)total=(total+prefix[hits[j-1]])%mod;prefix[r]=(prefix[r-1]+total)%mod;}\n\
    \    return (total+mod-1)%mod;\n}\ninline std::vector<int> maximum_nonoverlapping_occurrences_by_exact_deletions(std::string_view\
    \ s,std::string_view p){\n    int n=interval_word_detail::size(s.size());if(p.empty())throw\
    \ std::invalid_argument(\"nonempty pattern\");\n    if(p.size()>s.size())return\
    \ std::vector<int>(n+1);\n    int m=int(p.size());std::vector<int> stop(n,-1);for(int\
    \ i=0;i<n;++i)if(s[i]==p[0]){int h=1,j=i+1;while(j<n&&h<m){if(s[j]==p[h])++h;++j;}if(h==m)stop[i]=j;}\n\
    \    std::vector<std::vector<int>> d(n+1,std::vector<int>(n+1,-1));d[0][0]=0;\n\
    \    for(int i=0;i<n;++i)for(int x=0;x<=i;++x)if(d[i][x]>=0){int v=d[i][x];d[i+1][x]=std::max(d[i+1][x],v);d[i+1][x+1]=std::max(d[i+1][x+1],v);\n\
    \        if(stop[i]>=0){int& z=d[stop[i]][x+stop[i]-i-m];z=std::max(z,v+1);}}\n\
    \    return d[n];\n}\nstruct DigitConcentrationRepair{std::string word;std::uint64_t\
    \ cost;};\ninline std::optional<DigitConcentrationRepair> least_cost_to_repeat_a_digit(std::string_view\
    \ s,std::size_t k){\n    if(s.find_first_not_of(\"0123456789\")!=s.npos)throw\
    \ std::invalid_argument(\"decimal\");\n    if(k>s.size())return {};\n    std::optional<DigitConcentrationRepair>\
    \ best;for(int d=0;d<=9;++d){std::string w(s);auto count=std::size_t(std::count(w.begin(),w.end(),char('0'+d)));std::uint64_t\
    \ cost=0;\n        for(int diff=1;diff<=9&&count<k;++diff){for(std::size_t i=0;i<w.size()&&count<k;++i)if(w[i]-'0'==d+diff){w[i]=char('0'+d);cost+=diff;++count;}\n\
    \            for(auto i=w.size();i>0&&count<k;--i)if(w[i-1]-'0'==d-diff){w[i-1]=char('0'+d);cost+=diff;++count;}}\n\
    \        if(!best||cost<best->cost||(cost==best->cost&&w<best->word))best=DigitConcentrationRepair{std::move(w),cost};\n\
    \    }return best;\n}\ninline std::optional<std::pair<std::size_t,std::size_t>>\
    \ factor_with_even_distinct_substring_count(std::string_view s){\n    for(std::size_t\
    \ i=1;i<s.size();++i){if(s[i]==s[i-1])return std::pair{i-1,i+1};if(i>=2&&s[i]!=s[i-2]&&s[i-2]!=s[i-1])return\
    \ std::pair{i-2,i+1};}return {};\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: daily/string/IntervalAndInventoryWordRepairs.hpp
  requiredBy:
  - tests/sequence_text2_37.cpp
  - tests/sequence_text2_37_samples.cpp
  timestamp: '2026-12-27 18:13:23+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/IntervalAndInventoryWordRepairs.hpp
layout: document
title: "\u533A\u9593\u53CD\u8EE2\u30FB\u5728\u5EAB\u306E\u5076\u5947\u30FB\u7834\u68C4\
  \u4E88\u7B97\u3054\u3068\u306E\u8A9E\u7247\u6570"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-one-nonempty-complement-window-for-palindrome"></a>

## 非空区間を一度だけ反転して回文にする

二進語の一つの非空区間で全ビットを反転する。回文になる区間を一つ求める。

- **API:** `nonempty_binary_flip_to_palindrome(s)`。空語には非空操作を行えない。
- **根拠:** 左半分に射影すると、一つの区間が鏡の片側だけ覆う位置の集合は空か連続である（中央をまたげば中央寄りの二つの接尾区間の対称差）。不一致の左位置が単一ランならそこだけ反転し、既に回文なら全体を反転する。
- **計算量:** $O(N)$ 時間、$O(1)$ 補助空間。

<a id="text-shortest-single-erase-equalizing-two-letter-counts"></a>

## 二文字の個数が等しくなる最短の連続消去を求める

二文字からなる語から一つの区間を消し、残った二文字の出現数を等しくする。最短の消去区間を求める。

- **API:** `shortest_erase_to_balance_two_letters(s,plus,minus)`。二文字は相異なる。全消去しかないかは返す長さで識別できる。
- **根拠:** 二文字を±1に写し、消す区間和が全体の和と一致すればよい。右端の接頭和から総和を引いた値を持つ最も遅い左端を辞書から探す。
- **計算量:** $O(N\log N)$ 時間、$O(N)$ 空間。

<a id="text-count-anagrams-confining-each-symbol-to-one-index-parity"></a>

## 各文字が一方の添字偶奇だけに現れる並べ替えを数える

種類別個数に対し、同一文字の全出現位置が同じ偶奇となる相異なる並べ替えの数を求める。

- **API:** `count_anagrams_with_single_parity_per_letter(counts)`。個数は非負、総数Nは法未満。0個の種類を割当の二択として数えない。
- **根拠:** 片側の席数に個数の和が一致する種類の部分集合をDPで数える。それぞれの選択の並べ方は両側の席数の階乗積を全種類の個数の階乗積で割った一定値。
- **計算量:** 正の種類数A・配列長Kとして $O(K+AN)$ 時間、$O(N)$ 補助空間。

<a id="text-dynamic-minimum-swaps-for-ordered-interval-concatenation"></a>

## 点反転後に区間連結語を最大にする最少交換数を求める

二進語に区間のリストを固定する。各点反転後、列挙順に区間を連結した語を、元語の任意交換で辞書順最大にする最少交換数を求める。

- **API:** `DynamicOrderedIntervalWordMaximum(s,intervals); flip(i); swaps()`。区間は半開。重複、空区間、範囲外に一度も現れない元位置を扱える。
- **根拠:** 元位置の優先順位は連結列での初出だけで決まる。範囲に初めて含まれた順で順位を固定し、1個数と被覆数の小さい方までの0の個数をFenwick木で数える。一回の交換でそのうち一個を埋められる。
- **計算量:** 区間数Mとして構築 $O((N+M)\log N)$、操作 $O(\log N)$、空間 $O(N)$。

<a id="text-count-word-pairs-with-a-palindromic-combined-inventory"></a>

## まとめた文字在庫から回文を作れる語の組数を数える

語リストから異なる二項目を選ぶ。両方の全文字を自由に並べ替えて回文にできる添字対の個数を求める。

- **API:** `count_pairs_with_palindromic_concatenation_anagrams(words)`。英小文字26種。空語や重複入力も添字ごとに扱う。
- **根拠:** 回文を作れる必要十分条件は、奇数個の種類が高々一つ。語ごとの偶奇マスクを作り、先行マスクのうち完全一致または1ビットだけ違う数を足す。
- **計算量:** 総文字数L、語数Wとして $O(L+26W\log(W+1))$ 時間、$O(W)$ 空間。

<a id="text-common-one-insertion-completions-of-two-distinct-words"></a>

## 異なる二語を各一字挿入で同じにする全補完を求める

相異なる等長二語にそれぞれ一字を追加する。両方から得られる共通の完成語を重複なく列挙する。

- **API:** `common_single_insertion_completions(a,b)`。二語の長さは同じで、異なること。一語の全挿入結果数はABC171Fの別カード。
- **根拠:** 最初の相違までの共通接頭辞を両方から貪欲に取ってよい。相違位置では一方の文字が他方だけへの挿入字となるため、先に使う側の二通りで全候補が固定される。それぞれを部分列照合し、先頭の相違字で候補同士も区別できる。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-count-disjoint-interval-families-each-containing-a-pattern"></a>

## どの区間も指定語を含む非重複区間族を数える

本文に対して一つ以上の非空区間を互いに交わらないように選ぶ。全区間が指定リテラルを内部に含む区間族の数を求める。

- **API:** `count_disjoint_factor_families_containing_literal(text,pattern)`。空の指定語は不可。区間同士は隣接してもよい。
- **根拠:** KMPで出現位置を得る。右端rの最後の区間は、rまでに終了した最新の出現の開始位置以前を左端に選べる。各左端より前の区間族の数（空を含む）の累積和で一括加算し、最終結果から空選択を引く。
- **計算量:** $O(N+M)$ 時間・空間（Mは指定語長）。

<a id="text-best-disjoint-literal-copies-by-exact-deletion-budget"></a>

## 削除数ごとに非重複で作れる指定語の最大個数を求める

元の語からちょうどd個の文字を消す。残る語で重ならずに出現する指定語の最大個数を、全てのdに対して求める。

- **API:** `maximum_nonoverlapping_occurrences_by_exact_deletions(s,p)`。指定語は非空。予算上限でなく各削除数を厳密に扱う。
- **根拠:** 各開始位置から指定語を部分列として最も早く完成できる位置を得る。1コピーを使うとき、その貪欲な範囲は他のどの実現より短く、浮く範囲の必要削除は後で払える。位置・削除数DPで通常文字を残す/消すか、1コピーを完成させる。
- **計算量:** $O(N^2)$ 時間・空間。

<a id="text-minimum-digit-edit-cost-for-k-equal-places"></a>

## 同一数字を指定個数以上にする最小費用の十進語を求める

十進語の各桁を別の数字に変え、変化量の絶対値を払う。少なくともK桁を同じ数字にする最小費用と、同費用で辞書順最小の結果を求める。

- **API:** `least_cost_to_repeat_a_digit(s,k)`。先頭ゼロ可、K=0可。
- **根拠:** 最終数字を十通り固定し、近い値の桁から使う。同じ変更量なら桁を小さくする変更を左から優先し、大きくする変更は右から実行すれば辞書順最小。各候補を費用・辞書順で比較する。
- **計算量:** 十進固定で $O(N)$ 時間・空間。

<a id="text-find-factor-with-even-number-of-distinct-substrings"></a>

## 相異なる部分文字列が偶数個の区間を一つ求める

元語の非空区間で、その区間が持つ相異なる非空部分文字列数が偶数となるものを求める。

- **API:** `factor_with_even_distinct_substring_count(s)`。元の文字アルファベットは任意。
- **根拠:** 同じ二連字は2種類の部分語を、相異なる三連字は6種類を持つ。どちらもなければ元語は二文字の交互列（または長さ1以下）で、その長さmの任意の因子には各長さm未満で2種類、長さmで1種類しかなく必ず奇数。
- **計算量:** $O(N)$ 時間、$O(1)$ 補助空間。

## 使用例

~~~cpp
#include "daily/string/IntervalAndInventoryWordRepairs.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(nonempty_binary_flip_to_palindrome("10010"));
    assert(count_disjoint_factor_families_containing_literal("ababa","aba")==5);
    assert(common_single_insertion_completions("reading","trading").size()==1);
    auto p=least_cost_to_repeat_a_digit("898196",5);
    assert(p->cost==4 && p->word=="888188");
}
~~~
