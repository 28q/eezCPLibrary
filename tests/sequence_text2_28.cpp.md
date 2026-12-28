---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/WordMorphismsAndCutProfiles.hpp
    title: "\u6587\u5B57\u306E\u4E00\u6589\u5C55\u958B\u30FB\u533A\u9593\u5225\u7DE8\
      \u96C6\u30FB\u5207\u308A\u51FA\u3057\u30D7\u30ED\u30D5\u30A1\u30A4\u30EB"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/WordMorphismsAndCutProfiles.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WordMorphismsAndCutProfiles.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <iterator>\n#include <map>\n#include <optional>\n\
    #include <set>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\nnamespace eez::daily {\ninline std::optional<std::string>\
    \ largest_divisible_decimal_palindrome(int n,int k){\n    if(n<1||n>1000000||k<1||k>100000)throw\
    \ std::invalid_argument(\"palindrome digit count or modulus\");\n    int h=(n+1)/2;\n\
    \    if(std::int64_t(h+1)*k>16000000)throw std::length_error(\"palindrome remainder\
    \ table limit\");\n    std::vector<int> p(n,1%k),weight(h);for(int i=1;i<n;++i)p[i]=(10*p[i-1])%k;\n\
    \    for(int i=0;i<h;++i)weight[i]=(p[n-1-i]+(i==n-1-i?0:p[i]))%k;\n    std::vector<unsigned\
    \ char> ok(std::size_t(h+1)*k);\n    auto index=[&](int i,int rem){return std::size_t(i)*k+rem;};\n\
    \    ok[index(h,0)]=1;\n    for(int i=h-1;i>=0;--i){\n        for(int r=0;r<k;++r)if(ok[index(i+1,r)]){\n\
    \            for(int digit=int(i==0);digit<=9;++digit)ok[index(i,(r+digit*weight[i])%k)]=1;\n\
    \        }\n    }\n    if(!ok[0])return std::nullopt;\n    std::string result(n,'0');int\
    \ need=0;\n    for(int i=0;i<h;++i){\n        for(int digit=9;digit>=int(i==0);--digit){\n\
    \            int rem=(need+k-digit*weight[i]%k)%k;\n            if(ok[index(i+1,rem)]){result[i]=result[n-1-i]=char('0'+digit);need=rem;break;}\n\
    \        }\n    }\n    return result;\n}\n\ninline std::array<std::uint32_t,26>\
    \ cyclic_successor_expansion_histogram(std::string_view s,std::uint64_t rounds,const\
    \ std::array<unsigned,26>& widths,std::uint32_t mod=1000000007){\n    using V=std::array<std::uint32_t,26>;using\
    \ M=std::array<V,26>;using U=std::uint64_t;if(!mod)throw std::invalid_argument(\"\
    positive modulus\");\n    M power{};for(unsigned i=0;i<26;++i){if(widths[i]>26)throw\
    \ std::invalid_argument(\"cyclic width <= 26\");for(unsigned j=1;j<=widths[i];++j)power[i][(i+j)%26]=1%mod;}\n\
    \    V count{};for(char c:s){if(c<'a'||c>'z')throw std::invalid_argument(\"lowercase\
    \ text\");auto& n=count[c-'a'];n=n+U{1}==mod?0:n+1;}\n    auto apply=[&](const\
    \ V& v,const M& m){V x{};for(int i=0;i<26;++i)if(v[i])for(int j=0;j<26;++j)x[j]=std::uint32_t((U(v[i])*m[i][j]+x[j])%mod);return\
    \ x;};\n    for(;rounds;rounds/=2){if(rounds%2)count=apply(count,power);if(rounds>1){M\
    \ next{};for(int i=0;i<26;++i)next[i]=apply(power[i],power);power=next;}}return\
    \ count;\n}\ninline std::vector<std::pair<std::size_t,std::size_t>> pack_same_ends_with_length_floor(std::string_view\
    \ s,std::size_t k=4){\n    if(!k)throw std::invalid_argument(\"positive length\"\
    );\n    std::array<std::size_t,256> last;last.fill(s.npos);std::vector<std::pair<std::size_t,std::size_t>>\
    \ out;std::size_t from=0;\n    for(std::size_t r=1;r<=s.size();++r){if(r-from<k)continue;auto\
    \ l=r-k;last[static_cast<unsigned char>(s[l])]=l;auto p=last[static_cast<unsigned\
    \ char>(s[r-1])];\n        if(p!=s.npos&&p>=from){out.emplace_back(p,r);from=r;}}return\
    \ out;\n}\nstruct SegmentReplaceSwapReversePlan {std::size_t cost;struct Part{std::size_t\
    \ first,last;bool reverse;};std::vector<Part> parts;};\ninline std::optional<SegmentReplaceSwapReversePlan>\
    \ minimize_segment_replace_swap_reverse(std::string_view s,std::string_view t){\n\
    \    if(s.size()!=t.size())return {};\n    for(auto w:{s,t})if(w.find_first_not_of(\"\
    abcdefghijklmnopqrstuvwxyz\")!=w.npos)throw std::invalid_argument(\"lowercase\
    \ words\");\n    auto n=s.size();std::vector<std::size_t> dp(n+1,n+1),prev(n+1);std::vector<bool>\
    \ rev(n+1);dp[0]=0;\n    for(std::size_t l=0;l<n;++l){std::array<std::array<std::size_t,26>,26>\
    \ f{};std::size_t cost=0;\n        auto push=[](auto& table,std::size_t& value,int\
    \ x,int y){if(x!=y){if(table[y][x])--table[y][x];else{++table[x][y];++value;}}};\n\
    \        for(std::size_t r=l+1;r<=n;++r){push(f,cost,s[r-1]-'a',t[r-1]-'a');std::size_t\
    \ inv=1;\n            std::array<std::array<std::size_t,26>,26> g{};for(std::size_t\
    \ j=l;j<r;++j)push(g,inv,s[r-1-(j-l)]-'a',t[j]-'a');\n            auto best=std::min(cost,inv);if(dp[l]+best<dp[r]){dp[r]=dp[l]+best;prev[r]=l;rev[r]=inv<cost;}}}\n\
    \    SegmentReplaceSwapReversePlan out{dp[n],{}};for(auto r=n;r;r=prev[r])out.parts.push_back({prev[r],r,rev[r]});std::reverse(out.parts.begin(),out.parts.end());return\
    \ out;\n}\nstruct NovelPhraseParse {struct Token{std::size_t parent;char letter;};std::vector<Token>\
    \ tokens;std::size_t residual;};\ninline NovelPhraseParse parse_shortest_novel_phrases(std::string_view\
    \ s){\n    NovelPhraseParse p{{},0};std::map<std::pair<std::size_t,unsigned char>,std::size_t>\
    \ edges;std::size_t cur=0;\n    for(char c:s){auto key=std::pair{cur,static_cast<unsigned\
    \ char>(c)};auto [it,newly]=edges.try_emplace(key,p.tokens.size()+1);if(newly){p.tokens.push_back({cur,c});cur=0;}else\
    \ cur=it->second;}p.residual=cur;return p;\n}\ninline std::string expand_novel_phrase_parse(const\
    \ NovelPhraseParse& p){std::string s;auto add=[&](std::size_t id){auto start=s.size();while(id){auto\
    \ v=p.tokens[id-1];s+=v.letter;id=v.parent;}std::reverse(s.begin()+start,s.end());};\n\
    \    for(std::size_t i=0;i<p.tokens.size();++i){if(p.tokens[i].parent>i)throw\
    \ std::invalid_argument(\"parent must precede token\");add(i+1);}\n    if(p.residual>p.tokens.size())throw\
    \ std::invalid_argument(\"invalid residual id\");\n    add(p.residual);return\
    \ s;}\ninline std::vector<std::size_t> maximum_adjacent_lcp_after_omitting_each(const\
    \ std::vector<std::string>& w){\n    auto n=w.size();std::vector<std::size_t>\
    \ pref(n+1),suff(n+1),ans(n);auto lcp=[&](std::size_t i,std::size_t j){std::size_t\
    \ k=0;while(k<w[i].size()&&k<w[j].size()&&w[i][k]==w[j][k])++k;return k;};\n \
    \   for(std::size_t i=1;i<n;++i)pref[i+1]=std::max(pref[i],lcp(i-1,i));\n    for(auto\
    \ i=n;i-- >0;)suff[i]=i+1<n?std::max(suff[i+1],lcp(i,i+1)):0;\n    for(std::size_t\
    \ i=0;i<n;++i){ans[i]=std::max(pref[i],suff[i+1]);if(i&&i+1<n)ans[i]=std::max(ans[i],lcp(i-1,i+1));}return\
    \ ans;\n}\nclass ThreeKeyDisplayIndex{\n    std::string keys_;std::vector<std::uint64_t>\
    \ len_;\npublic:\n    explicit ThreeKeyDisplayIndex(std::string_view keys):keys_(keys),len_(keys.size()+1){using\
    \ U=std::uint64_t;constexpr U lim=std::numeric_limits<U>::max();\n        for(std::size_t\
    \ i=0;i<keys_.size();++i){auto n=len_[i];char c=keys_[i];if(c=='*')n-=n!=0;else\
    \ if(c=='#'){if(n>lim/2)throw std::length_error(\"display exceeds uint64\");n*=2;}\n\
    \            else if(c!='%'){if(c<'a'||c>'z')throw std::invalid_argument(\"invalid\
    \ key\");if(n==lim)throw std::length_error(\"display exceeds uint64\");++n;}\n\
    \            len_[i+1]=n;}}\n    std::uint64_t size()const{return len_.back();}\n\
    \    std::optional<char> at(std::uint64_t p)const{if(p>=size())return {};for(auto\
    \ i=keys_.size();i-- >0;){auto n=len_[i];char c=keys_[i];if(c=='%')p=n-1-p;\n\
    \            else if(c=='#'){if(p>=n)p-=n;}else if(c!='*'&&p==n)return c;}return\
    \ {};}\n};\nstruct InsertForThreeLetterSubsequences {std::uint64_t count;std::size_t\
    \ position;char letter;};\ninline InsertForThreeLetterSubsequences maximize_triple_embeddings_one_insert(std::string_view\
    \ s,std::string_view p=\"LCT\"){\n    if(p.size()!=3)throw std::invalid_argument(\"\
    pattern length three\");\n    using U=std::uint64_t;constexpr auto lim=std::numeric_limits<U>::max();auto\
    \ add=[](U a,U b){if(b>std::numeric_limits<U>::max()-a)throw std::overflow_error(\"\
    embedding count\");return a+b;};\n    auto n=s.size();std::vector<U> z(n+1),yz(n+1);for(auto\
    \ i=n;i-- >0;){z[i]=z[i+1]+(s[i]==p[2]);yz[i]=s[i]==p[1]?add(yz[i+1],z[i+1]):yz[i+1];}\n\
    \    U x=0,xy=0,original=0,best=0;std::size_t at=0;char letter=p[0];for(std::size_t\
    \ i=0;;++i){if(x&&z[i]>lim/x)throw std::overflow_error(\"embedding count\");U\
    \ middle=x*z[i];\n        for(char c:p){U gain=0;if(c==p[0])gain=yz[i];if(c==p[1])gain=add(gain,middle);if(c==p[2])gain=add(gain,xy);if(gain>best){best=gain;at=i;letter=c;}}\n\
    \        if(i==n)break;\n        if(s[i]==p[2])original=add(original,xy);\n  \
    \      if(s[i]==p[1])xy=add(xy,x);\n        x+=s[i]==p[0];}return {add(original,best),at,letter};\n\
    }\ninline std::optional<std::size_t> first_mark_round_covering_substrings(std::size_t\
    \ n,const std::vector<std::size_t>& order,std::uint64_t need){\n    std::set<std::size_t>\
    \ marks;std::uint64_t count=0;std::optional<std::size_t> first;if(!need)first=0;\n\
    \    for(std::size_t i=0;i<order.size();++i){auto p=order[i];if(p>=n)throw std::out_of_range(\"\
    mark index\");auto [it,ins]=marks.insert(p);if(ins&&!first){auto r=std::next(it);\n\
    \            auto a=it==marks.begin()?p+1:p-*std::prev(it),b=r==marks.end()?n-p:*r-p;\n\
    \            if(a>=(need-count)/b+((need-count)%b!=0))first=i+1;else count+=std::uint64_t(a)*b;}}\n\
    \    return first;\n}\ninline std::pair<std::size_t,std::size_t> longest_balanced_ternary_factor(std::string_view\
    \ s,std::string_view alphabet=\"abc\"){\n    if(alphabet.size()!=3||alphabet[0]==alphabet[1]||alphabet[1]==alphabet[2]||alphabet[0]==alphabet[2])throw\
    \ std::invalid_argument(\"three distinct letters\");\n    using I=std::int64_t;\n\
    \    if(s.size()>std::size_t(std::numeric_limits<I>::max()))throw std::length_error(\"\
    text\");\n    std::vector<int> a;for(char c:s){auto i=alphabet.find(c);if(i==alphabet.npos)throw\
    \ std::invalid_argument(\"letter outside alphabet\");a.push_back(int(i));}\n \
    \   std::pair<std::size_t,std::size_t> best{};auto offer=[&](std::size_t l,std::size_t\
    \ r){if(r-l>best.second-best.first||(r-l==best.second-best.first&&l<best.first))best={l,r};};\n\
    \    for(std::size_t i=0,j=0;i<a.size();i=j){j=i+1;while(j<a.size()&&a[j]==a[i])++j;offer(i,j);}\n\
    \    for(int skip=0;skip<3;++skip){std::map<I,std::size_t> seen{{0,0}};I diff=0;for(std::size_t\
    \ i=0;i<a.size();++i){if(a[i]==skip){seen.clear();diff=0;seen[0]=i+1;continue;}\n\
    \            diff+=a[i]==(skip+1)%3?1:-1;auto [it,fresh]=seen.emplace(diff,i+1);if(!fresh)offer(it->second,i+1);}}\n\
    \    using Key=std::pair<I,I>;std::map<Key,std::size_t> seen{{Key{0,0},0}};std::array<I,3>\
    \ f{};for(std::size_t i=0;i<a.size();++i){++f[a[i]];auto [it,fresh]=seen.emplace(Key{f[0]-f[1],f[0]-f[2]},i+1);if(!fresh)offer(it->second,i+1);}\n\
    \    return best;\n}\ninline std::optional<std::string> least_palindromic_bag_above_target(std::string_view\
    \ bag,std::string_view target){\n    if(bag.size()!=target.size())throw std::invalid_argument(\"\
    equal length\");\n    std::array<std::size_t,256> left{};for(unsigned char c:bag)++left[c];std::string\
    \ center;\n    for(std::size_t c=0;c<256;++c){if(left[c]%2)center+=static_cast<char>(c);left[c]/=2;}if(center.size()>1)return\
    \ {};\n    auto half=bag.size()/2;auto finish=[&](std::string prefix){auto rev=prefix;std::reverse(rev.begin(),rev.end());return\
    \ prefix+center+rev;};std::string w;\n    while(w.size()<half){auto c=static_cast<unsigned\
    \ char>(target[w.size()]);if(!left[c])break;--left[c];w+=static_cast<char>(c);}\n\
    \    if(w.size()==half){auto res=finish(w);if(res>target)return res;}\n    for(;;){auto\
    \ at=w.size();if(at<half){auto c=std::size_t(static_cast<unsigned char>(target[at]))+1;while(c<256&&!left[c])++c;\n\
    \            if(c<256){w+=static_cast<char>(c);--left[c];for(std::size_t d=0;d<256;++d)w.append(left[d],static_cast<char>(d));return\
    \ finish(std::move(w));}}\n        if(w.empty())return {};\n        ++left[static_cast<unsigned\
    \ char>(w.back())];w.pop_back();}\n}\n}\n#line 2 \"tests/sequence_text2_28.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <random>\nusing namespace\
    \ eez::daily;using S=std::string;using U=std::uint64_t;using Z=std::size_t;static\
    \ Z checks;\ntemplate<class F>static void words(const S& a,int n,F f,S s={}){f(s);if(n)for(char\
    \ c:a)words(a,n-1,f,s+c);}\nstatic Z best_swaps(S s,const S& t,Z pos){if(pos==s.size()){Z\
    \ d=0;for(Z i=0;i<s.size();++i)d+=s[i]!=t[i];return d;}\n    // Enumerate all\
    \ involutions by permuting unhandled positions in tandem with the target.\n  \
    \  auto a=s.substr(pos+1),b=t.substr(pos+1);Z res=Z(s[pos]!=t[pos])+best_swaps(a,b,0);\n\
    \    for(Z j=pos+1;j<s.size();++j){auto x=a,y=b;x.erase(j-pos-1,1);y.erase(j-pos-1,1);\n\
    \        res=std::min(res,1+Z(s[pos]!=t[j])+Z(s[j]!=t[pos])+best_swaps(x,y,0));}return\
    \ res;}\nstatic Z segment(S s,const S& t,bool reverse){if(reverse)std::reverse(s.begin(),s.end());return\
    \ Z(reverse)+best_swaps(s,t,0);}\nstatic void small(){std::mt19937 rng(31828);for(int\
    \ i=0;i<250;++i){std::array<unsigned,26> width;for(auto& x:width)x=rng()%4;S s;for(int\
    \ j=0;j<7;++j)s+=char('a'+rng()%26);S cur=s;\n    for(int r=0;r<5;++r){auto got=cyclic_successor_expansion_histogram(s,r,width,7);std::array<std::uint32_t,26>\
    \ expected{};S next;for(char c:cur){++expected[c-'a'];expected[c-'a']%=7;for(unsigned\
    \ k=1;k<=width[c-'a'];++k)next+=char('a'+(c-'a'+k)%26);}assert(got==expected);++checks;cur=next;}}\n\
    \    words(\"ab\",8,[](S s){for(Z k=1;k<=6;++k){std::vector<Z> best(s.size()+1);for(Z\
    \ a=s.size();a-- >0;){best[a]=best[a+1];for(Z b=a+k;b<=s.size();++b)if(s[a]==s[b-1])best[a]=std::max(best[a],1+best[b]);}\n\
    \            auto out=pack_same_ends_with_length_floor(s,k);assert(out.size()==best[0]);Z\
    \ start=0;for(auto [l,r]:out){assert(start<=l&&r<=s.size()&&r-l>=k&&s[l]==s[r-1]);start=r;}++checks;}});\n\
    \    words(\"ab\",5,[](S s){words(\"ab\",int(s.size()),[&](S t){if(t.size()!=s.size())return;Z\
    \ best=s.size();for(unsigned cuts=0;cuts<(1u<<s.size());++cuts){Z start=0,total=0;\n\
    \                for(Z j=1;j<=s.size();++j)if(j==s.size()||(cuts&(1u<<j))){auto\
    \ a=s.substr(start,j-start),b=t.substr(start,j-start);total+=std::min(segment(a,b,false),segment(a,b,true));start=j;}\n\
    \                best=std::min(best,total);}\n            auto plan=minimize_segment_replace_swap_reverse(s,t);assert(plan&&plan->cost==best);Z\
    \ score=0,start=0;for(auto [l,r,back]:plan->parts){assert(l==start&&l<r&&r<=s.size());score+=segment(s.substr(l,r-l),t.substr(l,r-l),back);start=r;}assert(start==s.size()&&score==best);++checks;});});\n\
    \    words(\"abc\",7,[](S s){auto p=parse_shortest_novel_phrases(s);std::vector<S>\
    \ list{\"\"};std::set<S> seen;S cur;for(char c:s){cur+=c;if(seen.insert(cur).second){list.push_back(cur);cur.clear();}}\n\
    \        assert(p.tokens.size()+1==list.size()&&list.at(p.residual)==cur&&expand_novel_phrase_parse(p)==s);for(Z\
    \ i=0;i<p.tokens.size();++i)assert(list.at(p.tokens[i].parent)+p.tokens[i].letter==list[i+1]);++checks;});\n\
    \    for(int it=0;it<1000;++it){std::vector<S>w(rng()%10);for(auto& a:w){Z len=rng()%8;for(Z\
    \ j=0;j<len;++j)a+=char('a'+rng()%3);}auto v=maximum_adjacent_lcp_after_omitting_each(w);assert(v.size()==w.size());\n\
    \        for(Z i=0;i<v.size();++i){auto y=w;y.erase(y.begin()+i);Z m=0;for(Z j=1;j<y.size();++j){Z\
    \ l=0;while(l<y[j].size()&&l<y[j-1].size()&&y[j][l]==y[j-1][l])++l;m=std::max(m,l);}assert(m==v[i]);++checks;}}\n\
    \    words(\"ab*#%\",6,[](S s){S show;for(char c:s){if(c=='*'){if(!show.empty())show.pop_back();}else\
    \ if(c=='#')show+=show;else if(c=='%')std::reverse(show.begin(),show.end());else\
    \ show+=c;}\n        ThreeKeyDisplayIndex idx(s);assert(idx.size()==show.size()&&!idx.at(show.size()));for(Z\
    \ i=0;i<show.size();++i)assert(idx.at(i)==show[i]);++checks;});\n    auto triples=[](const\
    \ S& s,const S& p){U v=0;for(Z i=0;i<s.size();++i)for(Z j=i+1;j<s.size();++j)for(Z\
    \ k=j+1;k<s.size();++k)v+=s[i]==p[0]&&s[j]==p[1]&&s[k]==p[2];return v;};\n   \
    \ words(\"ab\",6,[&](S s){words(\"ab\",3,[&](S p){if(p.size()!=3)return;U m=0;for(Z\
    \ i=0;i<=s.size();++i)for(char c:p)m=std::max(m,triples(s.substr(0,i)+c+s.substr(i),p));auto\
    \ a=maximize_triple_embeddings_one_insert(s,p);assert(a.count==m&&triples(s.substr(0,a.position)+a.letter+s.substr(a.position),p)==m);++checks;});});\n\
    \    for(int it=0;it<400;++it){Z n=1+rng()%8;std::vector<Z> q(rng()%12);for(auto&\
    \ p:q)p=rng()%n;\n        for(U k=0;k<=n*(n+1)/2+1;++k){std::optional<Z> expected;std::set<Z>\
    \ marked;for(Z t=0;t<=q.size();++t){if(t)marked.insert(q[t-1]);U cnt=0;for(Z l=0;l<n;++l)for(Z\
    \ r=l;r<n;++r){auto p=marked.lower_bound(l);cnt+=p!=marked.end()&&*p<=r;}if(cnt>=k){expected=t;break;}}assert(first_mark_round_covering_substrings(n,q,k)==expected);++checks;}}\n\
    \    words(\"abc\",7,[](S s){std::pair<Z,Z> expected{};for(Z i=0;i<s.size();++i){std::map<char,int>\
    \ cnt;for(Z j=i;j<s.size();++j){++cnt[s[j]];bool ok=true;for(auto v:cnt)ok&=v.second==cnt.begin()->second;if(ok&&j+1-i>expected.second-expected.first)expected={i,j+1};}}\n\
    \        assert(longest_balanced_ternary_factor(s)==expected);++checks;});\n \
    \   for(Z n=0;n<=6;++n){words(\"abc\",int(n),[&](S bag){if(bag.size()!=n||!std::is_sorted(bag.begin(),bag.end()))return;std::vector<S>\
    \ p;do{if(std::equal(bag.begin(),bag.end(),bag.rbegin()))p.push_back(bag);}while(std::next_permutation(bag.begin(),bag.end()));\n\
    \            words(\"abc\",int(n),[&](S t){if(t.size()!=n)return;auto it=std::upper_bound(p.begin(),p.end(),t);std::optional<S>\
    \ target;if(it!=p.end())target=*it;assert(least_palindromic_bag_above_target(bag,t)==target);++checks;});});}\n\
    }\nstatic void divisible_palindrome_oracle(){\n    int first=1;for(int n=1;n<=5;++n){\n\
    \        std::array<std::optional<S>,81> best;\n        for(int x=first;x<10*first;++x){S\
    \ s=std::to_string(x);if(!std::equal(s.begin(),s.end(),s.rbegin()))continue;for(int\
    \ k=1;k<=80;++k)if(x%k==0)best[k]=s;}\n        for(int k=1;k<=80;++k){assert(largest_divisible_decimal_palindrome(n,k)==best[k]);++checks;}first*=10;\n\
    \    }\n    auto big=largest_divisible_decimal_palindrome(100000,9);assert(big&&*big==S(100000,'9'));++checks;\n\
    }\nint main(){divisible_palindrome_oracle();small();assert(!minimize_segment_replace_swap_reverse(\"\
    a\",\"\")&&!first_mark_round_covering_substrings(0,{},1));bool threw=false;try{ThreeKeyDisplayIndex\
    \ x(\"a\"+S(64,'#'));}catch(const std::length_error&){threw=true;}assert(threw);std::cout<<checks<<\"\
    \ independent checks\\n\";}\n"
  code: "#include \"../daily/string/WordMorphismsAndCutProfiles.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <random>\nusing namespace eez::daily;using S=std::string;using\
    \ U=std::uint64_t;using Z=std::size_t;static Z checks;\ntemplate<class F>static\
    \ void words(const S& a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\n\
    static Z best_swaps(S s,const S& t,Z pos){if(pos==s.size()){Z d=0;for(Z i=0;i<s.size();++i)d+=s[i]!=t[i];return\
    \ d;}\n    // Enumerate all involutions by permuting unhandled positions in tandem\
    \ with the target.\n    auto a=s.substr(pos+1),b=t.substr(pos+1);Z res=Z(s[pos]!=t[pos])+best_swaps(a,b,0);\n\
    \    for(Z j=pos+1;j<s.size();++j){auto x=a,y=b;x.erase(j-pos-1,1);y.erase(j-pos-1,1);\n\
    \        res=std::min(res,1+Z(s[pos]!=t[j])+Z(s[j]!=t[pos])+best_swaps(x,y,0));}return\
    \ res;}\nstatic Z segment(S s,const S& t,bool reverse){if(reverse)std::reverse(s.begin(),s.end());return\
    \ Z(reverse)+best_swaps(s,t,0);}\nstatic void small(){std::mt19937 rng(31828);for(int\
    \ i=0;i<250;++i){std::array<unsigned,26> width;for(auto& x:width)x=rng()%4;S s;for(int\
    \ j=0;j<7;++j)s+=char('a'+rng()%26);S cur=s;\n    for(int r=0;r<5;++r){auto got=cyclic_successor_expansion_histogram(s,r,width,7);std::array<std::uint32_t,26>\
    \ expected{};S next;for(char c:cur){++expected[c-'a'];expected[c-'a']%=7;for(unsigned\
    \ k=1;k<=width[c-'a'];++k)next+=char('a'+(c-'a'+k)%26);}assert(got==expected);++checks;cur=next;}}\n\
    \    words(\"ab\",8,[](S s){for(Z k=1;k<=6;++k){std::vector<Z> best(s.size()+1);for(Z\
    \ a=s.size();a-- >0;){best[a]=best[a+1];for(Z b=a+k;b<=s.size();++b)if(s[a]==s[b-1])best[a]=std::max(best[a],1+best[b]);}\n\
    \            auto out=pack_same_ends_with_length_floor(s,k);assert(out.size()==best[0]);Z\
    \ start=0;for(auto [l,r]:out){assert(start<=l&&r<=s.size()&&r-l>=k&&s[l]==s[r-1]);start=r;}++checks;}});\n\
    \    words(\"ab\",5,[](S s){words(\"ab\",int(s.size()),[&](S t){if(t.size()!=s.size())return;Z\
    \ best=s.size();for(unsigned cuts=0;cuts<(1u<<s.size());++cuts){Z start=0,total=0;\n\
    \                for(Z j=1;j<=s.size();++j)if(j==s.size()||(cuts&(1u<<j))){auto\
    \ a=s.substr(start,j-start),b=t.substr(start,j-start);total+=std::min(segment(a,b,false),segment(a,b,true));start=j;}\n\
    \                best=std::min(best,total);}\n            auto plan=minimize_segment_replace_swap_reverse(s,t);assert(plan&&plan->cost==best);Z\
    \ score=0,start=0;for(auto [l,r,back]:plan->parts){assert(l==start&&l<r&&r<=s.size());score+=segment(s.substr(l,r-l),t.substr(l,r-l),back);start=r;}assert(start==s.size()&&score==best);++checks;});});\n\
    \    words(\"abc\",7,[](S s){auto p=parse_shortest_novel_phrases(s);std::vector<S>\
    \ list{\"\"};std::set<S> seen;S cur;for(char c:s){cur+=c;if(seen.insert(cur).second){list.push_back(cur);cur.clear();}}\n\
    \        assert(p.tokens.size()+1==list.size()&&list.at(p.residual)==cur&&expand_novel_phrase_parse(p)==s);for(Z\
    \ i=0;i<p.tokens.size();++i)assert(list.at(p.tokens[i].parent)+p.tokens[i].letter==list[i+1]);++checks;});\n\
    \    for(int it=0;it<1000;++it){std::vector<S>w(rng()%10);for(auto& a:w){Z len=rng()%8;for(Z\
    \ j=0;j<len;++j)a+=char('a'+rng()%3);}auto v=maximum_adjacent_lcp_after_omitting_each(w);assert(v.size()==w.size());\n\
    \        for(Z i=0;i<v.size();++i){auto y=w;y.erase(y.begin()+i);Z m=0;for(Z j=1;j<y.size();++j){Z\
    \ l=0;while(l<y[j].size()&&l<y[j-1].size()&&y[j][l]==y[j-1][l])++l;m=std::max(m,l);}assert(m==v[i]);++checks;}}\n\
    \    words(\"ab*#%\",6,[](S s){S show;for(char c:s){if(c=='*'){if(!show.empty())show.pop_back();}else\
    \ if(c=='#')show+=show;else if(c=='%')std::reverse(show.begin(),show.end());else\
    \ show+=c;}\n        ThreeKeyDisplayIndex idx(s);assert(idx.size()==show.size()&&!idx.at(show.size()));for(Z\
    \ i=0;i<show.size();++i)assert(idx.at(i)==show[i]);++checks;});\n    auto triples=[](const\
    \ S& s,const S& p){U v=0;for(Z i=0;i<s.size();++i)for(Z j=i+1;j<s.size();++j)for(Z\
    \ k=j+1;k<s.size();++k)v+=s[i]==p[0]&&s[j]==p[1]&&s[k]==p[2];return v;};\n   \
    \ words(\"ab\",6,[&](S s){words(\"ab\",3,[&](S p){if(p.size()!=3)return;U m=0;for(Z\
    \ i=0;i<=s.size();++i)for(char c:p)m=std::max(m,triples(s.substr(0,i)+c+s.substr(i),p));auto\
    \ a=maximize_triple_embeddings_one_insert(s,p);assert(a.count==m&&triples(s.substr(0,a.position)+a.letter+s.substr(a.position),p)==m);++checks;});});\n\
    \    for(int it=0;it<400;++it){Z n=1+rng()%8;std::vector<Z> q(rng()%12);for(auto&\
    \ p:q)p=rng()%n;\n        for(U k=0;k<=n*(n+1)/2+1;++k){std::optional<Z> expected;std::set<Z>\
    \ marked;for(Z t=0;t<=q.size();++t){if(t)marked.insert(q[t-1]);U cnt=0;for(Z l=0;l<n;++l)for(Z\
    \ r=l;r<n;++r){auto p=marked.lower_bound(l);cnt+=p!=marked.end()&&*p<=r;}if(cnt>=k){expected=t;break;}}assert(first_mark_round_covering_substrings(n,q,k)==expected);++checks;}}\n\
    \    words(\"abc\",7,[](S s){std::pair<Z,Z> expected{};for(Z i=0;i<s.size();++i){std::map<char,int>\
    \ cnt;for(Z j=i;j<s.size();++j){++cnt[s[j]];bool ok=true;for(auto v:cnt)ok&=v.second==cnt.begin()->second;if(ok&&j+1-i>expected.second-expected.first)expected={i,j+1};}}\n\
    \        assert(longest_balanced_ternary_factor(s)==expected);++checks;});\n \
    \   for(Z n=0;n<=6;++n){words(\"abc\",int(n),[&](S bag){if(bag.size()!=n||!std::is_sorted(bag.begin(),bag.end()))return;std::vector<S>\
    \ p;do{if(std::equal(bag.begin(),bag.end(),bag.rbegin()))p.push_back(bag);}while(std::next_permutation(bag.begin(),bag.end()));\n\
    \            words(\"abc\",int(n),[&](S t){if(t.size()!=n)return;auto it=std::upper_bound(p.begin(),p.end(),t);std::optional<S>\
    \ target;if(it!=p.end())target=*it;assert(least_palindromic_bag_above_target(bag,t)==target);++checks;});});}\n\
    }\nstatic void divisible_palindrome_oracle(){\n    int first=1;for(int n=1;n<=5;++n){\n\
    \        std::array<std::optional<S>,81> best;\n        for(int x=first;x<10*first;++x){S\
    \ s=std::to_string(x);if(!std::equal(s.begin(),s.end(),s.rbegin()))continue;for(int\
    \ k=1;k<=80;++k)if(x%k==0)best[k]=s;}\n        for(int k=1;k<=80;++k){assert(largest_divisible_decimal_palindrome(n,k)==best[k]);++checks;}first*=10;\n\
    \    }\n    auto big=largest_divisible_decimal_palindrome(100000,9);assert(big&&*big==S(100000,'9'));++checks;\n\
    }\nint main(){divisible_palindrome_oracle();small();assert(!minimize_segment_replace_swap_reverse(\"\
    a\",\"\")&&!first_mark_round_covering_substrings(0,{},1));bool threw=false;try{ThreeKeyDisplayIndex\
    \ x(\"a\"+S(64,'#'));}catch(const std::length_error&){threw=true;}assert(threw);std::cout<<checks<<\"\
    \ independent checks\\n\";}\n"
  dependsOn:
  - daily/string/WordMorphismsAndCutProfiles.hpp
  isVerificationFile: false
  path: tests/sequence_text2_28.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:49:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_28.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_28.cpp
- /library/tests/sequence_text2_28.cpp.html
title: tests/sequence_text2_28.cpp
---
