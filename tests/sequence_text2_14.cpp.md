---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/WordSelectionsAndEmbeddings.hpp
    title: "\u6587\u5B57\u5217\u306E\u9078\u629E\u30FB\u30EF\u30A4\u30EB\u30C9\u30AB\
      \u30FC\u30C9\u88DC\u5B8C\u30FB\u90E8\u5206\u5217\u51FA\u73FE\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/WordSelectionsAndEmbeddings.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WordSelectionsAndEmbeddings.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <stdexcept>\n\
    #include <string>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    namespace eez::daily {\nstruct MajorityWordSubset {std::optional<unsigned char>\
    \ majority;std::vector<std::size_t> indices;};\ninline MajorityWordSubset largest_strict_majority_word_subset(const\
    \ std::vector<std::string>& a){\n    using I=std::int64_t;\n    std::array<bool,256>\
    \ used{};std::size_t total=0;\n    for(auto& s:a){if(s.size()>std::uint64_t(std::numeric_limits<I>::max())-total)throw\
    \ std::length_error(\"input too long\");total+=s.size();for(unsigned char c:s)used[c]=true;}\n\
    \    MajorityWordSubset best;\n    for(std::size_t c=0;c<256;++c)if(used[c]){\n\
    \        std::vector<std::pair<I,std::size_t>> b;for(std::size_t i=0;i<a.size();++i){\n\
    \            I good=std::count(a[i].begin(),a[i].end(),static_cast<char>(static_cast<unsigned\
    \ char>(c)));\n            b.emplace_back(good-(I(a[i].size())-good),i);}\n  \
    \      std::sort(b.begin(),b.end(),[](const auto& l,const auto& r){return l.first!=r.first?l.first>r.first:l.second<r.second;});\n\
    \        I sum=0;std::size_t i=0;for(;i<b.size();++i){sum+=b[i].first;if(sum<=0)break;}\n\
    \        if(i>best.indices.size()){best.majority=static_cast<unsigned char>(c);best.indices.clear();for(std::size_t\
    \ j=0;j<i;++j)best.indices.push_back(b[j].second);}\n    }\n    return best;\n\
    }\ninline std::uint64_t alternating_completable_substring_count(std::string_view\
    \ s){\n    using U=std::uint64_t;std::array<std::size_t,2> last{};U ans=0;\n \
    \   for(std::size_t i=0;i<s.size();++i){char c=s[i];if(c!='?'&&c!='0'&&c!='1')throw\
    \ std::invalid_argument(\"binary wildcard word required\");\n        if(c!='?')last[(c-'0')^(i%2)]=i+1;\n\
    \        U add=i+1-std::min(last[0],last[1]);\n        if(ans>std::numeric_limits<U>::max()-add)throw\
    \ std::overflow_error(\"substring count\");\n        ans+=add;\n    }return ans;\n\
    }\ninline std::uint32_t sum_embeddings_over_wildcard_fillings(std::string_view\
    \ s,std::string_view target,std::string_view alphabet,\n                     \
    \                                       char hole='?',std::uint32_t mod=1'000'000'007){\n\
    \    if(!mod||alphabet.empty())throw std::invalid_argument(\"positive modulus\
    \ and nonempty alphabet required\");\n    std::array<bool,256> used{};for(unsigned\
    \ char c:alphabet){if(used[c]||c==static_cast<unsigned char>(hole))throw std::invalid_argument(\"\
    ambiguous alphabet\");used[c]=true;}\n    std::vector<std::uint32_t> dp(target.size()+1);dp[0]=1%mod;\n\
    \    for(char c:s){if(c!=hole&&!used[static_cast<unsigned char>(c)])throw std::invalid_argument(\"\
    literal outside alphabet\");\n        std::uint64_t copies=c==hole?alphabet.size():1;\n\
    \        for(std::size_t j=target.size();j>0;--j){\n            bool match=c==hole?used[static_cast<unsigned\
    \ char>(target[j-1])]:c==target[j-1];\n            dp[j]=static_cast<std::uint32_t>((copies*dp[j]+(match?dp[j-1]:0))%mod);\n\
    \        }\n        dp[0]=static_cast<std::uint32_t>(copies*dp[0]%mod);\n    }return\
    \ dp.back();\n}\ninline std::uint64_t most_pair_embeddings_after_changes(std::string_view\
    \ s,char a,char b,std::size_t k,\n                                           \
    \              std::size_t cell_cap=2'000'000){\n    using I=std::int64_t;\n \
    \   auto n=s.size();k=std::min(k,n);\n    if(n>std::size_t(std::numeric_limits<std::int32_t>::max()))throw\
    \ std::length_error(\"word length\");\n    if(a==b){auto z=std::min(n,std::size_t(std::count(s.begin(),s.end(),a))+k);return\
    \ z?std::uint64_t(z)*(z-1)/2:0;}\n    if((n+1)>cell_cap/(k+1))throw std::length_error(\"\
    pair DP budget\");\n    std::vector<I> dp((n+1)*(k+1),-1),next(dp);auto idx=[&](std::size_t\
    \ i,std::size_t j){return i*(n+1)+j;};dp[0]=0;\n    for(std::size_t i=0;i<n;++i){std::fill(next.begin(),next.end(),-1);\n\
    \        for(std::size_t cost=0;cost<=k;++cost)for(std::size_t cnt=0;cnt<=i;++cnt)if(auto\
    \ value=dp[idx(cost,cnt)];value>=0){\n            for(char c:{s[i],a,b})if(cost+std::size_t(c!=s[i])<=k){\n\
    \                I& v=next[idx(cost+(c!=s[i]),cnt+(c==a))];v=std::max(v,value+(c==b?I(cnt):0));}}\n\
    \        dp.swap(next);\n    }return static_cast<std::uint64_t>(*std::max_element(dp.begin(),dp.end()));\n\
    }\nstruct WindowReversalSweep {std::size_t width;std::string result;};\ninline\
    \ WindowReversalSweep least_word_after_window_reversal_sweep(std::string_view\
    \ s){\n    if(s.empty())return {0,{}};\n    std::size_t n=s.size(),best=1;auto\
    \ at=[&](std::size_t k,std::size_t i){auto shift=k-1,front=n-shift;\n        if(i<front)return\
    \ static_cast<unsigned char>(s[i+shift]);\n        return static_cast<unsigned\
    \ char>(s[front%2?k-2-(i-front):i-front]);};\n    for(std::size_t k=2;k<=n;++k)for(std::size_t\
    \ i=0;i<n;++i){auto x=at(k,i),y=at(best,i);if(x!=y){if(x<y)best=k;break;}}\n \
    \   std::string w(n,' ');for(std::size_t i=0;i<n;++i)w[i]=static_cast<char>(at(best,i));return\
    \ {best,std::move(w)};\n}\nstruct InventoryInsertion {std::vector<std::size_t>\
    \ original_at;std::vector<std::size_t> supplied_at;};\ninline std::optional<InventoryInsertion>\
    \ expand_with_letter_inventory(std::string_view s,std::string_view goal,std::string_view\
    \ supply){\n    std::array<std::size_t,256> bag{};for(unsigned char c:supply)++bag[c];\n\
    \    std::size_t p=0;InventoryInsertion plan;for(std::size_t j=0;j<goal.size();++j){\n\
    \        auto c=static_cast<unsigned char>(goal[j]);if(p<s.size()&&s[p]==goal[j]){plan.original_at.push_back(j);++p;}\n\
    \        else if(bag[c]){--bag[c];plan.supplied_at.push_back(j);}else return {};\n\
    \    }\n    if(p==s.size())return plan;\n    return {};\n}\nstruct VowelStanza\
    \ {std::size_t left1,right1,left2,right2;};\ninline std::vector<VowelStanza> maximum_vowel_pair_quartets(const\
    \ std::vector<std::string>& words,std::string_view vowels=\"aeiou\"){\n    std::array<bool,256>\
    \ v{};for(unsigned char c:vowels)v[c]=true;\n    using Id=std::size_t;using P=std::pair<Id,Id>;\n\
    \    std::map<std::pair<Id,int>,std::vector<Id>> groups;\n    for(Id i=0;i<words.size();++i){Id\
    \ count=0;int last=-1;for(unsigned char c:words[i])if(v[c]){++count;last=c;}\n\
    \        if(!count)throw std::invalid_argument(\"each word must contain a vowel\"\
    );\n        groups[{count,last}].push_back(i);}\n    std::vector<P> strong,weak;std::map<Id,Id>\
    \ unmatched;\n    for(auto& [key,ids]:groups){while(ids.size()>=2){auto b=ids.back();ids.pop_back();auto\
    \ a=ids.back();ids.pop_back();strong.emplace_back(a,b);}\n        if(!ids.empty()){auto\
    \ [it,added]=unmatched.emplace(key.first,ids.back());if(!added){weak.emplace_back(it->second,ids.back());unmatched.erase(it);}}}\n\
    \    std::vector<VowelStanza> out;while(!strong.empty()){\n        auto [r1,r2]=strong.back();strong.pop_back();P\
    \ l;\n        if(!weak.empty()){l=weak.back();weak.pop_back();}else if(!strong.empty()){l=strong.back();strong.pop_back();}else\
    \ break;\n        out.push_back({l.first,r1,l.second,r2});\n    }\n    return\
    \ out;\n}\ninline std::uint64_t count_adjacent_pair_separator_pair(std::string_view\
    \ s,char doubled='v',char separator='o'){\n    if(doubled==separator)throw std::invalid_argument(\"\
    distinct symbols required\");\n    using U=std::uint64_t;constexpr U max=std::numeric_limits<U>::max();\n\
    \    U pairs=0;for(std::size_t i=1;i<s.size();++i)pairs+=s[i-1]==doubled&&s[i]==doubled;\n\
    \    U left=0,ans=0;for(std::size_t i=0;i<s.size();++i){if(i&&s[i-1]==doubled&&s[i]==doubled)++left;\n\
    \        if(s[i]==separator){if(left&&pairs-left>(max-ans)/left)throw std::overflow_error(\"\
    pattern count\");ans+=left*(pairs-left);}}\n    return ans;\n}\ninline std::optional<std::string>\
    \ rearrange_without_consecutive_letters(std::string_view s){\n    std::array<std::string,2>\
    \ b;for(char c:s){if(c<'a'||c>'z')throw std::invalid_argument(\"lowercase only\"\
    );b[(c-'a')%2]+=c;}\n    if(b[0].empty()||b[1].empty())return std::string(s);\n\
    \    std::array<std::array<std::size_t,26>,2> at;for(auto& t:at)t.fill(s.npos);\n\
    \    for(std::size_t i=0;i<2;++i)for(std::size_t j=0;j<b[i].size();++j)at[i][b[i][j]-'a']=j;\n\
    \    for(int x=0;x<26;x+=2)for(int y=1;y<26;y+=2)if(x+1!=y&&y+1!=x&&at[0][x]!=s.npos&&at[1][y]!=s.npos){\n\
    \        std::swap(b[0][at[0][x]],b[0].back());std::swap(b[1][at[1][y]],b[1].front());return\
    \ b[0]+b[1];}\n    return {};\n}\ninline std::string midpoint_alphabet_words(std::string_view\
    \ x,std::string_view y){\n    if(x.size()!=y.size())throw std::invalid_argument(\"\
    length mismatch\");\n    std::string out(x.size(),'a');int carry=0;for(std::size_t\
    \ i=x.size();i-- >0;){\n        if(x[i]<'a'||x[i]>'z'||y[i]<'a'||y[i]>'z')throw\
    \ std::invalid_argument(\"lowercase only\");\n        int z=(x[i]-'a')+(y[i]-'a')+carry;out[i]=char('a'+z%26);carry=z/26;}\n\
    \    for(char& c:out){int v=carry*26+(c-'a');c=char('a'+v/2);carry=v%2;}\n   \
    \ return out;\n}\n}\n#line 2 \"tests/sequence_text2_14.cpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <random>\nusing namespace eez::daily;using S=std::string;using\
    \ W=std::vector<S>;using U=std::uint64_t;\nstatic std::size_t tests;\ntemplate<class\
    \ F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\n\
    static void edits(){\n    words(\"01?\",7,[](auto s){U want=0;for(std::size_t\
    \ i=0;i<s.size();++i)for(std::size_t j=i+1;j<=s.size();++j){\n        bool alive[2]={true,true};for(std::size_t\
    \ k=i;k<j;++k)for(int v=0;v<2;++v)if(s[k]!='?'&&s[k]!=char('0'+(v^int((k-i)%2))))alive[v]=false;\n\
    \        want+=alive[0]||alive[1];}assert(want==alternating_completable_substring_count(s));++tests;});\n\
    \    W patterns;words(\"ab\",3,[&](auto s){patterns.push_back(s);});words(\"ab?\"\
    ,5,[&](auto s){for(auto& t:patterns){U ans=0;\n        int z=int(std::count(s.begin(),s.end(),'?'));for(int\
    \ mask=0;mask<(1<<z);++mask){S w=s;int pos=0;for(char& c:w)if(c=='?')c=char('a'+((mask>>pos++)&1));\n\
    \            for(unsigned m=0;m<(1u<<w.size());++m){S sub;for(std::size_t i=0;i<w.size();++i)if(m>>i&1)sub+=w[i];ans+=sub==t;}}\n\
    \        assert(sum_embeddings_over_wildcard_fillings(s,t,\"ab\",'?',73)==ans%73);++tests;}});\n\
    \    words(\"abc\",5,[](auto s){std::vector<U> a(s.size()+1),b(a);words(\"abc\"\
    ,int(s.size()),[&](auto w){if(w.size()!=s.size())return;\n        std::size_t\
    \ cost=0;U ab=0,aa=0;for(std::size_t i=0;i<w.size();++i){cost+=w[i]!=s[i];for(std::size_t\
    \ j=0;j<i;++j)if(w[j]=='a'){ab+=w[i]=='b';aa+=w[i]=='a';}}\n        for(std::size_t\
    \ k=cost;k<=s.size();++k){a[k]=std::max(a[k],ab);b[k]=std::max(b[k],aa);}});\n\
    \        for(std::size_t k=0;k<=s.size();++k){assert(most_pair_embeddings_after_changes(s,'a','b',k)==a[k]);assert(most_pair_embeddings_after_changes(s,'a','a',k)==b[k]);tests+=2;}});\n\
    \    words(\"abc\",7,[](auto s){S best=s;std::size_t width=s.empty()?0:1;\n  \
    \      for(std::size_t k=1;k<=s.size();++k){auto t=s;for(std::size_t j=0;j+k<=s.size();++j)std::reverse(t.begin()+j,t.begin()+j+k);if(t<best){best=t;width=k;}}\n\
    \        auto p=least_word_after_window_reversal_sweep(s);assert(p.width==width&&p.result==best);++tests;});\n\
    \    words(\"vow\",8,[](auto s){U ans=0;for(std::size_t j=0;j<s.size();++j)if(s[j]=='o')for(std::size_t\
    \ i=1;i<j;++i)if(s[i-1]=='v'&&s[i]=='v'){\n        for(std::size_t k=j+2;k<s.size();++k)ans+=s[k]=='v'&&s[k-1]=='v';}\n\
    \        assert(count_adjacent_pair_separator_pair(s)==ans);++tests;});\n    words(\"\
    abcde\",5,[](auto s){auto t=s;std::sort(t.begin(),t.end());auto ok=[](const S&w){for(std::size_t\
    \ i=1;i<w.size();++i)if(std::abs(w[i]-w[i-1])==1)return false;return true;};\n\
    \        bool yes=false;do{if(ok(t)){yes=true;break;}}while(std::next_permutation(t.begin(),t.end()));auto\
    \ p=rearrange_without_consecutive_letters(s);assert(bool(p)==yes);\n        if(p){assert(ok(*p));std::sort(s.begin(),s.end());std::sort(p->begin(),p->end());assert(s==*p);}++tests;});\n\
    }\nstatic void sets(){\n    std::mt19937 rng(18288);W input{\"ab\",\"aac\",\"\
    cb\",\"b\",\"bbd\",\"bb\",\"adde\",\"caa\",\"eg\",\"dfg\",\"\",\"deee\"};\n  \
    \  for(int z=0;z<1000;++z){W a;unsigned n=rng()%10;for(unsigned i=0;i<n;++i)a.push_back(input[rng()%input.size()]);\n\
    \        std::size_t opt=0;for(unsigned m=1;m<(1u<<n);++m){S w;std::size_t amt=0;for(unsigned\
    \ j=0;j<n;++j)if(m>>j&1){w+=a[j];++amt;}\n            for(char c='a';c<='g';++c)if(std::size_t(std::count(w.begin(),w.end(),c))*2>w.size())opt=std::max(opt,amt);}\n\
    \        auto p=largest_strict_majority_word_subset(a);assert(p.indices.size()==opt);if(opt){S\
    \ w;for(auto j:p.indices)w+=a.at(j);assert(2*std::size_t(std::count(w.begin(),w.end(),char(*p.majority)))>w.size());}++tests;}\n\
    \    W band;words(\"ab\",3,[&](auto s){band.push_back(s);});for(auto& s:band)for(auto&\
    \ bag:band)words(\"ab\",4,[&](auto goal){bool yes=false;\n        for(unsigned\
    \ mask=0;mask<(1u<<goal.size());++mask){S orig,added;for(std::size_t j=0;j<goal.size();++j)((mask>>j&1)?orig:added)+=goal[j];\n\
    \            auto v=bag;bool fits=true;for(char c:added){auto at=v.find(c);if(at==S::npos){fits=false;break;}v.erase(at,1);}if(fits&&orig==s)yes=true;}\n\
    \        auto p=expand_with_letter_inventory(s,goal,bag);assert(bool(p)==yes);if(p){S\
    \ w;std::vector<bool> used(goal.size());for(auto j:p->original_at){w+=goal.at(j);assert(!used.at(j));used[j]=true;}assert(w==s);\n\
    \            auto spare=bag;for(auto j:p->supplied_at){assert(!used.at(j));used[j]=true;auto\
    \ at=spare.find(goal.at(j));assert(at!=S::npos);spare.erase(at,1);}assert(std::find(used.begin(),used.end(),false)==used.end());}++tests;});\n\
    \    W vs{\"a\",\"e\",\"ee\",\"bea\",\"pea\",\"pep\",\"aea\",\"abae\",\"bi\",\"\
    tine\",\"tea\"};\n    auto key=[](const S& w){int n=0;char last=0;for(char c:w)if(S(\"\
    aeiou\").find(c)!=S::npos){last=c;++n;}return std::pair{n,last};};\n    for(int\
    \ z=0;z<350;++z){unsigned n=rng()%10;W a;for(unsigned j=0;j<n;++j)a.push_back(vs[rng()%vs.size()]);std::vector<unsigned>\
    \ parts;\n        for(unsigned m=0;m<(1u<<n);++m){std::vector<unsigned> v;for(unsigned\
    \ j=0;j<n;++j)if(m>>j&1)v.push_back(j);\n            if(v.size()!=4)continue;\n\
    \            do{if(key(a[v[0]]).first==key(a[v[2]]).first&&key(a[v[1]])==key(a[v[3]])){parts.push_back(m);break;}}while(std::next_permutation(v.begin(),v.end()));}\n\
    \        std::size_t best=parts.empty()?0:1;for(auto x:parts)for(auto y:parts)if(!(x&y))best=2;\n\
    \        auto out=maximum_vowel_pair_quartets(a);assert(out.size()==best);std::vector<bool>\
    \ used(n);for(auto [l,r,t,b]:out){assert(key(a[l]).first==key(a[t]).first&&key(a[r])==key(a[b]));\n\
    \            for(auto j:{l,r,t,b}){assert(!used.at(j));used[j]=true;}}++tests;}\n\
    \    auto encode=[](int rank){S s(3,'a');for(int i=2;i>=0;--i){s[i]=char('a'+rank%26);rank/=26;}return\
    \ s;};\n    for(int i=0;i<5000;++i){int a=int(rng()%17576),b=int(rng()%17576);assert(midpoint_alphabet_words(encode(a),encode(b))==encode((a+b)/2));++tests;}\n\
    }\nint main(){edits();sets();std::cout<<tests<<\" independent comparisons\\n\"\
    ;}\n"
  code: "#include \"../daily/string/WordSelectionsAndEmbeddings.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <random>\nusing namespace eez::daily;using S=std::string;using\
    \ W=std::vector<S>;using U=std::uint64_t;\nstatic std::size_t tests;\ntemplate<class\
    \ F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\n\
    static void edits(){\n    words(\"01?\",7,[](auto s){U want=0;for(std::size_t\
    \ i=0;i<s.size();++i)for(std::size_t j=i+1;j<=s.size();++j){\n        bool alive[2]={true,true};for(std::size_t\
    \ k=i;k<j;++k)for(int v=0;v<2;++v)if(s[k]!='?'&&s[k]!=char('0'+(v^int((k-i)%2))))alive[v]=false;\n\
    \        want+=alive[0]||alive[1];}assert(want==alternating_completable_substring_count(s));++tests;});\n\
    \    W patterns;words(\"ab\",3,[&](auto s){patterns.push_back(s);});words(\"ab?\"\
    ,5,[&](auto s){for(auto& t:patterns){U ans=0;\n        int z=int(std::count(s.begin(),s.end(),'?'));for(int\
    \ mask=0;mask<(1<<z);++mask){S w=s;int pos=0;for(char& c:w)if(c=='?')c=char('a'+((mask>>pos++)&1));\n\
    \            for(unsigned m=0;m<(1u<<w.size());++m){S sub;for(std::size_t i=0;i<w.size();++i)if(m>>i&1)sub+=w[i];ans+=sub==t;}}\n\
    \        assert(sum_embeddings_over_wildcard_fillings(s,t,\"ab\",'?',73)==ans%73);++tests;}});\n\
    \    words(\"abc\",5,[](auto s){std::vector<U> a(s.size()+1),b(a);words(\"abc\"\
    ,int(s.size()),[&](auto w){if(w.size()!=s.size())return;\n        std::size_t\
    \ cost=0;U ab=0,aa=0;for(std::size_t i=0;i<w.size();++i){cost+=w[i]!=s[i];for(std::size_t\
    \ j=0;j<i;++j)if(w[j]=='a'){ab+=w[i]=='b';aa+=w[i]=='a';}}\n        for(std::size_t\
    \ k=cost;k<=s.size();++k){a[k]=std::max(a[k],ab);b[k]=std::max(b[k],aa);}});\n\
    \        for(std::size_t k=0;k<=s.size();++k){assert(most_pair_embeddings_after_changes(s,'a','b',k)==a[k]);assert(most_pair_embeddings_after_changes(s,'a','a',k)==b[k]);tests+=2;}});\n\
    \    words(\"abc\",7,[](auto s){S best=s;std::size_t width=s.empty()?0:1;\n  \
    \      for(std::size_t k=1;k<=s.size();++k){auto t=s;for(std::size_t j=0;j+k<=s.size();++j)std::reverse(t.begin()+j,t.begin()+j+k);if(t<best){best=t;width=k;}}\n\
    \        auto p=least_word_after_window_reversal_sweep(s);assert(p.width==width&&p.result==best);++tests;});\n\
    \    words(\"vow\",8,[](auto s){U ans=0;for(std::size_t j=0;j<s.size();++j)if(s[j]=='o')for(std::size_t\
    \ i=1;i<j;++i)if(s[i-1]=='v'&&s[i]=='v'){\n        for(std::size_t k=j+2;k<s.size();++k)ans+=s[k]=='v'&&s[k-1]=='v';}\n\
    \        assert(count_adjacent_pair_separator_pair(s)==ans);++tests;});\n    words(\"\
    abcde\",5,[](auto s){auto t=s;std::sort(t.begin(),t.end());auto ok=[](const S&w){for(std::size_t\
    \ i=1;i<w.size();++i)if(std::abs(w[i]-w[i-1])==1)return false;return true;};\n\
    \        bool yes=false;do{if(ok(t)){yes=true;break;}}while(std::next_permutation(t.begin(),t.end()));auto\
    \ p=rearrange_without_consecutive_letters(s);assert(bool(p)==yes);\n        if(p){assert(ok(*p));std::sort(s.begin(),s.end());std::sort(p->begin(),p->end());assert(s==*p);}++tests;});\n\
    }\nstatic void sets(){\n    std::mt19937 rng(18288);W input{\"ab\",\"aac\",\"\
    cb\",\"b\",\"bbd\",\"bb\",\"adde\",\"caa\",\"eg\",\"dfg\",\"\",\"deee\"};\n  \
    \  for(int z=0;z<1000;++z){W a;unsigned n=rng()%10;for(unsigned i=0;i<n;++i)a.push_back(input[rng()%input.size()]);\n\
    \        std::size_t opt=0;for(unsigned m=1;m<(1u<<n);++m){S w;std::size_t amt=0;for(unsigned\
    \ j=0;j<n;++j)if(m>>j&1){w+=a[j];++amt;}\n            for(char c='a';c<='g';++c)if(std::size_t(std::count(w.begin(),w.end(),c))*2>w.size())opt=std::max(opt,amt);}\n\
    \        auto p=largest_strict_majority_word_subset(a);assert(p.indices.size()==opt);if(opt){S\
    \ w;for(auto j:p.indices)w+=a.at(j);assert(2*std::size_t(std::count(w.begin(),w.end(),char(*p.majority)))>w.size());}++tests;}\n\
    \    W band;words(\"ab\",3,[&](auto s){band.push_back(s);});for(auto& s:band)for(auto&\
    \ bag:band)words(\"ab\",4,[&](auto goal){bool yes=false;\n        for(unsigned\
    \ mask=0;mask<(1u<<goal.size());++mask){S orig,added;for(std::size_t j=0;j<goal.size();++j)((mask>>j&1)?orig:added)+=goal[j];\n\
    \            auto v=bag;bool fits=true;for(char c:added){auto at=v.find(c);if(at==S::npos){fits=false;break;}v.erase(at,1);}if(fits&&orig==s)yes=true;}\n\
    \        auto p=expand_with_letter_inventory(s,goal,bag);assert(bool(p)==yes);if(p){S\
    \ w;std::vector<bool> used(goal.size());for(auto j:p->original_at){w+=goal.at(j);assert(!used.at(j));used[j]=true;}assert(w==s);\n\
    \            auto spare=bag;for(auto j:p->supplied_at){assert(!used.at(j));used[j]=true;auto\
    \ at=spare.find(goal.at(j));assert(at!=S::npos);spare.erase(at,1);}assert(std::find(used.begin(),used.end(),false)==used.end());}++tests;});\n\
    \    W vs{\"a\",\"e\",\"ee\",\"bea\",\"pea\",\"pep\",\"aea\",\"abae\",\"bi\",\"\
    tine\",\"tea\"};\n    auto key=[](const S& w){int n=0;char last=0;for(char c:w)if(S(\"\
    aeiou\").find(c)!=S::npos){last=c;++n;}return std::pair{n,last};};\n    for(int\
    \ z=0;z<350;++z){unsigned n=rng()%10;W a;for(unsigned j=0;j<n;++j)a.push_back(vs[rng()%vs.size()]);std::vector<unsigned>\
    \ parts;\n        for(unsigned m=0;m<(1u<<n);++m){std::vector<unsigned> v;for(unsigned\
    \ j=0;j<n;++j)if(m>>j&1)v.push_back(j);\n            if(v.size()!=4)continue;\n\
    \            do{if(key(a[v[0]]).first==key(a[v[2]]).first&&key(a[v[1]])==key(a[v[3]])){parts.push_back(m);break;}}while(std::next_permutation(v.begin(),v.end()));}\n\
    \        std::size_t best=parts.empty()?0:1;for(auto x:parts)for(auto y:parts)if(!(x&y))best=2;\n\
    \        auto out=maximum_vowel_pair_quartets(a);assert(out.size()==best);std::vector<bool>\
    \ used(n);for(auto [l,r,t,b]:out){assert(key(a[l]).first==key(a[t]).first&&key(a[r])==key(a[b]));\n\
    \            for(auto j:{l,r,t,b}){assert(!used.at(j));used[j]=true;}}++tests;}\n\
    \    auto encode=[](int rank){S s(3,'a');for(int i=2;i>=0;--i){s[i]=char('a'+rank%26);rank/=26;}return\
    \ s;};\n    for(int i=0;i<5000;++i){int a=int(rng()%17576),b=int(rng()%17576);assert(midpoint_alphabet_words(encode(a),encode(b))==encode((a+b)/2));++tests;}\n\
    }\nint main(){edits();sets();std::cout<<tests<<\" independent comparisons\\n\"\
    ;}\n"
  dependsOn:
  - daily/string/WordSelectionsAndEmbeddings.hpp
  isVerificationFile: false
  path: tests/sequence_text2_14.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:50:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_14.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_14.cpp
- /library/tests/sequence_text2_14.cpp.html
title: tests/sequence_text2_14.cpp
---
