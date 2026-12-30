---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_46.cpp
    title: tests/sequence_text2_46.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_46_samples.cpp
    title: tests/sequence_text2_46_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/WordInventoriesAndKeyboardPlans.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordInventoriesAndKeyboardPlans.hpp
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
    }\n}\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordInventoriesAndKeyboardPlans.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WordInventoriesAndKeyboardPlans.hpp.html\n\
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
    }\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/WordInventoriesAndKeyboardPlans.hpp
  requiredBy:
  - tests/sequence_text2_46.cpp
  - tests/sequence_text2_46_samples.cpp
  timestamp: '2026-12-27 18:55:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/WordInventoriesAndKeyboardPlans.hpp
layout: document
title: "\u4F4D\u7F6E\u5225\u8A31\u53EF\u6587\u5B57\u30FB\u540C\u5B57\u533A\u9593\u306E\
  \u7DE8\u96C6\u30FB\u6587\u5B57\u5217\u5165\u529B\u6700\u9069\u5316"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-minimize-numeral-over-injective-digit-assignments"></a>

## 記号から十進数字への単射割当による数値最小化

空でない記号列に対し、基数と記号から相異なる桁への対応を自由に選ぶ。先頭を0にできないときの最小の数を求める。

- **API:** `minimal_injective_symbol_numeral(s)`。基数は2以上。256種類のバイトを区別する。
- **根拠:** 使用する記号数以下には基数を下げられず、未使用の桁を残して基数を増やしても得しない。最上位から初出記号に最小の空き桁を与えるため、初出順の割当は1,0,2,3,…になる。
- **計算量:** $O(N)$ 時間、出力 $O(N)$ 空間。

<a id="text-query-dictionary-with-per-position-letter-sets"></a>

## 位置ごとに許した文字集合で辞書を絞る

等長の英小文字語の辞書に対し、各位置を単字または括弧に並べた選択肢で表すパターンに合う登録語数を求める。

- **API:** `PositionClassDictionary(n,words); count(pattern)`。同じ登録語は行ごとに数える。選択肢に長さ0や2の展開はない。
- **根拠:** 位置・文字別に該当する行のビット集合を持つ。各欄の候補の和集合を取り、すべての欄の間で積集合にすると残る行が一致語。
- **計算量:** 幅L、辞書D語、BをD/64の切上げ（最低1）、Pをパターン長とし、構築 $O(LD+LB)$、格納 $O(LB)$、照会 $O(LB+P+D)$ 時間。

<a id="text-equalize-many-word-runs-by-neighbor-replication"></a>

## 同字連続区間の伸縮で複数文字列を一致させる最小回数

隣の同じ文字一つを取り去るか、一文字をその場で複製できる。全ての語を同一語にするための総操作数の最小値を求める。

- **API:** `equalize_words_by_neighbor_replication(words)`。単独の一文字runは消せない。
- **根拠:** 連長圧縮後の文字列は不変なので異なれば不可能。一致すればrunごとに独立して、一つの目標長までの絶対差和を中央値で最小化できる。
- **計算量:** 総入力長L、語数Mで $O(L\log(M+1))$ 時間、$O(L+M)$ 空間。

<a id="text-compare-random-and-optimal-keyboard-occurrence-counts"></a>

## 独立文字抽出によるパターンの期待出現数と最大出現数

重複を許す文字多重集合から毎回独立一様に抽出して長さ N の文字列を得る。指定パターンの重複を許す出現数の期待値と最大値を求める。

- **API:** `random_keyboard_word_occurrences(keys,word,strokes)`。期待値はlong double。重なった出現も数える。
- **根拠:** 期待値は各開始位置の一致確率の和であり、各桁頻度の積が使える。最大詰込みは最長境界だけ重ねて繰り返す。これより短い開始間隔があればさらに長い境界があることになり矛盾。
- **計算量:** キーボード長K・語長Mで $O(K+M)$ 時間、$O(M)$ 空間。

<a id="text-beat-periodic-opponents-with-one-rps-program"></a>

## 周期的なじゃんけんの相手に一つの手順で全勝する

相手それぞれが巡回して出す手の列が既知のとき、一度も負けず全員に対して最初の非あいこで勝つ自分の手順を求める。

