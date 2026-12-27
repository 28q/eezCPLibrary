---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/ConstrainedAnagramsAndWordFactorQueries.hpp
    title: "\u5236\u7D04\u4ED8\u304D\u30A2\u30CA\u30B0\u30E9\u30E0\u30FB\u6587\u5B57\
      \u533A\u9593\u3068\u53CD\u5FA9\u306E\u7167\u4F1A"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/ConstrainedAnagramsAndWordFactorQueries.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/ConstrainedAnagramsAndWordFactorQueries.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <set>\n#include <span>\n#include <stdexcept>\n#include\
    \ <string>\n#include <string_view>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\nnamespace word_factor_detail {\ninline unsigned lower(char\
    \ c){if(c<'a'||c>'z')throw std::invalid_argument(\"expected lowercase\");return\
    \ unsigned(c-'a');}\ninline int digit(char c){if(c<'0'||c>'9')throw std::invalid_argument(\"\
    expected digit\");return c-'0';}\ninline void small(std::size_t n){if(n>=static_cast<std::size_t>(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"word too long\");}\n}\n\ninline std::optional<std::string>\
    \ anagram_equal_on_prime_multiples(std::string_view s) {\n    const auto n=s.size();std::array<std::size_t,256>\
    \ count{};\n    for(unsigned char c:s)++count[c];\n    std::vector<bool> prime(n+1,true),tied(n);\n\
    \    for(std::size_t p=2;p<=n/p;++p)if(prime[p]){\n        for(auto i=p*p;i<=n;i+=p)prime[i]=false;\n\
    \    }\n    std::size_t need=0;\n    for(std::size_t i=2;i<=n;++i)if(!prime[i]||i<=n/2){tied[i-1]=true;++need;}\n\
    \    auto key=std::size_t(std::max_element(count.begin(),count.end())-count.begin());\n\
    \    if(count[key]<need)return {};\n    count[key]-=need;std::string out(n,char(key));std::size_t\
    \ next=0;\n    for(std::size_t i=0;i<n;++i)if(!tied[i]){\n        while(count[next]==0)++next;\n\
    \        --count[next];out[i]=char(next);\n    }\n    return out;\n}\ninline std::string\
    \ least_lowercase_anagram_avoiding_abc_permutation(std::string_view s,std::string_view\
    \ pattern) {\n    std::string t(pattern);std::sort(t.begin(),t.end());if(t!=\"\
    abc\")throw std::invalid_argument(\"expected permutation of abc\");\n    std::array<std::size_t,26>\
    \ freq{};for(char c:s)++freq[word_factor_detail::lower(c)];\n    std::string alphabet=\"\
    abcdefghijklmnopqrstuvwxyz\";\n    if(pattern==\"abc\"&&freq[0]&&freq[1]&&freq[2])std::swap(alphabet[1],alphabet[2]);\n\
    \    std::string out;out.reserve(s.size());for(char c:alphabet)out.append(freq[c-'a'],c);\n\
    \    return out;\n}\ninline bool can_sort_factors_and_erase_to_word(std::string_view\
    \ s,std::string_view t) {\n    std::array<std::vector<std::size_t>,26> pos;std::array<std::size_t,26>\
    \ head{};\n    for(std::size_t i=0;i<s.size();++i)pos[word_factor_detail::lower(s[i])].push_back(i);\n\
    \    for(char a:t)(void)word_factor_detail::lower(a);\n    for(char a:t){\n  \
    \      auto c=unsigned(a-'a');if(head[c]==pos[c].size())return false;auto index=pos[c][head[c]++];\n\
    \        for(unsigned d=0;d<c;++d)while(head[d]<pos[d].size()&&pos[d][head[d]]<index)++head[d];\n\
    \    }\n    return true;\n}\ninline std::optional<std::string> absent_subsequence_with_digit_ranges(std::string_view\
    \ s,std::string_view lo,std::string_view hi) {\n    if(lo.size()!=hi.size())throw\
    \ std::invalid_argument(\"unequal digit ranges\");\n    for(std::size_t i=0;i<lo.size();++i)if(word_factor_detail::digit(lo[i])>word_factor_detail::digit(hi[i]))throw\
    \ std::invalid_argument(\"empty digit range\");\n    std::array<std::vector<std::size_t>,10>\
    \ pos;\n    for(std::size_t i=0;i<s.size();++i)pos[word_factor_detail::digit(s[i])].push_back(i);\n\
    \    std::array<std::size_t,10> ptr{};std::size_t start=0;std::string w(lo);\n\
    \    for(std::size_t i=0;i<w.size();++i){\n        std::size_t far=0;for(int c=lo[i]-'0';c<=hi[i]-'0';++c){\n\
    \            while(ptr[c]<pos[c].size()&&pos[c][ptr[c]]<start)++ptr[c];\n    \
    \        if(ptr[c]==pos[c].size()){w[i]=char(c+'0');return w;}\n            if(pos[c][ptr[c]]>=far){far=pos[c][ptr[c]];w[i]=char(c+'0');}\n\
    \        }\n        start=far+1;\n    }\n    return {};\n}\nstruct AlternatingTowerSplit\
    \ {std::size_t moves,left_size;};\ninline std::optional<AlternatingTowerSplit>\
    \ nearest_alternating_tower_split(std::string_view a,std::string_view b) {\n \
    \   std::string w(a);w.append(b.rbegin(),b.rend());std::optional<std::size_t>\
    \ forced;\n    for(std::size_t i=1;i<w.size();++i)if(w[i]==w[i-1]){\n        if(forced)return\
    \ {};\n        forced=i;\n    }\n    auto k=forced.value_or(a.size());return AlternatingTowerSplit{k>a.size()?k-a.size():a.size()-k,k};\n\
    }\ninline std::string lexicographically_mark_mirror_pairs(std::size_t width,std::span<const\
    \ std::size_t> marks) {\n    std::string result(width,'B');for(auto i:marks){\n\
    \        if(i>=width)throw std::out_of_range(\"mirror slot\");\n        auto j=width-1-i;if(j<i)std::swap(i,j);result[result[i]=='B'?i:j]='A';\n\
    \    }\n    return result;\n}\nstruct FrequentArithmeticStepWord {std::uint64_t\
    \ count;std::string word;};\ninline FrequentArithmeticStepWord most_frequent_arithmetic_step_word(std::string_view\
    \ s) {\n    word_factor_detail::small(s.size());std::array<std::uint64_t,26> freq{};std::array<std::array<std::uint64_t,26>,26>\
    \ pairs{};\n    for(char c:s){auto b=word_factor_detail::lower(c);for(unsigned\
    \ a=0;a<26;++a)pairs[a][b]+=freq[a];++freq[b];}\n    FrequentArithmeticStepWord\
    \ best{0,{}};for(unsigned a=0;a<26;++a){\n        if(freq[a]>best.count)best={freq[a],std::string(1,char('a'+a))};\n\
    \        for(unsigned b=0;b<26;++b)if(pairs[a][b]>best.count)best={pairs[a][b],std::string{char('a'+a),char('a'+b)}};\n\
    \    }\n    return best;\n}\nclass GappedFactorEmbeddingIndex {\n    std::string\
    \ s_;std::array<std::set<std::size_t>,256> loc_;\npublic:\n    explicit GappedFactorEmbeddingIndex(std::string\
    \ s):s_(std::move(s)){\n        for(std::size_t i=0;i<s_.size();++i)loc_[static_cast<unsigned\
    \ char>(s_[i])].insert(i);\n    }\n    void set(std::size_t i,char c){\n     \
    \   if(i>=s_.size())throw std::out_of_range(\"character\");\n        loc_[static_cast<unsigned\
    \ char>(s_[i])].erase(i);s_[i]=c;loc_[static_cast<unsigned char>(c)].insert(i);\n\
    \    }\n    // Optional replacement of one endpoint: (position in original factor,\
    \ position to use).\n    std::optional<std::pair<std::size_t,std::size_t>> move_endpoint(std::size_t\
    \ l,std::size_t r) const{\n        if(l>r||r>s_.size())throw std::out_of_range(\"\
    factor range\");\n        if(r-l<2)return {};\n        auto first=*loc_[static_cast<unsigned\
    \ char>(s_[l])].begin();if(first<l)return std::pair{l,first};\n        auto last=*loc_[static_cast<unsigned\
    \ char>(s_[r-1])].rbegin();if(last>=r)return std::pair{r-1,last};return {};\n\
    \    }\n};\ninline std::optional<std::vector<std::size_t>> split_cv_cvc_syllables(std::string_view\
    \ s,std::string_view vowels=\"ae\",std::string_view consonants=\"bcd\") {\n  \
    \  std::array<int,256> type{};for(unsigned char c:vowels)type[c]=1;\n    for(unsigned\
    \ char c:consonants){if(type[c]==1)throw std::invalid_argument(\"letter classes\
    \ intersect\");type[c]=2;}\n    auto get=[&](std::size_t i){return type[static_cast<unsigned\
    \ char>(s[i])];};\n    std::size_t i=s.size();std::vector<std::size_t> ends;\n\
    \    while(i){auto len=get(i-1)==1?2u:3u;if(i<len||get(i-len)!=2||get(i-len+1)!=1||(len==3&&get(i-1)!=2))return\
    \ {};\n        ends.push_back(i);i-=len;\n    }\n    std::reverse(ends.begin(),ends.end());return\
    \ ends;\n}\ninline std::uint64_t count_repeatable_word_with_neutral_fill(std::string_view\
    \ s,char neutral='a') {\n    word_factor_detail::small(s.size());int n=int(s.size());std::vector<int>\
    \ loc;\n    for(int i=0;i<n;++i)if(s[i]!=neutral)loc.push_back(i);\n    auto q=int(loc.size());if(!q)return\
    \ n?std::uint64_t(n-1):0;\n    auto tri=[](std::int64_t t)->std::int64_t{return\
    \ t<0?0:(t+1)*(t+2)/2;};\n    std::uint64_t ans=0;int left=loc.front(),right=n-1-loc.back();\n\
    \    for(int k=1;k<=q;++k)if(q%k==0){\n        auto a=loc.front(),len=loc[k-1]-a+1;auto\
    \ core=s.substr(a,len);bool ok=true;int gap=left+right;\n        for(int off=k;off<q;off+=k){int\
    \ x=loc[off];if(loc[off+k-1]-x+1!=len||s.substr(x,len)!=core){ok=false;break;}\n\
    \            gap=std::min(gap,x-loc[off-1]-1);\n        }\n        if(ok){std::int64_t\
    \ g=gap;ans+=std::uint64_t(tri(g)-tri(g-left-1)-tri(g-right-1)+tri(g-left-right-2));}\n\
    \    }\n    return ans;\n}\n} // namespace eez::daily\n#line 2 \"tests/sequence_text2_40.cpp\"\
    \n#include <bit>\n#include <cassert>\n#include <iostream>\n#include <map>\n#include\
    \ <random>\nusing namespace eez::daily;using S=std::string;using Z=std::size_t;static\
    \ Z checks;\ntemplate<class F>static void words(const S&abc,int n,F&& f,S w={}){f(w);if(n)for(char\
    \ c:abc)words(abc,n-1,f,w+c);}\nstatic bool sub(const S&s,const S&t){Z j=0;for(char\
    \ c:s)if(j<t.size()&&t[j]==c)++j;return j==t.size();}\nstatic bool prime_ok(const\
    \ S&s){for(Z p=2;p<=s.size();++p){bool prime=true;for(Z d=2;d<p;++d)if(p%d==0)prime=false;if(prime)for(Z\
    \ i=p;i<=s.size();i+=p)if(s[i-1]!=s[p-1])return false;}return true;}\nstatic void\
    \ permutations(){for(int a=0;a<=8;++a)for(int b=0;a+b<=8;++b)for(int c=0;a+b+c<=8;++c){\n\
    \    S s=S(a,'a')+S(b,'b')+S(c,'c'),w=s;bool can=false;std::map<S,S> ans;do{can|=prime_ok(w);S\
    \ t=\"abc\";do{if(!sub(w,t)&&!ans.contains(t))ans[t]=w;}while(std::next_permutation(t.begin(),t.end()));}while(std::next_permutation(w.begin(),w.end()));\n\
    \    auto p=anagram_equal_on_prime_multiples(s);assert(bool(p)==can);if(p){assert(prime_ok(*p));std::sort(p->begin(),p->end());assert(*p==s);}++checks;\n\
    \    for(auto& [t,best]:ans){assert(least_lowercase_anagram_avoiding_abc_permutation(s,t)==best);++checks;}\n\
    }}\nstatic void sorterase(){\n    words(\"abc\",5,[](S s){std::set<S> seen{s};std::vector<S>\
    \ todo{s};for(Z at=0;at<todo.size();++at){auto w=todo[at];auto visit=[&](S z){if(seen.insert(z).second)todo.push_back(z);};\n\
    \        for(Z i=0;i<w.size();++i){auto z=w;z.erase(i,1);visit(z);for(auto j=i+1;j<w.size();++j){z=w;std::sort(z.begin()+i,z.begin()+j+1);visit(z);}}\n\
    \    }words(\"abc\",4,[&](S t){assert(can_sort_factors_and_erase_to_word(s,t)==seen.contains(t));++checks;});});\n\
    }\nstatic void range_digits(){std::mt19937 g(4040);for(int z=0;z<5400;++z){int\
    \ n=g()%14,m=g()%6;S s,lo,hi;while(n--)s+=char('0'+g()%3);for(int j=0;j<m;++j){char\
    \ x=char('0'+g()%3),y=char('0'+g()%3);lo+=std::min(x,y);hi+=std::max(x,y);}\n\
    \    bool any=false;auto rec=[&](auto&& self,S t)->void{if(t.size()==lo.size()){any|=!sub(s,t);return;}for(char\
    \ c=lo[t.size()];c<=hi[t.size()];++c)self(self,t+c);};rec(rec,S{});auto got=absent_subsequence_with_digit_ranges(s,lo,hi);assert(bool(got)==any);\n\
    \    if(got){assert(!sub(s,*got)&&got->size()==lo.size());for(Z j=0;j<lo.size();++j)assert(lo[j]<=(*got)[j]&&(*got)[j]<=hi[j]);}++checks;\n\
    }}\nstatic bool alt(const S&s){return std::adjacent_find(s.begin(),s.end())==s.end();}\n\
    static void towers(){words(\"ab\",4,[](S a){words(\"ab\",4,[&](S b){using P=std::pair<S,S>;std::set<P>seen;std::vector<P>todo{{a,b}};std::vector<Z>dist{0};std::optional<Z>\
    \ want;for(Z i=0;i<todo.size();++i){auto [x,y]=todo[i];if(!seen.insert({x,y}).second)continue;if(alt(x)&&alt(y)){want=dist[i];break;}\n\
    \        auto move=[&](bool rev){auto u=x,v=y;if(rev){u+=v.back();v.pop_back();}else{v+=u.back();u.pop_back();}todo.emplace_back(u,v);dist.push_back(dist[i]+1);};if(!x.empty())move(false);if(!y.empty())move(true);\n\
    \    }auto p=nearest_alternating_tower_split(a,b);assert(bool(p)==bool(want));if(p){auto\
    \ w=a+S(b.rbegin(),b.rend());assert(p->moves==*want&&alt(w.substr(0,p->left_size))&&alt(w.substr(p->left_size)));}++checks;});});}\n\
    static void mark(){std::mt19937 g(4041);for(int z=0;z<2000;++z){Z m=1+g()%11,k=g()%9;std::vector<Z>\
    \ a(k);for(auto& i:a)i=g()%m;S best(m,'B');for(unsigned mask=0;mask<(1u<<k);++mask){S\
    \ w(m,'B');for(Z j=0;j<k;++j)w[(mask>>j&1)?a[j]:m-1-a[j]]='A';best=std::min(best,w);}assert(lexicographically_mark_mirror_pairs(m,a)==best);++checks;}}\n\
    static void factors(){words(\"abc\",6,[](S s){std::map<S,unsigned>count;for(Z\
    \ i=0;i<s.size();++i){++count[s.substr(i,1)];for(Z step=1;i+step<s.size();++step){S\
    \ w(1,s[i]);for(Z j=i+step;j<s.size();j+=step){w+=s[j];++count[w];}}}\n    unsigned\
    \ best=0;for(const auto& [p,c]:count){(void)p;best=std::max(best,c);}auto x=most_frequent_arithmetic_step_word(s);assert(x.count==best&&count[x.word]==best);++checks;\n\
    \    std::set<S> gapped;for(unsigned mask=1;mask<(1u<<s.size());++mask){int first=std::countr_zero(mask),last=int(std::bit_width(mask))-1;if(last-first+1==std::popcount(mask))continue;S\
    \ w;for(Z j=0;j<s.size();++j)if(mask>>j&1)w+=s[j];gapped.insert(w);}\n    GappedFactorEmbeddingIndex\
    \ ix(S(s.size(),'x'));for(Z j=0;j<s.size();++j)ix.set(j,s[j]);for(Z l=0;l<=s.size();++l)for(auto\
    \ r=l;r<=s.size();++r){auto got=ix.move_endpoint(l,r);assert(bool(got)==gapped.contains(s.substr(l,r-l)));if(got){auto\
    \ [k,j]=*got;assert(s[k]==s[j]&&((k==l&&j<l)||(k==r-1&&j>=r)));}++checks;}\n \
    \   std::set<S> good;for(Z l=0;l<s.size();++l)for(auto r=l+1;r<=s.size();++r){auto\
    \ p=s.substr(l,r-l);if(p==\"a\")continue;std::vector<std::array<bool,2>> dp(s.size()+1);dp[0][0]=true;for(Z\
    \ i=0;i<s.size();++i)for(int b=0;b<=1;++b)if(dp[i][b]){if(s[i]=='a')dp[i+1][b]=true;if(s.compare(i,p.size(),p)==0)dp[i+p.size()][1]=true;}if(dp.back()[1])good.insert(p);}\n\
    \    assert(count_repeatable_word_with_neutral_fill(s)==good.size());++checks;\n\
    });}\nstatic void syllables(){words(\"bcax\",7,[](S s){std::vector<std::vector<Z>>\
    \ ways;std::vector<Z> path;auto rec=[&](auto&&self,Z i)->void{if(i==s.size()){ways.push_back(path);return;}for(auto\
    \ pattern:{\"ba\",\"ca\",\"bab\",\"bac\",\"cab\",\"cac\"}){S w(pattern);if(s.compare(i,w.size(),w)!=0)continue;path.push_back(i+w.size());self(self,path.back());path.pop_back();}};\n\
    \    rec(rec,0);auto got=split_cv_cvc_syllables(s,\"a\",\"bc\");assert(ways.size()<=1&&bool(got)==!ways.empty());if(got)assert(*got==ways.front());++checks;});}\n\
    int main(){permutations();sorterase();range_digits();towers();mark();factors();syllables();std::cout<<checks<<\"\
    \ independent checks\\n\";}\n"
  code: "#include \"../daily/string/ConstrainedAnagramsAndWordFactorQueries.hpp\"\n\
    #include <bit>\n#include <cassert>\n#include <iostream>\n#include <map>\n#include\
    \ <random>\nusing namespace eez::daily;using S=std::string;using Z=std::size_t;static\
    \ Z checks;\ntemplate<class F>static void words(const S&abc,int n,F&& f,S w={}){f(w);if(n)for(char\
    \ c:abc)words(abc,n-1,f,w+c);}\nstatic bool sub(const S&s,const S&t){Z j=0;for(char\
    \ c:s)if(j<t.size()&&t[j]==c)++j;return j==t.size();}\nstatic bool prime_ok(const\
    \ S&s){for(Z p=2;p<=s.size();++p){bool prime=true;for(Z d=2;d<p;++d)if(p%d==0)prime=false;if(prime)for(Z\
    \ i=p;i<=s.size();i+=p)if(s[i-1]!=s[p-1])return false;}return true;}\nstatic void\
    \ permutations(){for(int a=0;a<=8;++a)for(int b=0;a+b<=8;++b)for(int c=0;a+b+c<=8;++c){\n\
    \    S s=S(a,'a')+S(b,'b')+S(c,'c'),w=s;bool can=false;std::map<S,S> ans;do{can|=prime_ok(w);S\
    \ t=\"abc\";do{if(!sub(w,t)&&!ans.contains(t))ans[t]=w;}while(std::next_permutation(t.begin(),t.end()));}while(std::next_permutation(w.begin(),w.end()));\n\
    \    auto p=anagram_equal_on_prime_multiples(s);assert(bool(p)==can);if(p){assert(prime_ok(*p));std::sort(p->begin(),p->end());assert(*p==s);}++checks;\n\
    \    for(auto& [t,best]:ans){assert(least_lowercase_anagram_avoiding_abc_permutation(s,t)==best);++checks;}\n\
    }}\nstatic void sorterase(){\n    words(\"abc\",5,[](S s){std::set<S> seen{s};std::vector<S>\
    \ todo{s};for(Z at=0;at<todo.size();++at){auto w=todo[at];auto visit=[&](S z){if(seen.insert(z).second)todo.push_back(z);};\n\
    \        for(Z i=0;i<w.size();++i){auto z=w;z.erase(i,1);visit(z);for(auto j=i+1;j<w.size();++j){z=w;std::sort(z.begin()+i,z.begin()+j+1);visit(z);}}\n\
    \    }words(\"abc\",4,[&](S t){assert(can_sort_factors_and_erase_to_word(s,t)==seen.contains(t));++checks;});});\n\
    }\nstatic void range_digits(){std::mt19937 g(4040);for(int z=0;z<5400;++z){int\
    \ n=g()%14,m=g()%6;S s,lo,hi;while(n--)s+=char('0'+g()%3);for(int j=0;j<m;++j){char\
    \ x=char('0'+g()%3),y=char('0'+g()%3);lo+=std::min(x,y);hi+=std::max(x,y);}\n\
    \    bool any=false;auto rec=[&](auto&& self,S t)->void{if(t.size()==lo.size()){any|=!sub(s,t);return;}for(char\
    \ c=lo[t.size()];c<=hi[t.size()];++c)self(self,t+c);};rec(rec,S{});auto got=absent_subsequence_with_digit_ranges(s,lo,hi);assert(bool(got)==any);\n\
    \    if(got){assert(!sub(s,*got)&&got->size()==lo.size());for(Z j=0;j<lo.size();++j)assert(lo[j]<=(*got)[j]&&(*got)[j]<=hi[j]);}++checks;\n\
    }}\nstatic bool alt(const S&s){return std::adjacent_find(s.begin(),s.end())==s.end();}\n\
    static void towers(){words(\"ab\",4,[](S a){words(\"ab\",4,[&](S b){using P=std::pair<S,S>;std::set<P>seen;std::vector<P>todo{{a,b}};std::vector<Z>dist{0};std::optional<Z>\
    \ want;for(Z i=0;i<todo.size();++i){auto [x,y]=todo[i];if(!seen.insert({x,y}).second)continue;if(alt(x)&&alt(y)){want=dist[i];break;}\n\
    \        auto move=[&](bool rev){auto u=x,v=y;if(rev){u+=v.back();v.pop_back();}else{v+=u.back();u.pop_back();}todo.emplace_back(u,v);dist.push_back(dist[i]+1);};if(!x.empty())move(false);if(!y.empty())move(true);\n\
    \    }auto p=nearest_alternating_tower_split(a,b);assert(bool(p)==bool(want));if(p){auto\
    \ w=a+S(b.rbegin(),b.rend());assert(p->moves==*want&&alt(w.substr(0,p->left_size))&&alt(w.substr(p->left_size)));}++checks;});});}\n\
    static void mark(){std::mt19937 g(4041);for(int z=0;z<2000;++z){Z m=1+g()%11,k=g()%9;std::vector<Z>\
    \ a(k);for(auto& i:a)i=g()%m;S best(m,'B');for(unsigned mask=0;mask<(1u<<k);++mask){S\
    \ w(m,'B');for(Z j=0;j<k;++j)w[(mask>>j&1)?a[j]:m-1-a[j]]='A';best=std::min(best,w);}assert(lexicographically_mark_mirror_pairs(m,a)==best);++checks;}}\n\
    static void factors(){words(\"abc\",6,[](S s){std::map<S,unsigned>count;for(Z\
    \ i=0;i<s.size();++i){++count[s.substr(i,1)];for(Z step=1;i+step<s.size();++step){S\
    \ w(1,s[i]);for(Z j=i+step;j<s.size();j+=step){w+=s[j];++count[w];}}}\n    unsigned\
    \ best=0;for(const auto& [p,c]:count){(void)p;best=std::max(best,c);}auto x=most_frequent_arithmetic_step_word(s);assert(x.count==best&&count[x.word]==best);++checks;\n\
    \    std::set<S> gapped;for(unsigned mask=1;mask<(1u<<s.size());++mask){int first=std::countr_zero(mask),last=int(std::bit_width(mask))-1;if(last-first+1==std::popcount(mask))continue;S\
    \ w;for(Z j=0;j<s.size();++j)if(mask>>j&1)w+=s[j];gapped.insert(w);}\n    GappedFactorEmbeddingIndex\
    \ ix(S(s.size(),'x'));for(Z j=0;j<s.size();++j)ix.set(j,s[j]);for(Z l=0;l<=s.size();++l)for(auto\
    \ r=l;r<=s.size();++r){auto got=ix.move_endpoint(l,r);assert(bool(got)==gapped.contains(s.substr(l,r-l)));if(got){auto\
    \ [k,j]=*got;assert(s[k]==s[j]&&((k==l&&j<l)||(k==r-1&&j>=r)));}++checks;}\n \
    \   std::set<S> good;for(Z l=0;l<s.size();++l)for(auto r=l+1;r<=s.size();++r){auto\
    \ p=s.substr(l,r-l);if(p==\"a\")continue;std::vector<std::array<bool,2>> dp(s.size()+1);dp[0][0]=true;for(Z\
    \ i=0;i<s.size();++i)for(int b=0;b<=1;++b)if(dp[i][b]){if(s[i]=='a')dp[i+1][b]=true;if(s.compare(i,p.size(),p)==0)dp[i+p.size()][1]=true;}if(dp.back()[1])good.insert(p);}\n\
    \    assert(count_repeatable_word_with_neutral_fill(s)==good.size());++checks;\n\
    });}\nstatic void syllables(){words(\"bcax\",7,[](S s){std::vector<std::vector<Z>>\
    \ ways;std::vector<Z> path;auto rec=[&](auto&&self,Z i)->void{if(i==s.size()){ways.push_back(path);return;}for(auto\
    \ pattern:{\"ba\",\"ca\",\"bab\",\"bac\",\"cab\",\"cac\"}){S w(pattern);if(s.compare(i,w.size(),w)!=0)continue;path.push_back(i+w.size());self(self,path.back());path.pop_back();}};\n\
    \    rec(rec,0);auto got=split_cv_cvc_syllables(s,\"a\",\"bc\");assert(ways.size()<=1&&bool(got)==!ways.empty());if(got)assert(*got==ways.front());++checks;});}\n\
    int main(){permutations();sorterase();range_digits();towers();mark();factors();syllables();std::cout<<checks<<\"\
    \ independent checks\\n\";}\n"
  dependsOn:
  - daily/string/ConstrainedAnagramsAndWordFactorQueries.hpp
  isVerificationFile: false
  path: tests/sequence_text2_40.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:13:23+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_40.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_40.cpp
- /library/tests/sequence_text2_40.cpp.html
title: tests/sequence_text2_40.cpp
---
