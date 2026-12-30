---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_09.cpp
    title: tests/sequence_text2_09.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_09_samples.cpp
    title: tests/sequence_text2_09_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/WordRepairsAndWeights.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordRepairsAndWeights.hpp
  bundledCode: "#line 2 \"daily/string/WordRepairsAndWeights.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WordRepairsAndWeights.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n#include\
    \ <string>\n#include <string_view>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\ninline std::string balanced_abc_without_two_pairs(std::size_t\
    \ n,std::string_view p,std::string_view q){\n    for(auto s:{p,q})if(s.size()!=2||s.find_first_not_of(\"\
    abc\")!=s.npos)throw std::invalid_argument(\"two a/b/c bytes required\");\n  \
    \  if(n>std::string().max_size()/3)throw std::length_error(\"word too long\");\n\
    \    std::string order=\"abc\";\n    do{for(bool blocks:{false,true}){std::string\
    \ word;word.reserve(3*n);\n        if(blocks)for(char c:order)word.append(n,c);else\
    \ for(std::size_t i=0;i<n;++i)word+=order;\n        if(word.find(p)==word.npos&&word.find(q)==word.npos)return\
    \ word;\n    }}while(std::next_permutation(order.begin(),order.end()));\n    throw\
    \ std::logic_error(\"unreachable abc pair constraints\");\n}\n\nstruct MirrorPeriodRepair\
    \ {std::size_t changes;std::string word;};\ninline MirrorPeriodRepair repair_palindromic_period(std::string_view\
    \ s,std::size_t k){\n    if(!k)throw std::invalid_argument(\"positive period required\"\
    );\n    k=std::min(k,s.size());MirrorPeriodRepair out{0,std::string(s)};\n   \
    \ for(std::size_t r=0;r<k;++r){auto other=(s.size()-1-r)%k;if(other<r)continue;\n\
    \        std::array<std::size_t,256> count{};auto scan=[&](auto f){for(auto i=r;i<s.size();i+=k)f(i);\n\
    \            if(other!=r)for(auto i=other;i<s.size();i+=k)f(i);};\n        scan([&](auto\
    \ i){++count[static_cast<unsigned char>(s[i])];});\n        auto c=static_cast<unsigned\
    \ char>(std::max_element(count.begin(),count.end())-count.begin());\n        scan([&](auto\
    \ i){out.changes+=static_cast<unsigned char>(s[i])!=c;out.word[i]=char(c);});\n\
    \    }\n    return out;\n}\n\n// Each symbol class consistently becomes '(' or\
    \ ')'.\ninline std::optional<std::string> bracket_by_symbol_class(std::string_view\
    \ s,unsigned class_cap=16){\n    if(s.empty())return std::string();\n    if(s.size()%2||s.front()==s.back())return\
    \ {};\n    std::array<int,256> index;index.fill(-1);int n=0;for(unsigned char\
    \ c:s)if(index[c]<0)index[c]=n++;\n    if(unsigned(n)>class_cap||n>=31)throw std::length_error(\"\
    class choice cap\");\n    const auto begin=index[static_cast<unsigned char>(s.front())],end=index[static_cast<unsigned\
    \ char>(s.back())];\n    for(std::uint32_t m=0;m<(std::uint32_t(1)<<n);++m)if((m>>begin&1)&&!(m>>end&1)){\n\
    \        std::size_t depth=0;bool ok=true;std::string w;for(unsigned char c:s)if(m>>index[c]&1){++depth;w+='(';}\n\
    \            else{if(!depth){ok=false;break;}--depth;w+=')';}\n        if(ok&&!depth)return\
    \ w;\n    }\n    return {};\n}\n\ninline std::string minimum_increment_reinserted_digits(std::string_view\
    \ s){\n    std::array<std::size_t,10> supply{};int floor=10;\n    for(auto i=s.size();i>0;){char\
    \ c=s[--i];if(c<'0'||c>'9')throw std::invalid_argument(\"decimal digit required\"\
    );\n        int d=c-'0';if(d>floor)d=std::min(9,d+1);else floor=d;++supply[d];}\n\
    \    std::string out;for(int i=0;i<10;++i)out.append(supply[i],char('0'+i));return\
    \ out;\n}\n\nstruct BinaryTrimCost {std::size_t cost,l,r;};\ninline BinaryTrimCost\
    \ min_zero_inside_one_outside(std::string_view s){\n    std::size_t ones=0;for(char\
    \ c:s){if(c!='0'&&c!='1')throw std::invalid_argument(\"binary word required\"\
    );ones+=c=='1';}\n    std::size_t zeros=std::count(s.begin(),s.begin()+ones,'0');BinaryTrimCost\
    \ ans{zeros,0,ones};\n    for(std::size_t r=ones;r<s.size();++r){zeros+=s[r]=='0';zeros-=s[r-ones]=='0';if(zeros<ans.cost)ans={zeros,r-ones+1,r+1};}\n\
    \    return ans;\n}\n\ninline std::optional<std::string> least_equidistant_binary_word(std::string_view\
    \ a,std::string_view b){\n    if(a.size()!=b.size())throw std::invalid_argument(\"\
    unequal binary lengths\");\n    std::size_t diff=0;for(std::size_t i=0;i<a.size();++i){\n\
    \        if((a[i]!='0'&&a[i]!='1')||(b[i]!='0'&&b[i]!='1'))throw std::invalid_argument(\"\
    binary words required\");\n        diff+=a[i]!=b[i];}\n    if(diff%2)return {};\n\
    \    std::size_t x=diff/2,y=x;std::string w(a.size(),'0');\n    for(std::size_t\
    \ i=0;i<a.size();++i)if(a[i]!=b[i]){\n        if(x&&(a[i]=='0'||!y)){w[i]=a[i];--x;}else{w[i]=b[i];--y;}}\n\
    \    return w;\n}\n\ninline std::string longest_repeatable_subsequence_word(std::string_view\
    \ s,std::size_t k,unsigned max_len=7){\n    if(!k)throw std::invalid_argument(\"\
    positive repetition required\");\n    if(k==1)return std::string(s);\n    std::array<std::size_t,256>\
    \ quota{};for(unsigned char c:s)++quota[c];\n    std::vector<unsigned char> letters;std::size_t\
    \ total=0;for(int i=0;i<256;++i){quota[i]/=k;total+=quota[i];if(quota[i])letters.push_back(static_cast<unsigned\
    \ char>(i));}\n    if(total>std::min(max_len,10u))throw std::length_error(\"candidate\
    \ length exceeds budget\");\n    std::string w,best;\n    auto fits=[&](){std::size_t\
    \ phase=0,cycles=0;for(char c:s)if(c==w[phase]){if(++phase==w.size()){phase=0;if(++cycles==k)return\
    \ true;}}return false;};\n    auto dfs=[&](auto&& self)->void{for(auto it=letters.rbegin();it!=letters.rend();++it){auto\
    \ c=*it;if(!quota[c])continue;\n        --quota[c];w+=char(c);if(fits()){if(w.size()>best.size())best=w;self(self);}w.pop_back();++quota[c];}};\n\
    \    dfs(dfs);return best;\n}\n\nstruct WeightedWordHarvest {std::size_t copies;std::uint64_t\
    \ deleted_cost;};\n// Keep arbitrary text between completed, contiguous copies;\
    \ skipped bytes WITHIN a copy must be deleted.\ninline WeightedWordHarvest best_costed_literal_harvest(std::string_view\
    \ s,std::string_view pattern,\n                                              \
    \          const std::vector<std::uint64_t>& deletion_cost){\n    if(s.size()!=deletion_cost.size()||pattern.empty())throw\
    \ std::invalid_argument(\"cost size or empty literal\");\n    std::uint64_t total=0;for(auto\
    \ x:deletion_cost){if(x>std::numeric_limits<std::uint64_t>::max()-total)throw\
    \ std::length_error(\"sum of costs exceeds uint64\");total+=x;}\n    std::vector<std::optional<WeightedWordHarvest>>\
    \ dp(pattern.size()),next(dp.size());dp[0]=WeightedWordHarvest{0,0};\n    auto\
    \ offer=[&](std::size_t state,WeightedWordHarvest v){auto& x=next[state];\n  \
    \      if(!x||v.copies>x->copies||(v.copies==x->copies&&v.deleted_cost<x->deleted_cost))x=v;};\n\
    \    for(std::size_t i=0;i<s.size();++i){std::fill(next.begin(),next.end(),std::nullopt);\n\
    \        for(std::size_t p=0;p<dp.size();++p)if(dp[p]){\n            auto v=*dp[p];offer(p,{v.copies,v.deleted_cost+(p?deletion_cost[i]:0)});\n\
    \            if(s[i]==pattern[p]){if(p+1==pattern.size())offer(0,{v.copies+1,v.deleted_cost});else\
    \ offer(p+1,v);}\n        }\n        dp.swap(next);}\n    return *dp[0];\n}\n\n\
    inline std::uint64_t distinct_cyclic_alphabet_factors(std::string_view s,std::string_view\
    \ cycle=\"abcdefghijklmnopqrstuvwxyz\"){\n    if(cycle.empty())throw std::invalid_argument(\"\
    nonempty cycle required\");\n    std::array<int,256> rank;rank.fill(-1);for(std::size_t\
    \ i=0;i<cycle.size();++i){auto c=static_cast<unsigned char>(cycle[i]);\n     \
    \   if(rank[c]!=-1)throw std::invalid_argument(\"distinct cycle bytes required\"\
    );\n        rank[c]=int(i);}\n    std::array<std::uint64_t,256> best{};int prev=-1;std::uint64_t\
    \ len=0;\n    for(unsigned char c:s){auto r=rank[c];if(r<0)len=0;\n        else\
    \ if(prev>=0&&r==(prev+1)%int(cycle.size()))++len;\n        else len=1;\n    \
    \    if(r>=0)best[c]=std::max(best[c],len);\n        prev=r;}\n    std::uint64_t\
    \ sum=0;for(auto n:best){if(n>std::numeric_limits<std::uint64_t>::max()-sum)throw\
    \ std::overflow_error(\"distinct factor count\");sum+=n;}\n    return sum;\n}\n\
    \nstruct PianoDirectionPlan {std::size_t violations;std::vector<std::size_t> keys;};\n\
    inline PianoDirectionPlan fewest_key_direction_breaks(const std::vector<int>&\
    \ notes,std::size_t keys=4,std::size_t state_cap=8000000){\n    if(!keys)throw\
    \ std::invalid_argument(\"positive key count required\");\n    if(notes.empty())return\
    \ {0,{}};\n    if(keys>state_cap/notes.size())throw std::length_error(\"piano\
    \ state budget\");\n    std::vector<std::size_t> parent(notes.size()*keys),d(keys),nx(keys);using\
    \ P=std::pair<std::size_t,std::size_t>;\n    auto inf=std::numeric_limits<std::size_t>::max();std::vector<P>\
    \ low(keys),high(keys);\n    for(std::size_t i=1;i<notes.size();++i){P l{inf,0},h=l;\n\
    \        for(std::size_t j=0;j<keys;++j){low[j]=l;l=std::min(l,P{d[j],j});auto\
    \ t=keys-1-j;high[t]=h;h=std::min(h,P{d[t],t});}\n        for(std::size_t j=0;j<keys;++j){auto\
    \ ok=notes[i-1]<notes[i]?low[j]:notes[i-1]>notes[i]?high[j]:P{d[j],j};\n     \
    \       auto v=std::min(ok,P{l.first+1,l.second});nx[j]=v.first;parent[i*keys+j]=v.second;}d.swap(nx);}\n\
    \    auto it=std::min_element(d.begin(),d.end());std::size_t j=std::size_t(it-d.begin());PianoDirectionPlan\
    \ out{*it,std::vector<std::size_t>(notes.size())};\n    for(auto i=notes.size();i>0;){--i;out.keys[i]=j;j=parent[i*keys+j];}return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordRepairsAndWeights.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WordRepairsAndWeights.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n#include\
    \ <string>\n#include <string_view>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\ninline std::string balanced_abc_without_two_pairs(std::size_t\
    \ n,std::string_view p,std::string_view q){\n    for(auto s:{p,q})if(s.size()!=2||s.find_first_not_of(\"\
    abc\")!=s.npos)throw std::invalid_argument(\"two a/b/c bytes required\");\n  \
    \  if(n>std::string().max_size()/3)throw std::length_error(\"word too long\");\n\
    \    std::string order=\"abc\";\n    do{for(bool blocks:{false,true}){std::string\
    \ word;word.reserve(3*n);\n        if(blocks)for(char c:order)word.append(n,c);else\
    \ for(std::size_t i=0;i<n;++i)word+=order;\n        if(word.find(p)==word.npos&&word.find(q)==word.npos)return\
    \ word;\n    }}while(std::next_permutation(order.begin(),order.end()));\n    throw\
    \ std::logic_error(\"unreachable abc pair constraints\");\n}\n\nstruct MirrorPeriodRepair\
    \ {std::size_t changes;std::string word;};\ninline MirrorPeriodRepair repair_palindromic_period(std::string_view\
    \ s,std::size_t k){\n    if(!k)throw std::invalid_argument(\"positive period required\"\
    );\n    k=std::min(k,s.size());MirrorPeriodRepair out{0,std::string(s)};\n   \
    \ for(std::size_t r=0;r<k;++r){auto other=(s.size()-1-r)%k;if(other<r)continue;\n\
    \        std::array<std::size_t,256> count{};auto scan=[&](auto f){for(auto i=r;i<s.size();i+=k)f(i);\n\
    \            if(other!=r)for(auto i=other;i<s.size();i+=k)f(i);};\n        scan([&](auto\
    \ i){++count[static_cast<unsigned char>(s[i])];});\n        auto c=static_cast<unsigned\
    \ char>(std::max_element(count.begin(),count.end())-count.begin());\n        scan([&](auto\
    \ i){out.changes+=static_cast<unsigned char>(s[i])!=c;out.word[i]=char(c);});\n\
    \    }\n    return out;\n}\n\n// Each symbol class consistently becomes '(' or\
    \ ')'.\ninline std::optional<std::string> bracket_by_symbol_class(std::string_view\
    \ s,unsigned class_cap=16){\n    if(s.empty())return std::string();\n    if(s.size()%2||s.front()==s.back())return\
    \ {};\n    std::array<int,256> index;index.fill(-1);int n=0;for(unsigned char\
    \ c:s)if(index[c]<0)index[c]=n++;\n    if(unsigned(n)>class_cap||n>=31)throw std::length_error(\"\
    class choice cap\");\n    const auto begin=index[static_cast<unsigned char>(s.front())],end=index[static_cast<unsigned\
    \ char>(s.back())];\n    for(std::uint32_t m=0;m<(std::uint32_t(1)<<n);++m)if((m>>begin&1)&&!(m>>end&1)){\n\
    \        std::size_t depth=0;bool ok=true;std::string w;for(unsigned char c:s)if(m>>index[c]&1){++depth;w+='(';}\n\
    \            else{if(!depth){ok=false;break;}--depth;w+=')';}\n        if(ok&&!depth)return\
    \ w;\n    }\n    return {};\n}\n\ninline std::string minimum_increment_reinserted_digits(std::string_view\
    \ s){\n    std::array<std::size_t,10> supply{};int floor=10;\n    for(auto i=s.size();i>0;){char\
    \ c=s[--i];if(c<'0'||c>'9')throw std::invalid_argument(\"decimal digit required\"\
    );\n        int d=c-'0';if(d>floor)d=std::min(9,d+1);else floor=d;++supply[d];}\n\
    \    std::string out;for(int i=0;i<10;++i)out.append(supply[i],char('0'+i));return\
    \ out;\n}\n\nstruct BinaryTrimCost {std::size_t cost,l,r;};\ninline BinaryTrimCost\
    \ min_zero_inside_one_outside(std::string_view s){\n    std::size_t ones=0;for(char\
    \ c:s){if(c!='0'&&c!='1')throw std::invalid_argument(\"binary word required\"\
    );ones+=c=='1';}\n    std::size_t zeros=std::count(s.begin(),s.begin()+ones,'0');BinaryTrimCost\
    \ ans{zeros,0,ones};\n    for(std::size_t r=ones;r<s.size();++r){zeros+=s[r]=='0';zeros-=s[r-ones]=='0';if(zeros<ans.cost)ans={zeros,r-ones+1,r+1};}\n\
    \    return ans;\n}\n\ninline std::optional<std::string> least_equidistant_binary_word(std::string_view\
    \ a,std::string_view b){\n    if(a.size()!=b.size())throw std::invalid_argument(\"\
    unequal binary lengths\");\n    std::size_t diff=0;for(std::size_t i=0;i<a.size();++i){\n\
    \        if((a[i]!='0'&&a[i]!='1')||(b[i]!='0'&&b[i]!='1'))throw std::invalid_argument(\"\
    binary words required\");\n        diff+=a[i]!=b[i];}\n    if(diff%2)return {};\n\
    \    std::size_t x=diff/2,y=x;std::string w(a.size(),'0');\n    for(std::size_t\
    \ i=0;i<a.size();++i)if(a[i]!=b[i]){\n        if(x&&(a[i]=='0'||!y)){w[i]=a[i];--x;}else{w[i]=b[i];--y;}}\n\
    \    return w;\n}\n\ninline std::string longest_repeatable_subsequence_word(std::string_view\
    \ s,std::size_t k,unsigned max_len=7){\n    if(!k)throw std::invalid_argument(\"\
    positive repetition required\");\n    if(k==1)return std::string(s);\n    std::array<std::size_t,256>\
    \ quota{};for(unsigned char c:s)++quota[c];\n    std::vector<unsigned char> letters;std::size_t\
    \ total=0;for(int i=0;i<256;++i){quota[i]/=k;total+=quota[i];if(quota[i])letters.push_back(static_cast<unsigned\
    \ char>(i));}\n    if(total>std::min(max_len,10u))throw std::length_error(\"candidate\
    \ length exceeds budget\");\n    std::string w,best;\n    auto fits=[&](){std::size_t\
    \ phase=0,cycles=0;for(char c:s)if(c==w[phase]){if(++phase==w.size()){phase=0;if(++cycles==k)return\
    \ true;}}return false;};\n    auto dfs=[&](auto&& self)->void{for(auto it=letters.rbegin();it!=letters.rend();++it){auto\
    \ c=*it;if(!quota[c])continue;\n        --quota[c];w+=char(c);if(fits()){if(w.size()>best.size())best=w;self(self);}w.pop_back();++quota[c];}};\n\
    \    dfs(dfs);return best;\n}\n\nstruct WeightedWordHarvest {std::size_t copies;std::uint64_t\
    \ deleted_cost;};\n// Keep arbitrary text between completed, contiguous copies;\
    \ skipped bytes WITHIN a copy must be deleted.\ninline WeightedWordHarvest best_costed_literal_harvest(std::string_view\
    \ s,std::string_view pattern,\n                                              \
    \          const std::vector<std::uint64_t>& deletion_cost){\n    if(s.size()!=deletion_cost.size()||pattern.empty())throw\
    \ std::invalid_argument(\"cost size or empty literal\");\n    std::uint64_t total=0;for(auto\
    \ x:deletion_cost){if(x>std::numeric_limits<std::uint64_t>::max()-total)throw\
    \ std::length_error(\"sum of costs exceeds uint64\");total+=x;}\n    std::vector<std::optional<WeightedWordHarvest>>\
    \ dp(pattern.size()),next(dp.size());dp[0]=WeightedWordHarvest{0,0};\n    auto\
    \ offer=[&](std::size_t state,WeightedWordHarvest v){auto& x=next[state];\n  \
    \      if(!x||v.copies>x->copies||(v.copies==x->copies&&v.deleted_cost<x->deleted_cost))x=v;};\n\
    \    for(std::size_t i=0;i<s.size();++i){std::fill(next.begin(),next.end(),std::nullopt);\n\
    \        for(std::size_t p=0;p<dp.size();++p)if(dp[p]){\n            auto v=*dp[p];offer(p,{v.copies,v.deleted_cost+(p?deletion_cost[i]:0)});\n\
    \            if(s[i]==pattern[p]){if(p+1==pattern.size())offer(0,{v.copies+1,v.deleted_cost});else\
    \ offer(p+1,v);}\n        }\n        dp.swap(next);}\n    return *dp[0];\n}\n\n\
    inline std::uint64_t distinct_cyclic_alphabet_factors(std::string_view s,std::string_view\
    \ cycle=\"abcdefghijklmnopqrstuvwxyz\"){\n    if(cycle.empty())throw std::invalid_argument(\"\
    nonempty cycle required\");\n    std::array<int,256> rank;rank.fill(-1);for(std::size_t\
    \ i=0;i<cycle.size();++i){auto c=static_cast<unsigned char>(cycle[i]);\n     \
    \   if(rank[c]!=-1)throw std::invalid_argument(\"distinct cycle bytes required\"\
    );\n        rank[c]=int(i);}\n    std::array<std::uint64_t,256> best{};int prev=-1;std::uint64_t\
    \ len=0;\n    for(unsigned char c:s){auto r=rank[c];if(r<0)len=0;\n        else\
    \ if(prev>=0&&r==(prev+1)%int(cycle.size()))++len;\n        else len=1;\n    \
    \    if(r>=0)best[c]=std::max(best[c],len);\n        prev=r;}\n    std::uint64_t\
    \ sum=0;for(auto n:best){if(n>std::numeric_limits<std::uint64_t>::max()-sum)throw\
    \ std::overflow_error(\"distinct factor count\");sum+=n;}\n    return sum;\n}\n\
    \nstruct PianoDirectionPlan {std::size_t violations;std::vector<std::size_t> keys;};\n\
    inline PianoDirectionPlan fewest_key_direction_breaks(const std::vector<int>&\
    \ notes,std::size_t keys=4,std::size_t state_cap=8000000){\n    if(!keys)throw\
    \ std::invalid_argument(\"positive key count required\");\n    if(notes.empty())return\
    \ {0,{}};\n    if(keys>state_cap/notes.size())throw std::length_error(\"piano\
    \ state budget\");\n    std::vector<std::size_t> parent(notes.size()*keys),d(keys),nx(keys);using\
    \ P=std::pair<std::size_t,std::size_t>;\n    auto inf=std::numeric_limits<std::size_t>::max();std::vector<P>\
    \ low(keys),high(keys);\n    for(std::size_t i=1;i<notes.size();++i){P l{inf,0},h=l;\n\
    \        for(std::size_t j=0;j<keys;++j){low[j]=l;l=std::min(l,P{d[j],j});auto\
    \ t=keys-1-j;high[t]=h;h=std::min(h,P{d[t],t});}\n        for(std::size_t j=0;j<keys;++j){auto\
    \ ok=notes[i-1]<notes[i]?low[j]:notes[i-1]>notes[i]?high[j]:P{d[j],j};\n     \
    \       auto v=std::min(ok,P{l.first+1,l.second});nx[j]=v.first;parent[i*keys+j]=v.second;}d.swap(nx);}\n\
    \    auto it=std::min_element(d.begin(),d.end());std::size_t j=std::size_t(it-d.begin());PianoDirectionPlan\
    \ out{*it,std::vector<std::size_t>(notes.size())};\n    for(auto i=notes.size();i>0;){--i;out.keys[i]=j;j=parent[i*keys+j];}return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/WordRepairsAndWeights.hpp
  requiredBy:
  - tests/sequence_text2_09.cpp
  - tests/sequence_text2_09_samples.cpp
  timestamp: '2026-12-27 02:34:40+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/WordRepairsAndWeights.hpp
