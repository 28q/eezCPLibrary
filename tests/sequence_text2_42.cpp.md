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
    \ del+std::max(missing,replace);\n}\n} // namespace eez::daily\n#line 2 \"tests/sequence_text2_42.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <random>\n#include <set>\n\
    using namespace eez::daily;using Z=std::size_t;using S=std::string;static Z checks;\n\
    template<class F>static void words(const S&abc,int n,F&& f,S w={}){f(w);if(n)for(char\
    \ c:abc)words(abc,n-1,f,w+c);}\nstatic void words1(){words(\"01\",8,[](S s){int\
    \ best=0;auto check=[&](S w){for(Z l=0;l<w.size();++l){int sum=0;for(auto r=l;r<w.size();++r){sum+=w[r]=='0'?1:-1;if(!sum)best=std::max(best,int(r-l+1));}}};check(s);for(Z\
    \ i=0;i<s.size();++i)for(auto j=i+1;j<s.size();++j){auto w=s;std::swap(w[i],w[j]);check(w);}\n\
    \    auto p=longest_balanced_factor_after_one_swap(s);assert(p.r-p.l==best);if(p.exchange){auto\
    \ [i,j]=*p.exchange;assert(i>=0&&j>=0&&Z(i)<s.size()&&Z(j)<s.size());std::swap(s[i],s[j]);}assert(2*std::count(s.begin()+p.l,s.begin()+p.r,'1')==best);++checks;\n\
    });words(\"abc\",6,[](S s){std::uint64_t triples=0;for(Z i=0;i<s.size();++i){std::set<char>\
    \ a;for(auto j=i;j<s.size();++j){a.insert(s[j]);std::set<char> b;for(auto k=j+1;k<s.size();++k){b.insert(s[k]);triples+=a.size()==b.size();}}}assert(count_adjacent_factor_pairs_with_equal_diversities(s)==triples);++checks;\n\
    \    S best;auto p=least_word_predecessor_interval(s);for(Z l=0;l<s.size();++l){auto\
    \ w=s;for(auto r=l;r<s.size();++r){w[r]=w[r]=='a'?'z':char(w[r]-1);if(best.empty()||w<best)best=w;}}\n\
    \    assert(bool(p)==!s.empty());if(p){auto w=s;for(auto i=p->first;i<p->second;++i)w[i]=w[i]=='a'?'z':char(w[i]-1);assert(w==best);}++checks;\n\
    });words(\"012\",8,[](S w){std::uint64_t ans=0;for(Z a=0;a<w.size();++a)for(Z\
    \ b=a+1;b<w.size();++b)for(Z c=b+1;c<w.size();++c)for(Z d=c+1;d<w.size();++d)for(Z\
    \ e=d+1;e<w.size();++e)ans+=w[a]==w[e]&&w[b]==w[d];assert(count_five_digit_palindrome_extractions(w)==ans);++checks;});}\n\
    static void outlines(){std::mt19937 rng(4242);for(int z=0;z<700;++z){std::vector<S>\
    \ bag;words(\"ab\",3,[&](S w){if(w.size()==3&&rng()%3!=0)bag.push_back(w);});std::shuffle(bag.begin(),bag.end(),rng);\n\
    \    std::vector<std::array<S,4>> want,got;for(auto& t:bag)for(auto& l:bag)for(auto&\
    \ r:bag)for(auto& b:bag){std::set<S>s{t,l,r,b};if(s.size()==4&&t.front()==l.front()&&t.back()==r.front()&&b.front()==l.back()&&b.back()==r.back())want.push_back({t,l,r,b});}\n\
    \    std::sort(want.begin(),want.end());enumerate_distinct_word_rims(bag,[&](auto\
    \ ids){got.push_back({bag[ids[0]],bag[ids[1]],bag[ids[2]],bag[ids[3]]});});assert(got==want);++checks;}\n\
    \    for(int n=0;n<=9;++n)for(int cap=0;cap<=n*n;++cap){std::vector<S> want,actual;words(\"\
    01\",n,[&](S w){if(int(w.size())!=n||w.find(\"11\")!=S::npos)return;int cost=0;for(int\
    \ i=0;i<n;++i)if(w[i]=='1')cost+=i;if(cost<=cap)want.push_back(w);});enumerate_cost_limited_nonadjacent_one_words(n,cap,[&](auto\
    \ w){actual.emplace_back(w);});assert(want==actual);++checks;}\n    for(int n=0;n<=18;++n){std::set<S>\
    \ seen;std::vector<S> todo{S(n,'a')};for(Z i=0;i<todo.size();++i){auto w=todo[i];if(!seen.insert(w).second)continue;for(Z\
    \ j=1;j<w.size();++j)if(w[j]==w[j-1]&&w[j]!='z'){auto t=w;++t[j-1];t.erase(j,1);todo.push_back(t);}}\n\
    \        S got;for(auto [c,k]:greatest_word_from_adjacent_double_promotions(n))got.append(k,c);assert(got==*seen.rbegin());++checks;}\n\
    \    auto x=greatest_word_from_adjacent_double_promotions(std::numeric_limits<std::uint64_t>::max());assert(x.size()==26&&x.front().first=='z'&&x.front().second==(std::numeric_limits<std::uint64_t>::max()>>25));++checks;\n\
    }\nstatic void grammar(){std::mt19937 rng(4201);for(int z=0;z<1100;++z){S s;std::vector<S>\
    \ expanded;auto make=[&](auto&& self,int depth)->void{int terms=1+rng()%2;while(terms--){int\
    \ k=1+rng()%3;const auto at=expanded.size();if(depth&&rng()%2){s+='(';self(self,depth-1);s+=')';}else{std::array<S,4>\
    \ names{\"X\",\"Xx\",\"Al\",\"He\"};auto sym=names[rng()%4];s+=sym;expanded.push_back(sym);}if(k>1)s+=std::to_string(k);\n\
    \            std::vector<S> copy(expanded.begin()+at,expanded.end());for(int i=1;i<k;++i)expanded.insert(expanded.end(),copy.begin(),copy.end());}};make(make,3);\n\
    \        std::map<S,std::uint64_t> counts;for(auto& w:expanded)++counts[w];assert(count_symbols_in_grouped_formula(s)==counts);++checks;}\n\
    \    for(auto s:{\"\",\"()\",\"(A\",\"A)\",\"2\",\"a\",\"A01\",\"(A)0\",\"(A)18446744073709551615B2A\"\
    }){bool fail=false;try{(void)count_symbols_in_grouped_formula(s);}catch(const\
    \ std::exception&){fail=true;}assert(fail);++checks;}\n    for(int mask=0;mask<64;++mask){S\
    \ digits;for(int i=0;i<6;++i)if(mask>>i&1)digits+=char('0'+i);std::uint64_t ans=0;for(int\
    \ n=0;n<480;++n){if(n&&std::to_string(n).find_first_not_of(digits)==S::npos)++ans;assert(count_positive_decimals_using_digits_at_most(n,digits)==ans);++checks;}}\n\
    \    auto cap=std::numeric_limits<std::uint64_t>::max();assert(count_positive_decimals_using_digits_at_most(cap,\"\
    0123456789\")==cap);++checks;\n}\n// Exact Levenshtein distance to the 6..20 length\
    \ regular policy, restricted alphabet suffices for the test input alphabet.\n\
    static int policy_oracle(const S&s){constexpr int A=6,SZ=8*(1+A*2),inf=999;const\
    \ S abc=\"abAB01\";auto key=[](int mask,int last,int run){return mask*(1+A*2)+(last==A?0:1+2*last+run-1);};const\
    \ int n=int(s.size());\n    std::vector<int> old((n+1)*SZ,inf),now(old.size());for(int\
    \ i=0;i<=n;++i)old[i*SZ]=i;int answer=inf;\n    for(int length=1;length<=20;++length){std::fill(now.begin(),now.end(),inf);\n\
    \        for(int i=0;i<=n;++i){for(int state=0;state<SZ;++state){int mask=state/(1+A*2),v=state%(1+A*2),last=v?((v-1)/2):A,run=v?((v-1)%2+1):0;\n\
    \            if(i)now[i*SZ+state]=std::min(now[i*SZ+state],now[(i-1)*SZ+state]+1);\n\
    \            int ins=old[i*SZ+state]+1,prev=i?old[(i-1)*SZ+state]:inf;if(std::min(ins,prev)>=inf)continue;\n\
    \            for(int c=0;c<A;++c){if(last==c&&run==2)continue;auto& dest=now[i*SZ+key(mask|(1<<(c/2)),c,last==c?run+1:1)];dest=std::min({dest,ins,prev+(i&&s[i-1]!=abc[c])});}\n\
    \        }}\n        if(length>=6)for(int st=7*(1+A*2);st<SZ;++st)answer=std::min(answer,now[n*SZ+st]);\n\
    \        old.swap(now);\n    }return answer;\n}\nint main(){words1();outlines();grammar();std::mt19937\
    \ g(42);for(int z=0;z<54;++z){S w;int n=g()%31;while(n--){if(w.empty()||g()%6==0)w+=\"\
    abAB01\"[g()%6];else w+=w.back();}assert(minimum_ascii_word_policy_edits(w)==policy_oracle(w));++checks;}std::cout<<checks<<\"\
    \ independent checks\\n\";}\n"
  code: "#include \"../daily/string/WordQuotaRepairsAndBlockStatistics.hpp\"\n#include\
    \ <cassert>\n#include <iostream>\n#include <random>\n#include <set>\nusing namespace\
    \ eez::daily;using Z=std::size_t;using S=std::string;static Z checks;\ntemplate<class\
    \ F>static void words(const S&abc,int n,F&& f,S w={}){f(w);if(n)for(char c:abc)words(abc,n-1,f,w+c);}\n\
    static void words1(){words(\"01\",8,[](S s){int best=0;auto check=[&](S w){for(Z\
    \ l=0;l<w.size();++l){int sum=0;for(auto r=l;r<w.size();++r){sum+=w[r]=='0'?1:-1;if(!sum)best=std::max(best,int(r-l+1));}}};check(s);for(Z\
    \ i=0;i<s.size();++i)for(auto j=i+1;j<s.size();++j){auto w=s;std::swap(w[i],w[j]);check(w);}\n\
    \    auto p=longest_balanced_factor_after_one_swap(s);assert(p.r-p.l==best);if(p.exchange){auto\
    \ [i,j]=*p.exchange;assert(i>=0&&j>=0&&Z(i)<s.size()&&Z(j)<s.size());std::swap(s[i],s[j]);}assert(2*std::count(s.begin()+p.l,s.begin()+p.r,'1')==best);++checks;\n\
    });words(\"abc\",6,[](S s){std::uint64_t triples=0;for(Z i=0;i<s.size();++i){std::set<char>\
    \ a;for(auto j=i;j<s.size();++j){a.insert(s[j]);std::set<char> b;for(auto k=j+1;k<s.size();++k){b.insert(s[k]);triples+=a.size()==b.size();}}}assert(count_adjacent_factor_pairs_with_equal_diversities(s)==triples);++checks;\n\
    \    S best;auto p=least_word_predecessor_interval(s);for(Z l=0;l<s.size();++l){auto\
    \ w=s;for(auto r=l;r<s.size();++r){w[r]=w[r]=='a'?'z':char(w[r]-1);if(best.empty()||w<best)best=w;}}\n\
    \    assert(bool(p)==!s.empty());if(p){auto w=s;for(auto i=p->first;i<p->second;++i)w[i]=w[i]=='a'?'z':char(w[i]-1);assert(w==best);}++checks;\n\
    });words(\"012\",8,[](S w){std::uint64_t ans=0;for(Z a=0;a<w.size();++a)for(Z\
    \ b=a+1;b<w.size();++b)for(Z c=b+1;c<w.size();++c)for(Z d=c+1;d<w.size();++d)for(Z\
    \ e=d+1;e<w.size();++e)ans+=w[a]==w[e]&&w[b]==w[d];assert(count_five_digit_palindrome_extractions(w)==ans);++checks;});}\n\
    static void outlines(){std::mt19937 rng(4242);for(int z=0;z<700;++z){std::vector<S>\
    \ bag;words(\"ab\",3,[&](S w){if(w.size()==3&&rng()%3!=0)bag.push_back(w);});std::shuffle(bag.begin(),bag.end(),rng);\n\
    \    std::vector<std::array<S,4>> want,got;for(auto& t:bag)for(auto& l:bag)for(auto&\
    \ r:bag)for(auto& b:bag){std::set<S>s{t,l,r,b};if(s.size()==4&&t.front()==l.front()&&t.back()==r.front()&&b.front()==l.back()&&b.back()==r.back())want.push_back({t,l,r,b});}\n\
    \    std::sort(want.begin(),want.end());enumerate_distinct_word_rims(bag,[&](auto\
    \ ids){got.push_back({bag[ids[0]],bag[ids[1]],bag[ids[2]],bag[ids[3]]});});assert(got==want);++checks;}\n\
    \    for(int n=0;n<=9;++n)for(int cap=0;cap<=n*n;++cap){std::vector<S> want,actual;words(\"\
    01\",n,[&](S w){if(int(w.size())!=n||w.find(\"11\")!=S::npos)return;int cost=0;for(int\
    \ i=0;i<n;++i)if(w[i]=='1')cost+=i;if(cost<=cap)want.push_back(w);});enumerate_cost_limited_nonadjacent_one_words(n,cap,[&](auto\
    \ w){actual.emplace_back(w);});assert(want==actual);++checks;}\n    for(int n=0;n<=18;++n){std::set<S>\
    \ seen;std::vector<S> todo{S(n,'a')};for(Z i=0;i<todo.size();++i){auto w=todo[i];if(!seen.insert(w).second)continue;for(Z\
    \ j=1;j<w.size();++j)if(w[j]==w[j-1]&&w[j]!='z'){auto t=w;++t[j-1];t.erase(j,1);todo.push_back(t);}}\n\
    \        S got;for(auto [c,k]:greatest_word_from_adjacent_double_promotions(n))got.append(k,c);assert(got==*seen.rbegin());++checks;}\n\
    \    auto x=greatest_word_from_adjacent_double_promotions(std::numeric_limits<std::uint64_t>::max());assert(x.size()==26&&x.front().first=='z'&&x.front().second==(std::numeric_limits<std::uint64_t>::max()>>25));++checks;\n\
    }\nstatic void grammar(){std::mt19937 rng(4201);for(int z=0;z<1100;++z){S s;std::vector<S>\
    \ expanded;auto make=[&](auto&& self,int depth)->void{int terms=1+rng()%2;while(terms--){int\
    \ k=1+rng()%3;const auto at=expanded.size();if(depth&&rng()%2){s+='(';self(self,depth-1);s+=')';}else{std::array<S,4>\
    \ names{\"X\",\"Xx\",\"Al\",\"He\"};auto sym=names[rng()%4];s+=sym;expanded.push_back(sym);}if(k>1)s+=std::to_string(k);\n\
    \            std::vector<S> copy(expanded.begin()+at,expanded.end());for(int i=1;i<k;++i)expanded.insert(expanded.end(),copy.begin(),copy.end());}};make(make,3);\n\
    \        std::map<S,std::uint64_t> counts;for(auto& w:expanded)++counts[w];assert(count_symbols_in_grouped_formula(s)==counts);++checks;}\n\
    \    for(auto s:{\"\",\"()\",\"(A\",\"A)\",\"2\",\"a\",\"A01\",\"(A)0\",\"(A)18446744073709551615B2A\"\
    }){bool fail=false;try{(void)count_symbols_in_grouped_formula(s);}catch(const\
    \ std::exception&){fail=true;}assert(fail);++checks;}\n    for(int mask=0;mask<64;++mask){S\
    \ digits;for(int i=0;i<6;++i)if(mask>>i&1)digits+=char('0'+i);std::uint64_t ans=0;for(int\
    \ n=0;n<480;++n){if(n&&std::to_string(n).find_first_not_of(digits)==S::npos)++ans;assert(count_positive_decimals_using_digits_at_most(n,digits)==ans);++checks;}}\n\
    \    auto cap=std::numeric_limits<std::uint64_t>::max();assert(count_positive_decimals_using_digits_at_most(cap,\"\
    0123456789\")==cap);++checks;\n}\n// Exact Levenshtein distance to the 6..20 length\
    \ regular policy, restricted alphabet suffices for the test input alphabet.\n\
    static int policy_oracle(const S&s){constexpr int A=6,SZ=8*(1+A*2),inf=999;const\
    \ S abc=\"abAB01\";auto key=[](int mask,int last,int run){return mask*(1+A*2)+(last==A?0:1+2*last+run-1);};const\
    \ int n=int(s.size());\n    std::vector<int> old((n+1)*SZ,inf),now(old.size());for(int\
    \ i=0;i<=n;++i)old[i*SZ]=i;int answer=inf;\n    for(int length=1;length<=20;++length){std::fill(now.begin(),now.end(),inf);\n\
    \        for(int i=0;i<=n;++i){for(int state=0;state<SZ;++state){int mask=state/(1+A*2),v=state%(1+A*2),last=v?((v-1)/2):A,run=v?((v-1)%2+1):0;\n\
    \            if(i)now[i*SZ+state]=std::min(now[i*SZ+state],now[(i-1)*SZ+state]+1);\n\
    \            int ins=old[i*SZ+state]+1,prev=i?old[(i-1)*SZ+state]:inf;if(std::min(ins,prev)>=inf)continue;\n\
    \            for(int c=0;c<A;++c){if(last==c&&run==2)continue;auto& dest=now[i*SZ+key(mask|(1<<(c/2)),c,last==c?run+1:1)];dest=std::min({dest,ins,prev+(i&&s[i-1]!=abc[c])});}\n\
    \        }}\n        if(length>=6)for(int st=7*(1+A*2);st<SZ;++st)answer=std::min(answer,now[n*SZ+st]);\n\
    \        old.swap(now);\n    }return answer;\n}\nint main(){words1();outlines();grammar();std::mt19937\
    \ g(42);for(int z=0;z<54;++z){S w;int n=g()%31;while(n--){if(w.empty()||g()%6==0)w+=\"\
    abAB01\"[g()%6];else w+=w.back();}assert(minimum_ascii_word_policy_edits(w)==policy_oracle(w));++checks;}std::cout<<checks<<\"\
    \ independent checks\\n\";}\n"
  dependsOn:
  - daily/string/WordQuotaRepairsAndBlockStatistics.hpp
  isVerificationFile: false
  path: tests/sequence_text2_42.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:41:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_42.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_42.cpp
- /library/tests/sequence_text2_42.cpp.html
title: tests/sequence_text2_42.cpp
---
