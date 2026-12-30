---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/WordQuotaRepairsAndBlockStatistics.hpp
    title: "\u4E00\u4EA4\u63DB\u30FB\u90E8\u5206\u6587\u5B57\u5217\u306E\u983B\u5EA6\
      \u5236\u7D04\u30FB\u6587\u5B57\u5217\u69CB\u6210"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \ del+std::max(missing,replace);\n}\n} // namespace eez::daily\n#line 2 \"tests/sequence_text2_42_samples.cpp\"\
    \n#include <iostream>\nusing namespace eez::daily;using S=std::string;\nint main(int\
    \ argc,char**argv){if(argc!=2)return 2;S op=argv[1],s;int n,k;\nif(op==\"LC3900\"\
    ){std::cin>>s;auto p=longest_balanced_factor_after_one_swap(s);std::cout<<p.r-p.l;}\n\
    else if(op==\"LC4091\"){std::cin>>s;std::cout<<count_adjacent_factor_pairs_with_equal_diversities(s);}\n\
    else if(op==\"LC2484\"){std::cin>>s;std::cout<<count_five_digit_palindrome_extractions(s);}\n\
    else if(op==\"LC2734\"){std::cin>>s;auto [l,r]=*least_word_predecessor_interval(s);for(auto\
    \ i=l;i<r;++i)s[i]=(s[i]=='a'?'z':char(s[i]-1));std::cout<<s;}\nelse if(op==\"\
    LC3799\"){std::cin>>n;std::vector<S> words(n);for(auto& w:words)std::cin>>w;enumerate_distinct_word_rims(words,[&](auto\
    \ ids){std::cout<<4<<' ';for(auto i:ids)std::cout<<words[i]<<' ';});}\nelse if(op==\"\
    LC3955\"){std::cin>>n>>k;enumerate_cost_limited_nonadjacent_one_words(n,k,[](auto\
    \ w){std::cout<<w<<' ';});}\nelse if(op==\"LC4036\"){std::cin>>n;while(n--){std::uint64_t\
    \ v;std::cin>>v;for(auto [c,m]:greatest_word_from_adjacent_double_promotions(v))std::cout<<S(m,c);std::cout<<'\
    \ ';}}\nelse if(op==\"LC726\"){std::cin>>s;for(auto& [k0,v]:count_symbols_in_grouped_formula(s)){std::cout<<k0;if(v>1)std::cout<<v;}}\n\
    else if(op==\"LC902\"){std::cin>>k;S ds;while(k--){char c;std::cin>>c;ds+=c;}std::uint64_t\
    \ v;std::cin>>v;std::cout<<count_positive_decimals_using_digits_at_most(v,ds);}\n\
    else if(op==\"LC420\"){std::cin>>s;std::cout<<minimum_ascii_word_policy_edits(s);}\n\
    else return 3;}\n"
  code: '#include "../daily/string/WordQuotaRepairsAndBlockStatistics.hpp"

    #include <iostream>

    using namespace eez::daily;using S=std::string;

    int main(int argc,char**argv){if(argc!=2)return 2;S op=argv[1],s;int n,k;

    if(op=="LC3900"){std::cin>>s;auto p=longest_balanced_factor_after_one_swap(s);std::cout<<p.r-p.l;}

    else if(op=="LC4091"){std::cin>>s;std::cout<<count_adjacent_factor_pairs_with_equal_diversities(s);}

    else if(op=="LC2484"){std::cin>>s;std::cout<<count_five_digit_palindrome_extractions(s);}

    else if(op=="LC2734"){std::cin>>s;auto [l,r]=*least_word_predecessor_interval(s);for(auto
    i=l;i<r;++i)s[i]=(s[i]==''a''?''z'':char(s[i]-1));std::cout<<s;}

    else if(op=="LC3799"){std::cin>>n;std::vector<S> words(n);for(auto& w:words)std::cin>>w;enumerate_distinct_word_rims(words,[&](auto
    ids){std::cout<<4<<'' '';for(auto i:ids)std::cout<<words[i]<<'' '';});}

    else if(op=="LC3955"){std::cin>>n>>k;enumerate_cost_limited_nonadjacent_one_words(n,k,[](auto
    w){std::cout<<w<<'' '';});}

    else if(op=="LC4036"){std::cin>>n;while(n--){std::uint64_t v;std::cin>>v;for(auto
    [c,m]:greatest_word_from_adjacent_double_promotions(v))std::cout<<S(m,c);std::cout<<''
    '';}}

    else if(op=="LC726"){std::cin>>s;for(auto& [k0,v]:count_symbols_in_grouped_formula(s)){std::cout<<k0;if(v>1)std::cout<<v;}}

    else if(op=="LC902"){std::cin>>k;S ds;while(k--){char c;std::cin>>c;ds+=c;}std::uint64_t
    v;std::cin>>v;std::cout<<count_positive_decimals_using_digits_at_most(v,ds);}

    else if(op=="LC420"){std::cin>>s;std::cout<<minimum_ascii_word_policy_edits(s);}

    else return 3;}

    '
  dependsOn:
  - daily/string/WordQuotaRepairsAndBlockStatistics.hpp
  isVerificationFile: false
  path: tests/sequence_text2_42_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:41:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_42_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_42_samples.cpp
- /library/tests/sequence_text2_42_samples.cpp.html
title: tests/sequence_text2_42_samples.cpp
---
