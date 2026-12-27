---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/TandemAndMirrorWordConstructions.hpp
    title: "\u93E1\u6620\u3068\u53CD\u5468\u671F\u30FB\u4E8C\u8A9E\u306E\u5171\u6709\
      \u30FB\u4EA4\u4E92\u8A9E\u7247\u306E\u69CB\u6210"
  - icon: ':heavy_check_mark:'
    path: daily/string/ZAlgorithm.hpp
    title: "\u5404\u4F4D\u7F6E\u3068\u63A5\u982D\u8F9E\u306E\u6700\u9577\u4E00\u81F4\
      \uFF08Z \u30A2\u30EB\u30B4\u30EA\u30BA\u30E0\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/TandemAndMirrorWordConstructions.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/string/TandemAndMirrorWordConstructions.hpp.html\n\
    #line 2 \"daily/string/ZAlgorithm.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ZAlgorithm.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Seq>\nstd::vector<std::size_t> z_algorithm(const Seq& s)\
    \ {\n    const std::size_t n = s.size();\n    std::vector<std::size_t> z(n);\n\
    \    if (!n) return z;\n    z[0] = n;\n    for (std::size_t i = 1, l = 0, r =\
    \ 0; i < n; ++i) {\n        if (i < r) z[i] = std::min(r - i, z[i - l]);\n   \
    \     while (z[i] < n - i && s[z[i]] == s[i + z[i]]) ++z[i];\n        if (i +\
    \ z[i] > r) {\n            l = i;\n            r = i + z[i];\n        }\n    }\n\
    \    return z;\n}\n\n} // namespace eez::daily\n#line 5 \"daily/string/TandemAndMirrorWordConstructions.hpp\"\
    \n#include <array>\n#line 7 \"daily/string/TandemAndMirrorWordConstructions.hpp\"\
    \n#include <cstdint>\n#include <limits>\n#include <optional>\n#include <set>\n\
    #include <stdexcept>\n#include <string>\n#include <string_view>\n#include <utility>\n\
    #line 16 \"daily/string/TandemAndMirrorWordConstructions.hpp\"\nnamespace eez::daily\
    \ {\nstruct TwoOfThreeSuperword{std::string word;int first,second;};\ninline TwoOfThreeSuperword\
    \ bounded_superword_for_two_of_three_binary_words(const std::array<std::string,3>&\
    \ w){\n    auto n=w[0].size();if(n%2)throw std::invalid_argument(\"even length\"\
    );\n    for(auto& s:w)if(s.size()!=n||s.find_first_not_of(\"01\")!=s.npos)throw\
    \ std::invalid_argument(\"equal binary lengths\");\n    for(char c:std::string_view(\"\
    01\"))for(int i=0;i<3;++i)for(int j=i+1;j<3;++j)if(std::size_t(std::count(w[i].begin(),w[i].end(),c))>=n/2&&std::size_t(std::count(w[j].begin(),w[j].end(),c))>=n/2){\n\
    \        auto& a=w[i];auto& b=w[j];std::string s;std::size_t l=0,r=0;while(l<n&&r<n){\n\
    \            if(a[l]==c&&b[r]==c){s+=c;++l;++r;}else if(a[l]!=c)s+=a[l++];else\
    \ s+=b[r++];}\n        s+=a.substr(l);s+=b.substr(r);return {std::move(s),i,j};\n\
    \    }\n    throw std::logic_error(\"majority\");\n}\ninline bool tile_with_prescribed_oriented_digraphs(std::string_view\
    \ s,std::size_t a,std::size_t b,std::size_t ab,std::size_t ba){\n    if(s.find_first_not_of(\"\
    AB\")!=s.npos)throw std::invalid_argument(\"AB\");\n    auto na=std::size_t(std::count(s.begin(),s.end(),'A')),nb=s.size()-na;\n\
    \    if(a>na||ab>na-a||ba!=na-a-ab||b>nb||ab>nb-b||ba!=nb-b-ab)return false;\n\
    \    std::array<std::vector<std::size_t>,2> fixed;std::size_t flex=0;\n    for(std::size_t\
    \ l=0,r;l<s.size();l=r){r=l+1;while(r<s.size()&&s[r-1]!=s[r])++r;auto n=r-l;if(n%2)flex+=n/2;else\
    \ fixed[s[l]=='B'].push_back(n/2);}\n    for(int rev=0;rev<2;++rev){auto& need=rev?ba:ab;auto&\
    \ f=fixed[rev];std::sort(f.begin(),f.end());for(auto v:f){if(need>=v)need-=v;else\
    \ flex+=v-1;}}\n    return ab<=flex&&ba<=flex-ab;\n}\ninline std::optional<std::string>\
    \ avoid_a_literal_in_double_length_dyck_word(std::string_view s){\n    if(s.find_first_not_of(\"\
    ()\")!=s.npos)throw std::invalid_argument(\"brackets\");\n    if(s.size()>std::string{}.max_size()/2)throw\
    \ std::length_error(\"word\");\n    auto n=s.size();std::string t(n,'(');t.append(n,')');if(t.find(s)==t.npos)return\
    \ t;\n    for(std::size_t i=0;i<n;++i){t[2*i]='(';t[2*i+1]=')';}if(t.find(s)==t.npos)return\
    \ t;return {};\n}\ninline std::string least_bidirectional_anagram_ceiling(std::string\
    \ s){\n    std::array<std::size_t,256> f{};for(unsigned char c:s)++f[c];std::string\
    \ left,right;\n    for(int c=0;c<256;++c){auto p=f[c]/2;left.append(p,char(c));right.append(p,char(c));if(f[c]%2==0)continue;\n\
    \        int kinds=0,last=-1;for(int d=c+1;d<256;++d)if(f[d]){++kinds;last=d;}\n\
    \        if(!kinds)left+=char(c);\n        else if(kinds==1){left.append((f[last]+1)/2,char(last));left+=char(c);left.append(f[last]/2,char(last));}\n\
    \        else{for(int d=c+1;d<256;++d)left.append(f[d],char(d));left+=char(c);}\n\
    \        break;\n    }left.append(right.rbegin(),right.rend());return left;\n\
    }\ninline std::string word_with_only_odd_substring_multiplicities(std::size_t\
    \ n){\n    if(n<2)return std::string(n,'a');\n    auto h=n/2;std::string out(h,'a');out+='b';if(n%2)out+='c';out.append(h-1,'a');return\
    \ out;\n}\nstruct WildTandemRange{std::size_t l,r;std::string half;};\ninline\
    \ WildTandemRange longest_wildcard_tandem_factor(std::string_view s,char wild='?',char\
    \ fill='a'){\n    if(wild==fill)throw std::invalid_argument(\"literal fill\");\n\
    \    for(auto d=s.size()/2;d>0;--d){std::size_t run=0;for(std::size_t j=0;j<s.size()-d;++j){\n\
    \        if(s[j]!=s[j+d]&&s[j]!=wild&&s[j+d]!=wild){run=0;continue;}\n       \
    \ if(++run==d){std::size_t l=j+1-d;std::string half;for(auto i=l;i<l+d;++i)half+=s[i]!=wild?s[i]:s[i+d]!=wild?s[i+d]:fill;return\
    \ {l,l+2*d,std::move(half)};}}}\n    return {0,0,\"\"};\n}\ninline std::string\
    \ shortest_period_after_one_substitution(std::string_view s){\n    if(s.empty())return\
    \ {};\n    std::vector<std::size_t> divisors;for(std::size_t d=1;d<=s.size()/d;++d)if(s.size()%d==0){divisors.push_back(d);if(d!=s.size()/d)divisors.push_back(s.size()/d);}\n\
    \    std::sort(divisors.begin(),divisors.end());for(auto d:divisors){for(std::size_t\
    \ block=0;block<std::min<std::size_t>(2,s.size()/d);++block){auto p=s.substr(block*d,d);int\
    \ bad=0;\n            for(std::size_t i=0;i<s.size()&&bad<=1;++i)bad+=s[i]!=p[i%d];\n\
    \            if(bad<=1)return std::string(p);}}\n    throw std::logic_error(\"\
    whole word\");\n}\ninline std::vector<std::size_t> maximum_common_prefix_for_each_partition_count(std::string_view\
    \ s){\n    const auto n=s.size();auto z=z_algorithm(s);std::vector<std::vector<std::size_t>>\
    \ by(n+1);for(std::size_t i=0;i<n;++i)by[z[i]].push_back(i);\n    std::set<std::size_t>\
    \ starts;std::vector<std::size_t> ans(n+1);\n    for(std::size_t len=n;len>0;--len){starts.insert(by[len].begin(),by[len].end());std::size_t\
    \ count=0;\n        for(auto p=starts.begin();p!=starts.end();p=starts.lower_bound(*p+len))++count;\n\
    \        ans[count]=std::max(ans[count],len);}\n    for(auto k=n;k>1;--k)ans[k-1]=std::max(ans[k-1],ans[k]);\n\
    \    return ans;\n}\ninline std::optional<std::size_t> minimum_swaps_to_derange_mirror_pairs(std::string_view\
    \ s){\n    if(s.size()%2)return {};\n    std::array<std::size_t,256> hist{},bad{};std::size_t\
    \ total=0;for(unsigned char c:s)++hist[c];\n    if(*std::max_element(hist.begin(),hist.end())>s.size()/2)return\
    \ {};\n    for(std::size_t i=0;i<s.size()/2;++i)if(s[i]==s[s.size()-1-i]){++bad[static_cast<unsigned\
    \ char>(s[i])];++total;}\n    return std::max((total+1)/2,*std::max_element(bad.begin(),bad.end()));\n\
    }\ninline std::optional<std::string> common_pattern_with_no_more_stars_than_letters(std::string_view\
    \ a,std::string_view b){\n    if(a.find('*')!=a.npos||b.find('*')!=b.npos)throw\
    \ std::invalid_argument(\"literal word\");\n    if(a.empty()||b.empty()){if(a.empty()&&b.empty())return\
    \ std::string{};return {};}\n    if(a.front()==b.front())return std::string(1,a.front())+\"\
    *\";\n    if(a.back()==b.back())return \"*\"+std::string(1,a.back());\n    std::set<std::pair<char,char>>\
    \ pairs;for(std::size_t i=1;i<a.size();++i)pairs.emplace(a[i-1],a[i]);\n    for(std::size_t\
    \ i=1;i<b.size();++i)if(pairs.contains({b[i-1],b[i]}))return \"*\"+std::string(b.substr(i-1,2))+\"\
    *\";\n    return {};\n}\n} // namespace eez::daily\n#line 2 \"tests/sequence_text2_36.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <map>\nusing namespace eez::daily;using\
    \ S=std::string;using Z=std::size_t;static Z checks;\ntemplate<class F>static\
    \ void words(S abc,int n,F f,S w={}){f(w);if(n)for(char c:abc)words(abc,n-1,f,w+c);}\n\
    static bool sub(S a,S b){Z i=0;for(char c:b)if(i<a.size()&&a[i]==c)++i;return\
    \ i==a.size();}\nstatic bool dyck(S w){int x=0;for(char c:w){x+=c=='('?1:-1;if(x<0)return\
    \ false;}return x==0;}\nstatic void each(){\n    for(int n:{0,2,4}){std::vector<S>\
    \ xs;words(\"01\",n,[&](S s){if(int(s.size())==n)xs.push_back(s);});for(auto&\
    \ a:xs)for(auto& b:xs)for(auto& c:xs){std::array<S,3>w{a,b,c};auto q=bounded_superword_for_two_of_three_binary_words(w);assert(q.first!=q.second&&sub(w[q.first],q.word)&&sub(w[q.second],q.word)&&q.word.size()<=Z(3*n/2));++checks;}}\n\
    \    words(\"AB\",8,[](S s){using V=std::array<Z,4>;std::set<V> seen;auto go=[&](auto&&\
    \ self,Z i,V f)->void{if(i==s.size()){seen.insert(f);return;}auto g=f;++g[s[i]=='B'];self(self,i+1,g);if(i+1<s.size()&&s[i]!=s[i+1]){++f[2+(s[i]=='B')];self(self,i+2,f);}};go(go,0,{});\n\
    \        Z a=std::count(s.begin(),s.end(),'A'),b=s.size()-a;for(Z ab=0;ab<=s.size();++ab)for(Z\
    \ ba=0;ba<=s.size();++ba){Z sa=a>=ab+ba?a-ab-ba:0,sb=b>=ab+ba?b-ab-ba:0;assert(tile_with_prescribed_oriented_digraphs(s,sa,sb,ab,ba)==seen.contains({sa,sb,ab,ba}));++checks;}});\n\
    \    words(\"()\",5,[](S s){bool possible=false;words(\"()\",int(2*s.size()),[&](S\
    \ v){if(v.size()==2*s.size()&&dyck(v)&&v.find(s)==s.npos)possible=true;});auto\
    \ p=avoid_a_literal_in_double_length_dyck_word(s);assert(bool(p)==possible);if(p)assert(p->size()==2*s.size()&&dyck(*p)&&p->find(s)==s.npos);++checks;});\n\
    \    for(int a=0;a<=8;++a)for(int b=0;b<=8-a;++b)for(int c=0;c<=8-a-b;++c)for(int\
    \ d=0;d<=8-a-b-c;++d){S s=S(a,'a')+S(b,'b')+S(c,'c')+S(d,'d'),word=s,win(s.size(),'z');do{win=std::min(win,std::max(word,S(word.rbegin(),word.rend())));}while(std::next_permutation(word.begin(),word.end()));assert(least_bidirectional_anagram_ceiling(s)==win);++checks;}\n\
    \    for(int n=0;n<100;++n){auto s=word_with_only_odd_substring_multiplicities(n);assert(s.size()==Z(n));std::map<S,int>\
    \ freq;for(int i=0;i<n;++i)for(int d=1;i+d<=n;++d)++freq[s.substr(i,d)];for(auto&\
    \ row:freq)assert(row.second%2);++checks;}\n}\nstatic void repeats(){\n    words(\"\
    ab?\",7,[](S s){Z best=0;auto go=[&](auto&& self,S t)->void{auto p=t.find('?');if(p<t.size()){t[p]='a';self(self,t);t[p]='b';self(self,t);return;}\n\
    \            for(Z i=0;i<t.size();++i)for(Z d=1;i+2*d<=t.size();++d)if(t.substr(i,d)==t.substr(i+d,d))best=std::max(best,2*d);};go(go,s);\n\
    \        auto p=longest_wildcard_tandem_factor(s);assert(p.r-p.l==best&&p.half.size()*2==best);auto\
    \ full=p.half+p.half;for(Z j=0;j<best;++j)assert(s[p.l+j]=='?'||s[p.l+j]==full[j]);++checks;});\n\
    \    words(\"abc\",7,[](S s){Z best=s.size();for(Z i=0;i<=s.size();++i)for(char\
    \ c:S(\"abc\")){S t=s;if(i<t.size())t[i]=c;for(Z d=1;d<=t.size();++d)if(t.size()%d==0){bool\
    \ ok=true;for(Z j=d;j<t.size();++j)if(t[j]!=t[j-d])ok=false;if(ok)best=std::min(best,d);}}\n\
    \        auto w=shortest_period_after_one_substitution(s);assert(w.size()==best);Z\
    \ bad=0;for(Z i=0;i<s.size();++i)bad+=s[i]!=w[i%w.size()];assert(bad<=1);++checks;});\n\
    \    words(\"ab\",9,[](S s){Z n=s.size();std::vector<Z> best(n+1);if(n)for(unsigned\
    \ cuts=0;cuts<(1u<<(n-1));++cuts){std::vector<S>parts;Z l=0;for(Z j=1;j<=n;++j)if(j==n||(cuts>>(j-1)&1)){parts.push_back(s.substr(l,j-l));l=j;}\n\
    \            auto p=parts.front();for(auto& t:parts){Z k=0;while(k<p.size()&&k<t.size()&&p[k]==t[k])++k;p.resize(k);}best[parts.size()]=std::max(best[parts.size()],p.size());}\n\
    \        assert(maximum_common_prefix_for_each_partition_count(s)==best);++checks;});\n\
    }\nstatic void mirror(){\n    for(int n=0;n<=7;++n){std::map<S,int> d;std::vector<S>q;words(\"\
    abc\",n,[&](S s){if(int(s.size())!=n)return;bool ok=true;for(int i=0;i<n;++i)if(s[i]==s[n-i-1])ok=false;d[s]=ok?0:-1;if(ok)q.push_back(s);});for(Z\
    \ i=0;i<q.size();++i){auto s=q[i];for(int a=0;a<n;++a)for(int b=a+1;b<n;++b){S\
    \ v=s;std::swap(v[a],v[b]);if(d[v]<0){d[v]=d[s]+1;q.push_back(v);}}}\n       \
    \ for(auto& [s,v]:d){auto p=minimum_swaps_to_derange_mirror_pairs(s);assert((p?int(*p):-1)==v);++checks;}}\n\
    \    std::vector<S> all;words(\"ab\",4,[&](S s){all.push_back(s);});std::set<std::pair<S,S>>\
    \ accepted;\n    auto match=[](S p,S s){auto go=[&](auto&& self,Z i,Z j)->bool{if(i==p.size())return\
    \ j==s.size();if(p[i]=='*')return self(self,i+1,j)||(j<s.size()&&self(self,i,j+1));return\
    \ j<s.size()&&s[j]==p[i]&&self(self,i+1,j+1);};return go(go,0,0);};\n    words(\"\
    ab*\",8,[&](S p){if(2*Z(std::count(p.begin(),p.end(),'*'))>p.size()||p.find(\"\
    **\")!=p.npos)return;std::vector<S>hit;for(auto& s:all)if(match(p,s))hit.push_back(s);for(auto&\
    \ a:hit)for(auto& b:hit)accepted.emplace(a,b);});\n    for(auto& a:all)for(auto&\
    \ b:all){auto p=common_pattern_with_no_more_stars_than_letters(a,b);assert(bool(p)==accepted.contains({a,b}));if(p)assert(match(*p,a)&&match(*p,b)&&2*Z(std::count(p->begin(),p->end(),'*'))<=p->size());++checks;}\n\
    }\nint main(){each();repeats();mirror();std::cout<<checks<<\" independent checks\\\
    n\";}\n"
  code: "#include \"../daily/string/TandemAndMirrorWordConstructions.hpp\"\n#include\
    \ <cassert>\n#include <iostream>\n#include <map>\nusing namespace eez::daily;using\
    \ S=std::string;using Z=std::size_t;static Z checks;\ntemplate<class F>static\
    \ void words(S abc,int n,F f,S w={}){f(w);if(n)for(char c:abc)words(abc,n-1,f,w+c);}\n\
    static bool sub(S a,S b){Z i=0;for(char c:b)if(i<a.size()&&a[i]==c)++i;return\
    \ i==a.size();}\nstatic bool dyck(S w){int x=0;for(char c:w){x+=c=='('?1:-1;if(x<0)return\
    \ false;}return x==0;}\nstatic void each(){\n    for(int n:{0,2,4}){std::vector<S>\
    \ xs;words(\"01\",n,[&](S s){if(int(s.size())==n)xs.push_back(s);});for(auto&\
    \ a:xs)for(auto& b:xs)for(auto& c:xs){std::array<S,3>w{a,b,c};auto q=bounded_superword_for_two_of_three_binary_words(w);assert(q.first!=q.second&&sub(w[q.first],q.word)&&sub(w[q.second],q.word)&&q.word.size()<=Z(3*n/2));++checks;}}\n\
    \    words(\"AB\",8,[](S s){using V=std::array<Z,4>;std::set<V> seen;auto go=[&](auto&&\
    \ self,Z i,V f)->void{if(i==s.size()){seen.insert(f);return;}auto g=f;++g[s[i]=='B'];self(self,i+1,g);if(i+1<s.size()&&s[i]!=s[i+1]){++f[2+(s[i]=='B')];self(self,i+2,f);}};go(go,0,{});\n\
    \        Z a=std::count(s.begin(),s.end(),'A'),b=s.size()-a;for(Z ab=0;ab<=s.size();++ab)for(Z\
    \ ba=0;ba<=s.size();++ba){Z sa=a>=ab+ba?a-ab-ba:0,sb=b>=ab+ba?b-ab-ba:0;assert(tile_with_prescribed_oriented_digraphs(s,sa,sb,ab,ba)==seen.contains({sa,sb,ab,ba}));++checks;}});\n\
    \    words(\"()\",5,[](S s){bool possible=false;words(\"()\",int(2*s.size()),[&](S\
    \ v){if(v.size()==2*s.size()&&dyck(v)&&v.find(s)==s.npos)possible=true;});auto\
    \ p=avoid_a_literal_in_double_length_dyck_word(s);assert(bool(p)==possible);if(p)assert(p->size()==2*s.size()&&dyck(*p)&&p->find(s)==s.npos);++checks;});\n\
    \    for(int a=0;a<=8;++a)for(int b=0;b<=8-a;++b)for(int c=0;c<=8-a-b;++c)for(int\
    \ d=0;d<=8-a-b-c;++d){S s=S(a,'a')+S(b,'b')+S(c,'c')+S(d,'d'),word=s,win(s.size(),'z');do{win=std::min(win,std::max(word,S(word.rbegin(),word.rend())));}while(std::next_permutation(word.begin(),word.end()));assert(least_bidirectional_anagram_ceiling(s)==win);++checks;}\n\
    \    for(int n=0;n<100;++n){auto s=word_with_only_odd_substring_multiplicities(n);assert(s.size()==Z(n));std::map<S,int>\
    \ freq;for(int i=0;i<n;++i)for(int d=1;i+d<=n;++d)++freq[s.substr(i,d)];for(auto&\
    \ row:freq)assert(row.second%2);++checks;}\n}\nstatic void repeats(){\n    words(\"\
    ab?\",7,[](S s){Z best=0;auto go=[&](auto&& self,S t)->void{auto p=t.find('?');if(p<t.size()){t[p]='a';self(self,t);t[p]='b';self(self,t);return;}\n\
    \            for(Z i=0;i<t.size();++i)for(Z d=1;i+2*d<=t.size();++d)if(t.substr(i,d)==t.substr(i+d,d))best=std::max(best,2*d);};go(go,s);\n\
    \        auto p=longest_wildcard_tandem_factor(s);assert(p.r-p.l==best&&p.half.size()*2==best);auto\
    \ full=p.half+p.half;for(Z j=0;j<best;++j)assert(s[p.l+j]=='?'||s[p.l+j]==full[j]);++checks;});\n\
    \    words(\"abc\",7,[](S s){Z best=s.size();for(Z i=0;i<=s.size();++i)for(char\
    \ c:S(\"abc\")){S t=s;if(i<t.size())t[i]=c;for(Z d=1;d<=t.size();++d)if(t.size()%d==0){bool\
    \ ok=true;for(Z j=d;j<t.size();++j)if(t[j]!=t[j-d])ok=false;if(ok)best=std::min(best,d);}}\n\
    \        auto w=shortest_period_after_one_substitution(s);assert(w.size()==best);Z\
    \ bad=0;for(Z i=0;i<s.size();++i)bad+=s[i]!=w[i%w.size()];assert(bad<=1);++checks;});\n\
    \    words(\"ab\",9,[](S s){Z n=s.size();std::vector<Z> best(n+1);if(n)for(unsigned\
    \ cuts=0;cuts<(1u<<(n-1));++cuts){std::vector<S>parts;Z l=0;for(Z j=1;j<=n;++j)if(j==n||(cuts>>(j-1)&1)){parts.push_back(s.substr(l,j-l));l=j;}\n\
    \            auto p=parts.front();for(auto& t:parts){Z k=0;while(k<p.size()&&k<t.size()&&p[k]==t[k])++k;p.resize(k);}best[parts.size()]=std::max(best[parts.size()],p.size());}\n\
    \        assert(maximum_common_prefix_for_each_partition_count(s)==best);++checks;});\n\
    }\nstatic void mirror(){\n    for(int n=0;n<=7;++n){std::map<S,int> d;std::vector<S>q;words(\"\
    abc\",n,[&](S s){if(int(s.size())!=n)return;bool ok=true;for(int i=0;i<n;++i)if(s[i]==s[n-i-1])ok=false;d[s]=ok?0:-1;if(ok)q.push_back(s);});for(Z\
    \ i=0;i<q.size();++i){auto s=q[i];for(int a=0;a<n;++a)for(int b=a+1;b<n;++b){S\
    \ v=s;std::swap(v[a],v[b]);if(d[v]<0){d[v]=d[s]+1;q.push_back(v);}}}\n       \
    \ for(auto& [s,v]:d){auto p=minimum_swaps_to_derange_mirror_pairs(s);assert((p?int(*p):-1)==v);++checks;}}\n\
    \    std::vector<S> all;words(\"ab\",4,[&](S s){all.push_back(s);});std::set<std::pair<S,S>>\
    \ accepted;\n    auto match=[](S p,S s){auto go=[&](auto&& self,Z i,Z j)->bool{if(i==p.size())return\
    \ j==s.size();if(p[i]=='*')return self(self,i+1,j)||(j<s.size()&&self(self,i,j+1));return\
    \ j<s.size()&&s[j]==p[i]&&self(self,i+1,j+1);};return go(go,0,0);};\n    words(\"\
    ab*\",8,[&](S p){if(2*Z(std::count(p.begin(),p.end(),'*'))>p.size()||p.find(\"\
    **\")!=p.npos)return;std::vector<S>hit;for(auto& s:all)if(match(p,s))hit.push_back(s);for(auto&\
    \ a:hit)for(auto& b:hit)accepted.emplace(a,b);});\n    for(auto& a:all)for(auto&\
    \ b:all){auto p=common_pattern_with_no_more_stars_than_letters(a,b);assert(bool(p)==accepted.contains({a,b}));if(p)assert(match(*p,a)&&match(*p,b)&&2*Z(std::count(p->begin(),p->end(),'*'))<=p->size());++checks;}\n\
    }\nint main(){each();repeats();mirror();std::cout<<checks<<\" independent checks\\\
    n\";}\n"
  dependsOn:
  - daily/string/TandemAndMirrorWordConstructions.hpp
  - daily/string/ZAlgorithm.hpp
  isVerificationFile: false
  path: tests/sequence_text2_36.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:13:23+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_36.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_36.cpp
- /library/tests/sequence_text2_36.cpp.html
title: tests/sequence_text2_36.cpp
---
