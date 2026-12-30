---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_26.cpp
    title: tests/sequence_text2_26.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_26_samples.cpp
    title: tests/sequence_text2_26_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/LetterFrequencyEditProfiles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/LetterFrequencyEditProfiles.hpp
  bundledCode: "#line 2 \"daily/string/LetterFrequencyEditProfiles.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/LetterFrequencyEditProfiles.hpp.html\n\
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
    #line 4 \"daily/string/LetterFrequencyEditProfiles.hpp\"\n#include <algorithm>\n\
    #include <array>\n#line 7 \"daily/string/LetterFrequencyEditProfiles.hpp\"\n#include\
    \ <cstdint>\n#include <limits>\n#include <map>\n#include <optional>\n#include\
    \ <stdexcept>\n#include <string>\n#include <string_view>\n#include <utility>\n\
    #line 16 \"daily/string/LetterFrequencyEditProfiles.hpp\"\nnamespace eez::daily\
    \ {\nstruct PairFrequencyVariance {std::size_t gap,l,r;char frequent,rare;};\n\
    inline std::optional<PairFrequencyVariance> maximum_two_present_letter_gap(std::string_view\
    \ s){\n    if(s.size()>std::size_t(std::numeric_limits<std::int64_t>::max()/2))throw\
    \ std::length_error(\"word\");\n    std::array<std::size_t,26> cnt{};for(char\
    \ c:s){if(c<'a'||c>'z')throw std::invalid_argument(\"lowercase word\");++cnt[c-'a'];}\n\
    \    std::optional<PairFrequencyVariance> best;std::vector<std::int64_t> p(s.size()+1);\n\
    \    for(int a=0;a<26;++a)for(int b=0;b<26;++b)if(a!=b&&cnt[a]&&cnt[b]){\n   \
    \     std::size_t lasta=0,lastb=0,pos=0,left=0;std::int64_t low=std::numeric_limits<std::int64_t>::max();\n\
    \        for(std::size_t i=0;i<s.size();++i){int c=s[i]-'a';p[i+1]=p[i]+(c==a)-(c==b);if(c==a)lasta=i+1;if(c==b)lastb=i+1;\n\
    \            while(pos<std::min(lasta,lastb)){if(p[pos]<low){low=p[pos];left=pos;}++pos;}\n\
    \            if(pos&&p[i+1]>=low){auto gap=std::size_t(p[i+1]-low);if(!best||gap>best->gap)best=PairFrequencyVariance{gap,left,i+1,char('a'+a),char('a'+b)};}}}\n\
    \    return best;\n}\nstruct DoubleLetterBlockPlan {std::size_t aa,bb,ab;std::string\
    \ word;};\ninline DoubleLetterBlockPlan longest_triple_free_block_word(std::size_t\
    \ x,std::size_t y,std::size_t z){\n    auto m=std::min(x,y);DoubleLetterBlockPlan\
    \ plan{m+(x>y),m+(y>x),z,{}};\n    if(y>x)plan.word+=\"BB\";\n    if(x>=y){for(std::size_t\
    \ i=0;i<z;++i)plan.word+=\"AB\";}\n    for(std::size_t i=0;i<m;++i)plan.word+=\"\
    AABB\";\n    if(x>y)plan.word+=\"AA\";\n    if(y>x){for(std::size_t i=0;i<z;++i)plan.word+=\"\
    AB\";}\n    return plan;\n}\nclass RevertByBlockChopIndex {\n    std::vector<std::size_t>\
    \ ans_;\npublic:\n    explicit RevertByBlockChopIndex(std::string_view s):ans_(s.size()+1){auto\
    \ n=s.size();if(!n)return;auto pi=prefix_function(s);std::vector<bool> ok(n);\n\
    \        for(auto b=pi.back();b;b=pi[b-1])ok[n-b]=true;\n        for(std::size_t\
    \ k=1;k<=n;++k){auto steps=n/k+(n%k!=0);\n            for(std::size_t d=k;d<n;){if(ok[d]){steps=d/k;break;}if(n-d<=k)break;d+=k;}ans_[k]=steps;}}\n\
    \    std::size_t minimum(std::size_t k)const{if(!k||k>=ans_.size())throw std::out_of_range(\"\
    positive block <= word length\");return ans_[k];}\n};\nstruct FirstOfEachErasureRounds\
    \ {std::vector<std::size_t> deleted_in;std::size_t rounds;std::string final_nonempty;};\n\
    inline FirstOfEachErasureRounds first_each_letter_erasure_rounds(std::string_view\
    \ s){\n    std::array<std::size_t,256> seen{};FirstOfEachErasureRounds plan{{},0,{}};plan.deleted_in.reserve(s.size());for(unsigned\
    \ char c:s){auto n=++seen[c];plan.deleted_in.push_back(n);plan.rounds=std::max(plan.rounds,n);}\n\
    \    for(std::size_t i=0;i<s.size();++i)if(plan.deleted_in[i]==plan.rounds)plan.final_nonempty+=s[i];\n\
    \    return plan;\n}\ninline std::string least_filling_with_minimum_equal_pairs(std::string\
    \ s){\n    std::array<std::size_t,26> cnt{},add{};std::size_t holes=0;for(char\
    \ c:s){if(c=='?')++holes;else if(c>='a'&&c<='z')++cnt[c-'a'];else throw std::invalid_argument(\"\
    lowercase or wildcard\");}\n    for(std::size_t i=0;i<holes;++i){auto x=std::min_element(cnt.begin(),cnt.end())-cnt.begin();++cnt[x];++add[x];}\n\
    \    int x=0;for(char& c:s)if(c=='?'){while(!add[x])++x;c=char('a'+x);--add[x];}return\
    \ s;\n}\nstruct PeriodicWholeBlockCopies {std::size_t source;std::vector<std::size_t>\
    \ overwrite;};\ninline PeriodicWholeBlockCopies minimum_aligned_copies_to_periodic(std::string_view\
    \ s,std::size_t k){\n    if(!k||s.size()%k)throw std::invalid_argument(\"positive\
    \ block divides length\");\n    PeriodicWholeBlockCopies plan{0,{}};if(s.empty())return\
    \ plan;\n    std::map<std::string_view,std::pair<std::size_t,std::size_t>> freq;for(std::size_t\
    \ i=0;i<s.size();i+=k){auto [it,newly]=freq.try_emplace(s.substr(i,k),std::pair<std::size_t,std::size_t>{0,i/k});(void)newly;++it->second.first;}\n\
    \    auto best=freq.begin();for(auto it=freq.begin();it!=freq.end();++it)if(it->second.first>best->second.first)best=it;\n\
    \    plan.source=best->second.second;for(std::size_t i=0;i<s.size();i+=k)if(s.substr(i,k)!=best->first)plan.overwrite.push_back(i/k);return\
    \ plan;\n}\ninline std::vector<std::pair<std::size_t,std::size_t>> minimum_uniform_frequency_parts(std::string_view\
    \ s){\n    auto n=s.size();std::vector<std::size_t> dp(n+1,n+1),prev(n+1);dp[0]=0;for(std::size_t\
    \ r=1;r<=n;++r){std::array<std::size_t,256> f{};std::size_t distinct=0,high=0;\n\
    \        for(std::size_t l=r;l-- >0;){auto& v=f[static_cast<unsigned char>(s[l])];if(!v)++distinct;high=std::max(high,++v);\n\
    \            if((r-l)%high==0&&(r-l)/high==distinct&&dp[l]+1<dp[r]){dp[r]=dp[l]+1;prev[r]=l;}}}\n\
    \    std::vector<std::pair<std::size_t,std::size_t>> out;for(auto r=n;r;r=prev[r])out.emplace_back(prev[r],r);std::reverse(out.begin(),out.end());return\
    \ out;\n}\ninline std::optional<std::size_t> maximum_removable_designated_letters(std::string_view\
    \ s,std::string_view t,const std::vector<std::size_t>& allowed){\n    std::vector<bool>\
    \ paid(s.size());for(auto i:allowed){if(i>=s.size()||paid[i])throw std::invalid_argument(\"\
    distinct allowed positions\");paid[i]=true;}\n    auto inf=s.size()+1;std::vector<std::size_t>\
    \ dp(t.size()+1,inf);dp[0]=0;\n    for(std::size_t i=0;i<s.size();++i)for(std::size_t\
    \ j=std::min(i+1,t.size());j;--j)if(s[i]==t[j-1]&&dp[j-1]<inf)dp[j]=std::min(dp[j],dp[j-1]+paid[i]);\n\
    \    if(dp.back()==inf)return {};\n    return allowed.size()-dp.back();\n}\ninline\
    \ std::uint32_t count_long_press_sources_with_length_floor(std::string_view s,std::size_t\
    \ floor,std::uint32_t mod=1000000007){\n    if(!mod)throw std::invalid_argument(\"\
    positive modulus\");\n    if(floor>s.size())return 0;\n    std::uint64_t total=1%mod;std::vector<std::size_t>\
    \ sizes;for(std::size_t i=0;i<s.size();){auto j=i+1;while(j<s.size()&&s[j]==s[i])++j;sizes.push_back(j-i);total=total*((j-i)%mod)%mod;i=j;}\n\
    \    if(floor<=sizes.size())return std::uint32_t(total);\n    auto limit=floor-sizes.size();std::vector<std::uint32_t>\
    \ dp(limit);dp[0]=1%mod;\n    for(auto extent:sizes){if(extent==1)continue;std::vector<std::uint32_t>\
    \ row(limit);std::uint64_t window=0;for(std::size_t i=0;i<limit;++i){\n      \
    \      window=(window+dp[i]+mod-(i>=extent?dp[i-extent]:0))%mod;row[i]=std::uint32_t(window);}dp.swap(row);}\n\
    \    for(auto x:dp)total=(total+mod-x)%mod;\n    return std::uint32_t(total);\n\
    }\nstruct NearestMirrorPairScore {std::uint64_t score;std::vector<std::pair<std::size_t,std::size_t>>\
    \ pairs;};\ninline NearestMirrorPairScore pair_with_latest_unmarked_mirror(std::string_view\
    \ s){\n    std::array<std::vector<std::size_t>,26> pending;NearestMirrorPairScore\
    \ out{0,{}};for(std::size_t i=0;i<s.size();++i){char c=s[i];if(c<'a'||c>'z')throw\
    \ std::invalid_argument(\"lowercase word\");\n        auto& q=pending['z'-c];if(q.empty())pending[c-'a'].push_back(i);else{auto\
    \ j=q.back();q.pop_back();auto d=i-j;if(d>std::numeric_limits<std::uint64_t>::max()-out.score)throw\
    \ std::overflow_error(\"mirror score\");\n            out.score+=d;out.pairs.emplace_back(j,i);}}return\
    \ out;\n}\n}\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/LetterFrequencyEditProfiles.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/LetterFrequencyEditProfiles.hpp.html\n\
    #include \"PrefixFunction.hpp\"\n#include <algorithm>\n#include <array>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <map>\n#include <optional>\n\
    #include <stdexcept>\n#include <string>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\nnamespace eez::daily {\nstruct PairFrequencyVariance {std::size_t\
    \ gap,l,r;char frequent,rare;};\ninline std::optional<PairFrequencyVariance> maximum_two_present_letter_gap(std::string_view\
    \ s){\n    if(s.size()>std::size_t(std::numeric_limits<std::int64_t>::max()/2))throw\
    \ std::length_error(\"word\");\n    std::array<std::size_t,26> cnt{};for(char\
    \ c:s){if(c<'a'||c>'z')throw std::invalid_argument(\"lowercase word\");++cnt[c-'a'];}\n\
    \    std::optional<PairFrequencyVariance> best;std::vector<std::int64_t> p(s.size()+1);\n\
    \    for(int a=0;a<26;++a)for(int b=0;b<26;++b)if(a!=b&&cnt[a]&&cnt[b]){\n   \
    \     std::size_t lasta=0,lastb=0,pos=0,left=0;std::int64_t low=std::numeric_limits<std::int64_t>::max();\n\
    \        for(std::size_t i=0;i<s.size();++i){int c=s[i]-'a';p[i+1]=p[i]+(c==a)-(c==b);if(c==a)lasta=i+1;if(c==b)lastb=i+1;\n\
    \            while(pos<std::min(lasta,lastb)){if(p[pos]<low){low=p[pos];left=pos;}++pos;}\n\
    \            if(pos&&p[i+1]>=low){auto gap=std::size_t(p[i+1]-low);if(!best||gap>best->gap)best=PairFrequencyVariance{gap,left,i+1,char('a'+a),char('a'+b)};}}}\n\
    \    return best;\n}\nstruct DoubleLetterBlockPlan {std::size_t aa,bb,ab;std::string\
    \ word;};\ninline DoubleLetterBlockPlan longest_triple_free_block_word(std::size_t\
    \ x,std::size_t y,std::size_t z){\n    auto m=std::min(x,y);DoubleLetterBlockPlan\
    \ plan{m+(x>y),m+(y>x),z,{}};\n    if(y>x)plan.word+=\"BB\";\n    if(x>=y){for(std::size_t\
    \ i=0;i<z;++i)plan.word+=\"AB\";}\n    for(std::size_t i=0;i<m;++i)plan.word+=\"\
    AABB\";\n    if(x>y)plan.word+=\"AA\";\n    if(y>x){for(std::size_t i=0;i<z;++i)plan.word+=\"\
    AB\";}\n    return plan;\n}\nclass RevertByBlockChopIndex {\n    std::vector<std::size_t>\
    \ ans_;\npublic:\n    explicit RevertByBlockChopIndex(std::string_view s):ans_(s.size()+1){auto\
    \ n=s.size();if(!n)return;auto pi=prefix_function(s);std::vector<bool> ok(n);\n\
    \        for(auto b=pi.back();b;b=pi[b-1])ok[n-b]=true;\n        for(std::size_t\
    \ k=1;k<=n;++k){auto steps=n/k+(n%k!=0);\n            for(std::size_t d=k;d<n;){if(ok[d]){steps=d/k;break;}if(n-d<=k)break;d+=k;}ans_[k]=steps;}}\n\
    \    std::size_t minimum(std::size_t k)const{if(!k||k>=ans_.size())throw std::out_of_range(\"\
    positive block <= word length\");return ans_[k];}\n};\nstruct FirstOfEachErasureRounds\
    \ {std::vector<std::size_t> deleted_in;std::size_t rounds;std::string final_nonempty;};\n\
    inline FirstOfEachErasureRounds first_each_letter_erasure_rounds(std::string_view\
    \ s){\n    std::array<std::size_t,256> seen{};FirstOfEachErasureRounds plan{{},0,{}};plan.deleted_in.reserve(s.size());for(unsigned\
    \ char c:s){auto n=++seen[c];plan.deleted_in.push_back(n);plan.rounds=std::max(plan.rounds,n);}\n\
    \    for(std::size_t i=0;i<s.size();++i)if(plan.deleted_in[i]==plan.rounds)plan.final_nonempty+=s[i];\n\
    \    return plan;\n}\ninline std::string least_filling_with_minimum_equal_pairs(std::string\
    \ s){\n    std::array<std::size_t,26> cnt{},add{};std::size_t holes=0;for(char\
    \ c:s){if(c=='?')++holes;else if(c>='a'&&c<='z')++cnt[c-'a'];else throw std::invalid_argument(\"\
    lowercase or wildcard\");}\n    for(std::size_t i=0;i<holes;++i){auto x=std::min_element(cnt.begin(),cnt.end())-cnt.begin();++cnt[x];++add[x];}\n\
    \    int x=0;for(char& c:s)if(c=='?'){while(!add[x])++x;c=char('a'+x);--add[x];}return\
    \ s;\n}\nstruct PeriodicWholeBlockCopies {std::size_t source;std::vector<std::size_t>\
    \ overwrite;};\ninline PeriodicWholeBlockCopies minimum_aligned_copies_to_periodic(std::string_view\
    \ s,std::size_t k){\n    if(!k||s.size()%k)throw std::invalid_argument(\"positive\
    \ block divides length\");\n    PeriodicWholeBlockCopies plan{0,{}};if(s.empty())return\
    \ plan;\n    std::map<std::string_view,std::pair<std::size_t,std::size_t>> freq;for(std::size_t\
    \ i=0;i<s.size();i+=k){auto [it,newly]=freq.try_emplace(s.substr(i,k),std::pair<std::size_t,std::size_t>{0,i/k});(void)newly;++it->second.first;}\n\
    \    auto best=freq.begin();for(auto it=freq.begin();it!=freq.end();++it)if(it->second.first>best->second.first)best=it;\n\
    \    plan.source=best->second.second;for(std::size_t i=0;i<s.size();i+=k)if(s.substr(i,k)!=best->first)plan.overwrite.push_back(i/k);return\
    \ plan;\n}\ninline std::vector<std::pair<std::size_t,std::size_t>> minimum_uniform_frequency_parts(std::string_view\
    \ s){\n    auto n=s.size();std::vector<std::size_t> dp(n+1,n+1),prev(n+1);dp[0]=0;for(std::size_t\
    \ r=1;r<=n;++r){std::array<std::size_t,256> f{};std::size_t distinct=0,high=0;\n\
    \        for(std::size_t l=r;l-- >0;){auto& v=f[static_cast<unsigned char>(s[l])];if(!v)++distinct;high=std::max(high,++v);\n\
    \            if((r-l)%high==0&&(r-l)/high==distinct&&dp[l]+1<dp[r]){dp[r]=dp[l]+1;prev[r]=l;}}}\n\
    \    std::vector<std::pair<std::size_t,std::size_t>> out;for(auto r=n;r;r=prev[r])out.emplace_back(prev[r],r);std::reverse(out.begin(),out.end());return\
    \ out;\n}\ninline std::optional<std::size_t> maximum_removable_designated_letters(std::string_view\
    \ s,std::string_view t,const std::vector<std::size_t>& allowed){\n    std::vector<bool>\
    \ paid(s.size());for(auto i:allowed){if(i>=s.size()||paid[i])throw std::invalid_argument(\"\
    distinct allowed positions\");paid[i]=true;}\n    auto inf=s.size()+1;std::vector<std::size_t>\
    \ dp(t.size()+1,inf);dp[0]=0;\n    for(std::size_t i=0;i<s.size();++i)for(std::size_t\
    \ j=std::min(i+1,t.size());j;--j)if(s[i]==t[j-1]&&dp[j-1]<inf)dp[j]=std::min(dp[j],dp[j-1]+paid[i]);\n\
    \    if(dp.back()==inf)return {};\n    return allowed.size()-dp.back();\n}\ninline\
    \ std::uint32_t count_long_press_sources_with_length_floor(std::string_view s,std::size_t\
    \ floor,std::uint32_t mod=1000000007){\n    if(!mod)throw std::invalid_argument(\"\
    positive modulus\");\n    if(floor>s.size())return 0;\n    std::uint64_t total=1%mod;std::vector<std::size_t>\
    \ sizes;for(std::size_t i=0;i<s.size();){auto j=i+1;while(j<s.size()&&s[j]==s[i])++j;sizes.push_back(j-i);total=total*((j-i)%mod)%mod;i=j;}\n\
    \    if(floor<=sizes.size())return std::uint32_t(total);\n    auto limit=floor-sizes.size();std::vector<std::uint32_t>\
    \ dp(limit);dp[0]=1%mod;\n    for(auto extent:sizes){if(extent==1)continue;std::vector<std::uint32_t>\
    \ row(limit);std::uint64_t window=0;for(std::size_t i=0;i<limit;++i){\n      \
    \      window=(window+dp[i]+mod-(i>=extent?dp[i-extent]:0))%mod;row[i]=std::uint32_t(window);}dp.swap(row);}\n\
    \    for(auto x:dp)total=(total+mod-x)%mod;\n    return std::uint32_t(total);\n\
    }\nstruct NearestMirrorPairScore {std::uint64_t score;std::vector<std::pair<std::size_t,std::size_t>>\
    \ pairs;};\ninline NearestMirrorPairScore pair_with_latest_unmarked_mirror(std::string_view\
    \ s){\n    std::array<std::vector<std::size_t>,26> pending;NearestMirrorPairScore\
    \ out{0,{}};for(std::size_t i=0;i<s.size();++i){char c=s[i];if(c<'a'||c>'z')throw\
    \ std::invalid_argument(\"lowercase word\");\n        auto& q=pending['z'-c];if(q.empty())pending[c-'a'].push_back(i);else{auto\
    \ j=q.back();q.pop_back();auto d=i-j;if(d>std::numeric_limits<std::uint64_t>::max()-out.score)throw\
    \ std::overflow_error(\"mirror score\");\n            out.score+=d;out.pairs.emplace_back(j,i);}}return\
    \ out;\n}\n}\n"
  dependsOn:
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: daily/string/LetterFrequencyEditProfiles.hpp
  requiredBy:
  - tests/sequence_text2_26_samples.cpp
  - tests/sequence_text2_26.cpp
  timestamp: '2026-12-27 17:25:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/LetterFrequencyEditProfiles.hpp
layout: document
title: "\u6587\u5B57\u983B\u5EA6\u30FB\u540C\u5B57\u9023\u7D9A\u9577\u30FB\u5206\u5272\
  \u3068\u7F6E\u63DB\u306E\u6700\u9069\u5316"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-largest-gap-of-two-present-letter-frequencies"></a>

## 区間にともに現れる2字の個数差を最大化する

英小文字列から連続部分語と相異なる2字を選ぶ。両字がその部分語に現れるという条件で個数差の最大値を求める。

- **API:** `maximum_two_present_letter_gap(s)`。他の文字の存在は差に影響しない。
- **根拠:** 順序付き文字対を固定して出現を+1と−1にする。右端までに両字が入る左端の上限は両者の直近位置の小さい方。そこまでの累積値の最小を保持すると最大差となる左端を復元できる。
- **計算量:** 異字数 $D$ で $O(D^2N+26^2)$ 時間、$O(N)$ 空間。

<a id="text-three-double-block-inventory-no-triples"></a>

## AA・BB・AB の個数上限で AAA・BBB を含まない最長連結列

AA・BB・ABの各在庫に対し、任意個の片を連結しAAAもBBBも含まない最長語を求める。

- **API:** `longest_triple_free_block_word(x,y,z)`。片の内部は反転できない。
- **根拠:** AAが末尾でないなら直後はBBしか選べず、先頭でないBBの直前もAAに限る。従ってAAとBBの使用量差は高々1。それらを対で繰り返して多い側を両端のどちらかに1つ足し、ABの全在庫も適切な端に置けば達成できる。
- **計算量:** 結果長 $L$ に対し $O(L)$ 時間、結果以外 $O(1)$ 空間。

<a id="text-block-chop-append-original-word-return"></a>

## 先頭の固定幅を捨て同じ幅を追記して元の語に戻す

各手で先頭 $k$ 字を消し末尾に任意の $k$ 字を追加する。元の語に戻るまでの正の最少手数を全ての幅について求める。

- **API:** `RevertByBlockChopIndex(s); minimum(k)`。$1\le k\le N$。追記内容を全て列挙する必要はない。
- **根拠:** 合計切除長が $d<N$ なら残った接尾辞と同じ長さの接頭辞が一致することが必要十分。そのような $d$ を接頭辞関数から印し、各幅の倍数で最初に一致するものを探す。全て切除できる手数は常に可能。
- **計算量:** 全幅の構築 $O(N\log N)$ 時間、$O(N)$ 空間。1照会 $O(1)$。

<a id="text-erase-first-of-each-symbol-round-profile"></a>

## 各文字の最左出現の一斉削除による各位置の削除操作番号

文字列に対し、各操作で残存する各文字の最左出現を同時に削除する。各元位置が何回目に削除されるかと最後の非空文字列を求める。

- **API:** `first_each_letter_erasure_rounds(s)`。空語の回数は0。各非空ラウンドを1から数える。
- **根拠:** ある文字の左から $j$ 個目は、前の $j-1$ 個が消えて初めて選ばれる。従って元位置順の出現順位が消滅時刻に等しく、最大時刻を持つ位置を元の順に読むと最後の語になる。
- **計算量:** $O(N)$ 時間、結果以外 $O(256)$ 空間。

<a id="text-fill-holes-to-minimize-equal-letter-pairs"></a>

## 等しい文字の位置対を最少にする辞書順最小の穴埋めを求める

英小文字と疑問符の語に対し、全ての穴を英小文字に変え、同じ字の位置対の総数を最小化し、同点なら辞書順最小語を求める。

- **API:** `least_filling_with_minimum_equal_pairs(s)`。元からある字は変更しない。
- **根拠:** 現在 $f$ 個ある字を足す増分は $f$。各字の増分列は単調なので、その時点で最小の増分から選ぶ。同じ増分なら若い字を選んでから、追加した全字を昇順に穴へ割り当てれば辞書順も最小になる。
- **計算量:** 穴数 $H$ に対し $O(N+26H)$ 時間。入力・結果以外 $O(26)$ 空間。

<a id="text-overwrite-aligned-blocks-to-periodic"></a>

## 固定長ブロックの相互コピーで全ブロックを等しくする最小操作回数

長さが $k$ の倍数の語を $k$ 字ずつ区切る。一つのブロックを別のブロックの内容で上書きし、全ブロックを等しくする最少手順を求める。

- **API:** `minimum_aligned_copies_to_periodic(s,k)`。添字は文字位置でなく0始まりブロック番号。空語の書込先は空。
- **根拠:** 最終ブロックは既存種類のどれか。既存の同一片は変えず、それ以外を1回ずつその片から上書きすればよい。よって最多出現のブロックを残し、同数なら辞書順で決める。
- **計算量:** ブロック数 $B=N/k$ で $O(N\log(B+1))$ 時間、$O(B)$ 空間（文字列を複製しない）。

<a id="text-minimum-histogram-flat-substring-partition"></a>

## 区間内の正の文字頻度が全て等しい最小連続分割

語に対し、片内に出た文字が全て同じ回数ずつ現れるような非空連続片に切り分ける最少片数を求める。

- **API:** `minimum_uniform_frequency_parts(s)`。現れない字は頻度比較から除外。空語は0片。
- **根拠:** 右端を固定し左へ伸ばして異字数・最大頻度を更新する。長さが異字数と最大頻度の積に等しいときに限り、全ての正頻度が最大値と一致する。有効区間で終わるDPの最少遷移を採る。
- **計算量:** $O(N^2+256N)$ 時間、$O(N+256)$ 空間。

<a id="text-delete-designated-positions-keep-subsequence"></a>

## 指定位置の任意部分集合を消して目標部分列を保つ最大削除数を求める

元語・目標語・削除を許す位置集合に対し、目標を部分列として残すように消せる指定位置の最大個数を求める。

- **API:** `maximum_removable_designated_letters(s,t,allowed)`。位置は一意。削除順序の指定はない。
- **根拠:** 削除する以外の指定位置は目標の埋込みに使われる分だけあればよい。各目標接頭辞を元語に埋めるときに消費する指定位置数の最少をDPで求め、指定位置総数から引く。
- **計算量:** $O(NM+N+M)$ 時間、$O(N+M)$ 空間。

<a id="text-length-filtered-long-press-source-count"></a>

## 各極大同字区間を短縮して得られる長さ下限付き相異なる文字列数

同じ文字の連続入力がそれぞれ1回以上に伸びて得られた語と下限 $K$ に対し、伸長前として可能な長さ $K$ 以上の異なる語の数を求める。

- **API:** `count_long_press_sources_with_length_floor(s,k,mod)`。長押し履歴でなく異なる元語のみを計数。法は正のuint32。
- **根拠:** 各元ラン長は対応する観測ラン長 $g$ に対し1から $g$ まで。全組合せ数から短いものを引く。各ランに1字割り当てた残りの追加数をDPとし、上限つき和をスライド窓で更新する。
- **計算量:** ラン数 $R$ として $O(N+R\max(0,K-R))$ 時間、$O(R+\max(0,K-R))$ 空間。

<a id="text-latest-unused-alphabet-mirror-pair-score"></a>

## アルファベット逆順対応文字の最も近い未使用先行位置との距離和

英小文字列を左から読み、各字のa↔z型の鏡文字が左に未使用であれば最も近い位置と組にする。得点として組の位置差の総和を求める。

- **API:** `pair_with_latest_unmarked_mirror(s)`。得点はuint64、超過時は例外。距離最大となる自由マッチングではない。
- **根拠:** 字ごとに未使用位置をスタックへ積む。鏡文字のスタック末尾が選ぶべき直近位置で、ペア成立時は双方を以後未使用集合に入れない。
- **計算量:** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/string/LetterFrequencyEditProfiles.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(maximum_two_present_letter_gap("aababbb")->gap==3);
    assert(longest_triple_free_block_word(2,5,1).word.size()==12);
    assert(RevertByBlockChopIndex("abacaba").minimum(3)==2);
    assert(first_each_letter_erasure_rounds("aabcbbca").final_nonempty=="ba");
    assert(least_filling_with_minimum_equal_pairs("a?a?")=="abac");
    assert(minimum_aligned_copies_to_periodic("leetcodeleet",4).overwrite.size()==1);
    assert(minimum_uniform_frequency_parts("fabccddg").size()==3);
    assert(maximum_removable_designated_letters("abbaa","aba",{0,1,2})==1);
    assert(count_long_press_sources_with_length_floor("aabbccdd",7)==5);
    assert(pair_with_latest_unmarked_mirror("aczzx").score==5);
}
~~~
