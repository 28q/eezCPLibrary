---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/WordRepetitionAndSelection.hpp
    title: "\u6587\u5B57\u5217\u306E\u53CD\u5FA9\u30FB\u90E8\u5206\u5217\u9078\u629E\
      \u30FB\u7E2E\u7D04"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/WordRepetitionAndSelection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WordRepetitionAndSelection.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <set>\n#include <stdexcept>\n\
    #include <string>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace word_selection_exact {\ninline void add(std::uint64_t&\
    \ x,std::uint64_t y){\n    if(y>std::numeric_limits<std::uint64_t>::max()-x)throw\
    \ std::overflow_error(\"exact word count exceeds uint64\");\n    x+=y;\n}\n}\n\
    // Duplicate each individual source byte zero or one extra time.\ninline std::string\
    \ smallest_optional_duplication(std::string_view s) {\n    std::string out;\n\
    \    for(std::size_t l=0;l<s.size();){auto r=l+1;while(r<s.size()&&s[r]==s[l])++r;\n\
    \        out.append(s.substr(l,r-l));\n        if(r<s.size()&&static_cast<unsigned\
    \ char>(s[l])<static_cast<unsigned char>(s[r]))out.append(s.substr(l,r-l));\n\
    \        l=r;}\n    return out;\n}\n\ninline std::optional<std::pair<std::string,std::string>>\
    \ split_sum_avoiding_digits(std::string_view number,std::string_view forbidden=\"\
    4\"){\n    if(number.empty()||(number.size()>1&&number[0]=='0'))throw std::invalid_argument(\"\
    canonical decimal required\");\n    for(char c:number)if(c<'0'||c>'9')throw std::invalid_argument(\"\
    decimal digit required\");\n    std::array<bool,10> allowed;allowed.fill(true);\n\
    \    for(char c:forbidden){if(c<'1'||c>'9')throw std::invalid_argument(\"only\
    \ nonzero digits may be forbidden\");allowed[c-'0']=false;}\n    struct From{unsigned\
    \ char prev=255,pair=0;};std::vector<std::array<From,8>> hist(number.size()+1);hist[0][0].prev=0;\n\
    \    for(std::size_t i=0;i<number.size();++i){auto d=number[number.size()-1-i]-'0';\n\
    \        for(unsigned st=0;st<8;++st)if(hist[i][st].prev!=255)\n            for(int\
    \ x=0;x<10;++x)if(allowed[x])for(int y=0;y<10;++y)if(allowed[y]){\n          \
    \      auto sum=x+y+int(st&1);if(sum%10!=d)continue;\n                auto nxt=(sum/10)|(int(st)&6)|(x?2:0)|(y?4:0);\n\
    \                if(hist[i+1][nxt].prev==255)hist[i+1][nxt]={static_cast<unsigned\
    \ char>(st),static_cast<unsigned char>(10*x+y)};}}\n    if(hist.back()[6].prev==255)return\
    \ {};\n    std::string x,y;unsigned st=6;for(auto i=number.size();i>0;--i){auto\
    \ p=hist[i][st];x+=char('0'+p.pair/10);y+=char('0'+p.pair%10);st=p.prev;}\n  \
    \  x.erase(0,x.find_first_not_of('0'));y.erase(0,y.find_first_not_of('0'));return\
    \ std::pair{std::move(x),std::move(y)};\n}\n\nstruct BinaryPreferenceChoice {std::uint64_t\
    \ cost;std::string word;};\n// Minimize total Hamming distance to explicit preferences,\
    \ excluding explicit forbidden words.\ninline std::optional<BinaryPreferenceChoice>\
    \ least_complaint_unlisted_word(std::size_t length,const std::vector<std::string>&\
    \ preferences,\n                                                             \
    \             const std::set<std::string>& forbidden){\n    std::vector<std::size_t>\
    \ one(length);\n    auto check=[&](const std::string& w){if(w.size()!=length||w.find_first_not_of(\"\
    01\")!=w.npos)throw std::invalid_argument(\"equal-length binary words required\"\
    );};\n    for(auto& w:preferences){check(w);for(std::size_t i=0;i<length;++i)one[i]+=w[i]=='1';}\n\
    \    for(auto& w:forbidden)check(w);\n    if(length&&preferences.size()>std::numeric_limits<std::uint64_t>::max()/length)throw\
    \ std::length_error(\"cost cap\");\n    using Candidate=std::pair<std::uint64_t,std::string>;std::vector<Candidate>\
    \ current{{0,\"\"}};\n    for(std::size_t i=0;i<length;++i){std::vector<Candidate>\
    \ next;\n        for(auto& [cost,w]:current){next.emplace_back(cost+one[i],w+'0');next.emplace_back(cost+preferences.size()-one[i],w+'1');}\n\
    \        std::sort(next.begin(),next.end());if(next.size()>forbidden.size()+1)next.resize(forbidden.size()+1);current=std::move(next);}\n\
    \    for(auto& [c,w]:current)if(!forbidden.contains(w))return BinaryPreferenceChoice{c,std::move(w)};\n\
    \    return {};\n}\n\n// Keep only paths having no proper ancestor among the listed\
    \ absolute paths.\ninline std::vector<std::string> minimal_listed_directory_roots(const\
    \ std::vector<std::string>& paths){\n    std::vector<std::string> keys;for(auto&\
    \ p:paths){\n        if(p.empty()||p[0]!='/'||(p.size()>1&&p.back()=='/')||p.find(\"\
    //\")!=p.npos)throw std::invalid_argument(\"canonical absolute components required\"\
    );\n        for(std::size_t l=1;l<p.size();){auto r=p.find('/',l);if(r==p.npos)r=p.size();auto\
    \ piece=std::string_view(p).substr(l,r-l);\n            if(piece==\".\"||piece==\"\
    ..\")throw std::invalid_argument(\"dot components are not canonical\");\n    \
    \        l=r+1;}\n        keys.push_back(p==\"/\"?p:p+\"/\");}\n    std::sort(keys.begin(),keys.end());std::vector<std::string>\
    \ ans;std::string last;\n    for(auto& key:keys)if(last.empty()||!key.starts_with(last)){\n\
    \        ans.push_back(key==\"/\"?key:key.substr(0,key.size()-1));last=key;}\n\
    \    return ans;\n}\n\n// Distinct nonempty binary subsequences in canonical notation:\
    \ only \"0\" may begin with 0.\ninline std::uint32_t distinct_canonical_binary_subsequences(std::string_view\
    \ s) {\n    constexpr std::uint32_t mod=1000000007;std::uint32_t zero=0,one=0,standalone=0;\n\
    \    for(char c:s){auto n=(zero+one)%mod;if(c=='1')one=(n+1)%mod;\n        else\
    \ if(c=='0'){zero=n;standalone=1;}else throw std::invalid_argument(\"two binary\
    \ digits required\");}\n    return ((zero+one)%mod+standalone)%mod;\n}\n\ninline\
    \ std::uint64_t single_substitution_substring_pairs(std::string_view a,std::string_view\
    \ b){\n    std::uint64_t count=0;\n    auto diagonal=[&](std::size_t i,std::size_t\
    \ j){std::uint64_t equal=0,one=0;\n        for(;i<a.size()&&j<b.size();++i,++j){\n\
    \            if(a[i]==b[j])++equal;else{one=equal+1;equal=0;}word_selection_exact::add(count,one);}\n\
    \    };\n    if(a.empty()||b.empty())return 0;\n    for(std::size_t i=0;i<a.size();++i)diagonal(i,0);\n\
    \    for(std::size_t j=1;j<b.size();++j)diagonal(0,j);\n    return count;\n}\n\
    \ninline std::size_t longest_two_source_palindromic_subsequence(std::string_view\
    \ a,std::string_view b){\n    if(a.empty()||b.empty())return 0;\n    std::string\
    \ s(a);s+=b;std::vector<std::size_t> dp(s.size());std::size_t best=0;\n    for(auto\
    \ i=s.size();i>0;){--i;std::size_t inner=0;dp[i]=1;\n        for(auto j=i+1;j<s.size();++j){auto\
    \ old=dp[j];if(s[i]==s[j]){\n            dp[j]=inner+2;if(i<a.size()&&j>=a.size())best=std::max(best,dp[j]);}\n\
    \            else dp[j]=std::max(old,dp[j-1]);\n            inner=old;}}\n   \
    \ return best;\n}\n\n// For every nonempty substring, sum the maximum number of\
    \ ordered, nonoverlapping\n// copies of pattern obtainable as subsequences (positions\
    \ may be skipped).\ninline std::uint64_t sum_substring_pattern_harvest(std::string_view\
    \ s,std::string_view pattern){\n    if(pattern.empty())throw std::invalid_argument(\"\
    empty pattern would be unbounded\");\n    std::vector<std::uint64_t> count(pattern.size()),next(count.size());std::uint64_t\
    \ ending=0,sum=0;\n    for(char c:s){++count[0];std::fill(next.begin(),next.end(),0);\n\
    \        for(std::size_t phase=0;phase<count.size();++phase){\n            auto\
    \ q=phase;if(c==pattern[phase]&&++q==pattern.size()){q=0;word_selection_exact::add(ending,count[phase]);}\n\
    \            next[q]+=count[phase];\n        }\n        word_selection_exact::add(sum,ending);count.swap(next);}\n\
    \    return sum;\n}\n\n// Score ()=1, (A)=2*score(A), AB=score(A)+score(B).\n\
    inline std::uint64_t nested_pair_reduction_score(std::string_view s){\n    std::size_t\
    \ depth=0;bool was_open=false;std::uint64_t ans=0;\n    for(char c:s){if(c=='('){++depth;was_open=true;}\n\
    \        else if(c==')'&&depth){--depth;if(was_open){if(depth>=64)throw std::overflow_error(\"\
    parenthesis score exceeds uint64\");\n                word_selection_exact::add(ans,std::uint64_t(1)<<depth);}was_open=false;}\n\
    \        else throw std::invalid_argument(\"unbalanced parentheses\");}\n    if(depth)throw\
    \ std::invalid_argument(\"unbalanced parentheses\");\n    return ans;\n}\n\ninline\
    \ std::string strip_outer_primitive_pairs(std::string_view s){\n    std::size_t\
    \ depth=0;std::string out;for(char c:s){if(c=='('){if(depth++)out+=c;}\n     \
    \   else if(c==')'&&depth){if(--depth)out+=c;}else throw std::invalid_argument(\"\
    unbalanced parentheses\");}\n    if(depth)throw std::invalid_argument(\"unbalanced\
    \ parentheses\");\n    return out;\n}\n} // namespace eez::daily\n#line 2 \"tests/sequence_text2_08.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <random>\nusing namespace\
    \ eez::daily;using S=std::string;using W=std::vector<S>;using U=std::uint64_t;static\
    \ std::size_t tests;\ntemplate<class F>static void words(const S&a,int n,F f,S\
    \ s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\nstatic bool pal(const S&s){return\
    \ std::equal(s.begin(),s.end(),s.rbegin());}\nstatic S subset(const S&s,unsigned\
    \ m){S t;for(std::size_t i=0;i<s.size();++i)if(m>>i&1)t+=s[i];return t;}\nstatic\
    \ void strings(){\n    words(\"ab\",9,[](const S&s){std::optional<S> min;for(unsigned\
    \ m=0;m<(1u<<s.size());++m){S t;for(std::size_t i=0;i<s.size();++i){t+=s[i];if(m>>i&1)t+=s[i];}\n\
    \            if(!min||t<*min)min=t;}assert(smallest_optional_duplication(s)==min);++tests;\n\
    \        S b=s;for(auto&c:b)c=char(c-'a'+'0');std::set<S> positive;for(unsigned\
    \ m=1;m<(1u<<s.size());++m){auto v=subset(b,m);if(v==\"0\"||v[0]!='0')positive.insert(v);}\n\
    \        assert(distinct_canonical_binary_subsequences(b)==positive.size());++tests;\n\
    \        for(S target:{\"a\",\"ab\",\"ba\",\"aba\",\"bbb\"}){U sum=0;for(std::size_t\
    \ i=0;i<s.size();++i)for(std::size_t j=i+1;j<=s.size();++j){S v=s.substr(i,j-i);std::size_t\
    \ best=0;\n            for(unsigned m=0;m<(1u<<v.size());++m){auto x=subset(v,m);if(x.size()%target.size())continue;\n\
    \                bool ok=true;for(std::size_t z=0;z<x.size();++z)ok&=x[z]==target[z%target.size()];if(ok)best=std::max(best,x.size()/target.size());}sum+=best;}\n\
    \            assert(sum_substring_pattern_harvest(s,target)==sum);++tests;}\n\
    \    });\n    words(\"ab\",5,[](const S&a){words(\"ab\",5,[&](const S&b){U one=0;for(std::size_t\
    \ i=0;i<a.size();++i)for(std::size_t j=0;j<b.size();++j){int d=0;\n          \
    \  for(std::size_t len=0;i+len<a.size()&&j+len<b.size();++len){d+=a[i+len]!=b[j+len];one+=d==1;}}\n\
    \        assert(single_substitution_substring_pairs(a,b)==one);++tests;\n    \
    \    std::size_t best=0;for(unsigned x=1;x<(1u<<a.size());++x)for(unsigned y=1;y<(1u<<b.size());++y){\n\
    \            auto s=subset(a,x)+subset(b,y);if(pal(s))best=std::max(best,s.size());}\n\
    \        assert(longest_two_source_palindromic_subsequence(a,b)==best);++tests;\n\
    \    });});\n}\nstatic void constraints(){\n    for(unsigned mask=0;mask<64;++mask){S\
    \ bad;for(unsigned i=0;i<6;++i)if(mask>>i&1)bad+=char('1'+i);\n        auto good=[&](int\
    \ v){return std::to_string(v).find_first_of(bad)==S::npos;};\n        for(int\
    \ n=0;n<=240;++n){bool ok=false;for(int x=1;x<n;++x)if(good(x)&&good(n-x))ok=true;\n\
    \            auto res=split_sum_avoiding_digits(std::to_string(n),bad);assert(bool(res)==ok);if(ok){int\
    \ x=std::stoi(res->first),y=std::stoi(res->second);assert(x>0&&y>0&&x+y==n&&good(x)&&good(y));}++tests;}}\n\
    \    std::mt19937 gen(33581);for(int rep=0;rep<8000;++rep){int n=gen()%7;W dict,forbid,all;words(\"\
    01\",n,[&](const S&s){if(int(s.size())==n)all.push_back(s);});\n        for(int\
    \ i=0,k=int(gen()%10);i<k;++i)dict.push_back(all[gen()%all.size()]);\n       \
    \ for(auto&w:all)if(gen()%3)forbid.push_back(w);\n        std::set<S> blocked(forbid.begin(),forbid.end());\n\
    \        std::optional<std::pair<U,S>> best;for(auto&w:all)if(!blocked.contains(w)){U\
    \ score=0;for(auto&p:dict)for(int i=0;i<n;++i)score+=w[i]!=p[i];\n           \
    \ std::pair<U,S> now{score,w};if(!best||now<*best)best=now;}\n        auto got=least_complaint_unlisted_word(n,dict,blocked);assert(bool(got)==bool(best));if(got)assert(got->word==best->second&&got->cost==best->first);++tests;\n\
    \    }\n    W paths{\"/\",\"/a\",\"/a/b\",\"/a/b/d\",\"/a!\",\"/a!/b\",\"/a/x\"\
    ,\"/a-\",\"/b\",\"/z.x\"};\n    for(unsigned m=0;m<(1u<<paths.size());++m){W set;for(std::size_t\
    \ i=0;i<paths.size();++i)if(m>>i&1)set.push_back(paths[i]);\n        W expected;for(auto&p:set){bool\
    \ covered=false;for(auto&q:set)if(q!=p&&(q==\"/\"||p.starts_with(q+\"/\")))covered=true;if(!covered)expected.push_back(p);}\n\
    \        std::reverse(set.begin(),set.end());if(!set.empty())set.push_back(set.front());auto\
    \ got=minimal_listed_directory_roots(set);std::sort(got.begin(),got.end());std::sort(expected.begin(),expected.end());assert(got==expected);++tests;\n\
    \    }\n}\nstatic void brackets(){\n    words(\"()\",14,[](const S&s){std::vector<std::size_t>\
    \ stack,ends;bool ok=true;for(std::size_t i=0;i<s.size();++i){if(s[i]=='(')stack.push_back(i);else\
    \ if(stack.empty()){ok=false;break;}\n        else{stack.pop_back();if(stack.empty())ends.push_back(i+1);}}\n\
    \        ok&=stack.empty();if(!ok){try{(void)strip_outer_primitive_pairs(s);assert(false);}catch(const\
    \ std::invalid_argument&){}try{(void)nested_pair_reduction_score(s);assert(false);}catch(const\
    \ std::invalid_argument&){}tests+=2;return;}\n        auto rec=[&](auto&& f,const\
    \ S&w)->U{if(w.empty())return 0;int d=0;std::size_t cut=0;for(char c:w){++cut;d+=c=='('?1:-1;if(!d)break;}\n\
    \            if(cut==2)return 1+f(f,w.substr(2));\n            return 2*f(f,w.substr(1,cut-2))+f(f,w.substr(cut));};\n\
    \        S stripped;std::size_t p=0;for(auto e:ends){stripped+=s.substr(p+1,e-p-2);p=e;}assert(strip_outer_primitive_pairs(s)==stripped&&nested_pair_reduction_score(s)==rec(rec,s));tests+=2;\n\
    \    });\n    assert(nested_pair_reduction_score(S(64,'(')+S(64,')'))==(U(1)<<63));bool\
    \ overflow=false;try{(void)nested_pair_reduction_score(S(65,'(')+S(65,')'));}catch(const\
    \ std::overflow_error&){overflow=true;}assert(overflow);\n}\nint main(){strings();constraints();brackets();std::cout<<tests<<\"\
    \ independent checks\\n\";}\n"
  code: "#include \"../daily/string/WordRepetitionAndSelection.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <random>\nusing namespace eez::daily;using S=std::string;using\
    \ W=std::vector<S>;using U=std::uint64_t;static std::size_t tests;\ntemplate<class\
    \ F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\n\
    static bool pal(const S&s){return std::equal(s.begin(),s.end(),s.rbegin());}\n\
    static S subset(const S&s,unsigned m){S t;for(std::size_t i=0;i<s.size();++i)if(m>>i&1)t+=s[i];return\
    \ t;}\nstatic void strings(){\n    words(\"ab\",9,[](const S&s){std::optional<S>\
    \ min;for(unsigned m=0;m<(1u<<s.size());++m){S t;for(std::size_t i=0;i<s.size();++i){t+=s[i];if(m>>i&1)t+=s[i];}\n\
    \            if(!min||t<*min)min=t;}assert(smallest_optional_duplication(s)==min);++tests;\n\
    \        S b=s;for(auto&c:b)c=char(c-'a'+'0');std::set<S> positive;for(unsigned\
    \ m=1;m<(1u<<s.size());++m){auto v=subset(b,m);if(v==\"0\"||v[0]!='0')positive.insert(v);}\n\
    \        assert(distinct_canonical_binary_subsequences(b)==positive.size());++tests;\n\
    \        for(S target:{\"a\",\"ab\",\"ba\",\"aba\",\"bbb\"}){U sum=0;for(std::size_t\
    \ i=0;i<s.size();++i)for(std::size_t j=i+1;j<=s.size();++j){S v=s.substr(i,j-i);std::size_t\
    \ best=0;\n            for(unsigned m=0;m<(1u<<v.size());++m){auto x=subset(v,m);if(x.size()%target.size())continue;\n\
    \                bool ok=true;for(std::size_t z=0;z<x.size();++z)ok&=x[z]==target[z%target.size()];if(ok)best=std::max(best,x.size()/target.size());}sum+=best;}\n\
    \            assert(sum_substring_pattern_harvest(s,target)==sum);++tests;}\n\
    \    });\n    words(\"ab\",5,[](const S&a){words(\"ab\",5,[&](const S&b){U one=0;for(std::size_t\
    \ i=0;i<a.size();++i)for(std::size_t j=0;j<b.size();++j){int d=0;\n          \
    \  for(std::size_t len=0;i+len<a.size()&&j+len<b.size();++len){d+=a[i+len]!=b[j+len];one+=d==1;}}\n\
    \        assert(single_substitution_substring_pairs(a,b)==one);++tests;\n    \
    \    std::size_t best=0;for(unsigned x=1;x<(1u<<a.size());++x)for(unsigned y=1;y<(1u<<b.size());++y){\n\
    \            auto s=subset(a,x)+subset(b,y);if(pal(s))best=std::max(best,s.size());}\n\
    \        assert(longest_two_source_palindromic_subsequence(a,b)==best);++tests;\n\
    \    });});\n}\nstatic void constraints(){\n    for(unsigned mask=0;mask<64;++mask){S\
    \ bad;for(unsigned i=0;i<6;++i)if(mask>>i&1)bad+=char('1'+i);\n        auto good=[&](int\
    \ v){return std::to_string(v).find_first_of(bad)==S::npos;};\n        for(int\
    \ n=0;n<=240;++n){bool ok=false;for(int x=1;x<n;++x)if(good(x)&&good(n-x))ok=true;\n\
    \            auto res=split_sum_avoiding_digits(std::to_string(n),bad);assert(bool(res)==ok);if(ok){int\
    \ x=std::stoi(res->first),y=std::stoi(res->second);assert(x>0&&y>0&&x+y==n&&good(x)&&good(y));}++tests;}}\n\
    \    std::mt19937 gen(33581);for(int rep=0;rep<8000;++rep){int n=gen()%7;W dict,forbid,all;words(\"\
    01\",n,[&](const S&s){if(int(s.size())==n)all.push_back(s);});\n        for(int\
    \ i=0,k=int(gen()%10);i<k;++i)dict.push_back(all[gen()%all.size()]);\n       \
    \ for(auto&w:all)if(gen()%3)forbid.push_back(w);\n        std::set<S> blocked(forbid.begin(),forbid.end());\n\
    \        std::optional<std::pair<U,S>> best;for(auto&w:all)if(!blocked.contains(w)){U\
    \ score=0;for(auto&p:dict)for(int i=0;i<n;++i)score+=w[i]!=p[i];\n           \
    \ std::pair<U,S> now{score,w};if(!best||now<*best)best=now;}\n        auto got=least_complaint_unlisted_word(n,dict,blocked);assert(bool(got)==bool(best));if(got)assert(got->word==best->second&&got->cost==best->first);++tests;\n\
    \    }\n    W paths{\"/\",\"/a\",\"/a/b\",\"/a/b/d\",\"/a!\",\"/a!/b\",\"/a/x\"\
    ,\"/a-\",\"/b\",\"/z.x\"};\n    for(unsigned m=0;m<(1u<<paths.size());++m){W set;for(std::size_t\
    \ i=0;i<paths.size();++i)if(m>>i&1)set.push_back(paths[i]);\n        W expected;for(auto&p:set){bool\
    \ covered=false;for(auto&q:set)if(q!=p&&(q==\"/\"||p.starts_with(q+\"/\")))covered=true;if(!covered)expected.push_back(p);}\n\
    \        std::reverse(set.begin(),set.end());if(!set.empty())set.push_back(set.front());auto\
    \ got=minimal_listed_directory_roots(set);std::sort(got.begin(),got.end());std::sort(expected.begin(),expected.end());assert(got==expected);++tests;\n\
    \    }\n}\nstatic void brackets(){\n    words(\"()\",14,[](const S&s){std::vector<std::size_t>\
    \ stack,ends;bool ok=true;for(std::size_t i=0;i<s.size();++i){if(s[i]=='(')stack.push_back(i);else\
    \ if(stack.empty()){ok=false;break;}\n        else{stack.pop_back();if(stack.empty())ends.push_back(i+1);}}\n\
    \        ok&=stack.empty();if(!ok){try{(void)strip_outer_primitive_pairs(s);assert(false);}catch(const\
    \ std::invalid_argument&){}try{(void)nested_pair_reduction_score(s);assert(false);}catch(const\
    \ std::invalid_argument&){}tests+=2;return;}\n        auto rec=[&](auto&& f,const\
    \ S&w)->U{if(w.empty())return 0;int d=0;std::size_t cut=0;for(char c:w){++cut;d+=c=='('?1:-1;if(!d)break;}\n\
    \            if(cut==2)return 1+f(f,w.substr(2));\n            return 2*f(f,w.substr(1,cut-2))+f(f,w.substr(cut));};\n\
    \        S stripped;std::size_t p=0;for(auto e:ends){stripped+=s.substr(p+1,e-p-2);p=e;}assert(strip_outer_primitive_pairs(s)==stripped&&nested_pair_reduction_score(s)==rec(rec,s));tests+=2;\n\
    \    });\n    assert(nested_pair_reduction_score(S(64,'(')+S(64,')'))==(U(1)<<63));bool\
    \ overflow=false;try{(void)nested_pair_reduction_score(S(65,'(')+S(65,')'));}catch(const\
    \ std::overflow_error&){overflow=true;}assert(overflow);\n}\nint main(){strings();constraints();brackets();std::cout<<tests<<\"\
    \ independent checks\\n\";}\n"
  dependsOn:
  - daily/string/WordRepetitionAndSelection.hpp
  isVerificationFile: false
  path: tests/sequence_text2_08.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:34:40+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_08.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_08.cpp
- /library/tests/sequence_text2_08.cpp.html
title: tests/sequence_text2_08.cpp
---
