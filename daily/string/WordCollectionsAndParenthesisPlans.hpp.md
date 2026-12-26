---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/PrimeCombinatorics.hpp
    title: "\u7D20\u6570\u6CD5\u306E\u7D44\u5408\u305B\u30FB\u9806\u5217"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_18.cpp
    title: tests/sequence_text2_18.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_18_samples.cpp
    title: tests/sequence_text2_18_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/WordCollectionsAndParenthesisPlans.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordCollectionsAndParenthesisPlans.hpp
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
    \        return 2*best+1;\n    }\n};\n}\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordCollectionsAndParenthesisPlans.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WordCollectionsAndParenthesisPlans.hpp.html\n\
    #include \"../math/PrimeCombinatorics.hpp\"\n#include <algorithm>\n#include <array>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <optional>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\nnamespace eez::daily {\ninline std::optional<std::string>\
    \ second_word_block_permutation(const std::vector<std::string>& w){\n    if(w.size()<2)return\
    \ {};\n    auto cmp=[&](std::size_t i,std::size_t j){auto& a=w[i];auto& b=w[j];\n\
    \        for(std::size_t k=0;k<a.size()+b.size();++k){auto x=static_cast<unsigned\
    \ char>(k<a.size()?a[k]:b[k-a.size()]);auto y=static_cast<unsigned char>(k<b.size()?b[k]:a[k-b.size()]);if(x!=y)return\
    \ x<y?-1:1;}return 0;};\n    std::vector<std::size_t> ids;std::size_t len=0;bool\
    \ tie=false;for(std::size_t i=0;i<w.size();++i){if(w[i].size()>std::string().max_size()-len)throw\
    \ std::length_error(\"concatenation size\");len+=w[i].size();if(w[i].empty())tie=true;else\
    \ ids.push_back(i);}\n    std::sort(ids.begin(),ids.end(),[&](auto i,auto j){return\
    \ cmp(i,j)<0;});for(std::size_t i=1;i<ids.size();++i)if(!cmp(ids[i-1],ids[i]))tie=true;\n\
    \    auto print=[&](std::size_t split){std::string out;out.reserve(len);for(std::size_t\
    \ i=0;i<ids.size();++i){auto j=i;if(i==split)++j;else if(i&&i-1==split)--j;out+=w[ids[j]];}return\
    \ out;};\n    if(tie)return print(ids.size());\n    auto m=ids.size();auto best=print(m-2);if(m>=3)best=std::min(best,print(m-3));return\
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
    \        return 2*best+1;\n    }\n};\n}\n"
  dependsOn:
  - daily/math/PrimeCombinatorics.hpp
  isVerificationFile: false
  path: daily/string/WordCollectionsAndParenthesisPlans.hpp
  requiredBy:
  - tests/sequence_text2_18_samples.cpp
  - tests/sequence_text2_18.cpp
  timestamp: '2026-12-27 03:10:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/WordCollectionsAndParenthesisPlans.hpp
layout: document
title: "\u8A9E\u306E\u9023\u7D50\u9806\u4F4D\u30FB\u63A5\u982D\u8F9E\u88AB\u8986\u30FB\
  \u62EC\u5F27\u306E\u5BFE\u5FDC"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-second-permuted-block-concatenation"></a>

## 全語を一度ずつつないだ表記の2番目を求める

語の列に対し、全添字順列による連結結果を辞書順に重複込みで並べたときの2番目を求める。

- **API:** `second_word_block_permutation(words)`。空語・同じ語の別添字にも対応。同点なら1番目と同じ語を返す。
- **根拠:** 隣接語を $xy<yx$ で整列して最小を作る。同順がないなら、最小以外の順列は整列交換していく途中で最小列の隣接交換に到達する。離れた2箇所の候補なら、より前を変えた方が大きい。従って最後の2箇所だけを比較する。
- **計算量:** 語数 $M$、最長語長 $L$、総長 $T$ として $O(T+LM\log M)$ 時間、$O(M+T)$ 空間。

<a id="text-rank-concatenations-of-reusable-blocks"></a>

## 辞書から重複可で決めた個数をつなぐ語の順位を指定する

辞書と選択回数、正の順位に対し、復元抽出で選んだ語をつないでできる全表記の中から辞書順で指定順位のものを求める。