layout: document
title: "\u6587\u5B57\u7A2E\u306E\u5236\u7D04\u4ED8\u304D\u7F6E\u63DB\u30FB\u30CF\u30DF\
  \u30F3\u30B0\u8DDD\u96E2\u306E\u6700\u9069\u5316"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-balanced-abc-avoid-two-bigrams"></a>

## 三文字を等数使い禁止された二連字を二つとも避ける

a,b,c各文字の共通個数と禁止する長さ2の語二つに対し、禁止語を連続片に持たずに全在庫を使う語を求める。

- **API:** `balanced_abc_without_two_pairs(n,p,q)`。禁止対は a,b,c のみ。二つは同じでもよい。
- **根拠:** ループ禁止があれば3文字を一巡する順序を反復し、残る高々1本の非ループ辺を避ける向きを選ぶ。両方とも非ループなら3ランで並べる。各禁止辺が排除する並べ方は6通り中2通りなので必ず残る。
- **計算量:** $O(N)$ 時間、出力を含め $O(N)$ 空間。

<a id="text-periodic-whole-palindrome-repair"></a>

## 周期と全文回文を同時に満たす最少置換

列と正の周期に対し、その周期を持ち、かつ全体が回文となる最少の位置置換を求める。

- **API:** `repair_palindromic_period(s,k)`。周期は $s_i=s_{i+k}$ の意味。長さが周期の倍数でなくても可。
- **根拠:** 周期で同一になる剰余 $r$ は、回文条件によって $(N-1-r)\bmod K$ と組になるだけ。各組で最多文字を選ぶのが必要置換数最少で、同率時は最小バイトを採る。
- **計算量:** $O(N+256\min(N,K))$ 時間、出力以外 $O(256)$ 空間。

