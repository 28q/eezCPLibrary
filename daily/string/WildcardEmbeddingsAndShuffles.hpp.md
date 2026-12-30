---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_22.cpp
    title: tests/sequence_text2_22.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_22_samples.cpp
    title: tests/sequence_text2_22_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/WildcardEmbeddingsAndShuffles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/WildcardEmbeddingsAndShuffles.hpp
  bundledCode: "#line 2 \"daily/string/WildcardEmbeddingsAndShuffles.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WildcardEmbeddingsAndShuffles.hpp.html\n\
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
    #line 4 \"daily/string/WildcardEmbeddingsAndShuffles.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <string>\n#include <string_view>\n#line 13 \"daily/string/WildcardEmbeddingsAndShuffles.hpp\"\
    \nnamespace eez::daily {\ninline std::optional<std::string> least_wildcard_filling_embedding(std::string\
    \ s,std::string_view t){\n    for(char c:t)if(c<'a'||c>'z')throw std::invalid_argument(\"\
    lowercase target\");\n    for(char c:s)if(c!='?'&&(c<'a'||c>'z'))throw std::invalid_argument(\"\
    lowercase or wildcard\");\n    auto n=s.size(),m=t.size();std::vector<std::size_t>\
    \ need(n+1,m);\n    for(auto i=n;i-- >0;){need[i]=need[i+1];if(need[i]&&(s[i]=='?'||s[i]==t[need[i]-1]))--need[i];}\n\
    \    if(need[0])return {};\n    std::size_t j=0;for(std::size_t i=0;i<n;++i){if(s[i]=='?'){s[i]='a';if(j<need[i+1])s[i]=t[j];}\n\
    \        if(j<m&&s[i]==t[j])++j;}return s;\n}\ninline std::int64_t maximum_completed_cycle_block_score(const\
    \ std::vector<std::string>& blocks,std::string_view pattern=\"narek\"){\n    using\
    \ I=std::int64_t;constexpr auto lim=std::numeric_limits<I>::max();std::array<bool,256>\
    \ in{};if(pattern.empty())throw std::invalid_argument(\"empty cycle\");\n    for(unsigned\
    \ char c:pattern){if(in[c])throw std::invalid_argument(\"repeated cycle letter\"\
    );in[c]=true;}\n    I total=0;for(auto& s:blocks){if(s.size()>std::uint64_t(lim/2-total))throw\
    \ std::length_error(\"score range\");total+=I(s.size());}\n    auto m=pattern.size();std::vector<I>\
    \ dp(m,-lim);dp[0]=0;\n    for(auto& s:blocks){auto old=dp;for(std::size_t j=0;j<m;++j)if(old[j]!=-lim){auto\
    \ p=j;auto gain=old[j];\n        for(unsigned char c:s){if(in[c])--gain;if(c==static_cast<unsigned\
    \ char>(pattern[p])&&++p==m){gain+=2*I(m);p=0;}}\n        dp[p]=std::max(dp[p],gain);}}\n\
    \    return *std::max_element(dp.begin(),dp.end());\n}\ninline std::vector<std::size_t>\
    \ overlapping_twin_factor_lengths(std::string_view s){\n    auto pi=prefix_function(s);std::vector<std::size_t>\
    \ ans;\n    for(auto k=s.empty()?0:pi.back();k>s.size()/2;k=pi[k-1])ans.push_back(k);\n\
    \    return ans;\n}\nstruct RepairedInterleaving {std::size_t changes;std::string\
    \ word,sources;};\ninline std::optional<RepairedInterleaving> repair_ordered_two_source_interleaving(std::string_view\
    \ a,std::string_view b,std::string_view t){\n    if(a.size()>t.size()||b.size()!=t.size()-a.size())return\
    \ {};\n    auto n=a.size(),m=b.size();std::vector<std::vector<bool>> second(n+1,std::vector<bool>(m+1));\n\
    \    std::vector<std::size_t> dp(m+1);for(std::size_t j=1;j<=m;++j){dp[j]=dp[j-1]+(b[j-1]!=t[j-1]);second[0][j]=true;}\n\
    \    for(std::size_t i=1;i<=n;++i){dp[0]+=(a[i-1]!=t[i-1]);for(std::size_t j=1;j<=m;++j){auto\
    \ x=dp[j]+(a[i-1]!=t[i+j-1]),y=dp[j-1]+(b[j-1]!=t[i+j-1]);\n        second[i][j]=y<x;dp[j]=std::min(x,y);}}\n\
    \    RepairedInterleaving out{dp[m],std::string(t.size(),' '),std::string(t.size(),'\
    \ ')};auto i=n,j=m;\n    while(i||j){auto h=i+j-1;if(second[i][j]){out.word[h]=b[--j];out.sources[h]='B';}else{out.word[h]=a[--i];out.sources[h]='A';}}return\
    \ out;\n}\ninline std::optional<std::string> binary_inventory_at_exact_balance_span(std::size_t\
    \ zeros,std::size_t ones,std::size_t k){\n    if(!zeros&&!ones)return k?std::nullopt:std::optional<std::string>{\"\
    \"};\n    bool inv=ones>zeros;auto a=std::max(zeros,ones),b=std::min(zeros,ones);if(!k||k>a||k<a-b)return\
    \ {};\n    char pos=inv?'1':'0',neg=inv?'0':'1';std::string s(k,pos);for(std::size_t\
    \ j=0;j<a-k;++j){s+=neg;s+=pos;}s.append(b-(a-k),neg);return s;\n}\ninline std::optional<std::pair<std::size_t,std::size_t>>\
    \ shortest_interval_shuffle_to_palindrome(std::string_view s){\n    using A=std::array<std::size_t,26>;auto\
    \ n=s.size();std::vector<A> pref(n+1);std::vector<std::size_t> bad(n+1);\n   \
    \ for(std::size_t i=0;i<n;++i){char c=s[i];if(c<'a'||c>'z')throw std::invalid_argument(\"\
    lowercase letters\");\n        pref[i+1]=pref[i];++pref[i+1][c-'a'];bad[i+1]=bad[i]+(s[i]!=s[n-1-i]);}\n\
    \    auto freq=[&](std::size_t l,std::size_t r,int c){return l<r?pref[r][c]-pref[l][c]:0;};\n\
    \    auto found=[&](std::size_t k)->std::optional<std::size_t>{for(std::size_t\
    \ l=0;l<=n-k;++l){auto r=l+k,u=n-r,v=n-l;\n        auto a=std::max(l,u),b=std::min(r,v);auto\
    \ outside=(bad[n]-(bad[r]-bad[l]))-(bad[v]-bad[u]-(a<b?bad[b]-bad[a]:0));if(outside)continue;\n\
    \        std::size_t odd=0;bool ok=true;for(int c=0;c<26;++c){auto supply=freq(l,r,c),demand=freq(u,v,c)-freq(a,b,c);if(supply<demand){ok=false;break;}odd+=(supply-demand)%2;}\n\
    \        if(ok&&odd<=std::size_t(n%2&&l<=n/2&&n/2<r))return l;}return {};};\n\
    \    if(!found(n))return {};\n    std::size_t lo=0,hi=n;while(lo<hi){auto m=lo+(hi-lo)/2;if(found(m))hi=m;else\
    \ lo=m+1;}\n    auto l=*found(lo);return std::pair{l,l+lo};\n}\nclass ShortestAbsentAppendIndex\
    \ {\n    std::vector<std::vector<std::size_t>> next_;std::vector<std::size_t>\
    \ best_;std::vector<char> choice_;int k_;\npublic:\n    ShortestAbsentAppendIndex(std::string_view\
    \ s,int k):k_(k){\n        if(k<1||k>26)throw std::invalid_argument(\"alphabet\
    \ size\");\n        auto n=s.size();next_.assign(n+1,std::vector<std::size_t>(k,n));best_.resize(n+1);choice_.resize(n+1);\n\
    \        for(std::size_t i=n;;--i){if(i<n){if(s[i]<'a'||s[i]>='a'+k)throw std::invalid_argument(\"\
    text alphabet\");next_[i]=next_[i+1];next_[i][s[i]-'a']=i;}\n            auto\
    \ it=std::max_element(next_[i].begin(),next_[i].end());choice_[i]=char('a'+(it-next_[i].begin()));best_[i]=*it==n?1:1+best_[*it+1];if(i==0)break;}}\n\
    \    std::size_t after(std::string_view prefix)const{auto n=next_.size()-1;std::size_t\
    \ i=0;for(char c:prefix){if(c<'a'||c>='a'+k_)throw std::invalid_argument(\"query\
    \ alphabet\");\n        if(i<=n)i=next_[i][c-'a']+1;}return i;}\n    std::size_t\
    \ minimum(std::string_view prefix)const{auto i=after(prefix);return i==next_.size()?0:best_[i];}\n\
    \    std::string extension(std::string_view prefix)const{std::string res;for(auto\
    \ i=after(prefix);i<next_.size();){char c=choice_[i];res+=c;i=next_[i][c-'a']+1;}return\
    \ res;}\n};\ninline std::uint64_t count_open_close_erasures_breaking_dyck(std::string_view\
    \ s){\n    using U=std::uint64_t;constexpr U lim=std::numeric_limits<U>::max();std::size_t\
    \ depth=0;U old=0,opens=0,total=0;\n    for(char c:s){if(c=='('){++depth;++opens;}else\
    \ if(c==')'){if(!depth)throw std::invalid_argument(\"not Dyck\");--depth;if(old>lim-total)throw\
    \ std::overflow_error(\"pair count\");total+=old;\n            if(!depth){old+=opens;opens=0;}}else\
    \ throw std::invalid_argument(\"brackets required\");}\n    if(depth)throw std::invalid_argument(\"\
    not Dyck\");\n    return total;\n}\ninline std::optional<std::string> least_bag_order_embedding(std::string_view\
    \ required,std::string_view bag){\n    std::array<std::size_t,256> extra{};for(unsigned\
    \ char c:bag)++extra[c];for(unsigned char c:required){if(!extra[c])return {};--extra[c];}\n\
    \    std::string out;out.reserve(bag.size());std::size_t i=0,f=0;\n    while(i<required.size()||f<256){while(f<256&&!extra[f])++f;if(i<required.size()&&static_cast<unsigned\
    \ char>(required[i])<=f)out+=required[i++];\n        else if(f<256){out+=static_cast<char>(f);--extra[f];}}\n\
    \    return out;\n}\ninline std::optional<std::size_t> minimum_cyclic_shift_union_price(std::string_view\
    \ s){\n    if(s.find_first_not_of(\"01\")!=s.npos)throw std::invalid_argument(\"\
    binary word\");\n    if(s.empty())return 0;\n    auto first=s.find('1');if(first==s.npos)return\
    \ {};std::size_t best=0,run=0,i=first;\n    for(std::size_t j=0;j<s.size();++j){i=(i+1==s.size()?0:i+1);if(s[i]=='1')run=0;else\
    \ best=std::max(best,++run);}return best;\n}\n}\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WildcardEmbeddingsAndShuffles.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WildcardEmbeddingsAndShuffles.hpp.html\n\
    #include \"PrefixFunction.hpp\"\n#include <algorithm>\n#include <array>\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n#include\
    \ <string>\n#include <string_view>\n#include <vector>\nnamespace eez::daily {\n\
    inline std::optional<std::string> least_wildcard_filling_embedding(std::string\
    \ s,std::string_view t){\n    for(char c:t)if(c<'a'||c>'z')throw std::invalid_argument(\"\
    lowercase target\");\n    for(char c:s)if(c!='?'&&(c<'a'||c>'z'))throw std::invalid_argument(\"\
    lowercase or wildcard\");\n    auto n=s.size(),m=t.size();std::vector<std::size_t>\
    \ need(n+1,m);\n    for(auto i=n;i-- >0;){need[i]=need[i+1];if(need[i]&&(s[i]=='?'||s[i]==t[need[i]-1]))--need[i];}\n\
    \    if(need[0])return {};\n    std::size_t j=0;for(std::size_t i=0;i<n;++i){if(s[i]=='?'){s[i]='a';if(j<need[i+1])s[i]=t[j];}\n\
    \        if(j<m&&s[i]==t[j])++j;}return s;\n}\ninline std::int64_t maximum_completed_cycle_block_score(const\
    \ std::vector<std::string>& blocks,std::string_view pattern=\"narek\"){\n    using\
    \ I=std::int64_t;constexpr auto lim=std::numeric_limits<I>::max();std::array<bool,256>\
    \ in{};if(pattern.empty())throw std::invalid_argument(\"empty cycle\");\n    for(unsigned\
    \ char c:pattern){if(in[c])throw std::invalid_argument(\"repeated cycle letter\"\
    );in[c]=true;}\n    I total=0;for(auto& s:blocks){if(s.size()>std::uint64_t(lim/2-total))throw\
    \ std::length_error(\"score range\");total+=I(s.size());}\n    auto m=pattern.size();std::vector<I>\
    \ dp(m,-lim);dp[0]=0;\n    for(auto& s:blocks){auto old=dp;for(std::size_t j=0;j<m;++j)if(old[j]!=-lim){auto\
    \ p=j;auto gain=old[j];\n        for(unsigned char c:s){if(in[c])--gain;if(c==static_cast<unsigned\
    \ char>(pattern[p])&&++p==m){gain+=2*I(m);p=0;}}\n        dp[p]=std::max(dp[p],gain);}}\n\
    \    return *std::max_element(dp.begin(),dp.end());\n}\ninline std::vector<std::size_t>\
    \ overlapping_twin_factor_lengths(std::string_view s){\n    auto pi=prefix_function(s);std::vector<std::size_t>\
    \ ans;\n    for(auto k=s.empty()?0:pi.back();k>s.size()/2;k=pi[k-1])ans.push_back(k);\n\
    \    return ans;\n}\nstruct RepairedInterleaving {std::size_t changes;std::string\
    \ word,sources;};\ninline std::optional<RepairedInterleaving> repair_ordered_two_source_interleaving(std::string_view\
    \ a,std::string_view b,std::string_view t){\n    if(a.size()>t.size()||b.size()!=t.size()-a.size())return\
    \ {};\n    auto n=a.size(),m=b.size();std::vector<std::vector<bool>> second(n+1,std::vector<bool>(m+1));\n\
    \    std::vector<std::size_t> dp(m+1);for(std::size_t j=1;j<=m;++j){dp[j]=dp[j-1]+(b[j-1]!=t[j-1]);second[0][j]=true;}\n\
    \    for(std::size_t i=1;i<=n;++i){dp[0]+=(a[i-1]!=t[i-1]);for(std::size_t j=1;j<=m;++j){auto\
    \ x=dp[j]+(a[i-1]!=t[i+j-1]),y=dp[j-1]+(b[j-1]!=t[i+j-1]);\n        second[i][j]=y<x;dp[j]=std::min(x,y);}}\n\
    \    RepairedInterleaving out{dp[m],std::string(t.size(),' '),std::string(t.size(),'\
    \ ')};auto i=n,j=m;\n    while(i||j){auto h=i+j-1;if(second[i][j]){out.word[h]=b[--j];out.sources[h]='B';}else{out.word[h]=a[--i];out.sources[h]='A';}}return\
    \ out;\n}\ninline std::optional<std::string> binary_inventory_at_exact_balance_span(std::size_t\
    \ zeros,std::size_t ones,std::size_t k){\n    if(!zeros&&!ones)return k?std::nullopt:std::optional<std::string>{\"\
    \"};\n    bool inv=ones>zeros;auto a=std::max(zeros,ones),b=std::min(zeros,ones);if(!k||k>a||k<a-b)return\
    \ {};\n    char pos=inv?'1':'0',neg=inv?'0':'1';std::string s(k,pos);for(std::size_t\
    \ j=0;j<a-k;++j){s+=neg;s+=pos;}s.append(b-(a-k),neg);return s;\n}\ninline std::optional<std::pair<std::size_t,std::size_t>>\
    \ shortest_interval_shuffle_to_palindrome(std::string_view s){\n    using A=std::array<std::size_t,26>;auto\
    \ n=s.size();std::vector<A> pref(n+1);std::vector<std::size_t> bad(n+1);\n   \
    \ for(std::size_t i=0;i<n;++i){char c=s[i];if(c<'a'||c>'z')throw std::invalid_argument(\"\
    lowercase letters\");\n        pref[i+1]=pref[i];++pref[i+1][c-'a'];bad[i+1]=bad[i]+(s[i]!=s[n-1-i]);}\n\
    \    auto freq=[&](std::size_t l,std::size_t r,int c){return l<r?pref[r][c]-pref[l][c]:0;};\n\
    \    auto found=[&](std::size_t k)->std::optional<std::size_t>{for(std::size_t\
    \ l=0;l<=n-k;++l){auto r=l+k,u=n-r,v=n-l;\n        auto a=std::max(l,u),b=std::min(r,v);auto\
    \ outside=(bad[n]-(bad[r]-bad[l]))-(bad[v]-bad[u]-(a<b?bad[b]-bad[a]:0));if(outside)continue;\n\
    \        std::size_t odd=0;bool ok=true;for(int c=0;c<26;++c){auto supply=freq(l,r,c),demand=freq(u,v,c)-freq(a,b,c);if(supply<demand){ok=false;break;}odd+=(supply-demand)%2;}\n\
    \        if(ok&&odd<=std::size_t(n%2&&l<=n/2&&n/2<r))return l;}return {};};\n\
    \    if(!found(n))return {};\n    std::size_t lo=0,hi=n;while(lo<hi){auto m=lo+(hi-lo)/2;if(found(m))hi=m;else\
    \ lo=m+1;}\n    auto l=*found(lo);return std::pair{l,l+lo};\n}\nclass ShortestAbsentAppendIndex\
    \ {\n    std::vector<std::vector<std::size_t>> next_;std::vector<std::size_t>\
    \ best_;std::vector<char> choice_;int k_;\npublic:\n    ShortestAbsentAppendIndex(std::string_view\
    \ s,int k):k_(k){\n        if(k<1||k>26)throw std::invalid_argument(\"alphabet\
    \ size\");\n        auto n=s.size();next_.assign(n+1,std::vector<std::size_t>(k,n));best_.resize(n+1);choice_.resize(n+1);\n\
    \        for(std::size_t i=n;;--i){if(i<n){if(s[i]<'a'||s[i]>='a'+k)throw std::invalid_argument(\"\
    text alphabet\");next_[i]=next_[i+1];next_[i][s[i]-'a']=i;}\n            auto\
    \ it=std::max_element(next_[i].begin(),next_[i].end());choice_[i]=char('a'+(it-next_[i].begin()));best_[i]=*it==n?1:1+best_[*it+1];if(i==0)break;}}\n\
    \    std::size_t after(std::string_view prefix)const{auto n=next_.size()-1;std::size_t\
    \ i=0;for(char c:prefix){if(c<'a'||c>='a'+k_)throw std::invalid_argument(\"query\
    \ alphabet\");\n        if(i<=n)i=next_[i][c-'a']+1;}return i;}\n    std::size_t\
    \ minimum(std::string_view prefix)const{auto i=after(prefix);return i==next_.size()?0:best_[i];}\n\
    \    std::string extension(std::string_view prefix)const{std::string res;for(auto\
    \ i=after(prefix);i<next_.size();){char c=choice_[i];res+=c;i=next_[i][c-'a']+1;}return\
    \ res;}\n};\ninline std::uint64_t count_open_close_erasures_breaking_dyck(std::string_view\
    \ s){\n    using U=std::uint64_t;constexpr U lim=std::numeric_limits<U>::max();std::size_t\
    \ depth=0;U old=0,opens=0,total=0;\n    for(char c:s){if(c=='('){++depth;++opens;}else\
    \ if(c==')'){if(!depth)throw std::invalid_argument(\"not Dyck\");--depth;if(old>lim-total)throw\
    \ std::overflow_error(\"pair count\");total+=old;\n            if(!depth){old+=opens;opens=0;}}else\
    \ throw std::invalid_argument(\"brackets required\");}\n    if(depth)throw std::invalid_argument(\"\
    not Dyck\");\n    return total;\n}\ninline std::optional<std::string> least_bag_order_embedding(std::string_view\
    \ required,std::string_view bag){\n    std::array<std::size_t,256> extra{};for(unsigned\
    \ char c:bag)++extra[c];for(unsigned char c:required){if(!extra[c])return {};--extra[c];}\n\
    \    std::string out;out.reserve(bag.size());std::size_t i=0,f=0;\n    while(i<required.size()||f<256){while(f<256&&!extra[f])++f;if(i<required.size()&&static_cast<unsigned\
    \ char>(required[i])<=f)out+=required[i++];\n        else if(f<256){out+=static_cast<char>(f);--extra[f];}}\n\
    \    return out;\n}\ninline std::optional<std::size_t> minimum_cyclic_shift_union_price(std::string_view\
    \ s){\n    if(s.find_first_not_of(\"01\")!=s.npos)throw std::invalid_argument(\"\
    binary word\");\n    if(s.empty())return 0;\n    auto first=s.find('1');if(first==s.npos)return\
    \ {};std::size_t best=0,run=0,i=first;\n    for(std::size_t j=0;j<s.size();++j){i=(i+1==s.size()?0:i+1);if(s[i]=='1')run=0;else\
    \ best=std::max(best,++run);}return best;\n}\n}\n"
  dependsOn:
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: daily/string/WildcardEmbeddingsAndShuffles.hpp
  requiredBy:
  - tests/sequence_text2_22_samples.cpp
  - tests/sequence_text2_22.cpp
  timestamp: '2026-12-27 03:30:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/WildcardEmbeddingsAndShuffles.hpp
layout: document
title: "\u30EF\u30A4\u30EB\u30C9\u30AB\u30FC\u30C9\u88DC\u5B8C\u30FB\u90E8\u5206\u5217\
  \u8FFD\u52A0\u30FB\u533A\u9593\u4E26\u3079\u66FF\u3048"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-wildcard-minimum-completion-embedding"></a>

## 指定語が部分列になる最小の穴埋めを求める

英小文字と疑問符からなる語、目標語に対し、全ての穴を埋めて目標を部分列として含む辞書順最小の完成語を求める。

- **API:** `least_wildcard_filling_embedding(s,t)`。穴は英小文字1文字。既存の文字は固定する。
- **根拠:** 後ろから貪欲に合わせると、各接尾辞で埋め込める目標の最長接尾辞が分かる。左から穴を処理し、残りの位置で間に合えばa、間に合わないときは目標の次字を置けばよい。
- **計算量:** $O(N+M)$ 時間、$O(N)$ 空間。

<a id="text-select-whole-words-for-cycle-reward"></a>

## 文字列選択による周期パターンの部分列出現得点最大化

順序つき語列と異なる字からなる周回パターンに対し、一部の語を順に連結する。パターンを貪欲に周回して完了に使った字を加点し、他のパターン字を減点した最大スコアを求める。

- **API:** `maximum_completed_cycle_block_score(blocks,pattern)`。途中までの最後の周回は得点しない。既定のパターンはnarek。
- **根拠:** 関連字を全て先に1点減点、長さ $D$ の周回を完了するたびに $2D$ 点返すと同じ得点になる。現在待っているパターン位置別に最大値を保ち、各語を捨てる・全部流すの2通りを遷移する。
- **計算量:** 語数 $B$、総文字数 $T$ で $O(D(B+T))$ 時間、$O(D+256)$ 空間。

<a id="text-overlapping-identical-word-factorizations"></a>

## 同じ文字列2個の真の重なりで作れる全ての元文字列長

語に対し、同じ二つの語を同じ向きにずらして非空かつ真に重ね、指定語を得られる全てのコピー長を求める。

- **API:** `overlapping_twin_factor_lengths(s)`。同一位置に重ねる場合、接触するだけの場合は除く。
- **根拠:** コピー長を $k$ とすると $N/2<k<N$ かつ長さ $k$ の接頭辞と接尾辞が等しいことが必要十分。接頭辞関数の失敗辺を長い順にたどり、この範囲だけを出力する。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-substitute-to-a-whole-word-interleaving"></a>

## 2語の順序を維持したマージにする最少文字置換を求める

二語と候補語に対し、候補の文字を最少回数置き換えて、二語の全ての文字を各語内の順序のまま混ぜた語にする。

- **API:** `repair_ordered_two_source_interleaving(a,b,t)`。同じ文字でも出典は区別する。
- **根拠:** 両入力から使った接頭辞長の組を状態とする。末尾がA由来・B由来の2候補に、候補語の対応字との不一致を加える。各最小遷移の選択を保存すれば末尾から復元できる。
- **計算量:** 両方非空なら $O(NM)$ 時間・状態、片方が空なら $O(N+M)$ 時間・状態。数値は $O(M)$ 語、復元には状態ごと1ビット。

<a id="text-exact-factor-balance-span-with-inventory"></a>

## 全区間の |#0−#1| の最大値が指定値となる二値列構成

0と1の在庫と整数 $k$ に対し、在庫を使い切り、連続部分語について0と1の個数差の絶対値の最大がちょうど $k$ になる二進語を作る。

- **API:** `binary_inventory_at_exact_balance_span(zeros,ones,k)`。空在庫の最大値は0とする。
- **根拠:** 多い側を $a$、少ない側を $b$ とする。非空なら $1\le k\le a$ かつ $a-b\le k$ が必要。多い側を $k$ 個置き、残りの多い側は少ない側と対にし、最後に少ない側の余りを置けば、累積差は幅 $k$ の区間から出ず両端を訪れる。
- **計算量:** 出力長 $N$ に対し $O(N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-shortest-palindromizing-shuffle-interval"></a>

## 1区間内だけの並べ替えによる最短回文化区間

英小文字列に対し、一つの連続区間内だけを任意に並べ替えて全文を回文にできる最短区間を求める。

- **API:** `shortest_interval_shuffle_to_palindrome(s)`。奇数長・偶数長を許し、既に回文なら空区間。
- **根拠:** 選択区間と鏡像区間の外の文字対は元から一致している必要がある。鏡像にだけある位置は選択側の在庫から同字を要求し、残りは対に分ける（中央が選択内なら1字余ってよい）。不一致と文字個数の累積表で各窓を判定する。実行可能な窓の拡大も可能なので長さを二分探索できる。
- **計算量:** $O(26N\log N)$ 時間、$O(26N)$ 空間。

<a id="text-append-to-miss-a-subsequence-index"></a>

## 文字列への最短末尾追加で指定列の部分列から外す構成

固定の本文と複数の問い合わせ語に対し、許可文字を右に足し、本文の部分列でなくする最小の追記長と実例を求める。

- **API:** `ShortestAbsentAppendIndex(s,k); minimum(t), extension(t)`。許可文字はaから先頭 $1\le k\le26$ 個。
- **根拠:** 問い合わせを貪欲に埋めた最初の終端だけを考えればよい。残りの本文にない字ならそれを足せば終了。全てある場合、最も遅く初出する字を次に選ぶと残り本文が他の選択の接尾辞になり、その先の必要長は最小になる。
- **計算量:** 構築 $O(kN)$ 時間・空間、長さ $M$ の照会 $O(M)$ 時間、証人を作る場合は追記長分も必要。

<a id="text-count-dyck-breaking-open-close-removals"></a>

## 開き括弧と閉じ括弧を1個ずつ消して不正となる対を数える

正しい括弧列から開き括弧・閉じ括弧を各1個消すとき、残りが正しい括弧列でなくなる位置対を数える。

- **API:** `count_open_close_erasures_breaking_dyck(s)`。入力は正しい括弧列。総数がuint64を超えると例外。
- **根拠:** 開きを先に消し、閉じを後で消すと、その間だけ深さが1下がる。その間に元の深さ0がある場合に限り壊れる。深さ0に戻る区切りごとに、その前の成分の開きを集計し、後ろの各閉じと組ませる。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-least-full-bag-permutation-covering-subsequence"></a>

## 指定部分列を含む文字多重集合の辞書順最小並べ替え

必須部分列と使用する文字の多重集合が与えられる。多重集合の全文字を並べ替え、指定部分列を含む辞書順最小文字列を求める。

- **API:** `least_bag_order_embedding(required,bag)`。辞書順は符号なしバイト。
- **根拠:** 埋込みに必要な字を取り分け、余分は昇順に扱えばよい。次に置けるのは必須列の先頭か余分の最小で、小さい方を採る。同字なら必須側を先に消費しても、逆順で使う解の同字の役割を交換できる。
- **計算量:** $O(N+M+256)$ 時間、出力以外 $O(256)$ 空間。

<a id="text-cyclic-shift-or-price-to-fill"></a>

## 循環シフトとの論理和を重ねて全ビットを立てる最小費用を求める

二進円環に対し、現在の列と $d$ 個右に循環した列の論理和を取る操作に費用 $d$ がかかるとき、全てを1にする最小費用を求める。

- **API:** `minimum_cyclic_shift_union_price(s)`。各操作では変更前の列を使う。空列の費用は0。
- **根拠:** 費用合計 $C$ なら、新しく1になる場所は元の1から選んだシフト量の部分和だけ右にある。従って最長の0ランの終端へはその長さ以上かかる。毎回1だけ右へ広げれば、まさにその回数で全てに達する。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/string/WildcardEmbeddingsAndShuffles.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(least_wildcard_filling_embedding("??b","cb")=="acb");
    assert(maximum_completed_cycle_block_score({"nar","ek"})==5);
    assert(overlapping_twin_factor_lengths("ababa")==std::vector<std::size_t>{3});
    assert(repair_ordered_two_source_interleaving("ab","cd","acxd")->changes==1);
    assert(binary_inventory_at_exact_balance_span(3,2,2).has_value());
    assert(shortest_interval_shuffle_to_palindrome("baba")->second==2);
    assert(ShortestAbsentAppendIndex("abacaba",3).minimum("b")==2);
    assert(count_open_close_erasures_breaking_dyck("()()")==1);
    assert(least_bag_order_embedding("ba","aabc")=="abac");
    assert(minimum_cyclic_shift_union_price("0110")==2);
}
~~~