- **API:** `ranked_fixed_count_word_concatenation(words,k,rank,cell_cap)`。順位は1始まり。辞書の語は非空。全数より大きい場合は空のoptional。状態表の明示上限あり。
- **根拠:** 辞書語のどの文字まで到達し、何語を終えたかに従って現在の接頭辞の解析数を保つ。次字ごとに残りの全選択方法数を掛け、完成した語を先に、その後に次字の小さい順に数えて順位を下げる。数は元の順位で飽和させる。
- **計算量:** 選択回数 $K$、辞書総長 $T$、出力長 $L$ に対し $O((L+1)(KT+256))$ 時間、$O(KT+L)$ 空間。

<a id="text-maximum-distance-noncrossing-bracket-pairs"></a>

## 対応する括弧位置の値の絶対差総和を最大化する

偶数長の整数列に対し、対応括弧の各位置対で値の差の絶対値を合計したときに最大になる正しい括弧列を求める。

- **API:** `maximize_matched_value_difference(values)`。符号付き64ビット入力。合計得点がuint64を超えれば overflow_error。
- **根拠:** 値の上位半分の和から下位半分の和を引いた値が上界。各位置を上下の2色に分け、スタック先端と異色なら閉じると、常にスタックに1色だけが残る。両色同数なので最終的に空になり、全対が上下をつないで上界に達する。
- **計算量:** $O(N\log N)$ 時間、$O(N)$ 空間。

<a id="text-permute-fixed-bag-to-avoid-palindrome-window"></a>

## 所与の文字在庫を使い切り指定幅の回文を避ける語を数える

語と正の窓幅に対し、文字を全て並べ替えた異なる語のうち、その幅の回文を含まない語の数を求める。

- **API:** `count_palindrome_window_free_permutations(s,k,max_nodes)`。小規模入力向け（長さ63まで、既定探索上限2000万節）。打切りで部分答えを返さず length_error。$k=2$ は「同じ文字を隣接させない並べ替え」（CSES 2421の条件）となるが、その大規模入力向けの高速計数はこのAPIの対象外。
- **根拠:** 同じ字の候補は元添字順だけ許して同じ語を一度にする。新しい字で初めて生じうる禁止窓は末尾の1個だけなので、その回文性を調べて枝を打ち切る。
- **計算量:** 訪問した接頭辞数 $V$ と試した延長数 $E$ に対し $O(NV+KE+N\log N)$ 時間、$O(N)$ 空間。

<a id="text-count-two-equal-halves-successive-digits"></a>

## 同じ桁の前半と1大きい桁の等長な後半の出現を数える

十進語に対し、前半が同じ桁、後半がその1大きい桁である正の偶数長の語について、区間としての出現数と部分列としての埋込み数を求める。

- **API:** `equal_halves_with_successor_digit(s,prime)`。区間数は正確、部分列数は素数法。入力長が法未満である必要がある。
- **根拠:** 区間数は隣り合う適切なrun長の最小値。部分列は前半の最後に採る桁位置を固定する。同じ桁が左に $a$ 個、次の桁が右に $b$ 個なら、選び方は Vandermonde の畳み込みで $\binom{a+b}{a+1}$。
- **計算量:** 素数法 $p$ の入力検査込み $O(N+\sqrt p)$ 時間、$O(N)$ 空間。

<a id="text-fixed-order-digit-writes-maximum"></a>

## 指定順の桁上書きを全て使って最大表記を作る

十進語と書き込む桁の列に対し、各桁を与えられた順に元語の好きな1位置に必ず上書きして得られる最大の表記を求める。

- **API:** `greatest_after_mandatory_decimal_writes(s,digits)`。指示が空ならそのまま。位置の再利用可。
- **根拠:** まず採用しない書込みを無視し、未使用最大桁で左から改善できる位置だけ変える。最後の指示の桁は結果に一つ必須。なければ最後の位置で引き受け、あればその位置で引き受ける。その位置を最終書込み以前の不要指示の書き捨て先にもできる。
- **計算量:** $O(N+M)$ 時間、結果込み $O(N)$ 空間。

<a id="text-binary-prefix-cover-subset-updates"></a>

## 登録語の部分集合が全ての二進路を覆う選び方を数える

