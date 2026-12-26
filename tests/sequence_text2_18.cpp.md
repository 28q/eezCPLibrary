---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/PrimeCombinatorics.hpp
    title: "\u7D20\u6570\u6CD5\u306E\u7D44\u5408\u305B\u30FB\u9806\u5217"
  - icon: ':warning:'
    path: daily/string/WordCollectionsAndParenthesisPlans.hpp
    title: "\u8A9E\u306E\u9023\u7D50\u9806\u4F4D\u30FB\u63A5\u982D\u8F9E\u88AB\u8986\
      \u30FB\u62EC\u5F27\u306E\u5BFE\u5FDC"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/WordCollectionsAndParenthesisPlans.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WordCollectionsAndParenthesisPlans.hpp.html\n\
    #line 2 \"daily/math/PrimeCombinatorics.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PrimeCombinatorics.hpp.html\n\
    \n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass PrimeCombinatorics {\n  \
    \  using U = std::uint32_t;\n    using W = std::uint64_t;\n\n    U p_;\n    static\
    \ bool is_prime(U p) {\n        if (p < 2) return false;\n        for (U d = 2;\
    \ d <= p / d; ++d) if (p % d == 0) return false;\n        return true;\n    }\n\
    \n    U mul(U a, U b) const { return W(a) * b % p_; }\n    U power(U a, U e) const\
    \ {\n        U r = 1;\n        for (; e; e >>= 1, a = mul(a, a)) if (e & 1) r\
    \ = mul(r, a);\n        return r;\n    }\n\n    std::vector<U> fact_, inv_fact_;\n\
    \npublic:\n    PrimeCombinatorics(U p, U n) : p_(p) {\n        if (!is_prime(p)\
    \ || n >= p) throw std::invalid_argument(\"need prime p and limit below p\");\n\
    \        if (n >= fact_.max_size()) throw std::length_error(\"factorial table\
    \ too large\");\n        fact_.resize(std::size_t(n) + 1);\n        inv_fact_.resize(fact_.size());\n\
    \        fact_[0] = 1;\n        for (U i = 1; i <= n; ++i) fact_[i] = mul(fact_[i\
    \ - 1], i);\n        inv_fact_[n] = power(fact_[n], p_ - 2);\n        for (U i\
    \ = n; i; --i) inv_fact_[i - 1] = mul(inv_fact_[i], i);\n    }\n\n    U modulus()\
    \ const { return p_; }\n    U limit() const { return static_cast<U>(fact_.size()\
    \ - 1); }\n    U factorial(U n) const {\n        assert(n <= limit());\n     \
    \   return fact_[n];\n    }\n    U inv_factorial(U n) const {\n        assert(n\
    \ <= limit());\n        return inv_fact_[n];\n    }\n    U inverse(U n) const\
    \ {\n        assert(n > 0 && n <= limit());\n        return mul(inv_fact_[n],\
    \ fact_[n - 1]);\n    }\n    U choose(U n, U k) const {\n        assert(n <= limit());\n\
    \        return k <= n ? mul(fact_[n], mul(inv_fact_[k], inv_fact_[n - k])) :\
    \ 0;\n    }\n    U permute(U n, U k) const {\n        assert(n <= limit());\n\
    \        return k <= n ? mul(fact_[n], inv_fact_[n - k]) : 0;\n    }\n    U multi_choose(U\
    \ n, U k) const {\n        if (k == 0) return 1;\n        if (n == 0) return 0;\n\
    \        assert(W(n) + k - 1 <= limit());\n        return choose(static_cast<U>(W(n)\
    \ + k - 1), k);\n    }\n};\n\n}  // namespace eez::daily\n#line 4 \"daily/string/WordCollectionsAndParenthesisPlans.hpp\"\
    \n#include <algorithm>\n#include <array>\n#line 8 \"daily/string/WordCollectionsAndParenthesisPlans.hpp\"\
    \n#include <limits>\n#include <numeric>\n#include <optional>\n#line 12 \"daily/string/WordCollectionsAndParenthesisPlans.hpp\"\
    \n#include <string>\n#include <string_view>\n#include <utility>\n#line 16 \"daily/string/WordCollectionsAndParenthesisPlans.hpp\"\
    \nnamespace eez::daily {\ninline std::optional<std::string> second_word_block_permutation(const\
    \ std::vector<std::string>& w){\n    if(w.size()<2)return {};\n    auto cmp=[&](std::size_t\
    \ i,std::size_t j){auto& a=w[i];auto& b=w[j];\n        for(std::size_t k=0;k<a.size()+b.size();++k){auto\
    \ x=static_cast<unsigned char>(k<a.size()?a[k]:b[k-a.size()]);auto y=static_cast<unsigned\
    \ char>(k<b.size()?b[k]:a[k-b.size()]);if(x!=y)return x<y?-1:1;}return 0;};\n\
    \    std::vector<std::size_t> ids;std::size_t len=0;bool tie=false;for(std::size_t\
    \ i=0;i<w.size();++i){if(w[i].size()>std::string().max_size()-len)throw std::length_error(\"\
    concatenation size\");len+=w[i].size();if(w[i].empty())tie=true;else ids.push_back(i);}\n\
    \    std::sort(ids.begin(),ids.end(),[&](auto i,auto j){return cmp(i,j)<0;});for(std::size_t\
    \ i=1;i<ids.size();++i)if(!cmp(ids[i-1],ids[i]))tie=true;\n    auto print=[&](std::size_t\
    \ split){std::string out;out.reserve(len);for(std::size_t i=0;i<ids.size();++i){auto\
    \ j=i;if(i==split)++j;else if(i&&i-1==split)--j;out+=w[ids[j]];}return out;};\n\
    \    if(tie)return print(ids.size());\n    auto m=ids.size();auto best=print(m-2);if(m>=3)best=std::min(best,print(m-3));return\
    \ best;\n}\ninline std::optional<std::string> ranked_fixed_count_word_concatenation(const\
    \ std::vector<std::string>& words,std::size_t k,\n                           \
    \                                            std::uint64_t rank,std::size_t cell_cap=1'000'000){\n\
    \    using U=std::uint64_t;if(!rank)throw std::invalid_argument(\"rank is one-based\"\
    );\n    if(!k)return rank==1?std::optional<std::string>{\"\"}:std::nullopt;\n\
    \    if(words.empty())return {};\n    std::string flat;std::vector<std::size_t>\
    \ first;std::vector<bool> end;\n    for(auto& w:words){if(w.empty())throw std::invalid_argument(\"\
    empty dictionary fragment\");\n        if(w.size()>cell_cap/k-flat.size())throw\
    \ std::length_error(\"word selection table capacity\");\n        first.push_back(flat.size());flat+=w;end.resize(flat.size());end.back()=true;}\n\
    \    U top=rank;auto add=[&](U a,U b){return b>=top-a?top:a+b;};auto mul=[&](U\
    \ a,U b){return a&&b>top/a?top:a*b;};\n    std::vector<U> power(k+1,1);for(std::size_t\
    \ j=1;j<=k;++j)power[j]=mul(power[j-1],words.size());if(power[k]<rank)return {};\n\
    \    auto span=flat.size();std::vector<U> dp(k*span),nx(dp),done(k+1);done[0]=1;std::string\
    \ out;\n    for(;;){if(done[k]>=rank)return out;rank-=done[k];\n        std::array<U,256>\
    \ counts{};for(std::size_t d=0;d<k;++d){\n            if(done[d])for(auto j:first)dp[d*span+j]=add(dp[d*span+j],done[d]);\n\
    \            for(std::size_t j=0;j<span;++j){auto c=static_cast<unsigned char>(flat[j]);counts[c]=add(counts[c],mul(dp[d*span+j],power[k-1-d]));}}\n\
    \        std::size_t c=0;while(c<256&&rank>counts[c])rank-=counts[c++];if(c==256)throw\
    \ std::logic_error(\"lexical partition\");\n        out+=static_cast<char>(c);std::fill(done.begin(),done.end(),0);std::fill(nx.begin(),nx.end(),0);\n\
    \        for(std::size_t d=0;d<k;++d)for(std::size_t j=0;j<span;++j)if(static_cast<unsigned\
    \ char>(flat[j])==c){auto weight=dp[d*span+j];\n            if(end[j])done[d+1]=add(done[d+1],weight);else\
    \ nx[d*span+j+1]=weight;}\n        dp.swap(nx);}\n}\nstruct MaximumBracketDistance\
    \ {std::uint64_t score;std::string brackets;};\ninline MaximumBracketDistance\
    \ maximize_matched_value_difference(const std::vector<std::int64_t>& values){\n\
    \    auto n=values.size();if(n%2)throw std::invalid_argument(\"even number of\
    \ weights required\");\n    std::vector<std::size_t> ids(n),st;std::iota(ids.begin(),ids.end(),0);std::sort(ids.begin(),ids.end(),[&](auto\
    \ i,auto j){return values[i]!=values[j]?values[i]<values[j]:i<j;});\n    std::vector<bool>\
    \ high(n);for(std::size_t j=n/2;j<n;++j)high[ids[j]]=true;\n    std::string br(n,'(');std::uint64_t\
    \ score=0;for(std::size_t i=0;i<n;++i){\n        if(!st.empty()&&high[st.back()]!=high[i]){auto\
    \ j=st.back();st.pop_back();br[i]=')';using U=std::uint64_t;\n            U delta=U(std::max(values[i],values[j]))-U(std::min(values[i],values[j]));if(score>std::numeric_limits<U>::max()-delta)throw\
    \ std::overflow_error(\"pair score\");score+=delta;}\n        else st.push_back(i);}\n\
    \    return {score,std::move(br)};\n}\ninline std::uint64_t count_palindrome_window_free_permutations(std::string\
    \ s,std::size_t k,std::size_t max_nodes=20'000'000){\n    if(!k)throw std::invalid_argument(\"\
    positive window length\");\n    if(k==1)return s.empty()?1:0;\n    if(s.size()>63)throw\
    \ std::length_error(\"permutation witness depth limit\");\n    std::sort(s.begin(),s.end());std::vector<bool>\
    \ used(s.size());std::string w;w.reserve(s.size());std::uint64_t ans=0;\n    auto\
    \ search=[&](auto&& go)->void{if(!max_nodes)throw std::length_error(\"permutation\
    \ search work limit\");--max_nodes;\n        if(w.size()==s.size()){if(ans==std::numeric_limits<std::uint64_t>::max())throw\
    \ std::overflow_error(\"permutation count\");++ans;return;}\n        for(std::size_t\
    \ j=0;j<s.size();++j)if(!used[j]&&(!j||s[j]!=s[j-1]||used[j-1])){\n          \
    \  w+=s[j];bool bad=w.size()>=k;if(bad)for(std::size_t p=0;p<k/2;++p)if(w[w.size()-k+p]!=w[w.size()-1-p]){bad=false;break;}\n\
    \            if(!bad){used[j]=true;go(go);used[j]=false;}w.pop_back();}};\n  \
    \  search(search);return ans;\n}\nstruct ConsecutiveDigitHalves {std::uint64_t\
    \ substrings;std::uint32_t subsequences_mod;};\ninline ConsecutiveDigitHalves\
    \ equal_halves_with_successor_digit(std::string_view s,std::uint32_t prime=998244353){\n\
    \    if(s.size()>=prime||s.find_first_not_of(\"0123456789\")!=s.npos)throw std::invalid_argument(\"\
    digits and length below the prime required\");\n    PrimeCombinatorics cb(prime,static_cast<std::uint32_t>(s.size()));std::array<std::uint32_t,10>\
    \ pre{},suf{};for(char c:s)++suf[c-'0'];\n    std::uint64_t ways=0,intervals=0;for(char\
    \ c:s){auto d=c-'0';--suf[d];if(d<9){auto a=pre[d],b=suf[d+1];ways=(ways+cb.choose(a+b,a+1))%prime;}++pre[d];}\n\
    \    std::size_t prev=0;int old=-2;for(std::size_t l=0;l<s.size();){auto r=l+1;while(r<s.size()&&s[r]==s[l])++r;int\
    \ d=s[l]-'0';\n        if(d==old+1)intervals+=std::min(prev,r-l);\n        prev=r-l;old=d;l=r;}\n\
    \    return {intervals,static_cast<std::uint32_t>(ways)};\n}\ninline std::string\
    \ greatest_after_mandatory_decimal_writes(std::string s,std::string_view digits){\n\
    \    if(s.find_first_not_of(\"0123456789\")!=s.npos||digits.find_first_not_of(\"\
    0123456789\")!=digits.npos||(!digits.empty()&&s.empty()))throw std::invalid_argument(\"\
    invalid digit sequence\");\n    if(digits.empty())return s;\n    std::array<std::size_t,10>\
    \ supply{};for(char d:digits)++supply[d-'0'];\n    int best=9;for(char& c:s){while(best>=0&&!supply[best])--best;if(best>c-'0'){c=char('0'+best);--supply[best];}}\n\
    \    if(s.find(digits.back())==s.npos)s.back()=digits.back();\n    return s;\n\
    }\nclass BinaryPrefixCoverSubsetCounter {\n    using U=std::uint64_t;struct Node{std::array<std::size_t,2>\
    \ next{};U cover=0,all=1,below=1;};\n    std::uint32_t mod_;std::vector<Node>\
    \ nodes_{1};char a_,b_;\npublic:\n    explicit BinaryPrefixCoverSubsetCounter(std::uint32_t\
    \ mod=998244353,char a='A',char b='B'):mod_(mod),a_(a),b_(b){if(!mod||a==b)throw\
    \ std::invalid_argument(\"distinct binary alphabet and positive modulus required\"\
    );}\n    std::uint32_t count()const{return static_cast<std::uint32_t>(nodes_[0].cover);}\n\
    \    std::uint32_t add(std::string_view s){\n        for(char c:s)if(c!=a_&&c!=b_)throw\
    \ std::invalid_argument(\"symbol outside binary alphabet\");\n        std::vector<std::size_t>\
    \ chain{0};std::size_t v=0;for(char c:s){auto k=c==b_;auto u=nodes_[v].next[k];\n\
    \            if(!u){u=nodes_.size();nodes_.emplace_back();nodes_[v].next[k]=u;}chain.push_back(v=u);}\n\
    \        for(auto j=chain.size();j-- >0;){auto& a=nodes_[chain[j]];a.all=a.all*2%mod_;if(j+1<chain.size())a.below=a.below*2%mod_;\n\
    \            auto x=a.next[0],y=a.next[1];U children=x&&y?nodes_[x].cover*nodes_[y].cover%mod_:0;\n\
    \            a.cover=(a.all+mod_-a.below+children)%mod_;}\n        return count();\n\
    \    }\n};\nstruct RepairDyckBySwapOrFlip {std::uint64_t cost;std::vector<std::pair<std::size_t,std::size_t>>\
    \ swaps;std::vector<std::size_t> flips;std::string word;};\ninline std::optional<RepairDyckBySwapOrFlip>\
    \ cheapest_dyck_by_swaps_or_flips(std::string s,std::uint32_t swap_cost,std::uint32_t\
    \ flip_cost){\n    if(s.find_first_not_of(\"()\")!=s.npos)throw std::invalid_argument(\"\
    bracket text required\");\n    if(s.size()%2)return {};\n    std::vector<std::size_t>\
    \ clos,opens;for(std::size_t i=0;i<s.size();++i){if(s[i]=='(')opens.push_back(i);else\
    \ if(!opens.empty())opens.pop_back();else clos.push_back(i);}\n    clos.resize((clos.size()+1)/2);std::reverse(opens.begin(),opens.end());opens.resize((opens.size()+1)/2);\n\
    \    RepairDyckBySwapOrFlip out{};const auto pairs=swap_cost<2*std::uint64_t(flip_cost)?std::min(clos.size(),opens.size()):0;\n\
    \    auto pay=[&](std::uint64_t x){if(out.cost>std::numeric_limits<std::uint64_t>::max()-x)throw\
    \ std::overflow_error(\"repair cost\");out.cost+=x;};\n    for(std::size_t i=0;i<pairs;++i){out.swaps.emplace_back(clos[i],opens[i]);pay(swap_cost);std::swap(s[clos[i]],s[opens[i]]);}\n\
    \    for(auto* v:{&clos,&opens})for(std::size_t i=pairs;i<v->size();++i){auto\
    \ j=(*v)[i];out.flips.push_back(j);pay(flip_cost);s[j]=s[j]=='('?')':'(';}\n \
    \   out.word=std::move(s);return out;\n}\nstruct BinarySwapMedian {std::uint64_t\
    \ total;std::string center;};\ninline std::optional<BinarySwapMedian> median_for_adjacent_binary_swaps(const\
    \ std::vector<std::string>& words){\n    if(words.empty())return BinarySwapMedian{0,{}};\n\
    \    std::size_t n=words.front().size();std::vector<std::vector<std::size_t>>\
    \ pos;for(auto& w:words){\n        if(w.find_first_not_of(\"01\")!=w.npos)throw\
    \ std::invalid_argument(\"binary word required\");\n        if(w.size()!=n)return\
    \ {};\n        std::vector<std::size_t> p;for(std::size_t i=0;i<n;++i)if(w[i]=='1')p.push_back(i);\n\
    \        if(!pos.empty()&&p.size()!=pos.front().size())return {};\n        pos.push_back(std::move(p));}\n\
    \    std::string center(n,'0');std::uint64_t cost=0;std::vector<std::size_t> v(words.size());for(std::size_t\
    \ j=0;j<pos.front().size();++j){\n        for(std::size_t i=0;i<v.size();++i)v[i]=pos[i][j];\n\
    \        std::sort(v.begin(),v.end());auto m=v[(v.size()-1)/2];center[m]='1';\n\
    \        for(auto x:v){auto t=std::max(x,m)-std::min(x,m);if(t>std::numeric_limits<std::uint64_t>::max()-cost)throw\
    \ std::overflow_error(\"median distance\");cost+=t;}}\n    return BinarySwapMedian{cost,std::move(center)};\n\
    }\nclass SlashBalancedSubsequenceIndex {\n    std::vector<std::size_t> ones_,twos_,slashes_;\n\
    public:\n    explicit SlashBalancedSubsequenceIndex(std::string_view s):ones_(s.size()+1),twos_(s.size()+1){\n\
    \        for(std::size_t i=0;i<s.size();++i){char c=s[i];if(c!='1'&&c!='2'&&c!='/')throw\
    \ std::invalid_argument(\"1/2/slash required\");\n            ones_[i+1]=ones_[i]+(c=='1');twos_[i+1]=twos_[i]+(c=='2');if(c=='/')slashes_.push_back(i);}}\n\
    \    std::size_t longest(std::size_t l,std::size_t r)const{\n        if(l>r||r>=ones_.size())throw\
    \ std::out_of_range(\"slash interval\");\n        auto a=std::lower_bound(slashes_.begin(),slashes_.end(),l),b=std::lower_bound(a,slashes_.end(),r);\n\
    \        if(a==b)return 0;\n        auto lower=[&](auto j){return ones_[j]-ones_[l];};auto\
    \ upper=[&](auto j){return twos_[r]-twos_[j+1];};\n        auto mid=std::partition_point(a,b,[&](auto\
    \ j){return lower(j)<upper(j);});\n        std::size_t best=0;if(mid!=b)best=std::min(lower(*mid),upper(*mid));if(mid!=a){--mid;best=std::max(best,std::min(lower(*mid),upper(*mid)));}\n\
    \        return 2*best+1;\n    }\n};\n}\n#line 3 \"tests/sequence_text2_18.cpp\"\
    \n#include <iostream>\n#include <queue>\n#include <random>\n#include <set>\nusing\
    \ namespace eez::daily;using S=std::string;using W=std::vector<S>;using U=std::uint64_t;static\
    \ std::size_t tests;\ntemplate<class F>static void words(const S&a,int n,F f,S\
    \ s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\nstatic bool valid(const S&\
    \ s){int h=0;for(char c:s){h+=c=='('?1:-1;if(h<0)return false;}return !h;}\nstatic\
    \ void rank(){\n    std::mt19937 rng(6723);W bank{\"\",\"a\",\"b\",\"ab\",\"ba\"\
    ,\"aa\",\"abb\",\"ababa\",\"aba\",\"abab\"};\n    for(int z=0;z<2500;++z){W w;for(unsigned\
    \ n=rng()%7;n--;)w.push_back(bank[rng()%bank.size()]);std::vector<std::size_t>\
    \ ids(w.size());std::iota(ids.begin(),ids.end(),0);\n        W all;do{S s;for(auto\
    \ i:ids)s+=w[i];all.push_back(std::move(s));}while(std::next_permutation(ids.begin(),ids.end()));std::sort(all.begin(),all.end());\n\
    \        auto p=second_word_block_permutation(w);assert(bool(p)==(w.size()>=2));if(p)assert(*p==all[1]);++tests;}\n\
    \    for(int z=0;z<500;++z){W a;for(unsigned n=1+rng()%4;n--;)a.push_back(bank[1+rng()%(bank.size()-1)]);\n\
    \        unsigned k=rng()%5;W all{\"\"};for(unsigned t=0;t<k;++t){W next;for(auto&\
    \ s:all)for(auto& v:a)next.push_back(s+v);all=std::move(next);}\n        std::sort(all.begin(),all.end());for(std::size_t\
    \ i=1;i<=all.size()+1;++i){auto p=ranked_fixed_count_word_concatenation(a,k,i);assert(bool(p)==(i<=all.size()));if(p)assert(*p==all[i-1]);++tests;}}\n\
    \    assert(ranked_fixed_count_word_concatenation({\"a\",\"a\"},65,std::numeric_limits<U>::max())==S(65,'a'));\n\
    }\nstatic void brackets(){\n    std::mt19937 rng(6488);for(int z=0;z<400;++z){\n\
    \        int n=int(rng()%5)*2;std::vector<std::int64_t>a(n);for(auto& x:a)x=int(rng()%20)-10;\n\
    \        std::int64_t best=0;auto score=[&](const S& s){std::int64_t val=0;std::vector<int>\
    \ st;for(int j=0;j<n;++j){if(s[j]=='(')st.push_back(j);else{val+=std::abs(a[st.back()]-a[j]);st.pop_back();}}return\
    \ val;};\n        words(\"()\",n,[&](auto s){if(int(s.size())==n&&valid(s))best=std::max(best,score(s));});\n\
    \        auto p=maximize_matched_value_difference(a);assert(valid(p.brackets)&&p.score==U(best)&&score(p.brackets)==best);++tests;}\n\
    \    words(\"()\",6,[](auto s){for(unsigned A=0;A<4;++A)for(unsigned B=0;B<4;++B){\n\
    \        auto n=s.size();unsigned lim=1u<<n,init=0;for(std::size_t j=0;j<n;++j)init|=unsigned(s[j]=='(')<<j;\n\
    \        std::vector<U> cost(lim,9999);cost[init]=0;using Edge=std::pair<U,unsigned>;std::priority_queue<Edge,std::vector<Edge>,std::greater<Edge>>\
    \ q;q.emplace(0,init);std::optional<U> best;\n        while(!q.empty()){auto [c,m]=q.top();q.pop();if(c!=cost[m])continue;S\
    \ cur(n,')');for(std::size_t j=0;j<n;++j)if(m>>j&1)cur[j]='(';\n            if(valid(cur)){best=c;break;}auto\
    \ relax=[&](unsigned t,U newc){if(cost[t]>newc){cost[t]=newc;q.emplace(newc,t);}};\n\
    \            for(std::size_t j=0;j<n;++j){relax(m^(1u<<j),c+B);for(std::size_t\
    \ l=0;l<j;++l)if(cur[j]!=cur[l])relax(m^(1u<<j)^(1u<<l),c+A);}}\n        auto\
    \ p=cheapest_dyck_by_swaps_or_flips(s,A,B);assert(bool(p)==bool(best));if(p){auto\
    \ t=s;for(auto [i,j]:p->swaps)std::swap(t[i],t[j]);for(auto i:p->flips)t[i]=t[i]=='('?')':'(';\n\
    \            assert(valid(t)&&t==p->word&&p->cost==*best&&p->swaps.size()*A+p->flips.size()*B==*best);}++tests;}});\n\
    }\nstatic void words_count(){\n    words(\"abc\",6,[](auto s){S t=s;std::sort(t.begin(),t.end());for(std::size_t\
    \ k=1;k<=s.size()+1;++k){U count=0;do{bool ok=true;\n        for(std::size_t j=0;j+k<=t.size();++j){auto\
    \ w=t.substr(j,k);if(std::equal(w.begin(),w.end(),w.rbegin()))ok=false;}count+=ok;\n\
    \        }while(std::next_permutation(t.begin(),t.end()));assert(count_palindrome_window_free_permutations(s,k)==count);++tests;}});\n\
    \    std::mt19937 rng(234);for(int z=0;z<3000;++z){S s;for(unsigned j=0,n=rng()%11;j<n;++j)s+=char('0'+rng()%4);\n\
    \        auto good=[](const S& w){if(w.empty()||w.size()%2)return false;auto h=w.size()/2;return\
    \ w[h]==w[0]+1&&w.substr(0,h)==S(h,w[0])&&w.substr(h)==S(h,w[h]);};\n        U\
    \ a=0,b=0;for(std::size_t i=0;i<s.size();++i)for(std::size_t j=i+1;j<=s.size();++j)a+=good(s.substr(i,j-i));\n\
    \        for(unsigned m=1;m<(1u<<s.size());++m){S w;for(std::size_t j=0;j<s.size();++j)if(m>>j&1)w+=s[j];b+=good(w);}\n\
    \        auto ans=equal_halves_with_successor_digit(s,101);assert(ans.substrings==a&&ans.subsequences_mod==b%101);++tests;}\n\
    \    W all;words(\"012\",3,[&](auto s){all.push_back(s);});for(auto& s:all)if(!s.empty())for(auto&\
    \ t:all){\n        std::set<S> states{s};for(char c:t){std::set<S> nx;for(auto&\
    \ w:states)for(std::size_t j=0;j<w.size();++j){auto v=w;v[j]=c;nx.insert(v);}states=std::move(nx);}assert(greatest_after_mandatory_decimal_writes(s,t)==*states.rbegin());++tests;}\n\
    \    W bank;words(\"AB\",3,[&](auto s){bank.push_back(s);});for(int z=0;z<400;++z){BinaryPrefixCoverSubsetCounter\
    \ v(101);W a;\n        for(unsigned q=0;q<8;++q){a.push_back(bank[rng()%bank.size()]);unsigned\
    \ count=0;\n            for(unsigned m=0;m<(1u<<a.size());++m){bool ok=true;for(auto&\
    \ w:bank)if(w.size()==3){bool covered=false;for(std::size_t j=0;j<a.size();++j)if((m>>j&1)&&w.starts_with(a[j]))covered=true;if(!covered){ok=false;break;}}count+=ok;}\n\
    \            assert(v.add(a.back())==count%101);++tests;}}\n}\nstatic void alignment(){\n\
    \    std::mt19937 rng(199);for(int z=0;z<1800;++z){unsigned n=rng()%8;W a;std::size_t\
    \ ones=rng()%(n+1);S seed(ones,'1');seed+=S(n-ones,'0');\n        for(unsigned\
    \ c=1+rng()%7;c--;){std::shuffle(seed.begin(),seed.end(),rng);a.push_back(seed);}\n\
    \        std::optional<U> best;auto score=[&](const S& s){U sum=0;for(auto& t:a){int\
    \ excess=0;for(std::size_t i=0;i<s.size();++i){excess+=(s[i]=='1')-(t[i]=='1');sum+=std::abs(excess);}}return\
    \ sum;};\n        words(\"01\",int(n),[&](auto s){if(s.size()==n&&std::size_t(std::count(s.begin(),s.end(),'1'))==ones){auto\
    \ v=score(s);if(!best||v<*best)best=v;}});\n        auto ans=median_for_adjacent_binary_swaps(a);assert(ans&&ans->total==*best&&score(ans->center)==*best);++tests;}\n\
    \    words(\"12/\",5,[](auto s){SlashBalancedSubsequenceIndex index(s);for(std::size_t\
    \ l=0;l<=s.size();++l)for(std::size_t r=l;r<=s.size();++r){std::size_t best=0;\n\
    \        for(unsigned m=0;m<(1u<<(r-l));++m){S w;for(std::size_t j=l;j<r;++j)if(m>>(j-l)&1)w+=s[j];if(w.size()%2&&w==S(w.size()/2,'1')+\"\
    /\"+S(w.size()/2,'2'))best=std::max(best,w.size());}\n        assert(index.longest(l,r)==best);++tests;}});\n\
    }\nint main(){rank();brackets();words_count();alignment();std::cout<<tests<<\"\
    \ independent comparisons\\n\";}\n"
  code: "#include \"../daily/string/WordCollectionsAndParenthesisPlans.hpp\"\n#include\
    \ <cassert>\n#include <iostream>\n#include <queue>\n#include <random>\n#include\
    \ <set>\nusing namespace eez::daily;using S=std::string;using W=std::vector<S>;using\
    \ U=std::uint64_t;static std::size_t tests;\ntemplate<class F>static void words(const\
    \ S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\nstatic bool\
    \ valid(const S& s){int h=0;for(char c:s){h+=c=='('?1:-1;if(h<0)return false;}return\
    \ !h;}\nstatic void rank(){\n    std::mt19937 rng(6723);W bank{\"\",\"a\",\"b\"\
    ,\"ab\",\"ba\",\"aa\",\"abb\",\"ababa\",\"aba\",\"abab\"};\n    for(int z=0;z<2500;++z){W\
    \ w;for(unsigned n=rng()%7;n--;)w.push_back(bank[rng()%bank.size()]);std::vector<std::size_t>\
    \ ids(w.size());std::iota(ids.begin(),ids.end(),0);\n        W all;do{S s;for(auto\
    \ i:ids)s+=w[i];all.push_back(std::move(s));}while(std::next_permutation(ids.begin(),ids.end()));std::sort(all.begin(),all.end());\n\
    \        auto p=second_word_block_permutation(w);assert(bool(p)==(w.size()>=2));if(p)assert(*p==all[1]);++tests;}\n\
    \    for(int z=0;z<500;++z){W a;for(unsigned n=1+rng()%4;n--;)a.push_back(bank[1+rng()%(bank.size()-1)]);\n\
    \        unsigned k=rng()%5;W all{\"\"};for(unsigned t=0;t<k;++t){W next;for(auto&\
    \ s:all)for(auto& v:a)next.push_back(s+v);all=std::move(next);}\n        std::sort(all.begin(),all.end());for(std::size_t\
    \ i=1;i<=all.size()+1;++i){auto p=ranked_fixed_count_word_concatenation(a,k,i);assert(bool(p)==(i<=all.size()));if(p)assert(*p==all[i-1]);++tests;}}\n\
    \    assert(ranked_fixed_count_word_concatenation({\"a\",\"a\"},65,std::numeric_limits<U>::max())==S(65,'a'));\n\
    }\nstatic void brackets(){\n    std::mt19937 rng(6488);for(int z=0;z<400;++z){\n\
    \        int n=int(rng()%5)*2;std::vector<std::int64_t>a(n);for(auto& x:a)x=int(rng()%20)-10;\n\
    \        std::int64_t best=0;auto score=[&](const S& s){std::int64_t val=0;std::vector<int>\
    \ st;for(int j=0;j<n;++j){if(s[j]=='(')st.push_back(j);else{val+=std::abs(a[st.back()]-a[j]);st.pop_back();}}return\
    \ val;};\n        words(\"()\",n,[&](auto s){if(int(s.size())==n&&valid(s))best=std::max(best,score(s));});\n\
    \        auto p=maximize_matched_value_difference(a);assert(valid(p.brackets)&&p.score==U(best)&&score(p.brackets)==best);++tests;}\n\
    \    words(\"()\",6,[](auto s){for(unsigned A=0;A<4;++A)for(unsigned B=0;B<4;++B){\n\
    \        auto n=s.size();unsigned lim=1u<<n,init=0;for(std::size_t j=0;j<n;++j)init|=unsigned(s[j]=='(')<<j;\n\
    \        std::vector<U> cost(lim,9999);cost[init]=0;using Edge=std::pair<U,unsigned>;std::priority_queue<Edge,std::vector<Edge>,std::greater<Edge>>\
    \ q;q.emplace(0,init);std::optional<U> best;\n        while(!q.empty()){auto [c,m]=q.top();q.pop();if(c!=cost[m])continue;S\
    \ cur(n,')');for(std::size_t j=0;j<n;++j)if(m>>j&1)cur[j]='(';\n            if(valid(cur)){best=c;break;}auto\
    \ relax=[&](unsigned t,U newc){if(cost[t]>newc){cost[t]=newc;q.emplace(newc,t);}};\n\
    \            for(std::size_t j=0;j<n;++j){relax(m^(1u<<j),c+B);for(std::size_t\
    \ l=0;l<j;++l)if(cur[j]!=cur[l])relax(m^(1u<<j)^(1u<<l),c+A);}}\n        auto\
    \ p=cheapest_dyck_by_swaps_or_flips(s,A,B);assert(bool(p)==bool(best));if(p){auto\
    \ t=s;for(auto [i,j]:p->swaps)std::swap(t[i],t[j]);for(auto i:p->flips)t[i]=t[i]=='('?')':'(';\n\
    \            assert(valid(t)&&t==p->word&&p->cost==*best&&p->swaps.size()*A+p->flips.size()*B==*best);}++tests;}});\n\
    }\nstatic void words_count(){\n    words(\"abc\",6,[](auto s){S t=s;std::sort(t.begin(),t.end());for(std::size_t\
    \ k=1;k<=s.size()+1;++k){U count=0;do{bool ok=true;\n        for(std::size_t j=0;j+k<=t.size();++j){auto\
    \ w=t.substr(j,k);if(std::equal(w.begin(),w.end(),w.rbegin()))ok=false;}count+=ok;\n\
    \        }while(std::next_permutation(t.begin(),t.end()));assert(count_palindrome_window_free_permutations(s,k)==count);++tests;}});\n\
    \    std::mt19937 rng(234);for(int z=0;z<3000;++z){S s;for(unsigned j=0,n=rng()%11;j<n;++j)s+=char('0'+rng()%4);\n\
    \        auto good=[](const S& w){if(w.empty()||w.size()%2)return false;auto h=w.size()/2;return\
    \ w[h]==w[0]+1&&w.substr(0,h)==S(h,w[0])&&w.substr(h)==S(h,w[h]);};\n        U\
    \ a=0,b=0;for(std::size_t i=0;i<s.size();++i)for(std::size_t j=i+1;j<=s.size();++j)a+=good(s.substr(i,j-i));\n\
    \        for(unsigned m=1;m<(1u<<s.size());++m){S w;for(std::size_t j=0;j<s.size();++j)if(m>>j&1)w+=s[j];b+=good(w);}\n\
    \        auto ans=equal_halves_with_successor_digit(s,101);assert(ans.substrings==a&&ans.subsequences_mod==b%101);++tests;}\n\
    \    W all;words(\"012\",3,[&](auto s){all.push_back(s);});for(auto& s:all)if(!s.empty())for(auto&\
    \ t:all){\n        std::set<S> states{s};for(char c:t){std::set<S> nx;for(auto&\
    \ w:states)for(std::size_t j=0;j<w.size();++j){auto v=w;v[j]=c;nx.insert(v);}states=std::move(nx);}assert(greatest_after_mandatory_decimal_writes(s,t)==*states.rbegin());++tests;}\n\
    \    W bank;words(\"AB\",3,[&](auto s){bank.push_back(s);});for(int z=0;z<400;++z){BinaryPrefixCoverSubsetCounter\
    \ v(101);W a;\n        for(unsigned q=0;q<8;++q){a.push_back(bank[rng()%bank.size()]);unsigned\
    \ count=0;\n            for(unsigned m=0;m<(1u<<a.size());++m){bool ok=true;for(auto&\
    \ w:bank)if(w.size()==3){bool covered=false;for(std::size_t j=0;j<a.size();++j)if((m>>j&1)&&w.starts_with(a[j]))covered=true;if(!covered){ok=false;break;}}count+=ok;}\n\
    \            assert(v.add(a.back())==count%101);++tests;}}\n}\nstatic void alignment(){\n\
    \    std::mt19937 rng(199);for(int z=0;z<1800;++z){unsigned n=rng()%8;W a;std::size_t\
    \ ones=rng()%(n+1);S seed(ones,'1');seed+=S(n-ones,'0');\n        for(unsigned\
    \ c=1+rng()%7;c--;){std::shuffle(seed.begin(),seed.end(),rng);a.push_back(seed);}\n\
    \        std::optional<U> best;auto score=[&](const S& s){U sum=0;for(auto& t:a){int\
    \ excess=0;for(std::size_t i=0;i<s.size();++i){excess+=(s[i]=='1')-(t[i]=='1');sum+=std::abs(excess);}}return\
    \ sum;};\n        words(\"01\",int(n),[&](auto s){if(s.size()==n&&std::size_t(std::count(s.begin(),s.end(),'1'))==ones){auto\
    \ v=score(s);if(!best||v<*best)best=v;}});\n        auto ans=median_for_adjacent_binary_swaps(a);assert(ans&&ans->total==*best&&score(ans->center)==*best);++tests;}\n\
    \    words(\"12/\",5,[](auto s){SlashBalancedSubsequenceIndex index(s);for(std::size_t\
    \ l=0;l<=s.size();++l)for(std::size_t r=l;r<=s.size();++r){std::size_t best=0;\n\
    \        for(unsigned m=0;m<(1u<<(r-l));++m){S w;for(std::size_t j=l;j<r;++j)if(m>>(j-l)&1)w+=s[j];if(w.size()%2&&w==S(w.size()/2,'1')+\"\
    /\"+S(w.size()/2,'2'))best=std::max(best,w.size());}\n        assert(index.longest(l,r)==best);++tests;}});\n\
    }\nint main(){rank();brackets();words_count();alignment();std::cout<<tests<<\"\
    \ independent comparisons\\n\";}\n"
  dependsOn:
  - daily/string/WordCollectionsAndParenthesisPlans.hpp
  - daily/math/PrimeCombinatorics.hpp
  isVerificationFile: false
  path: tests/sequence_text2_18.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:10:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_18.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_18.cpp
- /library/tests/sequence_text2_18.cpp.html
title: tests/sequence_text2_18.cpp
---