<a id="text-class-consistent-bracket-assignment"></a>

## 同じ記号は同じ括弧にして正しい列に変換

記号列に対し、同じ記号の全出現を一律に開きか閉じ括弧へ割り当てて、正しい括弧列を作れるか求める。

- **API:** `bracket_by_symbol_class(s,class_cap=16)`。Byteクラス数 $A$ が既定16（設定時も30）を超える無自明入力は length_error。空列は有効。
- **根拠:** 分類ごとの2択を列挙する。先頭は開き・末尾は閉じの場合のみ検査し、全接頭辞の深さが非負で最後0なら受理。
- **計算量:** $O(N2^A)$ 時間、試行列を含め $O(N+256)$ 空間。

<a id="text-increment-reinsert-digit-minimum"></a>

## 取り出した桁を一つ増やして好きな位置へ差し戻す

十進桁列に対し、1桁を取り出し9を上限に1増やして任意位置へ挿入する操作を繰り返し、辞書順最小の列を求める。

- **API:** `minimum_increment_reinserted_digits(s)`。先頭ゼロ可。移動を省く桁は増えない。
- **根拠:** 残りの最小の桁をできる限り先に置くには、その最後の出現までにあるより大きい桁を移し、最小の桁は動かさないのが有利。この議論を小さい順に行うと、右により小さい桁がある位置だけ1増やして移す。残す桁は非減少なので、移動桁を混ぜて全体を昇順にできる。
- **計算量:** $O(N)$ 時間、出力以外 $O(10)$ 空間。

