---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/TandemAndMirrorWordConstructions.hpp
    title: "\u93E1\u6620\u3068\u53CD\u5468\u671F\u30FB\u4E8C\u8A9E\u306E\u5171\u6709\
      \u30FB\u4EA4\u4E92\u8A9E\u7247\u306E\u69CB\u6210"
  - icon: ':heavy_check_mark:'
    path: daily/string/ZAlgorithm.hpp
    title: "\u5404\u4F4D\u7F6E\u3068\u63A5\u982D\u8F9E\u306E\u6700\u9577\u4E00\u81F4\
      \uFF08Z \u30A2\u30EB\u30B4\u30EA\u30BA\u30E0\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/TandemAndMirrorWordConstructions.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/string/TandemAndMirrorWordConstructions.hpp.html\n\
    #line 2 \"daily/string/ZAlgorithm.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ZAlgorithm.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Seq>\nstd::vector<std::size_t> z_algorithm(const Seq& s)\
    \ {\n    const std::size_t n = s.size();\n    std::vector<std::size_t> z(n);\n\
    \    if (!n) return z;\n    z[0] = n;\n    for (std::size_t i = 1, l = 0, r =\
    \ 0; i < n; ++i) {\n        if (i < r) z[i] = std::min(r - i, z[i - l]);\n   \
    \     while (z[i] < n - i && s[z[i]] == s[i + z[i]]) ++z[i];\n        if (i +\
    \ z[i] > r) {\n            l = i;\n            r = i + z[i];\n        }\n    }\n\
    \    return z;\n}\n\n} // namespace eez::daily\n#line 5 \"daily/string/TandemAndMirrorWordConstructions.hpp\"\
    \n#include <array>\n#line 7 \"daily/string/TandemAndMirrorWordConstructions.hpp\"\
    \n#include <cstdint>\n#include <limits>\n#include <optional>\n#include <set>\n\
    #include <stdexcept>\n#include <string>\n#include <string_view>\n#include <utility>\n\
    #line 16 \"daily/string/TandemAndMirrorWordConstructions.hpp\"\nnamespace eez::daily\
    \ {\nstruct TwoOfThreeSuperword{std::string word;int first,second;};\ninline TwoOfThreeSuperword\
    \ bounded_superword_for_two_of_three_binary_words(const std::array<std::string,3>&\
    \ w){\n    auto n=w[0].size();if(n%2)throw std::invalid_argument(\"even length\"\
    );\n    for(auto& s:w)if(s.size()!=n||s.find_first_not_of(\"01\")!=s.npos)throw\
    \ std::invalid_argument(\"equal binary lengths\");\n    for(char c:std::string_view(\"\
    01\"))for(int i=0;i<3;++i)for(int j=i+1;j<3;++j)if(std::size_t(std::count(w[i].begin(),w[i].end(),c))>=n/2&&std::size_t(std::count(w[j].begin(),w[j].end(),c))>=n/2){\n\
    \        auto& a=w[i];auto& b=w[j];std::string s;std::size_t l=0,r=0;while(l<n&&r<n){\n\
    \            if(a[l]==c&&b[r]==c){s+=c;++l;++r;}else if(a[l]!=c)s+=a[l++];else\
    \ s+=b[r++];}\n        s+=a.substr(l);s+=b.substr(r);return {std::move(s),i,j};\n\
    \    }\n    throw std::logic_error(\"majority\");\n}\ninline bool tile_with_prescribed_oriented_digraphs(std::string_view\
    \ s,std::size_t a,std::size_t b,std::size_t ab,std::size_t ba){\n    if(s.find_first_not_of(\"\
    AB\")!=s.npos)throw std::invalid_argument(\"AB\");\n    auto na=std::size_t(std::count(s.begin(),s.end(),'A')),nb=s.size()-na;\n\
    \    if(a>na||ab>na-a||ba!=na-a-ab||b>nb||ab>nb-b||ba!=nb-b-ab)return false;\n\
    \    std::array<std::vector<std::size_t>,2> fixed;std::size_t flex=0;\n    for(std::size_t\
    \ l=0,r;l<s.size();l=r){r=l+1;while(r<s.size()&&s[r-1]!=s[r])++r;auto n=r-l;if(n%2)flex+=n/2;else\
    \ fixed[s[l]=='B'].push_back(n/2);}\n    for(int rev=0;rev<2;++rev){auto& need=rev?ba:ab;auto&\
    \ f=fixed[rev];std::sort(f.begin(),f.end());for(auto v:f){if(need>=v)need-=v;else\
    \ flex+=v-1;}}\n    return ab<=flex&&ba<=flex-ab;\n}\ninline std::optional<std::string>\
    \ avoid_a_literal_in_double_length_dyck_word(std::string_view s){\n    if(s.find_first_not_of(\"\
    ()\")!=s.npos)throw std::invalid_argument(\"brackets\");\n    if(s.size()>std::string{}.max_size()/2)throw\
    \ std::length_error(\"word\");\n    auto n=s.size();std::string t(n,'(');t.append(n,')');if(t.find(s)==t.npos)return\
    \ t;\n    for(std::size_t i=0;i<n;++i){t[2*i]='(';t[2*i+1]=')';}if(t.find(s)==t.npos)return\
    \ t;return {};\n}\ninline std::string least_bidirectional_anagram_ceiling(std::string\
    \ s){\n    std::array<std::size_t,256> f{};for(unsigned char c:s)++f[c];std::string\
    \ left,right;\n    for(int c=0;c<256;++c){auto p=f[c]/2;left.append(p,char(c));right.append(p,char(c));if(f[c]%2==0)continue;\n\
    \        int kinds=0,last=-1;for(int d=c+1;d<256;++d)if(f[d]){++kinds;last=d;}\n\
    \        if(!kinds)left+=char(c);\n        else if(kinds==1){left.append((f[last]+1)/2,char(last));left+=char(c);left.append(f[last]/2,char(last));}\n\
    \        else{for(int d=c+1;d<256;++d)left.append(f[d],char(d));left+=char(c);}\n\
    \        break;\n    }left.append(right.rbegin(),right.rend());return left;\n\
    }\ninline std::string word_with_only_odd_substring_multiplicities(std::size_t\
    \ n){\n    if(n<2)return std::string(n,'a');\n    auto h=n/2;std::string out(h,'a');out+='b';if(n%2)out+='c';out.append(h-1,'a');return\
    \ out;\n}\nstruct WildTandemRange{std::size_t l,r;std::string half;};\ninline\
    \ WildTandemRange longest_wildcard_tandem_factor(std::string_view s,char wild='?',char\
    \ fill='a'){\n    if(wild==fill)throw std::invalid_argument(\"literal fill\");\n\
    \    for(auto d=s.size()/2;d>0;--d){std::size_t run=0;for(std::size_t j=0;j<s.size()-d;++j){\n\
    \        if(s[j]!=s[j+d]&&s[j]!=wild&&s[j+d]!=wild){run=0;continue;}\n       \
    \ if(++run==d){std::size_t l=j+1-d;std::string half;for(auto i=l;i<l+d;++i)half+=s[i]!=wild?s[i]:s[i+d]!=wild?s[i+d]:fill;return\
    \ {l,l+2*d,std::move(half)};}}}\n    return {0,0,\"\"};\n}\ninline std::string\
    \ shortest_period_after_one_substitution(std::string_view s){\n    if(s.empty())return\
    \ {};\n    std::vector<std::size_t> divisors;for(std::size_t d=1;d<=s.size()/d;++d)if(s.size()%d==0){divisors.push_back(d);if(d!=s.size()/d)divisors.push_back(s.size()/d);}\n\
    \    std::sort(divisors.begin(),divisors.end());for(auto d:divisors){for(std::size_t\
    \ block=0;block<std::min<std::size_t>(2,s.size()/d);++block){auto p=s.substr(block*d,d);int\
    \ bad=0;\n            for(std::size_t i=0;i<s.size()&&bad<=1;++i)bad+=s[i]!=p[i%d];\n\
    \            if(bad<=1)return std::string(p);}}\n    throw std::logic_error(\"\
    whole word\");\n}\ninline std::vector<std::size_t> maximum_common_prefix_for_each_partition_count(std::string_view\
    \ s){\n    const auto n=s.size();auto z=z_algorithm(s);std::vector<std::vector<std::size_t>>\
    \ by(n+1);for(std::size_t i=0;i<n;++i)by[z[i]].push_back(i);\n    std::set<std::size_t>\
    \ starts;std::vector<std::size_t> ans(n+1);\n    for(std::size_t len=n;len>0;--len){starts.insert(by[len].begin(),by[len].end());std::size_t\
    \ count=0;\n        for(auto p=starts.begin();p!=starts.end();p=starts.lower_bound(*p+len))++count;\n\
    \        ans[count]=std::max(ans[count],len);}\n    for(auto k=n;k>1;--k)ans[k-1]=std::max(ans[k-1],ans[k]);\n\
    \    return ans;\n}\ninline std::optional<std::size_t> minimum_swaps_to_derange_mirror_pairs(std::string_view\
    \ s){\n    if(s.size()%2)return {};\n    std::array<std::size_t,256> hist{},bad{};std::size_t\
    \ total=0;for(unsigned char c:s)++hist[c];\n    if(*std::max_element(hist.begin(),hist.end())>s.size()/2)return\
    \ {};\n    for(std::size_t i=0;i<s.size()/2;++i)if(s[i]==s[s.size()-1-i]){++bad[static_cast<unsigned\
    \ char>(s[i])];++total;}\n    return std::max((total+1)/2,*std::max_element(bad.begin(),bad.end()));\n\
    }\ninline std::optional<std::string> common_pattern_with_no_more_stars_than_letters(std::string_view\
    \ a,std::string_view b){\n    if(a.find('*')!=a.npos||b.find('*')!=b.npos)throw\
    \ std::invalid_argument(\"literal word\");\n    if(a.empty()||b.empty()){if(a.empty()&&b.empty())return\
    \ std::string{};return {};}\n    if(a.front()==b.front())return std::string(1,a.front())+\"\
    *\";\n    if(a.back()==b.back())return \"*\"+std::string(1,a.back());\n    std::set<std::pair<char,char>>\
    \ pairs;for(std::size_t i=1;i<a.size();++i)pairs.emplace(a[i-1],a[i]);\n    for(std::size_t\
    \ i=1;i<b.size();++i)if(pairs.contains({b[i-1],b[i]}))return \"*\"+std::string(b.substr(i-1,2))+\"\
    *\";\n    return {};\n}\n} // namespace eez::daily\n#line 2 \"tests/sequence_text2_36_samples.cpp\"\
    \n#include <iostream>\n#include <map>\nusing namespace eez::daily;using S=std::string;\n\
    static bool sub(S a,S b){std::size_t j=0;for(char c:b)if(j<a.size()&&a[j]==c)++j;return\
    \ j==a.size();}\nstatic bool match(S p,S w){std::vector<bool> v(w.size()+1);v[0]=true;for(char\
    \ c:p){if(c=='*'){for(unsigned j=1;j<=w.size();++j)v[j]=v[j]||v[j-1];}\n    else{for(auto\
    \ j=w.size();j>0;--j)v[j]=v[j-1]&&w[j-1]==c;v[0]=false;}}return v.back();}\nint\
    \ main(int argc,char** argv){if(argc!=2)return 2;S op=argv[1],s,b;int cases,n,l,r,x,y;std::cin>>cases;while(cases--){\n\
    if(op==\"CF1508A\"){std::array<S,3>w;std::cin>>n>>w[0]>>w[1]>>w[2];auto o=bounded_superword_for_two_of_three_binary_words(w);if(int(o.word.size())>3*n||o.word.find_first_not_of(\"\
    01\")!=s.npos||!sub(w[o.first],o.word)||!sub(w[o.second],o.word)||o.first==o.second)return\
    \ 4;std::cout<<\"OK\";}\nelse if(op==\"CF1685B\"){std::cin>>l>>r>>x>>y>>s;std::cout<<(tile_with_prescribed_oriented_digraphs(s,l,r,x,y)?\"\
    YES\":\"NO\");}\nelse if(op==\"CF1860A\"){std::cin>>s;auto p=avoid_a_literal_in_double_length_dyck_word(s);if(p){int\
    \ bal=0;for(char c:*p){bal+=c=='('?1:-1;if(bal<0)return 4;}if(bal||p->size()!=2*s.size()||p->find(s)!=s.npos)return\
    \ 4;}std::cout<<(p?\"YES\":\"NO\");}\nelse if(op==\"CF1799C\"){std::cin>>s;std::cout<<least_bidirectional_anagram_ceiling(s);}\n\
    else if(op==\"CF1554D\"){std::cin>>n;auto w=word_with_only_odd_substring_multiplicities(n);if(int(w.size())!=n)return\
    \ 4;std::map<S,int> seen;for(int i=0;i<n;++i)for(int j=i+1;j<=n;++j)++seen[w.substr(i,j-i)];for(auto&\
    \ z:seen)if(z.second%2==0)return 4;std::cout<<\"OK\";}\nelse if(op==\"CF1948D\"\
    ){std::cin>>s;auto z=longest_wildcard_tandem_factor(s);std::cout<<z.r-z.l;}\n\
    else if(op==\"CF1950E\"){std::cin>>n>>s;std::cout<<shortest_period_after_one_substitution(s).size();}\n\
    else if(op==\"CF1968G2\"){std::cin>>n>>l>>r>>s;auto a=maximum_common_prefix_for_each_partition_count(s);for(int\
    \ j=l;j<=r;++j)std::cout<<a[j]<<' ';}\nelse if(op==\"CF1822E\"){std::cin>>n>>s;auto\
    \ a=minimum_swaps_to_derange_mirror_pairs(s);std::cout<<(a?int(*a):-1);}\nelse\
    \ if(op==\"CF1796B\"){std::cin>>s>>b;auto p=common_pattern_with_no_more_stars_than_letters(s,b);if(p&&(!match(*p,s)||!match(*p,b)||2*std::size_t(std::count(p->begin(),p->end(),'*'))>p->size()))return\
    \ 4;std::cout<<(p?\"YES\":\"NO\");}\nelse return 3;\nstd::cout<<' ';}}\n"
  code: "#include \"../daily/string/TandemAndMirrorWordConstructions.hpp\"\n#include\
    \ <iostream>\n#include <map>\nusing namespace eez::daily;using S=std::string;\n\
    static bool sub(S a,S b){std::size_t j=0;for(char c:b)if(j<a.size()&&a[j]==c)++j;return\
    \ j==a.size();}\nstatic bool match(S p,S w){std::vector<bool> v(w.size()+1);v[0]=true;for(char\
    \ c:p){if(c=='*'){for(unsigned j=1;j<=w.size();++j)v[j]=v[j]||v[j-1];}\n    else{for(auto\
    \ j=w.size();j>0;--j)v[j]=v[j-1]&&w[j-1]==c;v[0]=false;}}return v.back();}\nint\
    \ main(int argc,char** argv){if(argc!=2)return 2;S op=argv[1],s,b;int cases,n,l,r,x,y;std::cin>>cases;while(cases--){\n\
    if(op==\"CF1508A\"){std::array<S,3>w;std::cin>>n>>w[0]>>w[1]>>w[2];auto o=bounded_superword_for_two_of_three_binary_words(w);if(int(o.word.size())>3*n||o.word.find_first_not_of(\"\
    01\")!=s.npos||!sub(w[o.first],o.word)||!sub(w[o.second],o.word)||o.first==o.second)return\
    \ 4;std::cout<<\"OK\";}\nelse if(op==\"CF1685B\"){std::cin>>l>>r>>x>>y>>s;std::cout<<(tile_with_prescribed_oriented_digraphs(s,l,r,x,y)?\"\
    YES\":\"NO\");}\nelse if(op==\"CF1860A\"){std::cin>>s;auto p=avoid_a_literal_in_double_length_dyck_word(s);if(p){int\
    \ bal=0;for(char c:*p){bal+=c=='('?1:-1;if(bal<0)return 4;}if(bal||p->size()!=2*s.size()||p->find(s)!=s.npos)return\
    \ 4;}std::cout<<(p?\"YES\":\"NO\");}\nelse if(op==\"CF1799C\"){std::cin>>s;std::cout<<least_bidirectional_anagram_ceiling(s);}\n\
    else if(op==\"CF1554D\"){std::cin>>n;auto w=word_with_only_odd_substring_multiplicities(n);if(int(w.size())!=n)return\
    \ 4;std::map<S,int> seen;for(int i=0;i<n;++i)for(int j=i+1;j<=n;++j)++seen[w.substr(i,j-i)];for(auto&\
    \ z:seen)if(z.second%2==0)return 4;std::cout<<\"OK\";}\nelse if(op==\"CF1948D\"\
    ){std::cin>>s;auto z=longest_wildcard_tandem_factor(s);std::cout<<z.r-z.l;}\n\
    else if(op==\"CF1950E\"){std::cin>>n>>s;std::cout<<shortest_period_after_one_substitution(s).size();}\n\
    else if(op==\"CF1968G2\"){std::cin>>n>>l>>r>>s;auto a=maximum_common_prefix_for_each_partition_count(s);for(int\
    \ j=l;j<=r;++j)std::cout<<a[j]<<' ';}\nelse if(op==\"CF1822E\"){std::cin>>n>>s;auto\
    \ a=minimum_swaps_to_derange_mirror_pairs(s);std::cout<<(a?int(*a):-1);}\nelse\
    \ if(op==\"CF1796B\"){std::cin>>s>>b;auto p=common_pattern_with_no_more_stars_than_letters(s,b);if(p&&(!match(*p,s)||!match(*p,b)||2*std::size_t(std::count(p->begin(),p->end(),'*'))>p->size()))return\
    \ 4;std::cout<<(p?\"YES\":\"NO\");}\nelse return 3;\nstd::cout<<' ';}}\n"
  dependsOn:
  - daily/string/TandemAndMirrorWordConstructions.hpp
  - daily/string/ZAlgorithm.hpp
  isVerificationFile: false
  path: tests/sequence_text2_36_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:13:23+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_36_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_36_samples.cpp
- /library/tests/sequence_text2_36_samples.cpp.html
title: tests/sequence_text2_36_samples.cpp
---