- **API:** `beat_all_periodic_rps_words(words)`。R/P/Sのみ。相手は全手順が明示された入力データである。
- **根拠:** 残っている相手が三手すべてを出すと何を出しても負ける。二種なら負けずに片側を除く手は一意、一種ならそれを倒して終了できる。各成功ラウンドで少なくとも一人消える。
- **計算量:** 相手数K・総入力長Lで $O(L+K^2)$ 時間、$O(K)$ 補助空間。

<a id="text-wrap-digits-to-match-their-nesting-depths"></a>

## 各数字が値と同じ深さになるよう括弧を最少追加する

十進数字列の順は変えず、各数字がちょうどその値の深さに置かれる正しい括弧列を、最少の挿入で構成する。

- **API:** `wrap_digits_at_prescribed_depths(s)`。数字以外を受け付けない。空列はそのまま返す。
- **根拠:** 隣り合う指定深さa,bの間には少なくとも絶対差だけの括弧が必要。差の向きに必要個数ちょうどを出し、両端の外側は深さ0とすれば達成できる。
- **計算量:** 入力と出力の長さの和に線形。

<a id="text-successor-concatenation-of-increasing-neighbor-integers"></a>

## 連続する正整数の連結で作れる次の十進数を求める

非負整数Yに対し、二つ以上の連続する正整数を昇順に連結してできる、Yより大きい最小の十進数を求める。

- **API:** `next_consecutive_decimal_concatenation(y)`。Yはuint64。結果の長さと辞書順で厳密に比較する。
- **根拠:** 項数固定では先頭整数を増やすと連結数は狭義増加するため二分探索可能。9999999999と10000000000を連結した21桁はすべての入力より大きく、22項以上は最小にならない。
- **計算量:** 入力桁数の上限20に対し、20通りの項数と各々高々34回の探索。可変の桁長Dで同じ列挙は $O(D^4)$ 桁処理、$O(D^2)$ 空間。

<a id="text-count-independent-copy-from-neighbor-spellings"></a>

## 各位置の自身または隣接文字の一斉コピーによる相異なる文字列数

各位置について元の同位置または左右隣の文字から独立に一文字を選ぶ。全位置の一斉置換で得られる相異なる文字列の個数を求める。

- **API:** `count_neighbor_copy_words(s,mod)`。コピー元は常に更新前の語。空語は一通り。
- **根拠:** 各位置の候補文字を最大3個から重複を除いて数える。各位置が独立で異なる結果は少なくとも一箇所で異なるため直積がちょうど答え。
- **計算量:** $O(N)$ 時間、$O(1)$ 補助空間。

<a id="text-maximize-prefix-length-sum-of-equal-sized-word-groups"></a>

## K 要素ごとの文字列グループ分けで共通接頭辞長の総和を最大化

辞書の各語は一度だけ使い、K語ずつのグループを作る。余りを残してよいとき、各組の最長共通接頭辞長の合計の最大を求める。

- **API:** `maximum_grouped_prefix_score(words,k)`。重複した語も別の項目として使える。K≥1。
- **根拠:** 接頭辞uによる1点を得られるのはその配下語数/Kの切捨て組まで。深い節から未使用語をK個ずつまとめれば、子で既に作った組も親の点を得るため各節で同時に上限を達成する。
- **計算量:** 総長L・文字種類Aで $O(L\log(A+1))$ 時間、$O(L)$ 空間。

<a id="text-type-on-duplicate-key-strip-with-free-start"></a>

## 文字が重複する一次元座標列で目標順に読む最小移動距離

キーラベルを一直線に並べた盤と目標ラベル列を与える。開始位置を自由に選べる一本指の打鍵で、移動距離の合計の最小値を求める。

- **API:** `minimum_duplicate_touchbar_distance(keys,target)`。キーの値は任意のint。盤長と目標長はINT_MAX以下。環状ではない。
- **根拠:** 前ラベル各位置の費用に絶対距離を足した最小値が次の費用。左側からは費用から位置を引いた最小、右側からは費用に位置を足した最小を各一回の走査でまとめる。
- **計算量:** 盤長M・目標長N・キー種類A・非同字連打遷移ごとの出現位置走査数Tで $O((M+N)\log(A+1)+T)$ 時間、$O(M)$ 空間。

## 使用例

~~~cpp
#include "daily/string/WordInventoriesAndKeyboardPlans.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(minimal_injective_symbol_numeral("cats").value == 75);
    assert(maximum_grouped_prefix_score({"kiki","kiku","ki"},2)==3);
    assert(minimum_duplicate_touchbar_distance({1,2,1,3},{1,3})==1);
}
~~~