二文字アルファベットの語を逐次登録したとき、全ての無限語が少なくとも一つの選択済み語を接頭辞にもつような登録項目の部分集合数を求める。

- **API:** `BinaryPrefixCoverSubsetCounter(mod,a,b); add(s); count()`。同じ語の別登録を区別する。空語の登録可。既定アルファベット A・B。
- **根拠:** 各節で、その節の語を1個以上採る選び方は部分木内の全選び方から全ての節末端語を除く選び方を引いた数。節の語を採らないなら、両子で同時に被覆が必要。登録経路だけを下から更新する。
- **計算量:** 長さ $L$ の追加で $O(L+1)$ 時間、全節数 $V$ に対し $O(V)$ 空間。

<a id="text-minimum-swaps-or-flips-to-dyck"></a>

## 任意交換と単字反転に別料金を付けて括弧を修復する

括弧列と交換・反転の単価に対し、任意の二位置交換または開閉反転で正しい列にする最小費用を求める。

- **API:** `cheapest_dyck_by_swaps_or_flips(s,swap_cost,flip_cost)`。返す交換列の後に反転列を適用する。奇数長は不可能。費用超過は overflow_error。
- **根拠:** 対応を打ち消すと、閉じだけ $C$ 個の後に開きだけ $A$ 個が残る。接頭辞と接尾辞の高さ不足から、閉じ→開きを $\lceil C/2\rceil$ 箇所、逆向きを $\lceil A/2\rceil$ 箇所以上変える必要がある。最初の閉じと最後の開きからそれだけ変えれば達成。反対向きの変更2個は安ければ1交換で代用する。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-median-word-under-adjacent-binary-swaps"></a>

## 二値語群への隣接交換距離の総和を最小にする代表語を選ぶ

同じ長さ・同じ1の個数をもつ二値語の列に対し、全語への隣接交換回数の総和が最小になる代表語を求める。

- **API:** `median_for_adjacent_binary_swaps(words)`。語数は3に限らない。偶数なら各1位置の下側中央値を採る。uint64の合計を超えれば overflow_error。
- **根拠:** 二語の距離は、各 $j$ 番目の1の位置の差の絶対値の和。語群の各 $j$ について中央値を選ぶと総和が最小で、各語の位置が狭義増加なので中央値列も狭義増加し1語として実現できる。
- **計算量:** 語数 $M$、1の個数 $H$、1語長 $N$ に対し $O(MN+HM\log M)$ 時間、$O(N+M(H+1))$ 空間。

<a id="text-query-balanced-subsequence-around-slash"></a>

## 区間内で斜線を挟む等長の1列と2列の最長部分列を求める

1・2・斜線の語と区間に対し、1を同数の2と斜線の左右で選んで作る部分列の最長長を求める。

- **API:** `SlashBalancedSubsequenceIndex(s); longest(l,r)`。斜線単体の長さは1。範囲違反は out_of_range。
- **根拠:** 選ぶ斜線を固定すると左右の1と2の小さい個数だけを採れる。斜線を右へ動かすと左個数は非減少、右個数は非増加。大小が逆転する境界の直前直後で最適値が得られる。
- **計算量:** 構築 $O(N)$ 時間・空間、1照会 $O(\log N)$ 時間。

## 使用例

~~~cpp
#include "daily/string/WordCollectionsAndParenthesisPlans.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(second_word_block_permutation({"a","b","c"})=="acb");
    assert(ranked_fixed_count_word_concatenation({"b","a"},2,3)=="ba");
    assert(maximize_matched_value_difference({3,1,2,4}).score==4);
    assert(count_palindrome_window_free_permutations("aab",2)==1);
    assert(equal_halves_with_successor_digit("1122").subsequences_mod==5);
    assert(greatest_after_mandatory_decimal_writes("191","325")=="593");
    BinaryPrefixCoverSubsetCounter counter; counter.add("A"); assert(counter.add("B")==1);
    assert(cheapest_dyck_by_swaps_or_flips(")(",2,3)->cost==2);
    assert(median_for_adjacent_binary_swaps({"01","10","01"})->total==1);
    assert(SlashBalancedSubsequenceIndex("111/22").longest(0,6)==5);
}
~~~
