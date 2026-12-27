---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/ConstrainedAnagramsAndWordFactorQueries.hpp
    title: "\u5236\u7D04\u4ED8\u304D\u30A2\u30CA\u30B0\u30E9\u30E0\u30FB\u6587\u5B57\
      \u533A\u9593\u3068\u53CD\u5FA9\u306E\u7167\u4F1A"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \    }\n    return ans;\n}\n} // namespace eez::daily\n#line 2 \"tests/sequence_text2_40_samples.cpp\"\
    \n#include <iostream>\nusing namespace eez::daily;using S=std::string;\nint main(int\
    \ argc,char** argv){if(argc!=2)return 2;S op=argv[1],s,t;int tc=1,n,m,q;if(op!=\"\
    CF123A\"&&op!=\"CF1307C\")std::cin>>tc;\nwhile(tc--){\nif(op==\"CF123A\"){std::cin>>s;auto\
    \ p=anagram_equal_on_prime_multiples(s);if(p){auto w=*p;std::sort(w.begin(),w.end());std::sort(s.begin(),s.end());if(w!=s)return\
    \ 4;for(std::size_t d=2;d<=w.size();++d)for(auto i=d;i<=w.size();i+=d)if((*p)[i-1]!=(*p)[d-1])return\
    \ 4;}std::cout<<(p?\"YES\":\"NO\");}\nelse if(op==\"CF1617A\"){std::cin>>s>>t;std::cout<<least_lowercase_anagram_avoiding_abc_permutation(s,t);}\n\
    else if(op==\"CF1898E\"){std::cin>>n>>m>>s>>t;std::cout<<(can_sort_factors_and_erase_to_word(s,t)?\"\
    YES\":\"NO\");}\nelse if(op==\"CF1845C\"){S lo,hi;std::cin>>s>>m>>lo>>hi;std::cout<<(absent_subsequence_with_digit_ranges(s,lo,hi)?\"\
    YES\":\"NO\");}\nelse if(op==\"CF1795A\"){std::cin>>n>>m>>s>>t;std::cout<<(nearest_alternating_tower_split(s,t)?\"\
    YES\":\"NO\");}\nelse if(op==\"CF1706A\"){std::cin>>n>>m;std::vector<std::size_t>\
    \ a(n);for(auto& i:a){std::cin>>i;--i;}std::cout<<lexicographically_mark_mirror_pairs(m,a);}\n\
    else if(op==\"CF1307C\"){std::cin>>s;std::cout<<most_frequent_arithmetic_step_word(s).count;}\n\
    else if(op==\"CF1451B\"){std::cin>>n>>q>>s;GappedFactorEmbeddingIndex ix(s);while(q--){int\
    \ l,r;std::cin>>l>>r;std::cout<<(ix.move_endpoint(l-1,r)?\"YES\":\"NO\")<<' ';}}\n\
    else if(op==\"CF1915D\"){std::cin>>n>>s;auto p=split_cv_cvc_syllables(s);if(!p)return\
    \ 4;std::size_t start=0;for(auto r:*p){if(start)std::cout<<'.';std::cout<<s.substr(start,r-start);start=r;}}\n\
    else if(op==\"CF1984D\"){std::cin>>s;std::cout<<count_repeatable_word_with_neutral_fill(s);}\n\
    else return 3;\nstd::cout<<' ';}}\n"
  code: '#include "../daily/string/ConstrainedAnagramsAndWordFactorQueries.hpp"

    #include <iostream>

    using namespace eez::daily;using S=std::string;

    int main(int argc,char** argv){if(argc!=2)return 2;S op=argv[1],s,t;int tc=1,n,m,q;if(op!="CF123A"&&op!="CF1307C")std::cin>>tc;

    while(tc--){

    if(op=="CF123A"){std::cin>>s;auto p=anagram_equal_on_prime_multiples(s);if(p){auto
    w=*p;std::sort(w.begin(),w.end());std::sort(s.begin(),s.end());if(w!=s)return
    4;for(std::size_t d=2;d<=w.size();++d)for(auto i=d;i<=w.size();i+=d)if((*p)[i-1]!=(*p)[d-1])return
    4;}std::cout<<(p?"YES":"NO");}

    else if(op=="CF1617A"){std::cin>>s>>t;std::cout<<least_lowercase_anagram_avoiding_abc_permutation(s,t);}

    else if(op=="CF1898E"){std::cin>>n>>m>>s>>t;std::cout<<(can_sort_factors_and_erase_to_word(s,t)?"YES":"NO");}

    else if(op=="CF1845C"){S lo,hi;std::cin>>s>>m>>lo>>hi;std::cout<<(absent_subsequence_with_digit_ranges(s,lo,hi)?"YES":"NO");}

    else if(op=="CF1795A"){std::cin>>n>>m>>s>>t;std::cout<<(nearest_alternating_tower_split(s,t)?"YES":"NO");}

    else if(op=="CF1706A"){std::cin>>n>>m;std::vector<std::size_t> a(n);for(auto&
    i:a){std::cin>>i;--i;}std::cout<<lexicographically_mark_mirror_pairs(m,a);}

    else if(op=="CF1307C"){std::cin>>s;std::cout<<most_frequent_arithmetic_step_word(s).count;}

    else if(op=="CF1451B"){std::cin>>n>>q>>s;GappedFactorEmbeddingIndex ix(s);while(q--){int
    l,r;std::cin>>l>>r;std::cout<<(ix.move_endpoint(l-1,r)?"YES":"NO")<<'' '';}}

    else if(op=="CF1915D"){std::cin>>n>>s;auto p=split_cv_cvc_syllables(s);if(!p)return
    4;std::size_t start=0;for(auto r:*p){if(start)std::cout<<''.'';std::cout<<s.substr(start,r-start);start=r;}}

    else if(op=="CF1984D"){std::cin>>s;std::cout<<count_repeatable_word_with_neutral_fill(s);}

    else return 3;

    std::cout<<'' '';}}

    '
  dependsOn:
  - daily/string/ConstrainedAnagramsAndWordFactorQueries.hpp
  isVerificationFile: false
  path: tests/sequence_text2_40_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:13:23+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_40_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_40_samples.cpp
- /library/tests/sequence_text2_40_samples.cpp.html
title: tests/sequence_text2_40_samples.cpp
---
