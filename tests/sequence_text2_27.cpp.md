---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/GreedyPartitionAndMirrorPrograms.hpp
    title: "1\u5B57\u7DE8\u96C6\u5F8C\u306E\u8CAA\u6B32\u5206\u5272\u30FB\u96A3\u63A5\
      \u6D88\u53BB\u30FB\u4E8C\u8A9E\u56DE\u6587"
  - icon: ':heavy_check_mark:'
    path: daily/string/Manacher.hpp
    title: "\u5404\u4E2D\u5FC3\u306E\u6700\u9577\u56DE\u6587\uFF08Manacher\uFF09"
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
  bundledCode: "#line 2 \"daily/string/GreedyPartitionAndMirrorPrograms.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/string/GreedyPartitionAndMirrorPrograms.hpp.html\n\
    #line 2 \"daily/string/Manacher.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/Manacher.hpp.html\n\
    #include <algorithm>\n#include <cassert>\n#include <cstddef>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass Manacher {\n    std::vector<std::size_t>\
    \ odd_, even_;\n\n    template<bool Odd, class Seq>\n    static std::vector<std::size_t>\
    \ radii(const Seq& s) {\n        const std::size_t n = s.size();\n        std::vector<std::size_t>\
    \ d(n);\n        for (std::size_t i = 0, l = 0, r = 0; i < n; ++i) {\n       \
    \     // [l,r) is the previously reached rightmost palindrome.\n            auto\
    \ k = i < r ? std::min(r - i, d[l + (r - 1 - i) + !Odd]) : std::size_t{Odd};\n\
    \            while (k < i + Odd && k < n - i && s[i - k - !Odd] == s[i + k]) ++k;\n\
    \            d[i] = k;\n            if (i + k > r) {\n                l = i -\
    \ (k - Odd);\n                r = i + k;\n            }\n        }\n        return\
    \ d;\n    }\n\npublic:\n    template<class Seq>\n    explicit Manacher(const Seq&\
    \ s) : odd_(radii<true>(s)), even_(radii<false>(s)) {}\n\n    const std::vector<std::size_t>&\
    \ odd() const { return odd_; }\n    const std::vector<std::size_t>& even() const\
    \ { return even_; }\n\n    bool is_palindrome(std::size_t l, std::size_t r) const\
    \ {\n        assert(l <= r && r <= odd_.size());\n        const auto len = r -\
    \ l, m = l + len / 2;\n        return !len || (len % 2 ? odd_[m] > len / 2 : even_[m]\
    \ >= len / 2);\n    }\n\n    std::pair<std::size_t, std::size_t> longest() const\
    \ {\n        std::size_t l = 0, r = 0;\n        for (std::size_t i = 0; i < odd_.size();\
    \ ++i) {\n            if (odd_[i] + (odd_[i] - 1) > r - l) {\n               \
    \ l = i - (odd_[i] - 1);\n                r = i + odd_[i];\n            }\n  \
    \          if (even_[i] + even_[i] > r - l) {\n                l = i - even_[i];\n\
    \                r = i + even_[i];\n            }\n        }\n        return {l,\
    \ r};\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/string/PrefixFunction.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/PrefixFunction.hpp.html\n\
    #line 4 \"daily/string/PrefixFunction.hpp\"\n#include <numeric>\n#line 6 \"daily/string/PrefixFunction.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class Seq>\nstd::vector<std::size_t> prefix_function(const\
    \ Seq& s) {\n    const std::size_t n = s.size();\n    std::vector<std::size_t>\
    \ pi(n);\n    for (std::size_t i = 1; i < n; ++i) {\n        auto k = pi[i - 1];\n\
    \        while (k && !(s[i] == s[k])) k = pi[k - 1];\n        if (s[i] == s[k])\
    \ ++k;\n        pi[i] = k;\n    }\n    return pi;\n}\n\ntemplate<class Text, class\
    \ Pattern>\nstd::vector<std::size_t> kmp_occurrences(const Text& text, const Pattern&\
    \ pattern) {\n    const std::size_t n = text.size(), m = pattern.size();\n   \
    \ if (!m) {\n        std::vector<std::size_t> out(n + 1);\n        std::iota(out.begin(),\
    \ out.end(), std::size_t{0});\n        return out;\n    }\n    if (m > n) return\
    \ {};\n    const auto pi = eez::daily::prefix_function(pattern);\n    std::vector<std::size_t>\
    \ out;\n    for (std::size_t i = 0, k = 0; i < n; ++i) {\n        while (k &&\
    \ !(text[i] == pattern[k])) k = pi[k - 1];\n        if (text[i] == pattern[k])\
    \ ++k;\n        if (k == m) {\n            out.push_back(i + 1 - m);\n       \
    \     k = pi[k - 1];\n        }\n    }\n    return out;\n}\n\n} // namespace eez::daily\n\
    #line 6 \"daily/string/GreedyPartitionAndMirrorPrograms.hpp\"\n#include <array>\n\
    #include <bit>\n#line 9 \"daily/string/GreedyPartitionAndMirrorPrograms.hpp\"\n\
    #include <cstdint>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n\
    #include <string>\n#include <string_view>\n#line 17 \"daily/string/GreedyPartitionAndMirrorPrograms.hpp\"\
    \nnamespace eez::daily {\nstruct GreedyPartitionSingleSubstitution {std::size_t\
    \ pieces;std::optional<std::pair<std::size_t,char>> edit;};\ninline GreedyPartitionSingleSubstitution\
    \ maximize_greedy_alphabet_pieces_after_one_edit(std::string_view s,int k){\n\
    \    if(k<1||k>26)throw std::invalid_argument(\"alphabet limit\");\n    using\
    \ Mask=std::uint32_t;auto bit=[](int c){return Mask{1}<<c;};auto n=s.size();\n\
    \    std::vector<Mask> used(n+1);std::vector<std::size_t> closed(n+1),suffix(n+1);for(std::size_t\
    \ i=0;i<n;++i){char c=s[i];if(c<'a'||c>'z')throw std::invalid_argument(\"lowercase\
    \ word\");\n        auto m=used[i]|bit(c-'a');bool extra=std::popcount(m)>k;closed[i+1]=closed[i]+extra;used[i+1]=extra?bit(c-'a'):m;}\n\
    \    GreedyPartitionSingleSubstitution out{closed[n]+(n!=0),{}};std::array<std::pair<std::size_t,int>,26>\
    \ next;for(int c=0;c<26;++c)next[c]={n,c};\n    for(auto i=n;i-- >0;){auto boundary=[&](Mask\
    \ mask){int left=k-std::popcount(mask);for(auto [at,c]:next){if(at==n)break;\n\
    \                if(!(mask&bit(c))&&left--==0)return at;}return n;};\n       \
    \ for(int c=0;c<26;++c){auto m=used[i]|bit(c);bool close=std::popcount(m)>k;if(close)m=bit(c);auto\
    \ b=boundary(m);\n            auto value=closed[i]+close+1+suffix[b];if(value>out.pieces)out={value,std::pair{i,char('a'+c)}};}\n\
    \        suffix[i]=1+suffix[boundary(bit(s[i]-'a'))];auto it=std::find_if(next.begin(),next.end(),[&](auto\
    \ v){return v.second==s[i]-'a';});\n        std::rotate(next.begin(),it,it+1);next[0].first=i;}return\
    \ out;\n}\nclass BinaryMinorityWindowCountIndex {\n    std::vector<std::size_t>\
    \ end_;std::vector<std::uint64_t> sums_;\n    static std::uint64_t triangle(std::size_t\
    \ len){using U=std::uint64_t;U a=len,b=len;if(a%2){b=b/2+1;}else{a/=2;++b;}\n\
    \        if(a&&b>std::numeric_limits<U>::max()/a)throw std::overflow_error(\"\
    window count\");\n        return a*b;}\npublic:\n    BinaryMinorityWindowCountIndex(std::string_view\
    \ s,std::size_t k):end_(s.size()),sums_(s.size()+1){std::array<std::size_t,2>\
    \ cnt{};std::size_t l=0;\n        for(std::size_t r=0;r<s.size();++r){if(s[r]!='0'&&s[r]!='1')throw\
    \ std::invalid_argument(\"binary word\");++cnt[s[r]-'0'];while(std::min(cnt[0],cnt[1])>k){end_[l]=r;--cnt[s[l++]-'0'];}\n\
    \            // The sum is used modulo 2^64 only to obtain differences. The public\
    \ domain below ensures exact queries.\n            sums_[r+1]=sums_[r]+r-l+1;}\n\
    \        while(l<s.size())end_[l++]=s.size();\n        (void)triangle(s.size());}\n\
    \    std::uint64_t count(std::size_t l,std::size_t r)const{if(l>r||r>end_.size())throw\
    \ std::out_of_range(\"window\");if(l==r)return 0;\n        auto j=std::min(r,end_[l]);return\
    \ triangle(j-l)+(sums_[r]-sums_[j]);}\n};\nstruct CyclicAlphabetBudgetPlan {std::string\
    \ word;std::size_t used;};\ninline CyclicAlphabetBudgetPlan least_word_with_local_cyclic_budget(std::string\
    \ s,std::size_t budget){auto initial=budget;\n    for(char& c:s){if(c<'a'||c>'z')throw\
    \ std::invalid_argument(\"lowercase word\");int x=c-'a';std::size_t to_a=std::min(x,26-x);\n\
    \        if(to_a<=budget){c='a';budget-=to_a;}else{c=char(c-budget);budget=0;}}\n\
    \    return {std::move(s),initial-budget};\n}\ninline std::uint64_t minimum_directional_letter_walk_cost(std::string_view\
    \ s,std::string_view t,const std::array<std::uint64_t,26>& forward,const std::array<std::uint64_t,26>&\
    \ back){\n    using U=std::uint64_t;constexpr U lim=std::numeric_limits<U>::max();if(s.size()!=t.size())throw\
    \ std::invalid_argument(\"equal length\");struct V{U cost=0;bool overflow=false;};std::array<std::array<V,26>,26>\
    \ best{};\n    for(int a=0;a<26;++a){for(int dir:{1,-1}){V v;int cur=a;for(int\
    \ j=1;j<26;++j){auto w=dir==1?forward[cur]:back[cur];if(w>lim-v.cost)v.overflow=true;else\
    \ v.cost+=w;cur=(cur+dir+26)%26;\n                if(dir==1||(!v.overflow&&(best[a][cur].overflow||v.cost<best[a][cur].cost)))best[a][cur]=v;}}}\n\
    \    U ans=0;for(std::size_t i=0;i<s.size();++i){if(s[i]<'a'||s[i]>'z'||t[i]<'a'||t[i]>'z')throw\
    \ std::invalid_argument(\"lowercase words\");auto v=best[s[i]-'a'][t[i]-'a'];\n\
    \        if(v.overflow||v.cost>lim-ans)throw std::overflow_error(\"total letter\
    \ costs\");\n        ans+=v.cost;}return ans;\n}\ninline std::uint32_t count_two_uniform_append_words(std::size_t\
    \ low,std::size_t high,std::size_t zeros,std::size_t ones,std::uint32_t mod=1000000007){\n\
    \    if(!mod||!zeros||!ones||low>high)throw std::invalid_argument(\"bounds, block\
    \ widths or modulus\");\n    if(high==std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"length\");\n    std::vector<std::uint32_t> dp(high+1);dp[0]=1%mod;std::uint64_t\
    \ ans=low?0:dp[0];for(std::size_t n=1;n<=high;++n){\n        std::uint64_t value=n>=zeros?dp[n-zeros]:0;if(n>=ones)value+=dp[n-ones];dp[n]=std::uint32_t(value%mod);if(n>=low)ans=(ans+dp[n])%mod;}return\
    \ std::uint32_t(ans);\n}\ninline std::string reduce_decimal_digit_sum_blocks(std::string\
    \ s,std::size_t k){\n    if(k<2||s.find_first_not_of(\"0123456789\")!=s.npos)throw\
    \ std::invalid_argument(\"width >=2 and decimal digits\");\n    while(s.size()>k){std::string\
    \ t;for(std::size_t i=0;i<s.size();){auto n=std::min(k,s.size()-i);std::uint64_t\
    \ sum=0;for(std::size_t j=0;j<n;++j){auto d=unsigned(s[i++]-'0');if(d>std::numeric_limits<std::uint64_t>::max()-sum)throw\
    \ std::overflow_error(\"block sum\");sum+=d;}t+=std::to_string(sum);}s=std::move(t);}return\
    \ s;\n}\ninline std::string least_word_after_neighbor_letter_pair_removals(std::string_view\
    \ s){\n    for(char c:s)if(c<'a'||c>'z')throw std::invalid_argument(\"lowercase\
    \ letters\");\n    auto near=[](char a,char b){int d=std::max(a,b)-std::min(a,b);return\
    \ d==1||d==25;};\n    auto n=s.size();std::vector<std::vector<bool>> empty(n+1,std::vector<bool>(n+1));std::vector<std::string>\
    \ best(n+1);empty[n][n]=true;\n    for(auto i=n;i-- >0;){empty[i][i]=true;best[i]=s[i]+best[i+1];for(std::size_t\
    \ j=i+1;j<n;j+=2)if(empty[i+1][j]&&near(s[i],s[j])){\n            best[i]=std::min(best[i],best[j+1]);for(std::size_t\
    \ r=j+1;r<=n;r+=2)if(empty[j+1][r])empty[i][r]=true;}}\n    return best[0];\n\
    }\ninline std::size_t longest_palindrome_by_two_contiguous_factors(std::string_view\
    \ s,std::string_view t){\n    auto starts=[](const std::string_view w){auto n=w.size();Manacher\
    \ m(w);std::vector<std::size_t> longest(n+1);for(std::size_t i=0;i<n;++i){auto\
    \ x=m.odd()[i],y=m.even()[i];\n            auto& a=longest[i+1-x];a=std::max(a,2*x-1);auto&\
    \ b=longest[i-y];b=std::max(b,2*y);}\n        for(std::size_t i=1;i<n;++i)if(longest[i-1]>=2)longest[i]=std::max(longest[i],longest[i-1]-2);\n\
    \        return longest;};\n    auto rev=std::string(t.rbegin(),t.rend());auto\
    \ a=starts(s),b=starts(rev);auto m=rev.size();auto best=std::max(*std::max_element(a.begin(),a.end()),*std::max_element(b.begin(),b.end()));\n\
    \    std::vector<std::size_t> row(m+1),next(m+1);for(auto i=s.size();i-- >0;){for(std::size_t\
    \ j=0;j<m;++j){row[j]=0;if(s[i]==rev[j]){\n                row[j]=2+std::max({a[i+1],b[j+1],next[j+1]});best=std::max(best,row[j]);}}row.swap(next);}return\
    \ best;\n}\ninline std::optional<std::string> least_word_for_exact_literal_window_mask(std::string_view\
    \ mask,std::string_view pattern){\n    if(mask.find_first_not_of(\"TF\")!=mask.npos||pattern.empty()||pattern.find_first_not_of(\"\
    abcdefghijklmnopqrstuvwxyz\")!=pattern.npos)throw std::invalid_argument(\"mask\
    \ or pattern\");\n    auto m=pattern.size();if(m-1>std::numeric_limits<std::size_t>::max()-mask.size())throw\
    \ std::length_error(\"word length\");auto n=mask.size()+m-1;\n    auto pi=prefix_function(pattern);std::vector<std::array<std::size_t,26>>\
    \ go(m);for(std::size_t j=0;j<m;++j)for(int c=0;c<26;++c)go[j][c]=pattern[j]=='a'+c?j+1:(j?go[pi[j-1]][c]:0);\n\
    \    std::vector<std::vector<bool>> can(n+1,std::vector<bool>(m));std::fill(can[n].begin(),can[n].end(),true);\n\
    \    auto next=[&](std::size_t i,std::size_t q,int c){auto v=go[q][c];bool match=v==m,ok=i+1<m||match==(mask[i+1-m]=='T');return\
    \ std::pair{ok,match?pi[m-1]:v};};\n    for(auto i=n;i-- >0;)for(std::size_t q=0;q<m;++q)for(int\
    \ c=0;c<26;++c){auto [ok,v]=next(i,q,c);if(ok&&can[i+1][v]){can[i][q]=true;break;}}\n\
    \    if(!can[0][0])return {};\n    std::string w;std::size_t q=0;for(std::size_t\
    \ i=0;i<n;++i)for(int c=0;c<26;++c){auto [ok,v]=next(i,q,c);if(ok&&can[i+1][v]){w+=char('a'+c);q=v;break;}}return\
    \ w;\n}\nstruct EqualPositiveFrequencyRepair {std::size_t cost;std::array<std::size_t,26>\
    \ target;};\ninline EqualPositiveFrequencyRepair equalize_frequencies_by_deleting_adding_or_promoting(std::string_view\
    \ s){\n    std::array<std::size_t,26> f{};for(char c:s){if(c<'a'||c>'z')throw\
    \ std::invalid_argument(\"lowercase word\");++f[c-'a'];}EqualPositiveFrequencyRepair\
    \ ans{s.size(),{}};\n    auto high=*std::max_element(f.begin(),f.end());for(std::size_t\
    \ h=1;h<=high;++h){std::array<std::size_t,2> dp{f[0],std::max(h,f[0])-std::min(h,f[0])};\n\
    \        std::array<std::array<bool,2>,26> prev{};for(int i=1;i<26;++i){auto old=dp;for(int\
    \ v=0;v<=1;++v){auto want=v?h:0,added=want>f[i]?want-f[i]:0,base=std::max(want,f[i])-std::min(want,f[i]);dp[v]=std::numeric_limits<std::size_t>::max();\n\
    \                for(int u=0;u<=1;++u){auto last=u?h:0,spare=f[i-1]>last?f[i-1]-last:0;\n\
    \                    auto extra=base-std::min(added,spare);if(extra>std::numeric_limits<std::size_t>::max()-old[u])continue;auto\
    \ next=old[u]+extra;if(next<dp[v]){dp[v]=next;prev[i][v]=u;}}}}\n        int last=dp[1]<dp[0];if(dp[last]<ans.cost){ans.cost=dp[last];for(int\
    \ i=26;i-- >0;){ans.target[i]=last?h:0;last=prev[i][last];}}}return ans;\n}\n\
    }\n#line 3 \"tests/sequence_text2_27.cpp\"\n#include <iostream>\n#include <map>\n\
    #include <random>\n#include <set>\nusing namespace eez::daily;using S=std::string;using\
    \ W=std::vector<S>;using U=std::uint64_t;static std::size_t checks;\ntemplate<class\
    \ F>static void words(const S& a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\n\
    static void small(){\n    words(\"abc\",6,[](S s){auto greedy=[](const S& a,int\
    \ k){std::size_t cnt=0;std::set<char> letters;for(char c:a){if(letters.empty()||(!letters.count(c)&&letters.size()==std::size_t(k))){++cnt;letters.clear();}letters.insert(c);}return\
    \ cnt;};\n        for(int k=1;k<=4;++k){auto val=greedy(s,k);for(std::size_t i=0;i<s.size();++i)for(char\
    \ c:{'a','b','c','d'}){auto t=s;t[i]=c;val=std::max(val,greedy(t,k));}\n     \
    \       auto p=maximize_greedy_alphabet_pieces_after_one_edit(s,k);auto t=s;if(p.edit)t.at(p.edit->first)=p.edit->second;assert(p.pieces==val&&greedy(t,k)==val);++checks;}});\n\
    \    words(\"01\",8,[](S s){for(std::size_t k=0;k<=4;++k){BinaryMinorityWindowCountIndex\
    \ idx(s,k);for(std::size_t l=0;l<=s.size();++l)for(std::size_t r=l;r<=s.size();++r){U\
    \ count=0;\n        for(auto i=l;i<r;++i){std::array<std::size_t,2> n{};for(auto\
    \ j=i;j<r;++j){++n[s[j]-'0'];count+=std::min(n[0],n[1])<=k;}}\n        assert(idx.count(l,r)==count);++checks;}}});\n\
    \    words(\"azy\",3,[](S s){std::set<S> frontier{s},visited{s};for(std::size_t\
    \ k=0;k<=3;++k){auto p=least_word_with_local_cyclic_budget(s,k);assert(p.word==*visited.begin()&&p.used<=k);std::set<S>\
    \ next;\n        for(auto& w:frontier)for(std::size_t i=0;i<s.size();++i)for(int\
    \ sg:{-1,1}){auto t=w;t[i]=char('a'+(t[i]-'a'+sg+26)%26);if(visited.insert(t).second)next.insert(t);}\n\
    \        ++checks;frontier=std::move(next);}});\n    std::mt19937 rng(372);for(int\
    \ z=0;z<150;++z){std::array<U,26> a{},b{};U d[26][26];\n        for(int i=0;i<26;++i)for(int\
    \ j=0;j<26;++j)d[i][j]=i==j?0:1000000;\n        for(int i=0;i<26;++i){d[i][(i+1)%26]=a[i]=rng()%70;d[i][(i+25)%26]=b[i]=rng()%70;}\n\
    \        for(int k=0;k<26;++k)for(int i=0;i<26;++i)for(int j=0;j<26;++j)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);\n\
    \        S s,t;U cost=0;for(int j=0;j<30;++j){auto x=rng()%26,y=rng()%26;s+=char('a'+x);t+=char('a'+y);cost+=d[x][y];}assert(minimum_directional_letter_walk_cost(s,t,a,b)==cost);++checks;}\n\
    \    for(std::size_t z=1;z<=4;++z)for(std::size_t o=1;o<=4;++o){std::set<S> seen{\"\
    \"};W q{\"\"};for(std::size_t i=0;i<q.size();++i)for(auto& blk:W{S(z,'0'),S(o,'1')})if(q[i].size()+blk.size()<=9){auto\
    \ t=q[i]+blk;if(seen.insert(t).second)q.push_back(t);}\n        for(std::size_t\
    \ l=0;l<=9;++l)for(std::size_t r=l;r<=9;++r){U count=0;for(auto& w:seen)count+=l<=w.size()&&w.size()<=r;assert(count_two_uniform_append_words(l,r,z,o,7)==count%7);++checks;}}\n\
    \    words(\"019\",7,[](S s){for(std::size_t k=2;k<=4;++k){auto t=s;while(t.size()>k){S\
    \ w;for(std::size_t i=0;i<t.size();i+=k){auto part=t.substr(i,k);unsigned n=0;for(char\
    \ c:part)n+=c-'0';w+=std::to_string(n);}t=w;}\n        assert(reduce_decimal_digit_sum_blocks(s,k)==t);++checks;}});\n\
    }\nstatic void edits(){\n    words(\"abcz\",6,[](S s){std::set<S> all{s};W q{s};for(std::size_t\
    \ i=0;i<q.size();++i)for(std::size_t j=1;j<q[i].size();++j){auto a=q[i][j],b=q[i][j-1];int\
    \ diff=std::max(a,b)-std::min(a,b);\n        if(diff==1||diff==25){auto t=q[i];t.erase(j-1,2);if(all.insert(t).second)q.push_back(t);}}assert(least_word_after_neighbor_letter_pair_removals(s)==*all.begin());++checks;});\n\
    \    W bank;words(\"ab\",4,[&](S s){bank.push_back(s);});for(auto& a:bank)for(auto&\
    \ b:bank){std::size_t best=0;for(std::size_t i=0;i<=a.size();++i)for(std::size_t\
    \ j=i;j<=a.size();++j){\n        for(std::size_t u=0;u<=b.size();++u)for(std::size_t\
    \ v=u;v<=b.size();++v){auto w=a.substr(i,j-i)+b.substr(u,v-u);if(std::equal(w.begin(),w.end(),w.rbegin()))best=std::max(best,w.size());}}\n\
    \        assert(longest_palindrome_by_two_contiguous_factors(a,b)==best);++checks;}\n\
    \    W pat;words(\"ab\",3,[&](S s){if(s.size())pat.push_back(s);});words(\"TF\"\
    ,4,[&](S mask){for(auto& p:pat){std::optional<S> ans;auto n=mask.size()+p.size()-1;\n\
    \        words(\"abc\",int(n),[&](S w){if(w.size()!=n)return;bool good=true;for(std::size_t\
    \ j=0;j<mask.size();++j)if((w.substr(j,p.size())==p)!=(mask[j]=='T'))good=false;\n\
    \            if(good&&(!ans||w<*ans))ans=w;});assert(least_word_for_exact_literal_window_mask(mask,p)==ans);++checks;}});\n\
    \    for(int A=0;A<5;++A)for(int B=0;B<5;++B)for(int C=0;C<5;++C){using V=std::array<int,3>;V\
    \ from{A,B,C};std::map<V,std::size_t> d{{from,0}};std::vector<V> q{from};std::size_t\
    \ best=0;\n        for(std::size_t h=0;h<q.size();++h){auto x=q[h];std::set<int>\
    \ pos;for(int v:x)if(v)pos.insert(v);if(pos.size()<=1){best=d[x];break;}\n   \
    \         auto add=[&](V y){if(d.emplace(y,d[x]+1).second)q.push_back(y);};for(int\
    \ j=0;j<3;++j){auto y=x;if(x[j]){--y[j];add(y);if(j<2){++y[j+1];add(y);}}\n  \
    \              if(x[j]<8){y=x;++y[j];add(y);}}}\n        S s(A,'a');s+=S(B,'b')+S(C,'c');auto\
    \ p=equalize_frequencies_by_deleting_adding_or_promoting(s);assert(p.cost==best);std::set<std::size_t>\
    \ pos;for(auto x:p.target)if(x)pos.insert(x);assert(pos.size()<=1);++checks;}\n\
    }\nint main(){small();edits();std::cout<<checks<<\" independent comparisons\\\
    n\";}\n"
  code: "#include \"../daily/string/GreedyPartitionAndMirrorPrograms.hpp\"\n#include\
    \ <cassert>\n#include <iostream>\n#include <map>\n#include <random>\n#include\
    \ <set>\nusing namespace eez::daily;using S=std::string;using W=std::vector<S>;using\
    \ U=std::uint64_t;static std::size_t checks;\ntemplate<class F>static void words(const\
    \ S& a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\nstatic void\
    \ small(){\n    words(\"abc\",6,[](S s){auto greedy=[](const S& a,int k){std::size_t\
    \ cnt=0;std::set<char> letters;for(char c:a){if(letters.empty()||(!letters.count(c)&&letters.size()==std::size_t(k))){++cnt;letters.clear();}letters.insert(c);}return\
    \ cnt;};\n        for(int k=1;k<=4;++k){auto val=greedy(s,k);for(std::size_t i=0;i<s.size();++i)for(char\
    \ c:{'a','b','c','d'}){auto t=s;t[i]=c;val=std::max(val,greedy(t,k));}\n     \
    \       auto p=maximize_greedy_alphabet_pieces_after_one_edit(s,k);auto t=s;if(p.edit)t.at(p.edit->first)=p.edit->second;assert(p.pieces==val&&greedy(t,k)==val);++checks;}});\n\
    \    words(\"01\",8,[](S s){for(std::size_t k=0;k<=4;++k){BinaryMinorityWindowCountIndex\
    \ idx(s,k);for(std::size_t l=0;l<=s.size();++l)for(std::size_t r=l;r<=s.size();++r){U\
    \ count=0;\n        for(auto i=l;i<r;++i){std::array<std::size_t,2> n{};for(auto\
    \ j=i;j<r;++j){++n[s[j]-'0'];count+=std::min(n[0],n[1])<=k;}}\n        assert(idx.count(l,r)==count);++checks;}}});\n\
    \    words(\"azy\",3,[](S s){std::set<S> frontier{s},visited{s};for(std::size_t\
    \ k=0;k<=3;++k){auto p=least_word_with_local_cyclic_budget(s,k);assert(p.word==*visited.begin()&&p.used<=k);std::set<S>\
    \ next;\n        for(auto& w:frontier)for(std::size_t i=0;i<s.size();++i)for(int\
    \ sg:{-1,1}){auto t=w;t[i]=char('a'+(t[i]-'a'+sg+26)%26);if(visited.insert(t).second)next.insert(t);}\n\
    \        ++checks;frontier=std::move(next);}});\n    std::mt19937 rng(372);for(int\
    \ z=0;z<150;++z){std::array<U,26> a{},b{};U d[26][26];\n        for(int i=0;i<26;++i)for(int\
    \ j=0;j<26;++j)d[i][j]=i==j?0:1000000;\n        for(int i=0;i<26;++i){d[i][(i+1)%26]=a[i]=rng()%70;d[i][(i+25)%26]=b[i]=rng()%70;}\n\
    \        for(int k=0;k<26;++k)for(int i=0;i<26;++i)for(int j=0;j<26;++j)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);\n\
    \        S s,t;U cost=0;for(int j=0;j<30;++j){auto x=rng()%26,y=rng()%26;s+=char('a'+x);t+=char('a'+y);cost+=d[x][y];}assert(minimum_directional_letter_walk_cost(s,t,a,b)==cost);++checks;}\n\
    \    for(std::size_t z=1;z<=4;++z)for(std::size_t o=1;o<=4;++o){std::set<S> seen{\"\
    \"};W q{\"\"};for(std::size_t i=0;i<q.size();++i)for(auto& blk:W{S(z,'0'),S(o,'1')})if(q[i].size()+blk.size()<=9){auto\
    \ t=q[i]+blk;if(seen.insert(t).second)q.push_back(t);}\n        for(std::size_t\
    \ l=0;l<=9;++l)for(std::size_t r=l;r<=9;++r){U count=0;for(auto& w:seen)count+=l<=w.size()&&w.size()<=r;assert(count_two_uniform_append_words(l,r,z,o,7)==count%7);++checks;}}\n\
    \    words(\"019\",7,[](S s){for(std::size_t k=2;k<=4;++k){auto t=s;while(t.size()>k){S\
    \ w;for(std::size_t i=0;i<t.size();i+=k){auto part=t.substr(i,k);unsigned n=0;for(char\
    \ c:part)n+=c-'0';w+=std::to_string(n);}t=w;}\n        assert(reduce_decimal_digit_sum_blocks(s,k)==t);++checks;}});\n\
    }\nstatic void edits(){\n    words(\"abcz\",6,[](S s){std::set<S> all{s};W q{s};for(std::size_t\
    \ i=0;i<q.size();++i)for(std::size_t j=1;j<q[i].size();++j){auto a=q[i][j],b=q[i][j-1];int\
    \ diff=std::max(a,b)-std::min(a,b);\n        if(diff==1||diff==25){auto t=q[i];t.erase(j-1,2);if(all.insert(t).second)q.push_back(t);}}assert(least_word_after_neighbor_letter_pair_removals(s)==*all.begin());++checks;});\n\
    \    W bank;words(\"ab\",4,[&](S s){bank.push_back(s);});for(auto& a:bank)for(auto&\
    \ b:bank){std::size_t best=0;for(std::size_t i=0;i<=a.size();++i)for(std::size_t\
    \ j=i;j<=a.size();++j){\n        for(std::size_t u=0;u<=b.size();++u)for(std::size_t\
    \ v=u;v<=b.size();++v){auto w=a.substr(i,j-i)+b.substr(u,v-u);if(std::equal(w.begin(),w.end(),w.rbegin()))best=std::max(best,w.size());}}\n\
    \        assert(longest_palindrome_by_two_contiguous_factors(a,b)==best);++checks;}\n\
    \    W pat;words(\"ab\",3,[&](S s){if(s.size())pat.push_back(s);});words(\"TF\"\
    ,4,[&](S mask){for(auto& p:pat){std::optional<S> ans;auto n=mask.size()+p.size()-1;\n\
    \        words(\"abc\",int(n),[&](S w){if(w.size()!=n)return;bool good=true;for(std::size_t\
    \ j=0;j<mask.size();++j)if((w.substr(j,p.size())==p)!=(mask[j]=='T'))good=false;\n\
    \            if(good&&(!ans||w<*ans))ans=w;});assert(least_word_for_exact_literal_window_mask(mask,p)==ans);++checks;}});\n\
    \    for(int A=0;A<5;++A)for(int B=0;B<5;++B)for(int C=0;C<5;++C){using V=std::array<int,3>;V\
    \ from{A,B,C};std::map<V,std::size_t> d{{from,0}};std::vector<V> q{from};std::size_t\
    \ best=0;\n        for(std::size_t h=0;h<q.size();++h){auto x=q[h];std::set<int>\
    \ pos;for(int v:x)if(v)pos.insert(v);if(pos.size()<=1){best=d[x];break;}\n   \
    \         auto add=[&](V y){if(d.emplace(y,d[x]+1).second)q.push_back(y);};for(int\
    \ j=0;j<3;++j){auto y=x;if(x[j]){--y[j];add(y);if(j<2){++y[j+1];add(y);}}\n  \
    \              if(x[j]<8){y=x;++y[j];add(y);}}}\n        S s(A,'a');s+=S(B,'b')+S(C,'c');auto\
    \ p=equalize_frequencies_by_deleting_adding_or_promoting(s);assert(p.cost==best);std::set<std::size_t>\
    \ pos;for(auto x:p.target)if(x)pos.insert(x);assert(pos.size()<=1);++checks;}\n\
    }\nint main(){small();edits();std::cout<<checks<<\" independent comparisons\\\
    n\";}\n"
  dependsOn:
  - daily/string/GreedyPartitionAndMirrorPrograms.hpp
  - daily/string/Manacher.hpp
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: tests/sequence_text2_27.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:25:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_27.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_27.cpp
- /library/tests/sequence_text2_27.cpp.html
title: tests/sequence_text2_27.cpp
---
