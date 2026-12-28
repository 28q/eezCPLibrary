---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/string/BinaryWordBudgetsAndAssemblies.hpp
    title: "\u4E8C\u9032\u8A9E\u306E\u64CD\u4F5C\u4E88\u7B97\u30FB\u77ED\u8A9E\u306E\
      \u7D44\u307F\u7ACB\u3066\u30FB\u983B\u5EA6\u306E\u4FEE\u5FA9"
  - icon: ':warning:'
    path: tests/sequence_text2_28.cpp
    title: tests/sequence_text2_28.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_28_samples.cpp
    title: tests/sequence_text2_28_samples.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_30.cpp
    title: tests/sequence_text2_30.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_30_samples.cpp
    title: tests/sequence_text2_30_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/WordMorphismsAndCutProfiles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordMorphismsAndCutProfiles.hpp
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
    \ char>(w.back())];w.pop_back();}\n}\n}\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordMorphismsAndCutProfiles.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WordMorphismsAndCutProfiles.hpp.html\n\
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
    \ char>(w.back())];w.pop_back();}\n}\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/WordMorphismsAndCutProfiles.hpp
  requiredBy:
  - daily/string/BinaryWordBudgetsAndAssemblies.hpp
  - tests/sequence_text2_30.cpp
  - tests/sequence_text2_28_samples.cpp
  - tests/sequence_text2_28.cpp
  - tests/sequence_text2_30_samples.cpp
  timestamp: '2026-12-28 17:49:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/WordMorphismsAndCutProfiles.hpp
layout: document
title: "\u6587\u5B57\u306E\u4E00\u6589\u5C55\u958B\u30FB\u533A\u9593\u5225\u7DE8\u96C6\
  \u30FB\u5207\u308A\u51FA\u3057\u30D7\u30ED\u30D5\u30A1\u30A4\u30EB"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-cyclic-successor-expansion-letter-histogram"></a>

## 文字ごとの連続後続字への一斉展開後の頻度を求める

英小文字列と文字別幅に対し、各字をアルファベット円環上の次の指定個数の字で一斉置換し、$T$ 回後の各文字の個数を求める。

- **API:** `cyclic_successor_expansion_histogram(s,rounds,widths,mod)`。幅は0以上26以下、法は正のuint32。幅0は消滅。
- **根拠:** 各文字の寄与は置換前の他の位置と独立なので個数ベクトルに26行の遷移行列を右から掛ける。二進累乗で展開回数だけ合成する。
- **計算量:** $O(N+26^3\log(T+2))$ 時間、$O(26^2)$ 空間。

<a id="text-pack-disjoint-equal-ends-length-floor"></a>

## 両端が同じで指定長以上の区間を最多個選ぶ

文字列と下限長に対し、両端が等しく長さが下限以上の互いに重ならない連続区間を最大個数選ぶ。

- **API:** `pack_same_ends_with_length_floor(s,k=4)`。$k>0$。区間内の他の字に条件はない。
- **根拠:** 右端を左から動かし、その端と同じ字が下限長を確保できる位置に存在するか調べる。最初に終了可能な区間へ最適解の最初の区間を置き換えても後続区間は失われない。
- **計算量:** $O(N+256)$ 時間、結果以外 $O(256)$ 空間。

<a id="text-partition-disjoint-swaps-reversal-replacement-cost"></a>

## 分割した各片で反転・互いに素な交換・置換を使って一致させる

等長の英小文字列 $S,T$ に対し同じ境界で分割し、各片を高々1反転・頂点の重ならない交換・各位置高々1置換で対応片へ変換する最少操作数を求める。

- **API:** `minimize_segment_replace_swap_reverse(s,t)`。長さ不一致なら解なし。各交換・反転・1字置換は1。
- **根拠:** 反転は前に、置換は交換後に移せる。交換が独立置換より有利なのは $x$ を $y$ にしたい位置と逆の位置を同時に直す場合だけ。互いに逆の不一致を最大数結び、両向きの安い方を区間費用として境界DPする。
- **計算量:** $O(N^3+26^2N^2)$ 時間、$O(N+26^2)$ 補助空間。

