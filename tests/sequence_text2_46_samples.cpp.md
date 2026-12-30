---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/WordInventoriesAndKeyboardPlans.hpp
    title: "\u4F4D\u7F6E\u5225\u8A31\u53EF\u6587\u5B57\u30FB\u540C\u5B57\u533A\u9593\
      \u306E\u7DE8\u96C6\u30FB\u6587\u5B57\u5217\u5165\u529B\u6700\u9069\u5316"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/WordInventoriesAndKeyboardPlans.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WordInventoriesAndKeyboardPlans.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <set>\n#include <stdexcept>\n#include\
    \ <string>\n#include <string_view>\n#include <vector>\nnamespace eez::daily {\n\
    struct MinimalSymbolNumeral { unsigned base; std::vector<unsigned> digits; std::optional<std::uint64_t>\
    \ value; };\ninline MinimalSymbolNumeral minimal_injective_symbol_numeral(std::string_view\
    \ s) {\n    if(s.empty())throw std::invalid_argument(\"empty numeral\");\n   \
    \ std::array<int,256> table;table.fill(-1);unsigned seen=0;MinimalSymbolNumeral\
    \ r{2,{},{0}};\n    for(unsigned char c:s){if(table[c]<0){table[c]=seen==0?1:(seen==1?0:int(seen));++seen;}r.digits.push_back(unsigned(table[c]));}\n\
    \    r.base=std::max(2u,seen);for(auto x:r.digits){if(*r.value>(std::numeric_limits<std::uint64_t>::max()-x)/r.base){r.value.reset();break;}*r.value=*r.value*r.base+x;}return\
    \ r;\n}\nclass PositionClassDictionary {\n    std::size_t n_,d_; std::vector<std::array<std::vector<std::uint64_t>,26>>\
    \ bits_;\npublic:\n    PositionClassDictionary(std::size_t n,const std::vector<std::string>&\
    \ words):n_(n),d_(words.size()),bits_(n){\n        for(auto& a:bits_)for(auto&v:a)v.resize((d_+63)/64);\n\
    \        for(std::size_t i=0;i<d_;++i){if(words[i].size()!=n_)throw std::invalid_argument(\"\
    word width\");for(std::size_t j=0;j<n_;++j){char c=words[i][j];if(c<'a'||c>'z')throw\
    \ std::invalid_argument(\"alphabet\");bits_[j][c-'a'][i/64]|=std::uint64_t(1)<<(i%64);}}\n\
    \    }\n    std::size_t count(std::string_view p)const{\n        std::vector<std::uint64_t>\
    \ live((d_+63)/64,~std::uint64_t(0));\n        if(d_%64)live.back()=(std::uint64_t(1)<<(d_%64))-1;\n\
    \        std::size_t i=0,j=0;\n        while(i<p.size()){if(j==n_)throw std::invalid_argument(\"\
    pattern width\");std::uint32_t mask=0;\n            auto one=[&]{char c=p[i++];if(c<'a'||c>'z')throw\
    \ std::invalid_argument(\"pattern letter\");mask|=1u<<(c-'a');};\n           \
    \ if(p[i]=='('){++i;while(i<p.size()&&p[i]!=')')one();if(!mask||i==p.size())throw\
    \ std::invalid_argument(\"unclosed or empty class\");++i;}else one();\n      \
    \      for(std::size_t b=0;b<live.size();++b){std::uint64_t u=0;for(int c=0;c<26;++c)if(mask>>c&1)u|=bits_[j][c][b];live[b]&=u;}++j;\n\
    \        }\n        if(j!=n_)throw std::invalid_argument(\"pattern width\");\n\
    \        std::size_t ans=0;for(auto b:live)while(b){b&=b-1;++ans;}return ans;\n\
    \    }\n};\nstruct CommonRunEditPlan { std::string target; std::uint64_t moves;\
    \ };\ninline std::optional<CommonRunEditPlan> equalize_words_by_neighbor_replication(const\
    \ std::vector<std::string>& w){\n    if(w.empty())return CommonRunEditPlan{\"\"\
    ,0};\n    std::string skeleton;std::vector<std::vector<std::size_t>> lengths;\n\
    \    for(std::size_t t=0;t<w.size();++t){std::size_t j=0;for(std::size_t i=0;i<w[t].size();){auto\
    \ k=i+1;while(k<w[t].size()&&w[t][k]==w[t][i])++k;\n        if(!t){skeleton+=w[t][i];lengths.emplace_back();}if(j>=skeleton.size()||skeleton[j]!=w[t][i])return\
    \ std::nullopt;lengths[j++].push_back(k-i);i=k;}if(j!=skeleton.size())return std::nullopt;}\n\
    \    CommonRunEditPlan r{\"\",0};for(std::size_t j=0;j<lengths.size();++j){auto&v=lengths[j];std::sort(v.begin(),v.end());auto\
    \ m=v[v.size()/2];r.target.append(m,skeleton[j]);for(auto a:v)r.moves+=a>m?a-m:m-a;}return\
    \ r;\n}\nstruct RandomKeyboardOccurrences { std::size_t maximum;long double expected;\
    \ };\ninline RandomKeyboardOccurrences random_keyboard_word_occurrences(std::string_view\
    \ keys,std::string_view word,std::size_t strokes){\n    if(keys.empty()||word.empty())throw\
    \ std::invalid_argument(\"empty keyboard or target\");\n    if(strokes<word.size())return\
    \ {0,0};\n    std::array<std::size_t,256> f{};for(unsigned char c:keys)++f[c];\n\
    \    long double pr=1;for(unsigned char c:word){if(!f[c])return {0,0};pr*=static_cast<long\
    \ double>(f[c])/keys.size();}\n    std::vector<std::size_t> pi(word.size());for(std::size_t\
    \ i=1;i<word.size();++i){auto k=pi[i-1];while(k&&word[k]!=word[i])k=pi[k-1];if(word[k]==word[i])++k;pi[i]=k;}\n\
    \    return {1+(strokes-word.size())/(word.size()-pi.back()),(strokes-word.size()+1)*pr};\n\
    }\ninline std::optional<std::string> beat_all_periodic_rps_words(const std::vector<std::string>&\
    \ words){\n    std::vector<std::size_t> live;for(std::size_t j=0;j<words.size();++j){if(words[j].empty()||words[j].find_first_not_of(\"\
    RPS\")!=std::string::npos)throw std::invalid_argument(\"RPS word\");live.push_back(j);}\n\
    \    std::string out;auto win=[](char a,char b){return (a=='R'&&b=='S')||(a=='S'&&b=='P')||(a=='P'&&b=='R');};\n\
    \    while(!live.empty()){bool ok=false;std::vector<std::size_t> rest;for(char\
    \ a:std::string_view(\"RPS\")){\n        bool legal=true;rest.clear();for(auto\
    \ j:live){char b=words[j][out.size()%words[j].size()];if(win(b,a)){legal=false;break;}if(a==b)rest.push_back(j);}\n\
    \        if(legal&&rest.size()<live.size()){out+=a;live.swap(rest);ok=true;break;}}\n\
    \        if(!ok)return std::nullopt;\n    }return out;\n}\ninline std::string\
    \ wrap_digits_at_prescribed_depths(std::string_view s){\n    std::string r;int\
    \ h=0;for(char c:s){if(c<'0'||c>'9')throw std::invalid_argument(\"nondecimal\"\
    );int k=c-'0';if(h<k)r.append(k-h,'(');else r.append(h-k,')');r+=c;h=k;}r.append(h,')');return\
    \ r;\n}\ninline std::string next_consecutive_decimal_concatenation(std::uint64_t\
    \ y){\n    auto ys=std::to_string(y);std::string best(42,'9');auto less=[](const\
    \ std::string&a,const std::string&b){return a.size()!=b.size()?a.size()<b.size():a<b;};\n\
    \    auto make=[](std::uint64_t n,unsigned k){std::string s;for(unsigned i=0;i<k;++i)s+=std::to_string(n+i);return\
    \ s;};\n    for(unsigned k=2;k<=21;++k){std::uint64_t lo=1,hi=10000000000ULL;while(lo<hi){auto\
    \ mid=lo+(hi-lo)/2;if(less(ys,make(mid,k)))hi=mid;else lo=mid+1;}auto cand=make(lo,k);if(less(ys,cand)&&less(cand,best))best=std::move(cand);}\n\
    \    return best;\n}\ninline std::uint64_t count_neighbor_copy_words(std::string_view\
    \ s,std::uint32_t mod=1000000007){\n    if(!mod)throw std::invalid_argument(\"\
    zero modulus\");\n    std::uint64_t r=1%mod;for(std::size_t i=0;i<s.size();++i){unsigned\
    \ n=1;if(i&&s[i-1]!=s[i])++n;if(i+1<s.size()&&s[i+1]!=s[i]&&(!i||s[i+1]!=s[i-1]))++n;r=r*n%mod;}return\
    \ r;\n}\ninline std::uint64_t maximum_grouped_prefix_score(const std::vector<std::string>&\
    \ words,std::size_t group_size){\n    if(!group_size)throw std::invalid_argument(\"\
    group size\");\n    struct Node { std::map<unsigned char,std::size_t> next;std::size_t\
    \ freq=0; };\n    std::vector<Node> tr(1);std::uint64_t ans=0;for(auto&s:words){std::size_t\
    \ u=0;for(unsigned char c:s){auto [it,ok]=tr[u].next.emplace(c,tr.size());auto\
    \ v=it->second;if(ok)tr.emplace_back();u=v;++tr[u].freq;}}\n    for(std::size_t\
    \ i=1;i<tr.size();++i)ans+=tr[i].freq/group_size;\n    return ans;\n}\ninline\
    \ std::optional<std::uint64_t> minimum_duplicate_touchbar_distance(const std::vector<int>&\
    \ keys,const std::vector<int>& target){\n    if(target.empty())return 0;\n   \
    \ if(keys.size()>std::size_t(std::numeric_limits<int>::max())||target.size()>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"touchbar index\");\n    std::map<int,std::vector<int>> pos;for(std::size_t\
    \ i=0;i<keys.size();++i)pos[keys[i]].push_back(int(i));\n    auto it=pos.find(target[0]);if(it==pos.end())return\
    \ std::nullopt;auto prev=&it->second;std::vector<std::int64_t>d(prev->size(),0);constexpr\
    \ auto inf=std::numeric_limits<std::int64_t>::max()/2;\n    for(std::size_t i=1;i<target.size();++i){if(target[i]==target[i-1])continue;auto\
    \ jt=pos.find(target[i]);if(jt==pos.end())return std::nullopt;auto&cur=jt->second;std::vector<std::int64_t>\
    \ nd(cur.size(),inf);std::size_t p=0;auto v=inf;\n        for(std::size_t j=0;j<cur.size();++j){while(p<prev->size()&&(*prev)[p]<=cur[j]){v=std::min(v,d[p]-(*prev)[p]);++p;}if(v<inf)nd[j]=v+cur[j];}\n\
    \        p=prev->size();v=inf;for(std::size_t j=cur.size();j-->0;){while(p&&(*prev)[p-1]>=cur[j]){--p;v=std::min(v,d[p]+(*prev)[p]);}if(v<inf)nd[j]=std::min(nd[j],v-cur[j]);}prev=&cur;d.swap(nd);\n\
    \    }return static_cast<std::uint64_t>(*std::min_element(d.begin(),d.end()));\n\
    }\n}\n#line 2 \"tests/sequence_text2_46_samples.cpp\"\n#include <iomanip>\n#include\
    \ <iostream>\nusing namespace eez::daily;\nint main(int argc,char**argv){if(argc!=2)return\
    \ 1;std::string id=argv[1],s,t;int T,a,b,c;\nif(id==\"alien_language\"){std::cin>>a>>b>>T;std::vector<std::string>w(b);for(auto&x:w)std::cin>>x;PositionClassDictionary\
    \ d(a,w);for(int i=1;i<=T;++i){std::cin>>s;std::cout<<\"Case #\"<<i<<\": \"<<d.count(s)<<'\\\
    n';}return 0;}\nstd::cin>>T;for(int i=1;i<=T;++i){std::cout<<\"Case #\"<<i<<\"\
    : \";\nif(id==\"all_your_base\"){std::cin>>s;std::cout<<minimal_injective_symbol_numeral(s).value.value();}\n\
    else if(id==\"the_repeater\"){std::cin>>a;std::vector<std::string>w(a);for(auto&x:w)std::cin>>x;auto\
    \ r=equalize_words_by_neighbor_replication(w);if(r)std::cout<<r->moves;else std::cout<<\"\
    Fegla Won\";}\nelse if(id==\"typewriter_monkey\"){std::cin>>a>>b>>c>>s>>t;auto\
    \ r=random_keyboard_word_occurrences(s,t,c);std::cout<<std::fixed<<std::setprecision(6)<<r.maximum-r.expected;}\n\
    else if(id==\"robot_programming_strategy\"){std::cin>>a;std::vector<std::string>w(a);for(auto&x:w)std::cin>>x;auto\
    \ r=beat_all_periodic_rps_words(w);if(!r)std::cout<<\"IMPOSSIBLE\";else{for(auto&x:w){bool\
    \ beat=false;for(std::size_t j=0;j<r->size();++j){char u=(*r)[j],v=x[j%x.size()];if(u==v)continue;if(!((u=='R'&&v=='S')||(u=='P'&&v=='R')||(u=='S'&&v=='P')))return\
    \ 2;beat=true;break;}if(!beat)return 3;}std::cout<<\"POSSIBLE\";}}\nelse if(id==\"\
    nesting_depth\"){std::cin>>s;std::cout<<wrap_digits_at_prescribed_depths(s);}\n\
    else if(id==\"roaring_years\"){std::uint64_t y;std::cin>>y;std::cout<<next_consecutive_decimal_concatenation(y);}\n\
    else if(id==\"lazy_spelling_bee\"){std::cin>>s;std::cout<<count_neighbor_copy_words(s);}\n\
    else if(id==\"bundling\"){std::cin>>a>>b;std::vector<std::string>w(a);for(auto&x:w)std::cin>>x;std::cout<<maximum_grouped_prefix_score(w,b);}\n\
    else if(id==\"touchbar_typing\"){std::cin>>a;std::vector<int>w(a);for(int&x:w)std::cin>>x;std::cin>>b;std::vector<int>k(b);for(int&x:k)std::cin>>x;std::cout<<minimum_duplicate_touchbar_distance(k,w).value();}\n\
    else {return 1;}std::cout<<'\\n';}}\n"
  code: '#include "../daily/string/WordInventoriesAndKeyboardPlans.hpp"

    #include <iomanip>

    #include <iostream>

    using namespace eez::daily;

    int main(int argc,char**argv){if(argc!=2)return 1;std::string id=argv[1],s,t;int
    T,a,b,c;

    if(id=="alien_language"){std::cin>>a>>b>>T;std::vector<std::string>w(b);for(auto&x:w)std::cin>>x;PositionClassDictionary
    d(a,w);for(int i=1;i<=T;++i){std::cin>>s;std::cout<<"Case #"<<i<<": "<<d.count(s)<<''\n'';}return
    0;}

    std::cin>>T;for(int i=1;i<=T;++i){std::cout<<"Case #"<<i<<": ";

    if(id=="all_your_base"){std::cin>>s;std::cout<<minimal_injective_symbol_numeral(s).value.value();}

    else if(id=="the_repeater"){std::cin>>a;std::vector<std::string>w(a);for(auto&x:w)std::cin>>x;auto
    r=equalize_words_by_neighbor_replication(w);if(r)std::cout<<r->moves;else std::cout<<"Fegla
    Won";}

    else if(id=="typewriter_monkey"){std::cin>>a>>b>>c>>s>>t;auto r=random_keyboard_word_occurrences(s,t,c);std::cout<<std::fixed<<std::setprecision(6)<<r.maximum-r.expected;}

    else if(id=="robot_programming_strategy"){std::cin>>a;std::vector<std::string>w(a);for(auto&x:w)std::cin>>x;auto
    r=beat_all_periodic_rps_words(w);if(!r)std::cout<<"IMPOSSIBLE";else{for(auto&x:w){bool
    beat=false;for(std::size_t j=0;j<r->size();++j){char u=(*r)[j],v=x[j%x.size()];if(u==v)continue;if(!((u==''R''&&v==''S'')||(u==''P''&&v==''R'')||(u==''S''&&v==''P'')))return
    2;beat=true;break;}if(!beat)return 3;}std::cout<<"POSSIBLE";}}

    else if(id=="nesting_depth"){std::cin>>s;std::cout<<wrap_digits_at_prescribed_depths(s);}

    else if(id=="roaring_years"){std::uint64_t y;std::cin>>y;std::cout<<next_consecutive_decimal_concatenation(y);}

    else if(id=="lazy_spelling_bee"){std::cin>>s;std::cout<<count_neighbor_copy_words(s);}

    else if(id=="bundling"){std::cin>>a>>b;std::vector<std::string>w(a);for(auto&x:w)std::cin>>x;std::cout<<maximum_grouped_prefix_score(w,b);}

    else if(id=="touchbar_typing"){std::cin>>a;std::vector<int>w(a);for(int&x:w)std::cin>>x;std::cin>>b;std::vector<int>k(b);for(int&x:k)std::cin>>x;std::cout<<minimum_duplicate_touchbar_distance(k,w).value();}

    else {return 1;}std::cout<<''\n'';}}

    '
  dependsOn:
  - daily/string/WordInventoriesAndKeyboardPlans.hpp
  isVerificationFile: false
  path: tests/sequence_text2_46_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:55:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_46_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_46_samples.cpp
- /library/tests/sequence_text2_46_samples.cpp.html
title: tests/sequence_text2_46_samples.cpp
---