<a id="text-balanced-trim-zero-inside-one-outside"></a>

## 残す区間の0の個数と外側の1の個数の最大値の最小化

二進列に対し、前後を捨てて1区間を残し、残す0の数と捨てる1の数の最大を最小にする。

- **API:** `min_zero_inside_one_outside(s)`。空区間可。半開区間で返す。
- **根拠:** 1の総数を $H$ とする。長さが $H$ より短い区間は $H$ まで延長しても元の外側1数を費用が超えず、長い区間は縮めても元の内側0数を超えない。長さ $H$ なら二つの損失が等しいので、その長さで0が最少の窓を選ぶ。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-lex-smallest-equal-hamming"></a>

## 二つの二値列へのハミング距離が等しい辞書順最小列

同じ長さの二進列2本に対し、双方へのハミング距離が等しくなる二進列の辞書順最小値を求める。

- **API:** `least_equidistant_binary_word(a,b)`。距離の値そのものは指定しない。
- **根拠:** 一致位置は両距離に同じ影響なので0。異なる位置の半数で一方、残りで他方に合わせれば等距離になり、奇数個なら不可能。残り枠が許す限り0を採用する。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-choose-longest-kfold-embedded-word"></a>

## K回連結して部分列になる最長の語を選ぶ

元の列と正の反復数に対し、同じ語をK回連結した列が部分列となるような最長語を求める。