<a id="text-parse-shortest-unseen-phrases-with-residue"></a>

## 未登録の最短片で順に切り、末尾残余まで可逆に記録する

文字列を左から、辞書にない最短の非空片に到達するたびに切って登録する。最後に登録済みの片しか残らなければ残余として記録し、元の文字列を復元できる形を求める。

- **API:** `parse_shortest_novel_phrases(s); expand_novel_phrase_parse(parse)`。0は空語、各親IDは子より小さい。文字はバイト単位。
- **根拠:** 現在の語句IDから次の文字を足す枝があれば既出なので継続し、なければ新たな最短片となる。各登録片の親を戻って逆に読めば元の順序を復元できる。
- **計算量:** 登録片数 $D$ に対し構築 $O(N\log(D+2))$ 時間・$O(D)$ 空間、展開は出力長に線形。

<a id="text-adjacent-lcp-maximum-after-individual-word-removal"></a>

## 各語を単独で削除した後の隣接最長共通接頭辞を求める

語の列に対し各位置を独立に1個削除し、残る隣接語対の最長共通接頭辞長の最大値を削除位置ごとに求める。

- **API:** `maximum_adjacent_lcp_after_omitting_each(words)`。隣接対がなければ0。元の語順を維持する。
- **根拠:** 消えた語の左側・右側の旧隣接対の最大値は前後累積で共有できる。これら以外では消えた語の左右の2語だけが新たに接する。比較相手が各語につき定数個なので全文長に線形。
- **計算量:** 語数 $M$、総文字数 $L$ に対し $O(M+L)$ 時間、$O(M)$ 空間。

<a id="text-query-expanded-three-key-display-character"></a>

## 複製・反転・末尾削除のキー列から完成表示の指定文字を求める

文字入力と、全文複製・全文反転・末尾削除を表す固定キー列が与えられる。表示全体を展開せずに最終長と指定位置の文字を求める。

- **API:** `ThreeKeyDisplayIndex(keys); size(); at(k)`。英小文字の入力、* は末尾削除、# は複製、% は反転。途中長がuint64を超える場合は例外。
- **根拠:** 各キー後の長さを記録し、問合せ文字の位置を末尾から逆算する。反転では鏡映し、複製では後半の位置を前半へ戻す。追加された末尾に達したとき文字が確定する。
- **計算量:** 構築 $O(N)$ 時間・空間、参照 $O(N)$ 時間、長さ $O(1)$。

<a id="text-one-insert-maximizes-three-letter-embeddings"></a>

