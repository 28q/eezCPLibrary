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
    \ out;\n}\n} // namespace eez::daily\n#line 2 \"tests/sequence_text2_09.cpp\"\n\
    #include <cassert>\n#include <iostream>\n#include <map>\n#include <random>\n#include\
    \ <set>\nusing namespace eez::daily;using S=std::string;using W=std::vector<S>;using\
    \ U=std::uint64_t;static std::size_t tests;\ntemplate<class F>static void words(const\
    \ S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c); }\nstatic S\
    \ take(const S&s,unsigned m){S w;for(std::size_t i=0;i<s.size();++i)if(m>>i&1)w+=s[i];return\
    \ w;}\nstatic int dist(const S&a,const S&b){int d=0;for(std::size_t j=0;j<a.size();++j)d+=a[j]!=b[j];return\
    \ d;}\nstatic bool balanced(const S&s){int d=0;for(char c:s){d+=c=='('?1:-1;if(d<0)return\
    \ false;}return d==0;}\nstatic void shape(){\n    W pairs;for(char a:S(\"abc\"\
    ))for(char b:S(\"abc\"))pairs.push_back(S(1,a)+b);\n    for(unsigned n=0;n<=7;++n)for(auto&\
    \ p:pairs)for(auto& q:pairs){auto w=balanced_abc_without_two_pairs(n,p,q);\n \
    \       assert(w.size()==3*n&&w.find(p)==w.npos&&w.find(q)==w.npos);for(char c:S(\"\
    abc\"))assert(std::size_t(std::count(w.begin(),w.end(),c))==n);++tests;}\n   \
    \ words(\"abc\",6,[](const S&s){\n        for(std::size_t k=1;k<=s.size()+1;++k){auto\
    \ got=repair_palindromic_period(s,k);std::optional<std::pair<int,S>> best;words(\"\
    abc\",int(std::min(k,s.size())),[&](const S&p){\n            if(p.size()!=std::min(k,s.size()))return;\n\
    \            S full;while(full.size()<s.size())full+=p;full.resize(s.size());if(S(full.rbegin(),full.rend())!=full)return;\n\
    \            auto score=std::pair{dist(full,s),full};if(!best||score<*best)best=score;});\n\
    \            assert(best&&best->first==int(got.changes)&&best->second==got.word);++tests;}\n\
    \        auto got=bracket_by_symbol_class(s);bool possible=false;for(unsigned\
    \ m=0;m<8;++m){S w;for(char c:s)w+=(m>>(c-'a')&1)?'(':')';possible|=balanced(w);}\n\
    \        assert(bool(got)==possible);if(got){assert(got->size()==s.size()&&balanced(*got));std::map<char,char>\
    \ image;for(std::size_t i=0;i<s.size();++i){\n            image.try_emplace(s[i],(*got)[i]);assert(image[s[i]]==(*got)[i]);}}++tests;\n\
    \        for(S cycle:{\"abc\",\"ac\",\"a\",\"cba\"}){S inf;for(std::size_t i=0;i<=s.size()+1;++i)inf+=cycle;\n\
    \            std::set<S> unique;for(std::size_t i=0;i<s.size();++i)for(std::size_t\
    \ j=i+1;j<=s.size();++j){auto t=s.substr(i,j-i);if(inf.find(t)!=inf.npos)unique.insert(t);}\n\
    \            assert(unique.size()==distinct_cyclic_alphabet_factors(s,cycle));++tests;}\n\
    \    });\n}\nstatic void moves(){\n    words(\"079\",5,[](const S&s){S best=s;for(unsigned\
    \ mask=0;mask<(1u<<s.size());++mask){\n        std::vector<unsigned> p(s.size());for(unsigned\
    \ i=0;i<p.size();++i)p[i]=i;\n        do{bool ok=true;int prev=-1;S w;for(auto\
    \ j:p){bool moved=(mask>>j)&1;\n            if(!moved){ok&=int(j)>prev;prev=int(j);}w+=moved?std::min('9',char(s[j]+1)):s[j];}\n\
    \            if(ok)best=std::min(best,w);\n        }while(std::next_permutation(p.begin(),p.end()));\n\
    \    }assert(minimum_increment_reinserted_digits(s)==best);++tests;});\n    words(\"\
    01\",9,[](const S&s){std::size_t best=s.size();for(std::size_t i=0;i<=s.size();++i)for(std::size_t\
    \ j=i;j<=s.size();++j){\n            std::size_t left=0,right=0;for(std::size_t\
    \ v=0;v<s.size();++v)if(i<=v&&v<j)left+=s[v]=='0';else right+=s[v]=='1';best=std::min(best,std::max(left,right));}\n\
    \        auto c=min_zero_inside_one_outside(s);assert(c.l<=c.r&&c.r<=s.size()&&best==c.cost);auto\
    \ inner=s.substr(c.l,c.r-c.l),outer=s.substr(0,c.l)+s.substr(c.r);\n        assert(c.cost==std::size_t(std::max(std::count(inner.begin(),inner.end(),'0'),std::count(outer.begin(),outer.end(),'1'))));++tests;\n\
    \        if(s.size()<=6)words(\"01\",int(s.size()),[&](const S&t){if(t.size()!=s.size())return;std::optional<S>\
    \ want;words(\"01\",int(s.size()),[&](const S&w){\n            if(w.size()==s.size()&&dist(w,s)==dist(w,t)&&(!want||w<*want))want=w;});assert(want==least_equidistant_binary_word(s,t));++tests;});\n\
    \    });\n}\nstatic void collect(){\n    words(\"ab\",8,[](const S&s){for(unsigned\
    \ k=1;k<=4;++k){S best;\n        std::set<S> subs;for(unsigned m=0;m<(1u<<s.size());++m)subs.insert(take(s,m));\n\
    \        for(const auto& w:subs){S v;for(unsigned i=0;i<k;++i)v+=w;if(subs.contains(v)&&(w.size()>best.size()||(w.size()==best.size()&&w>best)))best=w;}\n\
    \        assert(longest_repeatable_subsequence_word(s,k)==best);++tests;}\n  \
    \      for(S p:{\"a\",\"ab\",\"aa\",\"baa\",\"bbb\"}){std::vector<U> fees(s.size());for(std::size_t\
    \ i=0;i<s.size();++i)fees[i]=(i*i+7*i+1)%31;\n            std::pair<int,U> best{0,0};for(unsigned\
    \ m=0;m<(1u<<s.size());++m){auto w=take(s,m);U cost=0;for(std::size_t i=0;i<fees.size();++i)if(!(m>>i&1))cost+=fees[i];\n\
    \                std::size_t pos=0;int count=0;while((pos=w.find(p,pos))!=w.npos){++count;pos+=p.size();}best=std::min(best,std::pair{-count,cost});}\n\
    \            auto got=best_costed_literal_harvest(s,p,fees);assert(int(got.copies)==-best.first&&got.deleted_cost==best.second);++tests;}\n\
    \    });\n    words(\"012\",6,[](const S&s){std::vector<int> notes;for(char c:s)notes.push_back(c-'0');\n\
    \        auto sign=[](int a,int b){return (a>b)-(a<b);};for(unsigned K=1;K<=3;++K){std::size_t\
    \ best=s.size();auto score=[&](const auto& x){\n            std::size_t wrong=0;for(std::size_t\
    \ i=1;i<x.size();++i)wrong+=sign(x[i-1],x[i])!=sign(notes[i-1],notes[i]);return\
    \ wrong;};\n            words(S(\"012\").substr(0,K),int(s.size()),[&](const S&v){if(v.size()==s.size())best=std::min(best,score(v));});\n\
    \            auto got=fewest_key_direction_breaks(notes,K);assert(got.keys.size()==s.size()&&got.violations==best&&score(got.keys)==best);for(auto\
    \ j:got.keys)assert(j<K);++tests;}\n    });\n}\nint main(){shape();moves();collect();std::cout<<tests<<\"\
    \ independent checks\\n\";}\n"
  code: "#include \"../daily/string/WordRepairsAndWeights.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <map>\n#include <random>\n#include <set>\nusing\
    \ namespace eez::daily;using S=std::string;using W=std::vector<S>;using U=std::uint64_t;static\
    \ std::size_t tests;\ntemplate<class F>static void words(const S&a,int n,F f,S\
    \ s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c); }\nstatic S take(const S&s,unsigned\
    \ m){S w;for(std::size_t i=0;i<s.size();++i)if(m>>i&1)w+=s[i];return w;}\nstatic\
    \ int dist(const S&a,const S&b){int d=0;for(std::size_t j=0;j<a.size();++j)d+=a[j]!=b[j];return\
    \ d;}\nstatic bool balanced(const S&s){int d=0;for(char c:s){d+=c=='('?1:-1;if(d<0)return\
    \ false;}return d==0;}\nstatic void shape(){\n    W pairs;for(char a:S(\"abc\"\
    ))for(char b:S(\"abc\"))pairs.push_back(S(1,a)+b);\n    for(unsigned n=0;n<=7;++n)for(auto&\
    \ p:pairs)for(auto& q:pairs){auto w=balanced_abc_without_two_pairs(n,p,q);\n \
    \       assert(w.size()==3*n&&w.find(p)==w.npos&&w.find(q)==w.npos);for(char c:S(\"\
    abc\"))assert(std::size_t(std::count(w.begin(),w.end(),c))==n);++tests;}\n   \
    \ words(\"abc\",6,[](const S&s){\n        for(std::size_t k=1;k<=s.size()+1;++k){auto\
    \ got=repair_palindromic_period(s,k);std::optional<std::pair<int,S>> best;words(\"\
    abc\",int(std::min(k,s.size())),[&](const S&p){\n            if(p.size()!=std::min(k,s.size()))return;\n\
    \            S full;while(full.size()<s.size())full+=p;full.resize(s.size());if(S(full.rbegin(),full.rend())!=full)return;\n\
    \            auto score=std::pair{dist(full,s),full};if(!best||score<*best)best=score;});\n\
    \            assert(best&&best->first==int(got.changes)&&best->second==got.word);++tests;}\n\
    \        auto got=bracket_by_symbol_class(s);bool possible=false;for(unsigned\
    \ m=0;m<8;++m){S w;for(char c:s)w+=(m>>(c-'a')&1)?'(':')';possible|=balanced(w);}\n\
    \        assert(bool(got)==possible);if(got){assert(got->size()==s.size()&&balanced(*got));std::map<char,char>\
    \ image;for(std::size_t i=0;i<s.size();++i){\n            image.try_emplace(s[i],(*got)[i]);assert(image[s[i]]==(*got)[i]);}}++tests;\n\
    \        for(S cycle:{\"abc\",\"ac\",\"a\",\"cba\"}){S inf;for(std::size_t i=0;i<=s.size()+1;++i)inf+=cycle;\n\
    \            std::set<S> unique;for(std::size_t i=0;i<s.size();++i)for(std::size_t\
    \ j=i+1;j<=s.size();++j){auto t=s.substr(i,j-i);if(inf.find(t)!=inf.npos)unique.insert(t);}\n\
    \            assert(unique.size()==distinct_cyclic_alphabet_factors(s,cycle));++tests;}\n\
    \    });\n}\nstatic void moves(){\n    words(\"079\",5,[](const S&s){S best=s;for(unsigned\
    \ mask=0;mask<(1u<<s.size());++mask){\n        std::vector<unsigned> p(s.size());for(unsigned\
    \ i=0;i<p.size();++i)p[i]=i;\n        do{bool ok=true;int prev=-1;S w;for(auto\
    \ j:p){bool moved=(mask>>j)&1;\n            if(!moved){ok&=int(j)>prev;prev=int(j);}w+=moved?std::min('9',char(s[j]+1)):s[j];}\n\
    \            if(ok)best=std::min(best,w);\n        }while(std::next_permutation(p.begin(),p.end()));\n\
    \    }assert(minimum_increment_reinserted_digits(s)==best);++tests;});\n    words(\"\
    01\",9,[](const S&s){std::size_t best=s.size();for(std::size_t i=0;i<=s.size();++i)for(std::size_t\
    \ j=i;j<=s.size();++j){\n            std::size_t left=0,right=0;for(std::size_t\
    \ v=0;v<s.size();++v)if(i<=v&&v<j)left+=s[v]=='0';else right+=s[v]=='1';best=std::min(best,std::max(left,right));}\n\
    \        auto c=min_zero_inside_one_outside(s);assert(c.l<=c.r&&c.r<=s.size()&&best==c.cost);auto\
    \ inner=s.substr(c.l,c.r-c.l),outer=s.substr(0,c.l)+s.substr(c.r);\n        assert(c.cost==std::size_t(std::max(std::count(inner.begin(),inner.end(),'0'),std::count(outer.begin(),outer.end(),'1'))));++tests;\n\
    \        if(s.size()<=6)words(\"01\",int(s.size()),[&](const S&t){if(t.size()!=s.size())return;std::optional<S>\
    \ want;words(\"01\",int(s.size()),[&](const S&w){\n            if(w.size()==s.size()&&dist(w,s)==dist(w,t)&&(!want||w<*want))want=w;});assert(want==least_equidistant_binary_word(s,t));++tests;});\n\
    \    });\n}\nstatic void collect(){\n    words(\"ab\",8,[](const S&s){for(unsigned\
    \ k=1;k<=4;++k){S best;\n        std::set<S> subs;for(unsigned m=0;m<(1u<<s.size());++m)subs.insert(take(s,m));\n\
    \        for(const auto& w:subs){S v;for(unsigned i=0;i<k;++i)v+=w;if(subs.contains(v)&&(w.size()>best.size()||(w.size()==best.size()&&w>best)))best=w;}\n\
    \        assert(longest_repeatable_subsequence_word(s,k)==best);++tests;}\n  \
    \      for(S p:{\"a\",\"ab\",\"aa\",\"baa\",\"bbb\"}){std::vector<U> fees(s.size());for(std::size_t\
    \ i=0;i<s.size();++i)fees[i]=(i*i+7*i+1)%31;\n            std::pair<int,U> best{0,0};for(unsigned\
    \ m=0;m<(1u<<s.size());++m){auto w=take(s,m);U cost=0;for(std::size_t i=0;i<fees.size();++i)if(!(m>>i&1))cost+=fees[i];\n\
    \                std::size_t pos=0;int count=0;while((pos=w.find(p,pos))!=w.npos){++count;pos+=p.size();}best=std::min(best,std::pair{-count,cost});}\n\
    \            auto got=best_costed_literal_harvest(s,p,fees);assert(int(got.copies)==-best.first&&got.deleted_cost==best.second);++tests;}\n\
    \    });\n    words(\"012\",6,[](const S&s){std::vector<int> notes;for(char c:s)notes.push_back(c-'0');\n\
    \        auto sign=[](int a,int b){return (a>b)-(a<b);};for(unsigned K=1;K<=3;++K){std::size_t\
    \ best=s.size();auto score=[&](const auto& x){\n            std::size_t wrong=0;for(std::size_t\
    \ i=1;i<x.size();++i)wrong+=sign(x[i-1],x[i])!=sign(notes[i-1],notes[i]);return\
    \ wrong;};\n            words(S(\"012\").substr(0,K),int(s.size()),[&](const S&v){if(v.size()==s.size())best=std::min(best,score(v));});\n\
    \            auto got=fewest_key_direction_breaks(notes,K);assert(got.keys.size()==s.size()&&got.violations==best&&score(got.keys)==best);for(auto\
    \ j:got.keys)assert(j<K);++tests;}\n    });\n}\nint main(){shape();moves();collect();std::cout<<tests<<\"\
    \ independent checks\\n\";}\n"
  dependsOn:
  - daily/string/WordRepairsAndWeights.hpp
  isVerificationFile: false
  path: tests/sequence_text2_09.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:34:40+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_09.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_09.cpp
- /library/tests/sequence_text2_09.cpp.html
title: tests/sequence_text2_09.cpp
---