- **API:** `longest_repeatable_subsequence_word(s,k,max_len=7)`。$K=1$ は元の列。各文字の出現数を $K$ で割り下に丸めた合計 $B$ は既定7、設定しても10まで。超過は length_error。
- **根拠:** 各文字の使用上限の範囲で候補を深さ優先列挙し、K回の埋め込みを前から確認する。失敗した接頭辞を延ばしても成功しない。大きい文字から辿ると同長最初の解が最大。
- **計算量:** 候補数の上界 $C=\sum_{d=0}^B B!/(B-d)!$ として $O(NC+256)$ 時間、出力以外 $O(256+B)$ 空間。

<a id="text-costed-kept-literal-copies"></a>

## 削除による目標部分文字列の非交差出現数最大化と最小削除費用

列、非空の目標語、各位置の削除料金に対し、削除後に互いに重ならない目標語の連続出現を最多化し、そのための料金を最小化する。

- **API:** `best_costed_literal_harvest(s,pattern,deletion_cost)`。コピーとコピーの間には自由な文字を残せる。費用は非負、総和はuint64内。
- **根拠:** 次コピーの合致途中の長さを状態にする。コピー外では残すのは無料、途中で合わない文字を飛ばすには削除料が必要。合う文字を残すと次へ進み完走で1点。各状態で個数最大・同率費用最小を残す。
- **計算量:** 長さ $N,M>0$ で $O(NM+M)$ 時間、$O(M)$ 空間。

