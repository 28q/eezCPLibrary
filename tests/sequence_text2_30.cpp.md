---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/BinaryWordBudgetsAndAssemblies.hpp
    title: "\u4E8C\u9032\u8A9E\u306E\u64CD\u4F5C\u4E88\u7B97\u30FB\u77ED\u8A9E\u306E\
      \u7D44\u307F\u7ACB\u3066\u30FB\u983B\u5EA6\u306E\u4FEE\u5FA9"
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
  bundledCode: "#line 2 \"daily/string/BinaryWordBudgetsAndAssemblies.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/BinaryWordBudgetsAndAssemblies.hpp.html\n\
    #line 2 \"daily/string/WordMorphismsAndCutProfiles.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WordMorphismsAndCutProfiles.hpp.html\n\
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
    \ char>(w.back())];w.pop_back();}\n}\n}\n#line 15 \"daily/string/BinaryWordBudgetsAndAssemblies.hpp\"\
    \nnamespace eez::daily {\ninline std::string minimize_equal_adjacent_bigram_collisions(std::size_t\
    \ n,int alphabet){\n    if(alphabet<1||alphabet>26)throw std::invalid_argument(\"\
    alphabet size\");\n    std::vector<int> edge(alphabet),walk{0},vertices;while(!walk.empty()){auto\
    \ u=walk.back();if(edge[u]<alphabet){walk.push_back(edge[u]++);}else{vertices.push_back(u);walk.pop_back();}}\n\
    \    std::reverse(vertices.begin(),vertices.end());vertices.pop_back();std::string\
    \ ans;ans.reserve(n);for(std::size_t i=0;i<n;++i)ans+=static_cast<char>('a'+vertices[i%vertices.size()]);return\
    \ ans;\n}\ninline std::pair<std::uint64_t,std::string> fill_binary_holes_minimizing_pair_penalties(std::string\
    \ s,std::uint32_t c01,std::uint32_t c10){\n    using I=std::int64_t;using U=std::uint64_t;if(s.find_first_not_of(\"\
    01?\")!=s.npos)throw std::invalid_argument(\"binary wildcard word\");\n    auto\
    \ n=s.size();bool inv=c01>c10;if(inv){std::swap(c01,c10);for(auto& c:s)if(c!='?')c=c=='0'?'1':'0';}\n\
    \    std::size_t a=n,b=n?n-1:0;if(a%2)b/=2;else a/=2;constexpr U lim=std::numeric_limits<I>::max();\n\
    \    if(n>lim||(c10&&a&&b>lim/c10/a))throw std::length_error(\"pair cost bound\"\
    );\n    I A=0,B=0,value=0;for(char c:s){if(c=='0'){value+=B*c10;++A;}else{value+=A*c01;++B;}}\n\
    \    I left0=0,left1=0,best=value;std::size_t split=0;for(std::size_t i=0;i<n;++i){if(s[i]=='?'){\n\
    \            auto right0=A-left0,right1=B-left1-1;value-=left0*c01+right0*c10;value+=left1*c10+right1*c01;++A;--B;++left0;\n\
    \            if(value<best){best=value;split=i+1;}}else if(s[i]=='0')++left0;else\
    \ ++left1;}\n    for(std::size_t i=0;i<n;++i){if(s[i]=='?')s[i]=i<split?'0':'1';if(inv)s[i]=s[i]=='0'?'1':'0';}return\
    \ {U(best),s};\n}\ninline std::optional<std::vector<std::size_t>> palindrome_from_ordered_short_pieces(const\
    \ std::vector<std::string>& w){\n    for(auto& s:w)if(s.empty()||s.size()>3||s.find_first_not_of(\"\
    abcdefghijklmnopqrstuvwxyz\")!=s.npos)throw std::invalid_argument(\"words of length\
    \ 1..3\");\n    std::map<std::string,std::size_t> seen;for(std::size_t i=0;i<w.size();++i){auto\
    \ s=w[i],r=s;std::reverse(r.begin(),r.end());if(s==r)return std::vector<std::size_t>{i};\n\
    \        auto find=[&](const auto& key)->std::optional<std::vector<std::size_t>>{auto\
    \ p=seen.find(key);if(p==seen.end())return {};return std::vector<std::size_t>{p->second,i};};\n\
    \        if(auto p=find(r))return p;\n        if(s.size()==3){if(auto p=find(r.substr(0,2)))return\
    \ p;}else if(s.size()==2){for(char c='a';c<='z';++c)if(auto p=find(r+c))return\
    \ p;}\n        seen.try_emplace(s,i);}return {};\n}\nstruct BinaryNeighborSumPlan{std::uint64_t\
    \ sum,used;std::string word;};\ninline BinaryNeighborSumPlan minimize_adjacent_binary_decimal_sum(std::string\
    \ s,std::uint64_t budget){\n    if(s.find_first_not_of(\"01\")!=s.npos)throw std::invalid_argument(\"\
    binary\");\n    auto n=s.size();if(n<2)return {0,0,s};std::uint64_t used=0;auto\
    \ r=s.rfind('1');if(r!=s.npos&&n-1-r<=budget){used=n-1-r;std::swap(s.back(),s[r]);}\n\
    \    auto l=s.find('1');if(l<n-1&&l<=budget-used){used+=l;std::swap(s.front(),s[l]);}\n\
    \    std::uint64_t sum=0;for(std::size_t j=1;j<n;++j){unsigned delta=10*(s[j-1]-'0')+s[j]-'0';if(sum>std::numeric_limits<std::uint64_t>::max()-delta)throw\
    \ std::overflow_error(\"adjacent sum\");sum+=delta;}return {sum,used,std::move(s)};\n\
    }\nstruct ExceptOneFlipSchedule{std::string word;std::vector<std::uint64_t> except;};\n\
    inline ExceptOneFlipSchedule lex_greatest_after_all_but_one_bit_flips(std::string\
    \ s,std::uint64_t rounds){\n    if(s.find_first_not_of(\"01\")!=s.npos||(s.empty()&&rounds))throw\
    \ std::invalid_argument(\"binary and selectable index\");\n    std::vector<std::uint64_t>\
    \ count(s.size());auto left=rounds;\n    for(std::size_t i=0;i<s.size();++i){int\
    \ bit=(s[i]-'0')^int(rounds%2);if(i+1==s.size()){count[i]=left;bit^=int(left%2);}else\
    \ if(!bit&&left){count[i]=1;--left;bit=1;}s[i]=char('0'+bit);}\n    return {s,std::move(count)};\n\
    }\ninline std::pair<std::size_t,std::string> replace_to_equal_positive_letter_counts(std::string\
    \ s){\n    std::array<std::size_t,26> freq{};for(char c:s){if(c<'a'||c>'z')throw\
    \ std::invalid_argument(\"lowercase\");++freq[c-'a'];}\n    if(s.empty())return\
    \ {0,s};\n    std::array<int,26> order{};for(int i=0;i<26;++i)order[i]=i;\n  \
    \  std::sort(order.begin(),order.end(),[&](int a,int b){return freq[a]!=freq[b]?freq[a]>freq[b]:a<b;});\n\
    \    std::size_t retained=0;int kinds=1;for(int d=1;d<=26;++d)if(s.size()%d==0){std::size_t\
    \ keep=0;for(int i=0;i<d;++i)keep+=std::min(freq[order[i]],s.size()/d);if(keep>retained){retained=keep;kinds=d;}}\n\
    \    std::array<std::size_t,26> need{};for(int i=0;i<kinds;++i)need[order[i]]=s.size()/kinds;std::vector<std::size_t>\
    \ holes;\n    for(std::size_t i=0;i<s.size();++i){int c=s[i]-'a';if(need[c])--need[c];else\
    \ holes.push_back(i);}\n    for(int c=0;c<26;++c)while(need[c]){--need[c];s[holes.back()]=char('a'+c);holes.pop_back();}\n\
    \    return {s.size()-retained,s};\n}\ninline std::uint64_t count_word_pairs_missing_one_with_odd_counts(const\
    \ std::vector<std::string>& words,int alphabet=26){\n    if(alphabet<2||alphabet>26)throw\
    \ std::invalid_argument(\"alphabet size\");\n    using M=std::uint32_t;std::vector<std::pair<M,M>>\
    \ masks;M full=(M(1)<<alphabet)-1;for(auto& s:words){M exists=0,odd=0;for(char\
    \ c:s){\n            if(c<'a'||c>='a'+alphabet)throw std::invalid_argument(\"\
    outside alphabet\");\n            M bit=M(1)<<(c-'a');exists|=bit;odd^=bit;}masks.emplace_back(exists,odd);}\n\
    \    std::uint64_t total=0;for(int k=0;k<alphabet;++k){M bit=M(1)<<k;std::map<M,std::uint64_t>\
    \ seen;for(auto [exists,odd]:masks)if(!(exists&bit)){\n            auto it=seen.find(full^bit^odd);if(it!=seen.end()){if(total>std::numeric_limits<std::uint64_t>::max()-it->second)throw\
    \ std::overflow_error(\"word pair count\");total+=it->second;}++seen[odd];}}\n\
    \    return total;\n}\ninline std::uint64_t count_factors_with_no_frequency_above_diversity(std::string_view\
    \ s){\n    std::array<bool,256> exist{};std::size_t sigma=0;for(unsigned char\
    \ c:s)if(!exist[c]){exist[c]=true;++sigma;}\n    std::uint64_t total=0;for(std::size_t\
    \ i=0;i<s.size();++i){std::array<std::size_t,256> cnt{};std::size_t d=0,mx=0;\n\
    \        for(std::size_t j=0;j<std::min(s.size()-i,sigma*sigma);++j){auto& n=cnt[static_cast<unsigned\
    \ char>(s[i+j])];if(!n)++d;mx=std::max(mx,++n);if(mx<=d){\n                if(total==std::numeric_limits<std::uint64_t>::max())throw\
    \ std::overflow_error(\"substring count\");\n                ++total;}}}return\
    \ total;\n}\ninline std::vector<bool> bit_flip_cardinalities_for_palindrome(std::string_view\
    \ s){\n    if(s.find_first_not_of(\"01\")!=s.npos)throw std::invalid_argument(\"\
    binary\");\n    auto n=s.size();std::size_t bad=0;for(std::size_t i=0;i<n/2;++i)bad+=s[i]!=s[n-i-1];\n\
    \    std::vector<bool> res(n+1);for(std::size_t k=bad;k<=n-bad;++k)res[k]=(n%2!=0||(k-bad)%2==0);return\
    \ res;\n}\ninline std::optional<std::string> next_palindromic_decimal_with_self_counted_digits(std::string_view\
    \ bound){\n    if(bound.empty()||bound.find_first_not_of(\"0123456789\")!=bound.npos)throw\
    \ std::invalid_argument(\"nonempty decimal\");\n    auto pos=bound.find_first_not_of('0');bound=pos==bound.npos?bound.substr(bound.size()-1):bound.substr(pos);std::optional<std::string>\
    \ best;\n    for(unsigned mask=1;mask<512;++mask){std::string half,center,bag;for(int\
    \ d=1;d<=9;++d)if(mask&(1u<<(d-1))){half.append(d/2,char('0'+d));if(d%2)center+=char('0'+d);bag.append(d,char('0'+d));}\n\
    \        if(center.size()>1||bag.size()<bound.size()||(best&&best->size()<bag.size()))continue;\n\
    \        std::optional<std::string> cand;if(bag.size()==bound.size())cand=least_palindromic_bag_above_target(bag,bound);else{auto\
    \ r=half;std::reverse(r.begin(),r.end());cand=half+center+r;}\n        if(cand&&(!best||cand->size()<best->size()||(cand->size()==best->size()&&*cand<*best)))best=std::move(cand);}\n\
    \    return best;\n}\n} // namespace eez::daily\n#line 2 \"tests/sequence_text2_30.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <random>\nusing namespace\
    \ eez::daily;using S=std::string;using U=std::uint64_t;using Z=std::size_t;static\
    \ Z checked;\ntemplate<class F>static void words(const S& a,int n,F f,S s={}){f(s);if(n)for(char\
    \ c:a)words(a,n-1,f,s+c);}\nstatic bool pal(const S& w){return std::equal(w.begin(),w.end(),w.rbegin());}\n\
    static U collisions(const S& s){U p=0;for(Z i=1;i<s.size();++i)for(Z j=1;j<i;++j)p+=s[i]==s[j]&&s[i-1]==s[j-1];return\
    \ p;}\nstatic U penalty(const S& s,U a,U b){U out=0;for(Z i=0;i<s.size();++i)for(Z\
    \ j=0;j<i;++j)if(s[i]!=s[j])out+=s[j]=='0'?a:b;return out;}\nstatic U adj(const\
    \ S& s){U out=0;for(Z i=1;i<s.size();++i)out+=10*(s[i-1]-'0')+(s[i]-'0');return\
    \ out;}\nstatic void small(){for(int k=1;k<=3;++k){Z n=8;std::vector<U> best(n+1,~U{});words(S(\"\
    abc\").substr(0,k),int(n),[&](S s){best[s.size()]=std::min(best[s.size()],collisions(s));});for(Z\
    \ i=0;i<=n;++i){\n            auto ans=minimize_equal_adjacent_bigram_collisions(i,k);assert(ans.size()==i&&ans.find_first_not_of(S(\"\
    abc\").substr(0,k))==S::npos&&collisions(ans)==best[i]);++checked;}}\n    words(\"\
    01?\",6,[](S s){for(auto [a,b]:std::vector<std::pair<unsigned,unsigned>>{{0,0},{0,4},{7,2},{2,4},{3,3}}){U\
    \ best=~U{};auto go=[&](auto&&self,S t)->void{auto i=t.find('?');\n          \
    \  if(i==t.npos){best=std::min(best,penalty(t,a,b));return;}t[i]='0';self(self,t);t[i]='1';self(self,t);};go(go,s);auto\
    \ [cost,w]=fill_binary_holes_minimizing_pair_penalties(s,a,b);\n            assert(cost==best&&penalty(w,a,b)==best&&w.find('?')==w.npos);for(Z\
    \ i=0;i<s.size();++i)assert(s[i]=='?'||s[i]==w[i]);++checked;}});\n    std::mt19937\
    \ g(3001);for(int z=0;z<3500;++z){std::vector<S> a(g()%9);for(auto& w:a){Z n=1+g()%3;for(Z\
    \ i=0;i<n;++i)w+=char('a'+g()%3);}bool yes=false;\n        for(unsigned m=1;m<(1u<<a.size());++m){S\
    \ w;for(Z i=0;i<a.size();++i)if(m&(1u<<i))w+=a[i];yes|=pal(w);}auto plan=palindrome_from_ordered_short_pieces(a);assert(bool(plan)==yes);\n\
    \        if(plan){S w;std::optional<Z> last;for(auto i:*plan){assert(!last||*last<i);last=i;w+=a.at(i);}assert(!w.empty()&&pal(w));}++checked;}\n\
    \    words(\"01\",7,[](S s){std::map<S,int> dist{{s,0}};std::vector<S> q{s};for(Z\
    \ p=0;p<q.size();++p){auto v=q[p];for(Z i=1;i<v.size();++i){std::swap(v[i-1],v[i]);if(dist.try_emplace(v,dist.at(q[p])+1).second)q.push_back(v);std::swap(v[i-1],v[i]);}}\n\
    \        for(U k=0;k<=8;++k){U best=~U{};for(auto& [w,d]:dist)if(U(d)<=k)best=std::min(best,adj(w));auto\
    \ p=minimize_adjacent_binary_decimal_sum(s,k);assert(p.sum==best&&p.used==U(dist.at(p.word))&&p.used<=k&&adj(p.word)==best);++checked;}\n\
    \        if(!s.empty()){std::set<S> cur{s};for(U k=0;k<=5;++k){auto p=lex_greatest_after_all_but_one_bit_flips(s,k);assert(p.word==*cur.rbegin());U\
    \ sum=0;for(Z i=0;i<s.size();++i){sum+=p.except.at(i);assert((s[i]!=p.word[i])==bool((k-p.except[i])%2));}assert(sum==k);++checked;\n\
    \                std::set<S> next;for(auto w:cur)for(Z j=0;j<w.size();++j){auto\
    \ v=w;for(Z i=0;i<v.size();++i)if(i!=j)v[i]=v[i]=='0'?'1':'0';next.insert(v);}cur=std::move(next);}}\n\
    \        auto mask=bit_flip_cardinalities_for_palindrome(s);std::vector<bool>\
    \ want(s.size()+1);for(unsigned m=0;m<(1u<<s.size());++m){auto w=s;Z num=0;for(Z\
    \ i=0;i<w.size();++i)if(m&(1u<<i)){w[i]=w[i]=='0'?'1':'0';++num;}if(pal(w))want[num]=true;}assert(mask==want);++checked;});\n\
    \    auto flat=[](const S& s){std::map<char,int> f;for(char c:s)++f[c];for(auto\
    \ p:f)if(p.second!=f.begin()->second)return false;return true;};for(int n=1;n<=5;++n){std::vector<S>\
    \ candidates;words(\"abcde\",n,[&](S s){if(int(s.size())==n&&flat(s))candidates.push_back(s);});\n\
    \        words(\"abc\",n,[&](S s){if(int(s.size())!=n)return;Z best=n;auto distance=[](auto&\
    \ x,auto& y){Z d=0;for(Z i=0;i<x.size();++i)d+=x[i]!=y[i];return d;};for(auto&\
    \ v:candidates)best=std::min(best,distance(s,v));auto [v,w]=replace_to_equal_positive_letter_counts(s);assert(flat(w)&&w.size()==s.size()&&v==best&&distance(s,w)==v);++checked;});}\n\
    \    for(int z=0;z<2000;++z){int k=2+g()%5;std::vector<S> w(g()%14);for(auto&\
    \ s:w){Z l=g()%15;for(Z i=0;i<l;++i)s+=char('a'+g()%k);}U count=0;for(Z i=0;i<w.size();++i)for(Z\
    \ j=0;j<i;++j){\n            std::vector<int> f(k);for(char c:w[i]+w[j])++f[c-'a'];count+=std::count(f.begin(),f.end(),0)==1&&std::all_of(f.begin(),f.end(),[](int\
    \ x){return x==0||x%2;});}\n        assert(count_word_pairs_missing_one_with_odd_counts(w,k)==count);++checked;}\n\
    \    words(\"abc\",8,[](S s){U want=0;for(Z i=0;i<s.size();++i)for(Z j=i+1;j<=s.size();++j){auto\
    \ w=s.substr(i,j-i);std::set<char> a(w.begin(),w.end());bool ok=true;for(char\
    \ c:a)if(Z(std::count(w.begin(),w.end(),c))>a.size())ok=false;want+=ok;}assert(count_factors_with_no_frequency_above_diversity(s)==want);++checked;});\n\
    \    std::vector<int> special;for(int i=1;i<=1000000;++i){auto s=std::to_string(i);if(!pal(s))continue;bool\
    \ ok=true;for(char c:s)ok&=std::count(s.begin(),s.end(),c)==c-'0';if(ok)special.push_back(i);}\n\
    \    for(int z=0;z<800;++z){int lo=int(g()%special.back());auto hi=*std::upper_bound(special.begin(),special.end(),lo);assert(next_palindromic_decimal_with_self_counted_digits(\"\
    00\"+std::to_string(lo))==std::to_string(hi));++checked;}\n    assert(!next_palindromic_decimal_with_self_counted_digits(S(100,'9')));\n\
    }\nint main(){small();std::cout<<checked<<\" independent checks\\n\";}\n"
  code: "#include \"../daily/string/BinaryWordBudgetsAndAssemblies.hpp\"\n#include\
    \ <cassert>\n#include <iostream>\n#include <random>\nusing namespace eez::daily;using\
    \ S=std::string;using U=std::uint64_t;using Z=std::size_t;static Z checked;\n\
    template<class F>static void words(const S& a,int n,F f,S s={}){f(s);if(n)for(char\
    \ c:a)words(a,n-1,f,s+c);}\nstatic bool pal(const S& w){return std::equal(w.begin(),w.end(),w.rbegin());}\n\
    static U collisions(const S& s){U p=0;for(Z i=1;i<s.size();++i)for(Z j=1;j<i;++j)p+=s[i]==s[j]&&s[i-1]==s[j-1];return\
    \ p;}\nstatic U penalty(const S& s,U a,U b){U out=0;for(Z i=0;i<s.size();++i)for(Z\
    \ j=0;j<i;++j)if(s[i]!=s[j])out+=s[j]=='0'?a:b;return out;}\nstatic U adj(const\
    \ S& s){U out=0;for(Z i=1;i<s.size();++i)out+=10*(s[i-1]-'0')+(s[i]-'0');return\
    \ out;}\nstatic void small(){for(int k=1;k<=3;++k){Z n=8;std::vector<U> best(n+1,~U{});words(S(\"\
    abc\").substr(0,k),int(n),[&](S s){best[s.size()]=std::min(best[s.size()],collisions(s));});for(Z\
    \ i=0;i<=n;++i){\n            auto ans=minimize_equal_adjacent_bigram_collisions(i,k);assert(ans.size()==i&&ans.find_first_not_of(S(\"\
    abc\").substr(0,k))==S::npos&&collisions(ans)==best[i]);++checked;}}\n    words(\"\
    01?\",6,[](S s){for(auto [a,b]:std::vector<std::pair<unsigned,unsigned>>{{0,0},{0,4},{7,2},{2,4},{3,3}}){U\
    \ best=~U{};auto go=[&](auto&&self,S t)->void{auto i=t.find('?');\n          \
    \  if(i==t.npos){best=std::min(best,penalty(t,a,b));return;}t[i]='0';self(self,t);t[i]='1';self(self,t);};go(go,s);auto\
    \ [cost,w]=fill_binary_holes_minimizing_pair_penalties(s,a,b);\n            assert(cost==best&&penalty(w,a,b)==best&&w.find('?')==w.npos);for(Z\
    \ i=0;i<s.size();++i)assert(s[i]=='?'||s[i]==w[i]);++checked;}});\n    std::mt19937\
    \ g(3001);for(int z=0;z<3500;++z){std::vector<S> a(g()%9);for(auto& w:a){Z n=1+g()%3;for(Z\
    \ i=0;i<n;++i)w+=char('a'+g()%3);}bool yes=false;\n        for(unsigned m=1;m<(1u<<a.size());++m){S\
    \ w;for(Z i=0;i<a.size();++i)if(m&(1u<<i))w+=a[i];yes|=pal(w);}auto plan=palindrome_from_ordered_short_pieces(a);assert(bool(plan)==yes);\n\
    \        if(plan){S w;std::optional<Z> last;for(auto i:*plan){assert(!last||*last<i);last=i;w+=a.at(i);}assert(!w.empty()&&pal(w));}++checked;}\n\
    \    words(\"01\",7,[](S s){std::map<S,int> dist{{s,0}};std::vector<S> q{s};for(Z\
    \ p=0;p<q.size();++p){auto v=q[p];for(Z i=1;i<v.size();++i){std::swap(v[i-1],v[i]);if(dist.try_emplace(v,dist.at(q[p])+1).second)q.push_back(v);std::swap(v[i-1],v[i]);}}\n\
    \        for(U k=0;k<=8;++k){U best=~U{};for(auto& [w,d]:dist)if(U(d)<=k)best=std::min(best,adj(w));auto\
    \ p=minimize_adjacent_binary_decimal_sum(s,k);assert(p.sum==best&&p.used==U(dist.at(p.word))&&p.used<=k&&adj(p.word)==best);++checked;}\n\
    \        if(!s.empty()){std::set<S> cur{s};for(U k=0;k<=5;++k){auto p=lex_greatest_after_all_but_one_bit_flips(s,k);assert(p.word==*cur.rbegin());U\
    \ sum=0;for(Z i=0;i<s.size();++i){sum+=p.except.at(i);assert((s[i]!=p.word[i])==bool((k-p.except[i])%2));}assert(sum==k);++checked;\n\
    \                std::set<S> next;for(auto w:cur)for(Z j=0;j<w.size();++j){auto\
    \ v=w;for(Z i=0;i<v.size();++i)if(i!=j)v[i]=v[i]=='0'?'1':'0';next.insert(v);}cur=std::move(next);}}\n\
    \        auto mask=bit_flip_cardinalities_for_palindrome(s);std::vector<bool>\
    \ want(s.size()+1);for(unsigned m=0;m<(1u<<s.size());++m){auto w=s;Z num=0;for(Z\
    \ i=0;i<w.size();++i)if(m&(1u<<i)){w[i]=w[i]=='0'?'1':'0';++num;}if(pal(w))want[num]=true;}assert(mask==want);++checked;});\n\
    \    auto flat=[](const S& s){std::map<char,int> f;for(char c:s)++f[c];for(auto\
    \ p:f)if(p.second!=f.begin()->second)return false;return true;};for(int n=1;n<=5;++n){std::vector<S>\
    \ candidates;words(\"abcde\",n,[&](S s){if(int(s.size())==n&&flat(s))candidates.push_back(s);});\n\
    \        words(\"abc\",n,[&](S s){if(int(s.size())!=n)return;Z best=n;auto distance=[](auto&\
    \ x,auto& y){Z d=0;for(Z i=0;i<x.size();++i)d+=x[i]!=y[i];return d;};for(auto&\
    \ v:candidates)best=std::min(best,distance(s,v));auto [v,w]=replace_to_equal_positive_letter_counts(s);assert(flat(w)&&w.size()==s.size()&&v==best&&distance(s,w)==v);++checked;});}\n\
    \    for(int z=0;z<2000;++z){int k=2+g()%5;std::vector<S> w(g()%14);for(auto&\
    \ s:w){Z l=g()%15;for(Z i=0;i<l;++i)s+=char('a'+g()%k);}U count=0;for(Z i=0;i<w.size();++i)for(Z\
    \ j=0;j<i;++j){\n            std::vector<int> f(k);for(char c:w[i]+w[j])++f[c-'a'];count+=std::count(f.begin(),f.end(),0)==1&&std::all_of(f.begin(),f.end(),[](int\
    \ x){return x==0||x%2;});}\n        assert(count_word_pairs_missing_one_with_odd_counts(w,k)==count);++checked;}\n\
    \    words(\"abc\",8,[](S s){U want=0;for(Z i=0;i<s.size();++i)for(Z j=i+1;j<=s.size();++j){auto\
    \ w=s.substr(i,j-i);std::set<char> a(w.begin(),w.end());bool ok=true;for(char\
    \ c:a)if(Z(std::count(w.begin(),w.end(),c))>a.size())ok=false;want+=ok;}assert(count_factors_with_no_frequency_above_diversity(s)==want);++checked;});\n\
    \    std::vector<int> special;for(int i=1;i<=1000000;++i){auto s=std::to_string(i);if(!pal(s))continue;bool\
    \ ok=true;for(char c:s)ok&=std::count(s.begin(),s.end(),c)==c-'0';if(ok)special.push_back(i);}\n\
    \    for(int z=0;z<800;++z){int lo=int(g()%special.back());auto hi=*std::upper_bound(special.begin(),special.end(),lo);assert(next_palindromic_decimal_with_self_counted_digits(\"\
    00\"+std::to_string(lo))==std::to_string(hi));++checked;}\n    assert(!next_palindromic_decimal_with_self_counted_digits(S(100,'9')));\n\
    }\nint main(){small();std::cout<<checked<<\" independent checks\\n\";}\n"
  dependsOn:
  - daily/string/BinaryWordBudgetsAndAssemblies.hpp
  - daily/string/WordMorphismsAndCutProfiles.hpp
  isVerificationFile: false
  path: tests/sequence_text2_30.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:49:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_30.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_30.cpp
- /library/tests/sequence_text2_30.cpp.html
title: tests/sequence_text2_30.cpp
---
