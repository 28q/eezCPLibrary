---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  - icon: ':warning:'
    path: daily/string/WildcardEmbeddingsAndShuffles.hpp
    title: "\u30EF\u30A4\u30EB\u30C9\u30AB\u30FC\u30C9\u88DC\u5B8C\u30FB\u90E8\u5206\
      \u5217\u8FFD\u52A0\u30FB\u533A\u9593\u4E26\u3079\u66FF\u3048"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \ best=std::max(best,++run);}return best;\n}\n}\n#line 2 \"tests/sequence_text2_22_samples.cpp\"\
    \n#include <iostream>\nusing namespace eez::daily;\nint main(int argc,char**argv){if(argc!=2)return\
    \ 2;std::string op=argv[1],s,t,u;std::size_t n,m,z;std::cin>>z;\n    if(op==\"\
    CF2104E\"){int k;std::cin>>k>>s>>m;ShortestAbsentAppendIndex idx(s,k);while(m--){std::cin>>t;std::cout<<idx.minimum(t)<<'\\\
    n';}return 0;}\n    while(z--){if(op==\"CF2005C\"){std::cin>>n>>m;std::vector<std::string>\
    \ w(n);for(auto& x:w)std::cin>>x;std::cout<<maximum_completed_cycle_block_score(w);}\n\
    \        else if(op==\"CF2050E\"){std::cin>>s>>t>>u;std::cout<<repair_ordered_two_source_interleaving(s,t,u)->changes;}\n\
    \        else if(op==\"CF2069D\"){std::cin>>s;auto q=shortest_interval_shuffle_to_palindrome(s);std::cout<<q->second-q->first;}\n\
    \        else if(op==\"CF2110B\"){std::cin>>s;std::cout<<(count_open_close_erasures_breaking_dyck(s)?\"\
    YES\":\"NO\");}\n        else if(op==\"CF2174A\"){std::cin>>s>>t;std::cout<<least_bag_order_embedding(s,t).value_or(\"\
    Impossible\");}\n        else if(op==\"CF2176B\"){std::cin>>n>>s;std::cout<<*minimum_cyclic_shift_union_price(s);}\n\
    \        else return 3;\n        std::cout<<'\\n';}}\n"
  code: "#include \"../daily/string/WildcardEmbeddingsAndShuffles.hpp\"\n#include\
    \ <iostream>\nusing namespace eez::daily;\nint main(int argc,char**argv){if(argc!=2)return\
    \ 2;std::string op=argv[1],s,t,u;std::size_t n,m,z;std::cin>>z;\n    if(op==\"\
    CF2104E\"){int k;std::cin>>k>>s>>m;ShortestAbsentAppendIndex idx(s,k);while(m--){std::cin>>t;std::cout<<idx.minimum(t)<<'\\\
    n';}return 0;}\n    while(z--){if(op==\"CF2005C\"){std::cin>>n>>m;std::vector<std::string>\
    \ w(n);for(auto& x:w)std::cin>>x;std::cout<<maximum_completed_cycle_block_score(w);}\n\
    \        else if(op==\"CF2050E\"){std::cin>>s>>t>>u;std::cout<<repair_ordered_two_source_interleaving(s,t,u)->changes;}\n\
    \        else if(op==\"CF2069D\"){std::cin>>s;auto q=shortest_interval_shuffle_to_palindrome(s);std::cout<<q->second-q->first;}\n\
    \        else if(op==\"CF2110B\"){std::cin>>s;std::cout<<(count_open_close_erasures_breaking_dyck(s)?\"\
    YES\":\"NO\");}\n        else if(op==\"CF2174A\"){std::cin>>s>>t;std::cout<<least_bag_order_embedding(s,t).value_or(\"\
    Impossible\");}\n        else if(op==\"CF2176B\"){std::cin>>n>>s;std::cout<<*minimum_cyclic_shift_union_price(s);}\n\
    \        else return 3;\n        std::cout<<'\\n';}}\n"
  dependsOn:
  - daily/string/WildcardEmbeddingsAndShuffles.hpp
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: tests/sequence_text2_22_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:30:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_22_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_22_samples.cpp
- /library/tests/sequence_text2_22_samples.cpp.html
title: tests/sequence_text2_22_samples.cpp
---
