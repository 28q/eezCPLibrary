---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/IntervalAndInventoryWordRepairs.hpp
    title: "\u533A\u9593\u53CD\u8EE2\u30FB\u5728\u5EAB\u306E\u5076\u5947\u30FB\u7834\
      \u68C4\u4E88\u7B97\u3054\u3068\u306E\u8A9E\u7247\u6570"
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/IntervalAndInventoryWordRepairs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/IntervalAndInventoryWordRepairs.hpp.html\n\
    #line 2 \"daily/string/PrefixFunction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PrefixFunction.hpp.html\n\
    #include <cstddef>\n#include <numeric>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Seq>\nstd::vector<std::size_t> prefix_function(const Seq&\
    \ s) {\n    const std::size_t n = s.size();\n    std::vector<std::size_t> pi(n);\n\
    \    for (std::size_t i = 1; i < n; ++i) {\n        auto k = pi[i - 1];\n    \
    \    while (k && !(s[i] == s[k])) k = pi[k - 1];\n        if (s[i] == s[k]) ++k;\n\
    \        pi[i] = k;\n    }\n    return pi;\n}\n\ntemplate<class Text, class Pattern>\n\
    std::vector<std::size_t> kmp_occurrences(const Text& text, const Pattern& pattern)\
    \ {\n    const std::size_t n = text.size(), m = pattern.size();\n    if (!m) {\n\
    \        std::vector<std::size_t> out(n + 1);\n        std::iota(out.begin(),\
    \ out.end(), std::size_t{0});\n        return out;\n    }\n    if (m > n) return\
    \ {};\n    const auto pi = eez::daily::prefix_function(pattern);\n    std::vector<std::size_t>\
    \ out;\n    for (std::size_t i = 0, k = 0; i < n; ++i) {\n        while (k &&\
    \ !(text[i] == pattern[k])) k = pi[k - 1];\n        if (text[i] == pattern[k])\
    \ ++k;\n        if (k == m) {\n            out.push_back(i + 1 - m);\n       \
    \     k = pi[k - 1];\n        }\n    }\n    return out;\n}\n\n} // namespace eez::daily\n\
    #line 4 \"daily/string/IntervalAndInventoryWordRepairs.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cstdint>\n#include <limits>\n#include <map>\n#include\
    \ <optional>\n#include <set>\n#include <span>\n#include <stdexcept>\n#include\
    \ <string>\n#include <string_view>\n#include <utility>\n#line 17 \"daily/string/IntervalAndInventoryWordRepairs.hpp\"\
    \nnamespace eez::daily {\nnamespace interval_word_detail{\ninline int size(std::size_t\
    \ n){if(n>std::size_t(std::numeric_limits<int>::max()/2-1))throw std::length_error(\"\
    word index\");return int(n);}\n}\ninline std::optional<std::pair<std::size_t,std::size_t>>\
    \ nonempty_binary_flip_to_palindrome(std::string_view s){\n    if(s.find_first_not_of(\"\
    01\")!=s.npos)throw std::invalid_argument(\"binary\");\n    if(s.empty())return\
    \ {};\n    auto n=s.size(),l=n,r=n;for(std::size_t i=0;i<n/2;++i)if(s[i]!=s[n-1-i]){if(l==n)l=i;else\
    \ if(r!=i)return {};r=i+1;}\n    if(l==n)return std::pair<std::size_t,std::size_t>{0,n};\n\
    \    return std::pair{l,r};\n}\ninline std::pair<int,int> shortest_erase_to_balance_two_letters(std::string_view\
    \ s,char plus='a',char minus='b'){\n    int n=interval_word_detail::size(s.size());if(plus==minus)throw\
    \ std::invalid_argument(\"distinct\");\n    int total=0;for(char c:s){if(c==plus)++total;else\
    \ if(c==minus)--total;else throw std::invalid_argument(\"unexpected symbol\");}\n\
    \    if(!total)return {0,0};\n    std::map<int,int> last{{0,0}};std::pair<int,int>\
    \ best{0,n};int v=0;for(int r=1;r<=n;++r){v+=s[r-1]==plus?1:-1;\n        auto\
    \ p=last.find(v-total);if(p!=last.end()&&r-p->second<best.second-best.first)best={p->second,r};last[v]=r;\n\
    \    }return best;\n}\ninline int count_anagrams_with_single_parity_per_letter(std::span<const\
    \ int> counts){\n    constexpr int mod=998244353;int n=0;for(int c:counts){if(c<0)throw\
    \ std::invalid_argument(\"negative count\");if(c>=mod-n)throw std::length_error(\"\
    factorials\");n+=c;}\n    int half=n/2;std::vector<int> ways(half+1);ways[0]=1;\n\
    \    for(int c:counts)if(c)for(int i=half;i>=c;--i){ways[i]+=ways[i-c];if(ways[i]>=mod)ways[i]-=mod;}\n\
    \    std::vector<int> fac(n+1,1);for(int i=2;i<=n;++i)fac[i]=int(std::int64_t(fac[i-1])*i%mod);\n\
    \    std::int64_t den=1;for(int c:counts)den=den*fac[c]%mod;std::int64_t ans=std::int64_t(ways[half])*fac[half]%mod*fac[n-half]%mod;\n\
    \    for(int e=mod-2;e;e/=2){if(e%2)ans=ans*den%mod;den=den*den%mod;}return int(ans);\n\
    }\nclass DynamicOrderedIntervalWordMaximum{\n    std::string s_;std::vector<int>\
    \ rank_,bit_;int ones_=0,covered_=0;\n    void add(int p,int x){for(++p;p<int(bit_.size());p+=p&-p)bit_[p]+=x;}\n\
    public:\n    DynamicOrderedIntervalWordMaximum(std::string s,std::span<const std::pair<int,int>>\
    \ intervals):s_(std::move(s)),rank_(s_.size(),-1){\n        int n=interval_word_detail::size(s_.size());if(s_.find_first_not_of(\"\
    01\")!=s_.npos)throw std::invalid_argument(\"binary\");\n        std::set<int>\
    \ unseen;for(int i=0;i<n;++i)unseen.insert(i);\n        for(auto [l,r]:intervals){if(l<0||l>r||r>n)throw\
    \ std::out_of_range(\"interval\");for(auto it=unseen.lower_bound(l);it!=unseen.end()&&*it<r;){rank_[*it]=covered_++;it=unseen.erase(it);}}\n\
    \        bit_.resize(covered_+1);for(int i=0;i<n;++i)if(s_[i]=='1'){++ones_;if(rank_[i]>=0)add(rank_[i],1);}\n\
    \    }\n    int swaps()const{int m=std::min(covered_,ones_),missing=m;while(m){missing-=bit_[m];m-=m&-m;}return\
    \ missing;}\n    int flip(std::size_t i){auto& c=s_.at(i);int delta=c=='0'?1:-1;c=c=='0'?'1':'0';ones_+=delta;if(rank_[i]>=0)add(rank_[i],delta);return\
    \ swaps();}\n};\ninline std::uint64_t count_pairs_with_palindromic_concatenation_anagrams(const\
    \ std::vector<std::string>& ws){\n    interval_word_detail::size(ws.size());std::map<unsigned,int>\
    \ seen;std::uint64_t ans=0;\n    for(auto& w:ws){unsigned mask=0;for(char c:w){if(c<'a'||c>'z')throw\
    \ std::invalid_argument(\"lowercase\");mask^=1u<<(c-'a');}\n        auto add=[&](unsigned\
    \ k){auto it=seen.find(k);if(it!=seen.end())ans+=it->second;};add(mask);for(int\
    \ j=0;j<26;++j)add(mask^(1u<<j));++seen[mask];}return ans;\n}\ninline std::vector<std::string>\
    \ common_single_insertion_completions(std::string_view a,std::string_view b){\n\
    \    if(a.size()!=b.size()||a==b)throw std::invalid_argument(\"distinct words\
    \ of equal length\");\n    std::size_t l=0;while(a[l]==b[l])++l;std::vector<std::string>\
    \ out;\n    for(int rev:{0,1}){auto x=rev?b:a,y=rev?a:b;std::string v(x.substr(0,l));v+=y[l];v+=x.substr(l);\n\
    \        std::size_t k=0;for(char c:v)if(k<y.size()&&y[k]==c)++k;if(k==y.size())out.push_back(std::move(v));}\n\
    \    return out;\n}\ninline int count_disjoint_factor_families_containing_literal(std::string_view\
    \ text,std::string_view pattern){\n    if(pattern.empty())throw std::invalid_argument(\"\
    nonempty literal\");\n    constexpr int mod=1000000007;auto n=text.size();auto\
    \ hits=kmp_occurrences(text,pattern);std::size_t j=0;std::vector<int> prefix(n+1);int\
    \ total=1;prefix[0]=1;\n    for(std::size_t r=1;r<=n;++r){while(j<hits.size()&&hits[j]+pattern.size()<=r)++j;if(j)total=(total+prefix[hits[j-1]])%mod;prefix[r]=(prefix[r-1]+total)%mod;}\n\
    \    return (total+mod-1)%mod;\n}\ninline std::vector<int> maximum_nonoverlapping_occurrences_by_exact_deletions(std::string_view\
    \ s,std::string_view p){\n    int n=interval_word_detail::size(s.size());if(p.empty())throw\
    \ std::invalid_argument(\"nonempty pattern\");\n    if(p.size()>s.size())return\
    \ std::vector<int>(n+1);\n    int m=int(p.size());std::vector<int> stop(n,-1);for(int\
    \ i=0;i<n;++i)if(s[i]==p[0]){int h=1,j=i+1;while(j<n&&h<m){if(s[j]==p[h])++h;++j;}if(h==m)stop[i]=j;}\n\
    \    std::vector<std::vector<int>> d(n+1,std::vector<int>(n+1,-1));d[0][0]=0;\n\
    \    for(int i=0;i<n;++i)for(int x=0;x<=i;++x)if(d[i][x]>=0){int v=d[i][x];d[i+1][x]=std::max(d[i+1][x],v);d[i+1][x+1]=std::max(d[i+1][x+1],v);\n\
    \        if(stop[i]>=0){int& z=d[stop[i]][x+stop[i]-i-m];z=std::max(z,v+1);}}\n\
    \    return d[n];\n}\nstruct DigitConcentrationRepair{std::string word;std::uint64_t\
    \ cost;};\ninline std::optional<DigitConcentrationRepair> least_cost_to_repeat_a_digit(std::string_view\
    \ s,std::size_t k){\n    if(s.find_first_not_of(\"0123456789\")!=s.npos)throw\
    \ std::invalid_argument(\"decimal\");\n    if(k>s.size())return {};\n    std::optional<DigitConcentrationRepair>\
    \ best;for(int d=0;d<=9;++d){std::string w(s);auto count=std::size_t(std::count(w.begin(),w.end(),char('0'+d)));std::uint64_t\
    \ cost=0;\n        for(int diff=1;diff<=9&&count<k;++diff){for(std::size_t i=0;i<w.size()&&count<k;++i)if(w[i]-'0'==d+diff){w[i]=char('0'+d);cost+=diff;++count;}\n\
    \            for(auto i=w.size();i>0&&count<k;--i)if(w[i-1]-'0'==d-diff){w[i-1]=char('0'+d);cost+=diff;++count;}}\n\
    \        if(!best||cost<best->cost||(cost==best->cost&&w<best->word))best=DigitConcentrationRepair{std::move(w),cost};\n\
    \    }return best;\n}\ninline std::optional<std::pair<std::size_t,std::size_t>>\
    \ factor_with_even_distinct_substring_count(std::string_view s){\n    for(std::size_t\
    \ i=1;i<s.size();++i){if(s[i]==s[i-1])return std::pair{i-1,i+1};if(i>=2&&s[i]!=s[i-2]&&s[i-2]!=s[i-1])return\
    \ std::pair{i-2,i+1};}return {};\n}\n} // namespace eez::daily\n#line 2 \"tests/sequence_text2_37.cpp\"\
    \n#include <bit>\n#include <cassert>\n#include <iostream>\n#include <random>\n\
    using namespace eez::daily;using S=std::string;using Z=std::size_t;static Z checks;\n\
    template<class F>static void words(S abc,int n,F f,S w={}){f(w);if(n)for(char\
    \ c:abc)words(abc,n-1,f,w+c);}\nstatic bool pal(S s){return std::equal(s.begin(),s.end(),s.rbegin());}\n\
    static void first(){\n    words(\"01\",9,[](S s){bool ok=false;for(Z l=0;l<s.size();++l){auto\
    \ w=s;for(Z r=l;r<s.size();++r){w[r]=w[r]=='0'?'1':'0';ok|=pal(w);}}auto p=nonempty_binary_flip_to_palindrome(s);assert(ok==bool(p));if(p){assert(p->first<p->second&&p->second<=s.size());for(Z\
    \ i=p->first;i<p->second;++i)s[i]=s[i]=='0'?'1':'0';assert(pal(s));}++checks;});\n\
    \    words(\"ab\",9,[](S s){Z best=s.size();for(Z l=0;l<=s.size();++l)for(Z r=l;r<=s.size();++r){auto\
    \ w=s.substr(0,l)+s.substr(r);if(2*Z(std::count(w.begin(),w.end(),'a'))==w.size())best=std::min(best,r-l);}auto\
    \ [l,r]=shortest_erase_to_balance_two_letters(s);auto w=s.substr(0,l)+s.substr(r);assert(Z(r-l)==best&&2*Z(std::count(w.begin(),w.end(),'a'))==w.size());++checks;});\n\
    \    for(int a=0;a<=8;++a)for(int b=0;a+b<=8;++b)for(int c=0;a+b+c<=8;++c)for(int\
    \ d=0;a+b+c+d<=8;++d){std::array<int,4> f{a,b,c,d},last;S w=S(a,'a')+S(b,'b')+S(c,'c')+S(d,'d');int\
    \ ways=0;do{bool ok=true;last.fill(-1);for(unsigned i=0;i<w.size();++i){int& v=last[w[i]-'a'];if(v>=0&&v!=int(i%2))ok=false;v=int(i%2);}ways+=ok;}while(std::next_permutation(w.begin(),w.end()));assert(count_anagrams_with_single_parity_per_letter(f)==ways);++checks;}\n\
    \    std::mt19937 g(378);for(int step=0;step<450;++step){int n=1+int(g()%7),mask=(1<<n)-1,initial=g()&mask;std::vector<std::pair<int,int>>is;int\
    \ m=g()%5;for(int j=0;j<m;++j){int l=g()%(n+1),r=g()%(n+1);is.emplace_back(std::min(l,r),std::max(l,r));}\n\
    \        auto make=[&](int s){S w;for(int i=0;i<n;++i)w+=char('0'+(s>>i&1));return\
    \ w;};auto concat=[&](S w){S x;for(auto [l,r]:is)x+=w.substr(l,r-l);return x;};DynamicOrderedIntervalWordMaximum\
    \ ix(make(initial),is);\n        for(int j=0;j<6;++j){int pos=g()%n;if(j){initial^=1<<pos;ix.flip(pos);}S\
    \ best=concat(make(initial));int dist=0;for(int t=0;t<=mask;++t)if(std::popcount(unsigned(t))==std::popcount(unsigned(initial))){auto\
    \ z=concat(make(t));int d=std::popcount(unsigned(t^initial))/2;if(z>best||(z==best&&d<dist)){best=z;dist=d;}}assert(ix.swaps()==dist);++checks;}}\n\
    \    for(int iter=0;iter<900;++iter){std::vector<S>ws(g()%8);for(auto& s:ws){Z\
    \ n=g()%4;while(n--)s+=char('a'+g()%3);}std::uint64_t count=0;for(Z i=0;i<ws.size();++i)for(Z\
    \ j=0;j<i;++j){S w=ws[i]+ws[j];std::sort(w.begin(),w.end());bool ok=false;do{ok|=pal(w);}while(!ok&&std::next_permutation(w.begin(),w.end()));count+=ok;}assert(count_pairs_with_palindromic_concatenation_anagrams(ws)==count);++checks;}\n\
    }\nstatic void count(){\n    for(int n=1;n<=5;++n){std::vector<S> all;words(\"\
    ab\",n,[&](S w){if(int(w.size())==n)all.push_back(w);});for(auto& a:all)for(auto&\
    \ b:all)if(a!=b){\n            std::set<S> both;for(Z i=0;i<=a.size();++i)for(char\
    \ c:S(\"ab\")){auto v=a.substr(0,i)+c+a.substr(i);for(Z j=0;j<v.size();++j)if(v.substr(0,j)+v.substr(j+1)==b)both.insert(v);}\n\
    \            auto p=common_single_insertion_completions(a,b);assert(p.size()==both.size()&&std::set<S>(p.begin(),p.end())==both);++checks;}}\n\
    \    words(\"ab\",7,[&](S s){words(\"ab\",3,[&](S p){if(p.empty())return;auto\
    \ go=[&](auto&& self,Z i)->int{if(i==s.size())return 1;int sum=self(self,i+1);for(auto\
    \ r=i+1;r<=s.size();++r)if(s.substr(i,r-i).find(p)!=s.npos)sum+=self(self,r);return\
    \ sum;};assert(count_disjoint_factor_families_containing_literal(s,p)==go(go,0)-1);++checks;\n\
    \            std::vector<int>best(s.size()+1);for(unsigned mask=0;mask<(1u<<s.size());++mask){S\
    \ t;for(unsigned i=0;i<s.size();++i)if(mask>>i&1)t+=s[i];int copies=0;for(Z l=0;l<t.size();){if(t.substr(l,p.size())==p){++copies;l+=p.size();}else\
    \ ++l;}auto d=s.size()-t.size();best[d]=std::max(best[d],copies);}assert(maximum_nonoverlapping_occurrences_by_exact_deletions(s,p)==best);++checks;});});\n\
    \    words(\"012\",4,[](S s){using P=std::pair<int,S>;std::vector<std::optional<P>>\
    \ opt(s.size()+1);auto go=[&](auto&& self,S t,int cost)->void{if(t.size()==s.size()){std::array<int,10>\
    \ freq{};for(char c:t)++freq[c-'0'];for(int k=0;k<=*std::max_element(freq.begin(),freq.end());++k){P\
    \ p{cost,t};if(!opt[k]||p<*opt[k])opt[k]=p;}return;}for(char c='0';c<='9';++c){int\
    \ d=s[t.size()]-c;self(self,t+c,cost+(d<0?-d:d));}};go(go,\"\",0);\n        for(Z\
    \ k=0;k<=s.size();++k){auto p=least_cost_to_repeat_a_digit(s,k);assert(p&&p->cost==std::uint64_t(opt[k]->first)&&p->word==opt[k]->second);++checks;}});\n\
    \    words(\"abc\",7,[](S s){std::set<std::pair<Z,Z>> ok;for(Z l=0;l<s.size();++l)for(auto\
    \ r=l+1;r<=s.size();++r){std::set<S>v;for(auto i=l;i<r;++i)for(auto j=i+1;j<=r;++j)v.insert(s.substr(i,j-i));if(v.size()%2==0)ok.emplace(l,r);}auto\
    \ p=factor_with_even_distinct_substring_count(s);assert(bool(p)==!ok.empty()&&(!p||ok.contains(*p)));++checks;});\n\
    }\nint main(){first();count();std::cout<<checks<<\" independent checks\\n\";}\n"
  code: "#include \"../daily/string/IntervalAndInventoryWordRepairs.hpp\"\n#include\
    \ <bit>\n#include <cassert>\n#include <iostream>\n#include <random>\nusing namespace\
    \ eez::daily;using S=std::string;using Z=std::size_t;static Z checks;\ntemplate<class\
    \ F>static void words(S abc,int n,F f,S w={}){f(w);if(n)for(char c:abc)words(abc,n-1,f,w+c);}\n\
    static bool pal(S s){return std::equal(s.begin(),s.end(),s.rbegin());}\nstatic\
    \ void first(){\n    words(\"01\",9,[](S s){bool ok=false;for(Z l=0;l<s.size();++l){auto\
    \ w=s;for(Z r=l;r<s.size();++r){w[r]=w[r]=='0'?'1':'0';ok|=pal(w);}}auto p=nonempty_binary_flip_to_palindrome(s);assert(ok==bool(p));if(p){assert(p->first<p->second&&p->second<=s.size());for(Z\
    \ i=p->first;i<p->second;++i)s[i]=s[i]=='0'?'1':'0';assert(pal(s));}++checks;});\n\
    \    words(\"ab\",9,[](S s){Z best=s.size();for(Z l=0;l<=s.size();++l)for(Z r=l;r<=s.size();++r){auto\
    \ w=s.substr(0,l)+s.substr(r);if(2*Z(std::count(w.begin(),w.end(),'a'))==w.size())best=std::min(best,r-l);}auto\
    \ [l,r]=shortest_erase_to_balance_two_letters(s);auto w=s.substr(0,l)+s.substr(r);assert(Z(r-l)==best&&2*Z(std::count(w.begin(),w.end(),'a'))==w.size());++checks;});\n\
    \    for(int a=0;a<=8;++a)for(int b=0;a+b<=8;++b)for(int c=0;a+b+c<=8;++c)for(int\
    \ d=0;a+b+c+d<=8;++d){std::array<int,4> f{a,b,c,d},last;S w=S(a,'a')+S(b,'b')+S(c,'c')+S(d,'d');int\
    \ ways=0;do{bool ok=true;last.fill(-1);for(unsigned i=0;i<w.size();++i){int& v=last[w[i]-'a'];if(v>=0&&v!=int(i%2))ok=false;v=int(i%2);}ways+=ok;}while(std::next_permutation(w.begin(),w.end()));assert(count_anagrams_with_single_parity_per_letter(f)==ways);++checks;}\n\
    \    std::mt19937 g(378);for(int step=0;step<450;++step){int n=1+int(g()%7),mask=(1<<n)-1,initial=g()&mask;std::vector<std::pair<int,int>>is;int\
    \ m=g()%5;for(int j=0;j<m;++j){int l=g()%(n+1),r=g()%(n+1);is.emplace_back(std::min(l,r),std::max(l,r));}\n\
    \        auto make=[&](int s){S w;for(int i=0;i<n;++i)w+=char('0'+(s>>i&1));return\
    \ w;};auto concat=[&](S w){S x;for(auto [l,r]:is)x+=w.substr(l,r-l);return x;};DynamicOrderedIntervalWordMaximum\
    \ ix(make(initial),is);\n        for(int j=0;j<6;++j){int pos=g()%n;if(j){initial^=1<<pos;ix.flip(pos);}S\
    \ best=concat(make(initial));int dist=0;for(int t=0;t<=mask;++t)if(std::popcount(unsigned(t))==std::popcount(unsigned(initial))){auto\
    \ z=concat(make(t));int d=std::popcount(unsigned(t^initial))/2;if(z>best||(z==best&&d<dist)){best=z;dist=d;}}assert(ix.swaps()==dist);++checks;}}\n\
    \    for(int iter=0;iter<900;++iter){std::vector<S>ws(g()%8);for(auto& s:ws){Z\
    \ n=g()%4;while(n--)s+=char('a'+g()%3);}std::uint64_t count=0;for(Z i=0;i<ws.size();++i)for(Z\
    \ j=0;j<i;++j){S w=ws[i]+ws[j];std::sort(w.begin(),w.end());bool ok=false;do{ok|=pal(w);}while(!ok&&std::next_permutation(w.begin(),w.end()));count+=ok;}assert(count_pairs_with_palindromic_concatenation_anagrams(ws)==count);++checks;}\n\
    }\nstatic void count(){\n    for(int n=1;n<=5;++n){std::vector<S> all;words(\"\
    ab\",n,[&](S w){if(int(w.size())==n)all.push_back(w);});for(auto& a:all)for(auto&\
    \ b:all)if(a!=b){\n            std::set<S> both;for(Z i=0;i<=a.size();++i)for(char\
    \ c:S(\"ab\")){auto v=a.substr(0,i)+c+a.substr(i);for(Z j=0;j<v.size();++j)if(v.substr(0,j)+v.substr(j+1)==b)both.insert(v);}\n\
    \            auto p=common_single_insertion_completions(a,b);assert(p.size()==both.size()&&std::set<S>(p.begin(),p.end())==both);++checks;}}\n\
    \    words(\"ab\",7,[&](S s){words(\"ab\",3,[&](S p){if(p.empty())return;auto\
    \ go=[&](auto&& self,Z i)->int{if(i==s.size())return 1;int sum=self(self,i+1);for(auto\
    \ r=i+1;r<=s.size();++r)if(s.substr(i,r-i).find(p)!=s.npos)sum+=self(self,r);return\
    \ sum;};assert(count_disjoint_factor_families_containing_literal(s,p)==go(go,0)-1);++checks;\n\
    \            std::vector<int>best(s.size()+1);for(unsigned mask=0;mask<(1u<<s.size());++mask){S\
    \ t;for(unsigned i=0;i<s.size();++i)if(mask>>i&1)t+=s[i];int copies=0;for(Z l=0;l<t.size();){if(t.substr(l,p.size())==p){++copies;l+=p.size();}else\
    \ ++l;}auto d=s.size()-t.size();best[d]=std::max(best[d],copies);}assert(maximum_nonoverlapping_occurrences_by_exact_deletions(s,p)==best);++checks;});});\n\
    \    words(\"012\",4,[](S s){using P=std::pair<int,S>;std::vector<std::optional<P>>\
    \ opt(s.size()+1);auto go=[&](auto&& self,S t,int cost)->void{if(t.size()==s.size()){std::array<int,10>\
    \ freq{};for(char c:t)++freq[c-'0'];for(int k=0;k<=*std::max_element(freq.begin(),freq.end());++k){P\
    \ p{cost,t};if(!opt[k]||p<*opt[k])opt[k]=p;}return;}for(char c='0';c<='9';++c){int\
    \ d=s[t.size()]-c;self(self,t+c,cost+(d<0?-d:d));}};go(go,\"\",0);\n        for(Z\
    \ k=0;k<=s.size();++k){auto p=least_cost_to_repeat_a_digit(s,k);assert(p&&p->cost==std::uint64_t(opt[k]->first)&&p->word==opt[k]->second);++checks;}});\n\
    \    words(\"abc\",7,[](S s){std::set<std::pair<Z,Z>> ok;for(Z l=0;l<s.size();++l)for(auto\
    \ r=l+1;r<=s.size();++r){std::set<S>v;for(auto i=l;i<r;++i)for(auto j=i+1;j<=r;++j)v.insert(s.substr(i,j-i));if(v.size()%2==0)ok.emplace(l,r);}auto\
    \ p=factor_with_even_distinct_substring_count(s);assert(bool(p)==!ok.empty()&&(!p||ok.contains(*p)));++checks;});\n\
    }\nint main(){first();count();std::cout<<checks<<\" independent checks\\n\";}\n"
  dependsOn:
  - daily/string/IntervalAndInventoryWordRepairs.hpp
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: tests/sequence_text2_37.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:13:23+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_37.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_37.cpp
- /library/tests/sequence_text2_37.cpp.html
title: tests/sequence_text2_37.cpp
---
