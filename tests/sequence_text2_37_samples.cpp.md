---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/IntervalAndInventoryWordRepairs.hpp
    title: "\u533A\u9593\u53CD\u8EE2\u30FB\u5728\u5EAB\u306E\u5076\u5947\u30FB\u7834\
      \u68C4\u4E88\u7B97\u3054\u3068\u306E\u8A9E\u7247\u6570"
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
    \ std::pair{i-2,i+1};}return {};\n}\n} // namespace eez::daily\n#line 2 \"tests/sequence_text2_37_samples.cpp\"\
    \n#include <iostream>\nusing namespace eez::daily;using S=std::string;\nint main(int\
    \ argc,char** argv){if(argc!=2)return 2;S op=argv[1],s,t;int n,q,m,k,tc=1;if(op==\"\
    CF1789B\"||op==\"CF2145C\"||op==\"CF2086D\"||op==\"CF2039B\")std::cin>>tc;while(tc--){\n\
    if(op==\"CF1789B\"){std::cin>>n>>s;std::cout<<(nonempty_binary_flip_to_palindrome(s)?\"\
    Yes\":\"No\");}\nelse if(op==\"CF2145C\"){std::cin>>n>>s;auto [l,r]=shortest_erase_to_balance_two_letters(s);std::cout<<(r-l==n?-1:r-l);}\n\
    else if(op==\"CF2086D\"){std::array<int,26>a;for(int& x:a)std::cin>>x;std::cout<<count_anagrams_with_single_parity_per_letter(a);}\n\
    else if(op==\"CF1847D\"){std::cin>>n>>m>>q>>s;std::vector<std::pair<int,int>>\
    \ is(m);for(auto& [l,r]:is){std::cin>>l>>r;--l;}DynamicOrderedIntervalWordMaximum\
    \ ix(s,is);while(q--){std::cin>>k;std::cout<<ix.flip(k-1)<<' ';}}\nelse if(op==\"\
    CF1045I\"){std::cin>>n;std::vector<S>w(n);for(auto& v:w)std::cin>>v;std::cout<<count_pairs_with_palindromic_concatenation_anagrams(w);}\n\
    else if(op==\"CF533E\"){std::cin>>n>>s>>t;std::cout<<common_single_insertion_completions(s,t).size();}\n\
    else if(op==\"CF494B\"){std::cin>>s>>t;std::cout<<count_disjoint_factor_families_containing_literal(s,t);}\n\
    else if(op==\"CF476E\"){std::cin>>s>>t;for(int x:maximum_nonoverlapping_occurrences_by_exact_deletions(s,t))std::cout<<x<<'\
    \ ';}\nelse if(op==\"CF118C\"){std::cin>>n>>k>>s;auto p=least_cost_to_repeat_a_digit(s,k);std::cout<<p->cost<<'\
    \ '<<p->word;}\nelse if(op==\"CF2039B\"){std::cin>>s;auto p=factor_with_even_distinct_substring_count(s);if(p){auto\
    \ w=s.substr(p->first,p->second-p->first);std::set<S>x;for(unsigned l=0;l<w.size();++l)for(auto\
    \ r=l+1;r<=w.size();++r)x.insert(w.substr(l,r-l));if(w.empty()||x.size()%2)return\
    \ 4;}std::cout<<(p?\"YES\":\"NO\");}\nelse return 3;\nstd::cout<<' ';}}\n"
  code: '#include "../daily/string/IntervalAndInventoryWordRepairs.hpp"

    #include <iostream>

    using namespace eez::daily;using S=std::string;

    int main(int argc,char** argv){if(argc!=2)return 2;S op=argv[1],s,t;int n,q,m,k,tc=1;if(op=="CF1789B"||op=="CF2145C"||op=="CF2086D"||op=="CF2039B")std::cin>>tc;while(tc--){

    if(op=="CF1789B"){std::cin>>n>>s;std::cout<<(nonempty_binary_flip_to_palindrome(s)?"Yes":"No");}

    else if(op=="CF2145C"){std::cin>>n>>s;auto [l,r]=shortest_erase_to_balance_two_letters(s);std::cout<<(r-l==n?-1:r-l);}

    else if(op=="CF2086D"){std::array<int,26>a;for(int& x:a)std::cin>>x;std::cout<<count_anagrams_with_single_parity_per_letter(a);}

    else if(op=="CF1847D"){std::cin>>n>>m>>q>>s;std::vector<std::pair<int,int>> is(m);for(auto&
    [l,r]:is){std::cin>>l>>r;--l;}DynamicOrderedIntervalWordMaximum ix(s,is);while(q--){std::cin>>k;std::cout<<ix.flip(k-1)<<''
    '';}}

    else if(op=="CF1045I"){std::cin>>n;std::vector<S>w(n);for(auto& v:w)std::cin>>v;std::cout<<count_pairs_with_palindromic_concatenation_anagrams(w);}

    else if(op=="CF533E"){std::cin>>n>>s>>t;std::cout<<common_single_insertion_completions(s,t).size();}

    else if(op=="CF494B"){std::cin>>s>>t;std::cout<<count_disjoint_factor_families_containing_literal(s,t);}

    else if(op=="CF476E"){std::cin>>s>>t;for(int x:maximum_nonoverlapping_occurrences_by_exact_deletions(s,t))std::cout<<x<<''
    '';}

    else if(op=="CF118C"){std::cin>>n>>k>>s;auto p=least_cost_to_repeat_a_digit(s,k);std::cout<<p->cost<<''
    ''<<p->word;}

    else if(op=="CF2039B"){std::cin>>s;auto p=factor_with_even_distinct_substring_count(s);if(p){auto
    w=s.substr(p->first,p->second-p->first);std::set<S>x;for(unsigned l=0;l<w.size();++l)for(auto
    r=l+1;r<=w.size();++r)x.insert(w.substr(l,r-l));if(w.empty()||x.size()%2)return
    4;}std::cout<<(p?"YES":"NO");}

    else return 3;

    std::cout<<'' '';}}

    '
  dependsOn:
  - daily/string/IntervalAndInventoryWordRepairs.hpp
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: tests/sequence_text2_37_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:13:23+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_37_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_37_samples.cpp
- /library/tests/sequence_text2_37_samples.cpp.html
title: tests/sequence_text2_37_samples.cpp
---
