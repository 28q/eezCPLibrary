---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/WordRepairsAndWeights.hpp
    title: "\u6587\u5B57\u7A2E\u306E\u5236\u7D04\u4ED8\u304D\u7F6E\u63DB\u30FB\u30CF\
      \u30DF\u30F3\u30B0\u8DDD\u96E2\u306E\u6700\u9069\u5316"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \ out;\n}\n} // namespace eez::daily\n#line 2 \"tests/sequence_text2_09_samples.cpp\"\
    \n#include <iostream>\nint main(int argc,char**argv){\n    if(argc!=2||std::string(argv[1])!=\"\
    arc151_a\")return 2;\n    std::size_t n;std::string a,b;std::cin>>n>>a>>b;std::cout<<eez::daily::least_equidistant_binary_word(a,b).value_or(\"\
    -1\")<<'\\n';\n}\n"
  code: "#include \"../daily/string/WordRepairsAndWeights.hpp\"\n#include <iostream>\n\
    int main(int argc,char**argv){\n    if(argc!=2||std::string(argv[1])!=\"arc151_a\"\
    )return 2;\n    std::size_t n;std::string a,b;std::cin>>n>>a>>b;std::cout<<eez::daily::least_equidistant_binary_word(a,b).value_or(\"\
    -1\")<<'\\n';\n}\n"
  dependsOn:
  - daily/string/WordRepairsAndWeights.hpp
  isVerificationFile: false
  path: tests/sequence_text2_09_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:34:40+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_09_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_09_samples.cpp
- /library/tests/sequence_text2_09_samples.cpp.html
title: tests/sequence_text2_09_samples.cpp
---