互換用の見出しです。この手法は[統合先のガイド](ConstrainedMirrorEdits.hpp.html#text-max-embeddings-one-insert)と同じカタログ項目です。旧APIとこのリンク先は引き続き使えます。

## 1文字挿入後の指定3文字部分列の出現数を最大化する

文字列と長さ3のパターンに対し、1文字を任意位置に挿入した後のパターンの部分列としての出現数を最大化する。

- **API:** `maximize_triple_embeddings_one_insert(s,p="LCT")`。3文字には同じ文字を使ってよい。個数はuint64、超過は例外。
- **根拠:** 挿入した字を使う新規出現のみが増える。第1、第2、第3字として使う個数はそれぞれ右側の末尾2字の埋め込み数、左の1字数と右の1字数の積、左側の先頭2字の埋め込み数。同じ字の担当分を合算して最大を取る。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-first-mark-round-covering-substrings"></a>

## 指定順の位置に印をつけ、印を含む部分文字列が閾値へ達する時点を求める

長さ $N$ の列で指定位置に順に印をつける。印を少なくとも1個含む非空連続区間の数が初めて $K$ 以上となる操作回数を求める。

- **API:** `first_mark_round_covering_substrings(n,order,need)`。重複した印は変化なし。閾値0は0回、初回操作は1回。
- **根拠:** 追加した印を初めて含む区間は、左の直前の印と右の直後の印の間で両端を選ぶ区間だけ。左右の選択肢数の積を加算し、閾値を超えるかは先に除算比較する。
- **計算量:** 操作数 $Q$ に対し $O(Q\log(Q+2))$ 時間、$O(Q)$ 空間。

<a id="text-longest-positive-equal-frequency-ternary-factor"></a>

## 3種類の文字から、現れる字の個数が全て同じ最長区間を取る

3種から成る文字列に対し、使用されている各文字の頻度が全て等しい最長の連続区間を求める。

- **API:** `longest_balanced_ternary_factor(s,alphabet="abc")`。異なる3バイトを指定。空列は空区間。
- **根拠:** 1字種ならラン、2字種なら残りの字で分断して二つの頻度の差が等しい接頭辞対、3字種なら二つの独立な差がともに等しい接頭辞対を取る。それぞれの状態が最初に現れた位置からの長さを比較する。
- **計算量:** $O(N\log N)$ 時間、$O(N)$ 空間。

<a id="text-least-palindromic-rearrangement-above-comparison-word"></a>

## 独立に与えた比較語より大きい最小の回文並べ替えを求める

同長の文字列 $S,T$ に対し、$S$ の全ての文字を使う回文のうち、$T$ より辞書順で厳密に大きい最小のものを求める。

- **API:** `least_palindromic_bag_above_target(bag,target)`。バイトの辞書順。比較語は回文にも入力の並べ替えにも限らない。
- **根拠:** 左半分の個数と中心は頻度から定まる。比較語の左と一致する最長の接頭辞を作り、全文を超えられなければ右から初めて増やせる桁を増やし、残りは昇順に埋めて反射する。
- **計算量:** $O(256N+256)$ 時間、$O(N+256)$ 空間。

<a id="text-largest-divisible-decimal-palindrome"></a>

## 指定桁数の回文で与えた法の倍数となる最大のものを求める

正整数NとKを与える。先頭が0でなく、十進表記がちょうどN桁の回文で、Kの倍数となる最大のものを求める。

- **API:** `largest_divisible_decimal_palindrome(n,k)`。最大の十進表記または不存在。入力は $1\le N\le10^6$、$1\le K\le10^5$、剰余表は1,600万要素まで。
- **根拠:** 外側からi番目の桁dは対称位置と合わせて既知の重みをもつ（中央は一度だけ）。未決定の桁で作れる剰余の集合を内側から表にして、残りで必要な剰余を実現できる最大のdを順に採用する。辞書順最初の差が数値順を決める。
- **計算量:** $O(NK)$ 時間・空間。
- **出典:** [LC3260](https://leetcode.com/problems/find-the-largest-palindrome-divisible-by-k/)。

## 使用例

~~~cpp
#include "daily/string/WordMorphismsAndCutProfiles.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(largest_divisible_decimal_palindrome(3,5)==std::optional<std::string>("595"));
    std::array<unsigned,26> widths{}; widths[0]=2;
    assert(cyclic_successor_expansion_histogram("a",1,widths)[2]==1);
    assert(pack_same_ends_with_length_floor("abca").size()==1);
    assert(minimize_segment_replace_swap_reverse("abc","cba")->cost==1);
    assert(expand_novel_phrase_parse(parse_shortest_novel_phrases("aaaa"))=="aaaa");
    assert(maximum_adjacent_lcp_after_omitting_each({"aa","b","ab"})[1]==1);
    assert(ThreeKeyDisplayIndex("ab#%*").at(0)=='b');
    assert(maximize_triple_embeddings_one_insert("LT").count==1);
    assert(first_mark_round_covering_substrings(3,{1},4)==1);
    auto p=longest_balanced_ternary_factor("aabbc"); assert(p.second-p.first==4);
    assert(least_palindromic_bag_above_target("aabb","abba")=="baab");
}
~~~
