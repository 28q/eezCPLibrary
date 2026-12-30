---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/LetterFrequencyEditProfiles.hpp
    title: "\u6587\u5B57\u983B\u5EA6\u30FB\u540C\u5B57\u9023\u7D9A\u9577\u30FB\u5206\
      \u5272\u3068\u7F6E\u63DB\u306E\u6700\u9069\u5316"
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \ out;\n}\n}\n#line 2 \"tests/sequence_text2_26_samples.cpp\"\n#include <iostream>\n\
    using namespace eez::daily;\nint main(int argc,char**argv){if(argc!=2)return 2;std::string\
    \ op=argv[1],s,t;std::size_t k,x,y,z;\n    if(op==\"LC2272\"){std::cin>>s;auto\
    \ q=maximum_two_present_letter_gap(s);std::cout<<(q?q->gap:0);}\n    else if(op==\"\
    LC2745\"){std::cin>>x>>y>>z;std::cout<<longest_triple_free_block_word(x,y,z).word.size();}\n\
    \    else if(op==\"LC3031\"){std::cin>>s>>k;std::cout<<RevertByBlockChopIndex(s).minimum(k);}\n\
    \    else if(op==\"LC3039\"){std::cin>>s;std::cout<<first_each_letter_erasure_rounds(s).final_nonempty;}\n\
    \    else if(op==\"LC3081\"){std::cin>>s;std::cout<<least_filling_with_minimum_equal_pairs(s);}\n\
    \    else if(op==\"LC3137\"){std::cin>>s>>k;std::cout<<minimum_aligned_copies_to_periodic(s,k).overwrite.size();}\n\
    \    else if(op==\"LC3144\"){std::cin>>s;std::cout<<minimum_uniform_frequency_parts(s).size();}\n\
    \    else if(op==\"LC3316\"){std::cin>>s>>t>>k;std::vector<std::size_t> p(k);for(auto&\
    \ v:p)std::cin>>v;std::cout<<*maximum_removable_designated_letters(s,t,p);}\n\
    \    else if(op==\"LC3333\"){std::cin>>s>>k;std::cout<<count_long_press_sources_with_length_floor(s,k);}\n\
    \    else if(op==\"LC3412\"){std::cin>>s;std::cout<<pair_with_latest_unmarked_mirror(s).score;}\n\
    \    else return 3;}\n"
  code: "#include \"../daily/string/LetterFrequencyEditProfiles.hpp\"\n#include <iostream>\n\
    using namespace eez::daily;\nint main(int argc,char**argv){if(argc!=2)return 2;std::string\
    \ op=argv[1],s,t;std::size_t k,x,y,z;\n    if(op==\"LC2272\"){std::cin>>s;auto\
    \ q=maximum_two_present_letter_gap(s);std::cout<<(q?q->gap:0);}\n    else if(op==\"\
    LC2745\"){std::cin>>x>>y>>z;std::cout<<longest_triple_free_block_word(x,y,z).word.size();}\n\
    \    else if(op==\"LC3031\"){std::cin>>s>>k;std::cout<<RevertByBlockChopIndex(s).minimum(k);}\n\
    \    else if(op==\"LC3039\"){std::cin>>s;std::cout<<first_each_letter_erasure_rounds(s).final_nonempty;}\n\
    \    else if(op==\"LC3081\"){std::cin>>s;std::cout<<least_filling_with_minimum_equal_pairs(s);}\n\
    \    else if(op==\"LC3137\"){std::cin>>s>>k;std::cout<<minimum_aligned_copies_to_periodic(s,k).overwrite.size();}\n\
    \    else if(op==\"LC3144\"){std::cin>>s;std::cout<<minimum_uniform_frequency_parts(s).size();}\n\
    \    else if(op==\"LC3316\"){std::cin>>s>>t>>k;std::vector<std::size_t> p(k);for(auto&\
    \ v:p)std::cin>>v;std::cout<<*maximum_removable_designated_letters(s,t,p);}\n\
    \    else if(op==\"LC3333\"){std::cin>>s>>k;std::cout<<count_long_press_sources_with_length_floor(s,k);}\n\
    \    else if(op==\"LC3412\"){std::cin>>s;std::cout<<pair_with_latest_unmarked_mirror(s).score;}\n\
    \    else return 3;}\n"
  dependsOn:
  - daily/string/LetterFrequencyEditProfiles.hpp
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: tests/sequence_text2_26_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:25:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_26_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_26_samples.cpp
- /library/tests/sequence_text2_26_samples.cpp.html
title: tests/sequence_text2_26_samples.cpp
---