<a id="text-distinct-cyclic-alphabet-cuts"></a>

## 循環アルファベット上で隣接文字が一段ずつ進む相異なる部分文字列数

列と、各文字が一度だけ現れる循環順に対し、元の列の非空連続片で循環順に1文字ずつ進むものを綴りの重複なしに数える。

- **API:** `distinct_cyclic_alphabet_factors(s,cycle)`。既定順は英小文字。循環外の文字は走査の切れ目。答えがuint64を超えれば overflow_error。
- **根拠:** 循環が各文字を1回ずつ持つので、終端文字と長さから語は一意に決まる。各終字で循環順となる最大長を記録すると1からその長さまでが全て現れる。
- **計算量:** $O(N+256)$ 時間、$O(256)$ 空間。

<a id="text-ordered-key-direction-repair"></a>

## 隣接値の大小・等号関係の不一致数を最小化した有限値域列

整数列と正の値域幅が与えられる。同じ長さの割当列を値域から選び、隣接2項について元列と割当列の大小・等号関係が不一致となる箇所の数を最小化する。

- **API:** `fewest_key_direction_breaks(notes,keys=4,state_cap=8000000)`。同じ値が非隣接なら異なるキーも可。正のキー数、$NK$ が予算を超えると length_error。
- **根拠:** 最後のキー別の違反数をDPする。正しい大小なら前キー側の接頭/接尾最小、等号なら同じキーの値。違反側は全前キー最少に1を足した値と比較すればよい。選択元を保存して復元する。
- **計算量:** $O(NK)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/string/WordRepairsAndWeights.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto w=balanced_abc_without_two_pairs(3,"ab","cc"); assert(w.size()==9 && w.find("ab")==w.npos);
    assert(repair_palindromic_period("abca",2).changes==2);
    assert(bracket_by_symbol_class("abba")==std::nullopt);
    assert(minimum_increment_reinserted_digits("04829")=="02599");
    assert(min_zero_inside_one_outside("01010").cost==1);
    assert(least_equidistant_binary_word("000","011")=="001");
    assert(longest_repeatable_subsequence_word("letsleetcode",2)=="let");
    auto v=best_costed_literal_harvest("axba","ab",{1,7,3,1}); assert(v.copies==1 && v.deleted_cost==7);
    assert(distinct_cyclic_alphabet_factors("zab")==6);
    assert(fewest_key_direction_breaks({1,2,3,4,5}).violations==1);
}
~~~
