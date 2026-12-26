---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/AhoCorasick.hpp
    title: "\u8907\u6570\u30D1\u30BF\u30FC\u30F3\u306E\u7167\u5408\uFF08Aho\u2013\
      Corasick\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_25.cpp
    title: tests/sequence_text2_25.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_25_samples.cpp
    title: tests/sequence_text2_25_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/WordProgramEditPlans.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordProgramEditPlans.hpp
  bundledCode: "#line 2 \"daily/string/WordProgramEditPlans.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WordProgramEditPlans.hpp.html\n\
    #line 2 \"daily/string/AhoCorasick.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/AhoCorasick.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct LowercaseAlphabet {\n    int operator()(char c) const { return c\
    \ >= 'a' && c <= 'z' ? c - 'a' : -1; }\n};\n\ntemplate<std::size_t Sigma = 26,\
    \ class Alphabet = LowercaseAlphabet>\nclass AhoCorasick {\n    static_assert(Sigma\
    \ > 0);\n    using Size = std::size_t;\n    static constexpr auto none = std::numeric_limits<Size>::max();\n\
    \    struct Node {\n        std::array<int, Sigma> next{};\n        int parent\
    \ = 0, failure = 0, output = -1;\n        Size ids = none;\n    };\n    Alphabet\
    \ alphabet_;\n    std::vector<Node> nodes_{1};\n    std::vector<int> terminals_,\
    \ bfs_{0};\n    std::vector<Size> lengths_, next_id_;\n\n    void check(int v)\
    \ const {\n        if (v < 0 || v >= states()) throw std::out_of_range(\"automaton\
    \ state\");\n    }\n    Size letter(char c) const {\n        auto x = static_cast<Size>(alphabet_(c));\n\
    \        if (x >= Sigma) throw std::invalid_argument(\"character outside alphabet\"\
    );\n        return x;\n    }\n\npublic:\n    template<class Dict>\n    explicit\
    \ AhoCorasick(const Dict& patterns, Alphabet alphabet = {}) : alphabet_(std::move(alphabet))\
    \ {\n        for (const std::string_view p : patterns) {\n            int v =\
    \ 0;\n            for (char c : p) {\n                const auto x = letter(c);\n\
    \                if (!nodes_[v].next[x]) {\n                    if (nodes_.size()\
    \ >= Size(std::numeric_limits<int>::max()))\n                        throw std::length_error(\"\
    too many automaton states\");\n                    nodes_[v].next[x] = states();\n\
    \                    nodes_.emplace_back();\n                    nodes_.back().parent\
    \ = v;\n                }\n                v = nodes_[v].next[x];\n          \
    \  }\n            next_id_.push_back(nodes_[v].ids);\n            nodes_[v].ids\
    \ = terminals_.size();\n            terminals_.push_back(v);\n            lengths_.push_back(p.size());\n\
    \        }\n        for (int u : nodes_[0].next) if (u) bfs_.push_back(u);\n \
    \       for (Size i = 1; i < bfs_.size(); ++i) {\n            const auto v = bfs_[i],\
    \ f = nodes_[v].failure;\n            nodes_[v].output = nodes_[f].ids == none\
    \ ? nodes_[f].output : f;\n            for (Size x = 0; x < Sigma; ++x) {\n  \
    \              const int u = nodes_[v].next[x], w = nodes_[f].next[x];\n     \
    \           if (!u) nodes_[v].next[x] = w;\n                else {\n         \
    \           nodes_[u].failure = w;\n                    bfs_.push_back(u);\n \
    \               }\n            }\n        }\n    }\n\n    int states() const {\
    \ return static_cast<int>(nodes_.size()); }\n    int advance(int v, char c) const\
    \ { check(v); return nodes_[v].next[letter(c)]; }\n    int parent(int v) const\
    \ { check(v); return nodes_[v].parent; }\n    int failure(int v) const { check(v);\
    \ return nodes_[v].failure; }\n    int terminal_state(Size id) const { return\
    \ terminals_.at(id); }\n    const std::vector<int>& bfs_order() const { return\
    \ bfs_; }\n\n    template<class Visit>\n    void for_each_output(int v, Visit&&\
    \ visit) const {\n        check(v);\n        for (; v >= 0; v = nodes_[v].output)\n\
    \            for (auto id = nodes_[v].ids; id != none; id = next_id_[id]) visit(id);\n\
    \    }\n\n    template<class Visit>\n    void for_each_match(std::string_view\
    \ text, Visit&& visit) const {\n        int v = 0;\n        Size r = 0;\n    \
    \    auto output = [&](Size id) { visit(id, r - lengths_[id], r); };\n       \
    \ for_each_output(v, output);\n        for (char c : text) {\n            ++r;\n\
    \            v = advance(v, c);\n            for_each_output(v, output);\n   \
    \     }\n    }\n\n    std::vector<Size> occurrence_counts(std::string_view text)\
    \ const {\n        std::vector<Size> sum(nodes_.size());\n        int v = 0;\n\
    \        ++sum[0];\n        for (char c : text) {\n            v = advance(v,\
    \ c);\n            ++sum[v];\n        }\n        for (Size i = bfs_.size(); i\
    \ > 1; --i) {\n            const auto u = bfs_[i - 1];\n            sum[nodes_[u].failure]\
    \ += sum[u];\n        }\n        std::vector<Size> out;\n        out.reserve(terminals_.size());\n\
    \        for (int u : terminals_) out.push_back(sum[u]);\n        return out;\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 4 \"daily/string/WordProgramEditPlans.hpp\"\
    \n#include <algorithm>\n#line 6 \"daily/string/WordProgramEditPlans.hpp\"\n#include\
    \ <bit>\n#line 8 \"daily/string/WordProgramEditPlans.hpp\"\n#include <cstdint>\n\
    #line 10 \"daily/string/WordProgramEditPlans.hpp\"\n#include <optional>\n#line\
    \ 12 \"daily/string/WordProgramEditPlans.hpp\"\n#include <string>\n#line 16 \"\
    daily/string/WordProgramEditPlans.hpp\"\nnamespace eez::daily {\ninline std::vector<unsigned>\
    \ binary_factor_universality_of_concats(const std::vector<std::string>& seeds,const\
    \ std::vector<std::pair<std::size_t,std::size_t>>& joins,unsigned maximum_width=19){\n\
    \    using U=std::uint64_t;if(maximum_width>23)throw std::invalid_argument(\"\
    maximum index width 23\");\n    std::size_t T=0;for(auto& s:seeds){if(s.find_first_not_of(\"\
    01\")!=s.npos)throw std::invalid_argument(\"binary words\");\n        if(s.size()>std::numeric_limits<std::size_t>::max()-T)throw\
    \ std::length_error(\"seed length\");\n        T+=s.size();}\n    unsigned k=0;while(true){auto\
    \ width=k+1;std::size_t target=std::size_t{1}<<width;\n        if(T<target&&(!k||joins.size()<=(target-1-T)/k))break;\n\
    \        if(k==maximum_width)throw std::length_error(\"factor universality width\
    \ bound exceeds cap\");\n        ++k;}\n    struct Node{std::vector<U> mask;std::string\
    \ head,tail;};std::vector<Node> nodes;auto mask_size=(std::size_t{1}<<(k+1))/64+1;\n\
    \    auto mark=[&](Node& v,std::string_view s){for(std::size_t i=0;i<s.size();++i){std::size_t\
    \ x=1;for(unsigned j=0;j<k&&j<s.size()-i;++j){\n            x=x*2+(s[i+j]-'0');v.mask[x/64]|=U{1}<<(x%64);}}};\n\
    \    auto ends=[&](Node& v,const std::string& first,const std::string& last){v.head=first.substr(0,k);v.tail=last.substr(last.size()>k?last.size()-k:0);};\n\
    \    for(auto& s:seeds){Node v;v.mask.resize(mask_size);mark(v,s);ends(v,s,s);nodes.push_back(std::move(v));}\n\
    \    std::vector<unsigned> ans;for(auto [a,b]:joins){if(a>=nodes.size()||b>=nodes.size())throw\
    \ std::out_of_range(\"concat parent\");\n        Node v;auto& p=nodes[a];auto&\
    \ q=nodes[b];v.mask=p.mask;for(std::size_t i=0;i<mask_size;++i)v.mask[i]|=q.mask[i];\n\
    \        mark(v,p.tail+q.head);ends(v,p.head+q.head,p.tail+q.tail);unsigned lvl=0;\n\
    \        for(unsigned j=1;j<=k;++j){bool ok=true;auto start=std::size_t{1}<<j,finish=start*2;\n\
    \            for(auto x=start;x<finish;){auto next=std::min(finish,(x/64+1)*64);auto\
    \ count=next-x;U bits=(count==64?~U{0}:((U{1}<<count)-1)<<(x%64));\n         \
    \       if((v.mask[x/64]&bits)!=bits){ok=false;break;}x=next;}if(!ok)break;lvl=j;}ans.push_back(lvl);nodes.push_back(std::move(v));}\n\
    \    return ans;\n}\ninline std::optional<std::size_t> minimum_skipped_keys_for_stack_output(std::string_view\
    \ keys,std::string_view target){\n    auto n=keys.size();std::vector<std::size_t>\
    \ mate(n,n),stack;\n    for(std::size_t i=0;i<n;++i){if(keys[i]=='.'){if(!stack.empty()){mate[stack.back()]=i;stack.pop_back();}}else\
    \ if(keys[i]>='a'&&keys[i]<='z')stack.push_back(i);else throw std::invalid_argument(\"\
    keys\");}\n    for(auto c:target)if(c<'a'||c>'z')throw std::invalid_argument(\"\
    target\");\n    if(target.size()>n)return {};\n    auto inf=n+1;std::vector<std::size_t>\
    \ cur(n+1,inf),next(n+1,inf);cur[0]=0;\n    for(std::size_t j=0;;++j){std::fill(next.begin(),next.end(),inf);for(std::size_t\
    \ i=0;i<n;++i)if(cur[i]<inf){\n            cur[i+1]=std::min(cur[i+1],cur[i]+1);if(mate[i]<n)cur[mate[i]+1]=std::min(cur[mate[i]+1],cur[i]);\n\
    \            if(j<target.size()&&keys[i]==target[j])next[i+1]=std::min(next[i+1],cur[i]);}\n\
    \        if(j==target.size())return cur[n]==inf?std::nullopt:std::optional<std::size_t>{cur[n]};\n\
    \        cur.swap(next);}\n}\ninline std::uint32_t count_deque_builds_with_prefix(std::string_view\
    \ s,std::string_view t,std::uint32_t mod=998244353){\n    if(!mod)throw std::invalid_argument(\"\
    positive modulus\");\n    auto n=s.size(),m=t.size();if(m>n)return 0;\n    std::vector<std::uint32_t>\
    \ dp(n+1,1%mod),next(n+1);std::uint64_t ans=m?0:1%mod;\n    for(std::size_t k=1;k<=n;++k){for(std::size_t\
    \ l=0;l<=n-k;++l){auto r=l+k-1;std::uint64_t v=0;\n            if(l>=m||s[k-1]==t[l])v+=dp[l+1];\n\
    \            if(r>=m||s[k-1]==t[r])v+=dp[l];\n            next[l]=std::uint32_t(v%mod);}\n\
    \        dp.swap(next);if(k>=m)ans=(ans+dp[0])%mod;}return std::uint32_t(ans);\n\
    }\ninline std::vector<std::uint64_t> dictionary_pair_counts_by_seam(std::string_view\
    \ s,const std::vector<std::string>& words){\n    using U=std::uint64_t;for(auto&\
    \ w:words)if(w.empty())throw std::invalid_argument(\"nonempty dictionary entries\"\
    );\n    auto totals=[](std::string_view t,const std::vector<std::string>& d){AhoCorasick<>\
    \ ac(d);std::vector<U> score(ac.states()),out(t.size()+1);\n        for(std::size_t\
    \ j=0;j<d.size();++j)++score[ac.terminal_state(j)];\n        for(auto v:ac.bfs_order())if(v)score[v]+=score[ac.failure(v)];\n\
    \        int v=0;for(std::size_t i=0;i<t.size();++i){v=ac.advance(v,t[i]);out[i+1]=score[v];}return\
    \ out;};\n    auto left=totals(s,words);auto rev=words;for(auto& w:rev)std::reverse(w.begin(),w.end());auto\
    \ right=totals(std::string(s.rbegin(),s.rend()),rev);\n    for(std::size_t i=0;i<=s.size();++i){auto\
    \ b=right[s.size()-i];if(left[i]&&b>std::numeric_limits<U>::max()/left[i])throw\
    \ std::overflow_error(\"dictionary seam count\");left[i]*=b;}\n    return left;\n\
    }\nclass ThreeSubsequenceDisjointEditor {\n    using Row=std::array<int,26>;int\
    \ n_;std::vector<Row> next_;std::array<std::size_t,3> cap_;std::array<std::string,3>\
    \ words_;\n    std::vector<int> dp_;std::size_t index(std::size_t a,std::size_t\
    \ b,std::size_t c)const{return (a*(cap_[1]+1)+b)*(cap_[2]+1)+c;}\n    int advance(int\
    \ i,char c)const{return i>n_?n_+1:next_[i][c-'a'];}\n    void update(std::size_t\
    \ a,std::size_t b,std::size_t c){int best=n_+1;if(a)best=advance(dp_[index(a-1,b,c)],words_[0][a-1]);\n\
    \        if(b)best=std::min(best,advance(dp_[index(a,b-1,c)],words_[1][b-1]));\n\
    \        if(c)best=std::min(best,advance(dp_[index(a,b,c-1)],words_[2][c-1]));\n\
    \        dp_[index(a,b,c)]=best;}\npublic:\n    ThreeSubsequenceDisjointEditor(std::string_view\
    \ s,std::array<std::size_t,3> cap):cap_(cap){if(s.size()>=std::size_t(std::numeric_limits<int>::max()-1))throw\
    \ std::length_error(\"text length\");\n        n_=int(s.size());next_.resize(s.size()+1);next_.back().fill(n_+1);for(int\
    \ i=n_;i-- >0;){char c=s[i];if(c<'a'||c>'z')throw std::invalid_argument(\"lowercase\
    \ text\");next_[i]=next_[i+1];next_[i][c-'a']=i+1;}\n        std::size_t cells=1;for(auto\
    \ d:cap){if(d==std::numeric_limits<std::size_t>::max()||cells>dp_.max_size()/(d+1))throw\
    \ std::length_error(\"three-word DP capacity\");cells*=d+1;}\n        dp_.assign(cells,n_+1);dp_[0]=0;}\n\
    \    bool feasible()const{return dp_[index(words_[0].size(),words_[1].size(),words_[2].size())]<=n_;}\n\
    \    bool push(unsigned lane,char c){if(lane>=3||c<'a'||c>'z')throw std::invalid_argument(\"\
    lane or letter\");if(words_[lane].size()==cap_[lane])throw std::length_error(\"\
    lane capacity\");\n        words_[lane]+=c;std::array<std::size_t,3> from{},to{words_[0].size(),words_[1].size(),words_[2].size()};from[lane]=to[lane];\n\
    \        for(auto a=from[0];a<=to[0];++a)for(auto b=from[1];b<=to[1];++b)for(auto\
    \ h=from[2];h<=to[2];++h)update(a,b,h);\n        return feasible();}\n    bool\
    \ pop(unsigned lane){if(lane>=3||words_[lane].empty())throw std::invalid_argument(\"\
    empty lane\");words_[lane].pop_back();return feasible();}\n};\ninline std::optional<std::uint64_t>\
    \ count_maximum_windows_containing_one(std::uint64_t n,std::uint64_t ones){\n\
    \    using U=std::uint64_t;constexpr U lim=std::numeric_limits<U>::max();if(ones>n)return\
    \ {};if(!ones)return 0;\n    if(ones==lim)throw std::overflow_error(\"window count\"\
    );\n    auto mul=[](U a,U b){if(a&&b>std::numeric_limits<U>::max()/a)throw std::overflow_error(\"\
    window count\");return a*b;};\n    auto pairs=[&](U a){if(a<2)return U{};return\
    \ a%2?mul(a,(a-1)/2):mul(a/2,a-1);};\n    U groups=ones+1,q=(n-ones)/groups,wide=(n-ones)%groups,small=groups-wide;\n\
    \    auto a=mul(mul(pairs(wide),q+2),q+2),b=mul(mul(pairs(small),q+1),q+1),c=mul(mul(mul(wide,small),q+2),q+1);\n\
    \    if(b>lim-a||c>lim-a-b)throw std::overflow_error(\"window count\");\n    return\
    \ a+b+c;\n}\nstruct OneContainingWindowMaximum {std::uint64_t count;std::string\
    \ word;};\ninline std::optional<OneContainingWindowMaximum> maximize_windows_containing_one(std::size_t\
    \ n,std::size_t ones){\n    if(ones>n)return {};\n    using U=std::uint64_t;if(ones==std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"size\");\n    auto gaps=ones+1,q=(n-ones)/gaps,r=(n-ones)%gaps;std::string\
    \ s;s.reserve(n);U last=0,total=0;\n    for(std::size_t j=0;j<gaps;++j){auto zeros=q+(j<r);if(zeros&&last>(std::numeric_limits<U>::max()-total)/zeros)throw\
    \ std::overflow_error(\"window count\");\n        total+=last*zeros;s.append(zeros,'0');if(j<ones){s+='1';last=s.size();if(last>std::numeric_limits<U>::max()-total)throw\
    \ std::overflow_error(\"window count\");total+=last;}}\n    return OneContainingWindowMaximum{total,std::move(s)};\n\
    }\ninline std::optional<std::vector<int>> poman_parenthesization_signs(std::string_view\
    \ s,std::int64_t target){\n    using I=std::int64_t;if(s.empty())return {};std::array<std::vector<std::size_t>,26>\
    \ bucket;I sum=0;\n    auto value=[](char c)->I{if(c<'a'||c>'z')throw std::invalid_argument(\"\
    lowercase poman digit\");return I{1}<<(c-'a');};\n    for(std::size_t i=0;i+2<s.size();++i){auto\
    \ x=value(s[i]);if(sum>std::numeric_limits<I>::max()/4-x)throw std::length_error(\"\
    Poman magnitude\");sum+=x;bucket[s[i]-'a'].push_back(i);}\n    I fix=value(s.back());std::vector<int>\
    \ sign(s.size(),-1);sign.back()=1;if(s.size()>=2)fix-=value(s[s.size()-2]);\n\
    \    if(target<fix-sum||target>fix+sum)return {};\n    auto diff=target-(fix-sum);if(diff%2)return\
    \ {};auto want=diff/2;\n    for(int k=26;k-- >0;){I v=I{1}<<k;for(auto i:bucket[k]){if(want<v)break;want-=v;sign[i]=1;}}\n\
    \    if(want)return {};\n    return sign;\n}\nclass OneShotPairDeletionSuffixIndex\
    \ {\n    struct Run{char c=0;std::size_t count=0,next=0,len=0;};std::vector<Run>\
    \ nodes_{{}};std::vector<std::size_t> best_;std::vector<std::string> tail_;\n\
    public:\n    explicit OneShotPairDeletionSuffixIndex(std::string_view s):best_(s.size()+1),tail_(s.size()+1){for(std::size_t\
    \ r=s.size();r;){auto l=r-1;while(l&&s[l-1]==s[r-1])--l;\n            auto v=best_[r];char\
    \ c=s[l];auto past=(v&&nodes_[v].c==c)?nodes_[v].next:v;bool all=past&&static_cast<unsigned\
    \ char>(c)<static_cast<unsigned char>(nodes_[past].c);\n            for(std::size_t\
    \ i=l;i<r;++i){auto take=all?r-i:(r-i)%2;if(!take){best_[i]=v;tail_[i]=tail_[r];continue;}\n\
    \                auto h=take+(past==v?0:nodes_[v].count);nodes_.push_back({c,h,past,take+nodes_[v].len});best_[i]=nodes_.size()-1;\n\
    \                tail_[i]=std::string(std::min<std::size_t>(2,take),c)+tail_[r];if(tail_[i].size()>2)tail_[i].erase(0,tail_[i].size()-2);}\n\
    \            r=l;}}\n    std::size_t length(std::size_t l)const{return nodes_[best_.at(l)].len;}\n\
    \    std::string prefix(std::size_t l,std::size_t limit)const{std::string w;for(auto\
    \ v=best_.at(l);v&&w.size()<limit;v=nodes_[v].next)w.append(std::min(limit-w.size(),nodes_[v].count),nodes_[v].c);return\
    \ w;}\n    const std::string& last_two(std::size_t l)const{return tail_.at(l);}\n\
    };\ninline std::pair<std::uint64_t,std::string> maximize_palindromic_factors_in_bag(std::string_view\
    \ s){\n    using U=std::uint64_t;std::array<U,256> counts{};U total=0;for(unsigned\
    \ char c:s){auto v=++counts[c];if(v>std::numeric_limits<U>::max()-total)throw\
    \ std::overflow_error(\"palindrome count\");total+=v;}\n    std::string w;w.reserve(s.size());for(std::size_t\
    \ c=0;c<256;++c)w.append(counts[c],static_cast<char>(c));return {total,std::move(w)};\n\
    }\ninline std::optional<std::size_t> minimum_right_rotations_to_word(std::string_view\
    \ s,std::string_view t){\n    if(s.size()!=t.size())return {};\n    auto n=s.size();std::array<std::size_t,256>\
    \ freq{};for(unsigned char c:s)++freq[c];\n    for(unsigned char c:t){if(!freq[c])return\
    \ {};--freq[c];}\n    auto inf=n+1;std::vector<std::size_t> dp(n+1,inf),next(n+1);dp[n]=0;\n\
    \    std::array<std::size_t,256> unreads{};for(unsigned char c:s)++unreads[c];\n\
    \    for(auto i=n;;--i){auto unreadt=std::array<std::size_t,256>{};for(unsigned\
    \ char c:t)++unreadt[c];std::fill(next.begin(),next.end(),inf);\n        for(auto\
    \ j=n;;--j){auto cost=dp[j];if(i&&cost<inf)next[j]=std::min(next[j],cost+1);\n\
    \            if(!j)break;\n            auto c=static_cast<unsigned char>(t[j-1]);if(i&&s[i-1]==t[j-1])next[j-1]=std::min(next[j-1],cost);\n\
    \            if(unreadt[c]>unreads[c])dp[j-1]=std::min(dp[j-1],cost);\n      \
    \      --unreadt[c];}\n        if(!i)return dp[0];\n        --unreads[static_cast<unsigned\
    \ char>(s[i-1])];dp.swap(next);}\n}\n}\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordProgramEditPlans.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WordProgramEditPlans.hpp.html\n\
    #include \"AhoCorasick.hpp\"\n#include <algorithm>\n#include <array>\n#include\
    \ <bit>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <string>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\nnamespace eez::daily {\ninline std::vector<unsigned> binary_factor_universality_of_concats(const\
    \ std::vector<std::string>& seeds,const std::vector<std::pair<std::size_t,std::size_t>>&\
    \ joins,unsigned maximum_width=19){\n    using U=std::uint64_t;if(maximum_width>23)throw\
    \ std::invalid_argument(\"maximum index width 23\");\n    std::size_t T=0;for(auto&\
    \ s:seeds){if(s.find_first_not_of(\"01\")!=s.npos)throw std::invalid_argument(\"\
    binary words\");\n        if(s.size()>std::numeric_limits<std::size_t>::max()-T)throw\
    \ std::length_error(\"seed length\");\n        T+=s.size();}\n    unsigned k=0;while(true){auto\
    \ width=k+1;std::size_t target=std::size_t{1}<<width;\n        if(T<target&&(!k||joins.size()<=(target-1-T)/k))break;\n\
    \        if(k==maximum_width)throw std::length_error(\"factor universality width\
    \ bound exceeds cap\");\n        ++k;}\n    struct Node{std::vector<U> mask;std::string\
    \ head,tail;};std::vector<Node> nodes;auto mask_size=(std::size_t{1}<<(k+1))/64+1;\n\
    \    auto mark=[&](Node& v,std::string_view s){for(std::size_t i=0;i<s.size();++i){std::size_t\
    \ x=1;for(unsigned j=0;j<k&&j<s.size()-i;++j){\n            x=x*2+(s[i+j]-'0');v.mask[x/64]|=U{1}<<(x%64);}}};\n\
    \    auto ends=[&](Node& v,const std::string& first,const std::string& last){v.head=first.substr(0,k);v.tail=last.substr(last.size()>k?last.size()-k:0);};\n\
    \    for(auto& s:seeds){Node v;v.mask.resize(mask_size);mark(v,s);ends(v,s,s);nodes.push_back(std::move(v));}\n\
    \    std::vector<unsigned> ans;for(auto [a,b]:joins){if(a>=nodes.size()||b>=nodes.size())throw\
    \ std::out_of_range(\"concat parent\");\n        Node v;auto& p=nodes[a];auto&\
    \ q=nodes[b];v.mask=p.mask;for(std::size_t i=0;i<mask_size;++i)v.mask[i]|=q.mask[i];\n\
    \        mark(v,p.tail+q.head);ends(v,p.head+q.head,p.tail+q.tail);unsigned lvl=0;\n\
    \        for(unsigned j=1;j<=k;++j){bool ok=true;auto start=std::size_t{1}<<j,finish=start*2;\n\
    \            for(auto x=start;x<finish;){auto next=std::min(finish,(x/64+1)*64);auto\
    \ count=next-x;U bits=(count==64?~U{0}:((U{1}<<count)-1)<<(x%64));\n         \
    \       if((v.mask[x/64]&bits)!=bits){ok=false;break;}x=next;}if(!ok)break;lvl=j;}ans.push_back(lvl);nodes.push_back(std::move(v));}\n\
    \    return ans;\n}\ninline std::optional<std::size_t> minimum_skipped_keys_for_stack_output(std::string_view\
    \ keys,std::string_view target){\n    auto n=keys.size();std::vector<std::size_t>\
    \ mate(n,n),stack;\n    for(std::size_t i=0;i<n;++i){if(keys[i]=='.'){if(!stack.empty()){mate[stack.back()]=i;stack.pop_back();}}else\
    \ if(keys[i]>='a'&&keys[i]<='z')stack.push_back(i);else throw std::invalid_argument(\"\
    keys\");}\n    for(auto c:target)if(c<'a'||c>'z')throw std::invalid_argument(\"\
    target\");\n    if(target.size()>n)return {};\n    auto inf=n+1;std::vector<std::size_t>\
    \ cur(n+1,inf),next(n+1,inf);cur[0]=0;\n    for(std::size_t j=0;;++j){std::fill(next.begin(),next.end(),inf);for(std::size_t\
    \ i=0;i<n;++i)if(cur[i]<inf){\n            cur[i+1]=std::min(cur[i+1],cur[i]+1);if(mate[i]<n)cur[mate[i]+1]=std::min(cur[mate[i]+1],cur[i]);\n\
    \            if(j<target.size()&&keys[i]==target[j])next[i+1]=std::min(next[i+1],cur[i]);}\n\
    \        if(j==target.size())return cur[n]==inf?std::nullopt:std::optional<std::size_t>{cur[n]};\n\
    \        cur.swap(next);}\n}\ninline std::uint32_t count_deque_builds_with_prefix(std::string_view\
    \ s,std::string_view t,std::uint32_t mod=998244353){\n    if(!mod)throw std::invalid_argument(\"\
    positive modulus\");\n    auto n=s.size(),m=t.size();if(m>n)return 0;\n    std::vector<std::uint32_t>\
    \ dp(n+1,1%mod),next(n+1);std::uint64_t ans=m?0:1%mod;\n    for(std::size_t k=1;k<=n;++k){for(std::size_t\
    \ l=0;l<=n-k;++l){auto r=l+k-1;std::uint64_t v=0;\n            if(l>=m||s[k-1]==t[l])v+=dp[l+1];\n\
    \            if(r>=m||s[k-1]==t[r])v+=dp[l];\n            next[l]=std::uint32_t(v%mod);}\n\
    \        dp.swap(next);if(k>=m)ans=(ans+dp[0])%mod;}return std::uint32_t(ans);\n\
    }\ninline std::vector<std::uint64_t> dictionary_pair_counts_by_seam(std::string_view\
    \ s,const std::vector<std::string>& words){\n    using U=std::uint64_t;for(auto&\
    \ w:words)if(w.empty())throw std::invalid_argument(\"nonempty dictionary entries\"\
    );\n    auto totals=[](std::string_view t,const std::vector<std::string>& d){AhoCorasick<>\
    \ ac(d);std::vector<U> score(ac.states()),out(t.size()+1);\n        for(std::size_t\
    \ j=0;j<d.size();++j)++score[ac.terminal_state(j)];\n        for(auto v:ac.bfs_order())if(v)score[v]+=score[ac.failure(v)];\n\
    \        int v=0;for(std::size_t i=0;i<t.size();++i){v=ac.advance(v,t[i]);out[i+1]=score[v];}return\
    \ out;};\n    auto left=totals(s,words);auto rev=words;for(auto& w:rev)std::reverse(w.begin(),w.end());auto\
    \ right=totals(std::string(s.rbegin(),s.rend()),rev);\n    for(std::size_t i=0;i<=s.size();++i){auto\
    \ b=right[s.size()-i];if(left[i]&&b>std::numeric_limits<U>::max()/left[i])throw\
    \ std::overflow_error(\"dictionary seam count\");left[i]*=b;}\n    return left;\n\
    }\nclass ThreeSubsequenceDisjointEditor {\n    using Row=std::array<int,26>;int\
    \ n_;std::vector<Row> next_;std::array<std::size_t,3> cap_;std::array<std::string,3>\
    \ words_;\n    std::vector<int> dp_;std::size_t index(std::size_t a,std::size_t\
    \ b,std::size_t c)const{return (a*(cap_[1]+1)+b)*(cap_[2]+1)+c;}\n    int advance(int\
    \ i,char c)const{return i>n_?n_+1:next_[i][c-'a'];}\n    void update(std::size_t\
    \ a,std::size_t b,std::size_t c){int best=n_+1;if(a)best=advance(dp_[index(a-1,b,c)],words_[0][a-1]);\n\
    \        if(b)best=std::min(best,advance(dp_[index(a,b-1,c)],words_[1][b-1]));\n\
    \        if(c)best=std::min(best,advance(dp_[index(a,b,c-1)],words_[2][c-1]));\n\
    \        dp_[index(a,b,c)]=best;}\npublic:\n    ThreeSubsequenceDisjointEditor(std::string_view\
    \ s,std::array<std::size_t,3> cap):cap_(cap){if(s.size()>=std::size_t(std::numeric_limits<int>::max()-1))throw\
    \ std::length_error(\"text length\");\n        n_=int(s.size());next_.resize(s.size()+1);next_.back().fill(n_+1);for(int\
    \ i=n_;i-- >0;){char c=s[i];if(c<'a'||c>'z')throw std::invalid_argument(\"lowercase\
    \ text\");next_[i]=next_[i+1];next_[i][c-'a']=i+1;}\n        std::size_t cells=1;for(auto\
    \ d:cap){if(d==std::numeric_limits<std::size_t>::max()||cells>dp_.max_size()/(d+1))throw\
    \ std::length_error(\"three-word DP capacity\");cells*=d+1;}\n        dp_.assign(cells,n_+1);dp_[0]=0;}\n\
    \    bool feasible()const{return dp_[index(words_[0].size(),words_[1].size(),words_[2].size())]<=n_;}\n\
    \    bool push(unsigned lane,char c){if(lane>=3||c<'a'||c>'z')throw std::invalid_argument(\"\
    lane or letter\");if(words_[lane].size()==cap_[lane])throw std::length_error(\"\
    lane capacity\");\n        words_[lane]+=c;std::array<std::size_t,3> from{},to{words_[0].size(),words_[1].size(),words_[2].size()};from[lane]=to[lane];\n\
    \        for(auto a=from[0];a<=to[0];++a)for(auto b=from[1];b<=to[1];++b)for(auto\
    \ h=from[2];h<=to[2];++h)update(a,b,h);\n        return feasible();}\n    bool\
    \ pop(unsigned lane){if(lane>=3||words_[lane].empty())throw std::invalid_argument(\"\
    empty lane\");words_[lane].pop_back();return feasible();}\n};\ninline std::optional<std::uint64_t>\
    \ count_maximum_windows_containing_one(std::uint64_t n,std::uint64_t ones){\n\
    \    using U=std::uint64_t;constexpr U lim=std::numeric_limits<U>::max();if(ones>n)return\
    \ {};if(!ones)return 0;\n    if(ones==lim)throw std::overflow_error(\"window count\"\
    );\n    auto mul=[](U a,U b){if(a&&b>std::numeric_limits<U>::max()/a)throw std::overflow_error(\"\
    window count\");return a*b;};\n    auto pairs=[&](U a){if(a<2)return U{};return\
    \ a%2?mul(a,(a-1)/2):mul(a/2,a-1);};\n    U groups=ones+1,q=(n-ones)/groups,wide=(n-ones)%groups,small=groups-wide;\n\
    \    auto a=mul(mul(pairs(wide),q+2),q+2),b=mul(mul(pairs(small),q+1),q+1),c=mul(mul(mul(wide,small),q+2),q+1);\n\
    \    if(b>lim-a||c>lim-a-b)throw std::overflow_error(\"window count\");\n    return\
    \ a+b+c;\n}\nstruct OneContainingWindowMaximum {std::uint64_t count;std::string\
    \ word;};\ninline std::optional<OneContainingWindowMaximum> maximize_windows_containing_one(std::size_t\
    \ n,std::size_t ones){\n    if(ones>n)return {};\n    using U=std::uint64_t;if(ones==std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"size\");\n    auto gaps=ones+1,q=(n-ones)/gaps,r=(n-ones)%gaps;std::string\
    \ s;s.reserve(n);U last=0,total=0;\n    for(std::size_t j=0;j<gaps;++j){auto zeros=q+(j<r);if(zeros&&last>(std::numeric_limits<U>::max()-total)/zeros)throw\
    \ std::overflow_error(\"window count\");\n        total+=last*zeros;s.append(zeros,'0');if(j<ones){s+='1';last=s.size();if(last>std::numeric_limits<U>::max()-total)throw\
    \ std::overflow_error(\"window count\");total+=last;}}\n    return OneContainingWindowMaximum{total,std::move(s)};\n\
    }\ninline std::optional<std::vector<int>> poman_parenthesization_signs(std::string_view\
    \ s,std::int64_t target){\n    using I=std::int64_t;if(s.empty())return {};std::array<std::vector<std::size_t>,26>\
    \ bucket;I sum=0;\n    auto value=[](char c)->I{if(c<'a'||c>'z')throw std::invalid_argument(\"\
    lowercase poman digit\");return I{1}<<(c-'a');};\n    for(std::size_t i=0;i+2<s.size();++i){auto\
    \ x=value(s[i]);if(sum>std::numeric_limits<I>::max()/4-x)throw std::length_error(\"\
    Poman magnitude\");sum+=x;bucket[s[i]-'a'].push_back(i);}\n    I fix=value(s.back());std::vector<int>\
    \ sign(s.size(),-1);sign.back()=1;if(s.size()>=2)fix-=value(s[s.size()-2]);\n\
    \    if(target<fix-sum||target>fix+sum)return {};\n    auto diff=target-(fix-sum);if(diff%2)return\
    \ {};auto want=diff/2;\n    for(int k=26;k-- >0;){I v=I{1}<<k;for(auto i:bucket[k]){if(want<v)break;want-=v;sign[i]=1;}}\n\
    \    if(want)return {};\n    return sign;\n}\nclass OneShotPairDeletionSuffixIndex\
    \ {\n    struct Run{char c=0;std::size_t count=0,next=0,len=0;};std::vector<Run>\
    \ nodes_{{}};std::vector<std::size_t> best_;std::vector<std::string> tail_;\n\
    public:\n    explicit OneShotPairDeletionSuffixIndex(std::string_view s):best_(s.size()+1),tail_(s.size()+1){for(std::size_t\
    \ r=s.size();r;){auto l=r-1;while(l&&s[l-1]==s[r-1])--l;\n            auto v=best_[r];char\
    \ c=s[l];auto past=(v&&nodes_[v].c==c)?nodes_[v].next:v;bool all=past&&static_cast<unsigned\
    \ char>(c)<static_cast<unsigned char>(nodes_[past].c);\n            for(std::size_t\
    \ i=l;i<r;++i){auto take=all?r-i:(r-i)%2;if(!take){best_[i]=v;tail_[i]=tail_[r];continue;}\n\
    \                auto h=take+(past==v?0:nodes_[v].count);nodes_.push_back({c,h,past,take+nodes_[v].len});best_[i]=nodes_.size()-1;\n\
    \                tail_[i]=std::string(std::min<std::size_t>(2,take),c)+tail_[r];if(tail_[i].size()>2)tail_[i].erase(0,tail_[i].size()-2);}\n\
    \            r=l;}}\n    std::size_t length(std::size_t l)const{return nodes_[best_.at(l)].len;}\n\
    \    std::string prefix(std::size_t l,std::size_t limit)const{std::string w;for(auto\
    \ v=best_.at(l);v&&w.size()<limit;v=nodes_[v].next)w.append(std::min(limit-w.size(),nodes_[v].count),nodes_[v].c);return\
    \ w;}\n    const std::string& last_two(std::size_t l)const{return tail_.at(l);}\n\
    };\ninline std::pair<std::uint64_t,std::string> maximize_palindromic_factors_in_bag(std::string_view\
    \ s){\n    using U=std::uint64_t;std::array<U,256> counts{};U total=0;for(unsigned\
    \ char c:s){auto v=++counts[c];if(v>std::numeric_limits<U>::max()-total)throw\
    \ std::overflow_error(\"palindrome count\");total+=v;}\n    std::string w;w.reserve(s.size());for(std::size_t\
    \ c=0;c<256;++c)w.append(counts[c],static_cast<char>(c));return {total,std::move(w)};\n\
    }\ninline std::optional<std::size_t> minimum_right_rotations_to_word(std::string_view\
    \ s,std::string_view t){\n    if(s.size()!=t.size())return {};\n    auto n=s.size();std::array<std::size_t,256>\
    \ freq{};for(unsigned char c:s)++freq[c];\n    for(unsigned char c:t){if(!freq[c])return\
    \ {};--freq[c];}\n    auto inf=n+1;std::vector<std::size_t> dp(n+1,inf),next(n+1);dp[n]=0;\n\
    \    std::array<std::size_t,256> unreads{};for(unsigned char c:s)++unreads[c];\n\
    \    for(auto i=n;;--i){auto unreadt=std::array<std::size_t,256>{};for(unsigned\
    \ char c:t)++unreadt[c];std::fill(next.begin(),next.end(),inf);\n        for(auto\
    \ j=n;;--j){auto cost=dp[j];if(i&&cost<inf)next[j]=std::min(next[j],cost+1);\n\
    \            if(!j)break;\n            auto c=static_cast<unsigned char>(t[j-1]);if(i&&s[i-1]==t[j-1])next[j-1]=std::min(next[j-1],cost);\n\
    \            if(unreadt[c]>unreads[c])dp[j-1]=std::min(dp[j-1],cost);\n      \
    \      --unreadt[c];}\n        if(!i)return dp[0];\n        --unreads[static_cast<unsigned\
    \ char>(s[i-1])];dp.swap(next);}\n}\n}\n"
  dependsOn:
  - daily/string/AhoCorasick.hpp
  isVerificationFile: false
  path: daily/string/WordProgramEditPlans.hpp
  requiredBy:
  - tests/sequence_text2_25.cpp
  - tests/sequence_text2_25_samples.cpp
  timestamp: '2026-12-27 03:30:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/WordProgramEditPlans.hpp
layout: document
title: "\u9023\u7D50\u3067\u751F\u3058\u308B\u90E8\u5206\u8A9E\u30FB\u30B9\u30BF\u30C3\
  \u30AF\u7DE8\u96C6\u30FB\u8F9E\u66F8\u9806\u306E\u69CB\u6210"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-factor-universality-after-word-concatenations"></a>

## 既存の二進語を連結するたび全パターンが出る最大長を求める

初期二進語と、以前の二語を連結して追加する操作列に対し、各新語に長さ $k$ の全二進語が連続部分文字列として現れる最大 $k$ を求める。

- **API:** `binary_factor_universality_of_concats(seeds,joins,maximum_width)`。参照は初期語を先に並べた0始まり。領域上限は既定19、最大23。理論上必要な幅が上限超過なら推測せず例外。
- **根拠:** 全ての節点を通じ、異なる長さ $k$ 部分語は初期総長 $T$ と、連結数 $Q$ による $Q(k-1)$ の和以下。これが $2^k$ 未満ならその長さは不可能。幅の上限 $K$ を決め、各語の出現ビット集合と両端だけを保持する。連結では両集合と境界にまたがる部分語を合わせる。
- **計算量:** 初期語数 $B$、ビット集合の64ビット語数 $W=O(1+2^K/64)$ として $O(TK+(B+Q)W+QK^2)$ 時間、$O((B+Q)(W+K))$ 空間。

<a id="text-skip-minimum-keys-for-stack-output"></a>

## バックスペース付き入力の一部を飛ばして表示を一致させる

英小文字キーと末尾消去キーからなる列に対し、空表示で消去することなく、目標語を表示するため無視すべきキーの最少個数を求める。

- **API:** `minimum_skipped_keys_for_stack_output(keys,target)`。ピリオドが末尾1字の消去を表す。
- **根拠:** 最後まで残る字の間を独立に考えると、その中で保持できる最多の相殺文字対は通常のスタック対応で作れる。未対応字は対応対の内側には残らず、保持位置は元から連続する正しい相殺ブロックに分かれる。従ってDPで1キーを捨てる、目標字を保持する、入力字と対応消去までの区間を丸ごと使う、の3遷移で足りる。
- **計算量:** 入力長 $N$、目標長 $M$ で $O(NM+N+M)$ 時間、$O(N)$ 空間。

<a id="text-count-deque-prefix-target-histories"></a>

## 前後への1文字追加で目標が接頭辞になる操作履歴を数える

元語を先頭から0文字以上使用し、読むたびにデックの前か後ろへ追加するとき、完成語が指定接頭辞を持つ操作列の個数を求める。

- **API:** `count_deque_builds_with_prefix(s,t,mod)`。初手で同じ字になる前側・後側の選択も別に数える。空目標なら0手も含む。
- **根拠:** 生成目標のうち指定接頭辞を越えた位置は自由字とする。長さ $d$ の配置区間を最後に増やした側で分け、元の第 $d$ 字と端の制約が一致すれば一つ短い状態を加える。先頭0から埋めた全ての停止長の個数を合計する。
- **計算量:** $O(N^2)$ 時間、$O(N)$ 空間。

<a id="text-count-adjacent-dictionary-word-pairs-at-boundaries"></a>

## 辞書二語が隣り合って現れる出現数を境界別に求める

本文と辞書に対し、各切れ目で左の辞書語の末尾と右の辞書語の先頭が接する順序対の個数を求める。

- **API:** `dictionary_pair_counts_by_seam(s,words)`。非空の英小文字辞書。重複登録した語は別ID。1箇所の個数がuint64を超えれば例外。
- **根拠:** 各Aho–Corasick状態について失敗辺をたどる先までの終端ID数を集約すれば、本文の各終点に合う辞書語数を線形走査で得る。左右反転した本文と辞書でも同様に開始数を求め、各境界で二数を掛ける。
- **計算量:** 総辞書長 $T$、本文長 $N$、両オートマトンの状態数合計 $V$ で $O(N+T+26V)$ 時間・空間。

<a id="text-three-editable-disjoint-subsequence-words"></a>

## 3語の末尾を編集しながら本文の重ならない部分列にできるか求める

固定本文と、三つの目標語への末尾追加・末尾削除列に対し、三語を本文内で相互に位置を共有しない部分列として同時に取れるか逐次求める。

- **API:** `ThreeSubsequenceDisjointEditor(s,caps); push(lane,c), pop(lane), feasible()`。各語長の容量を指定し、満杯の追加・空語の削除は例外。英小文字、laneは0から2。
- **根拠:** 三語の各接頭辞長の組ごとに、必要な部分列を順序を保って混ぜたときの最短の本文消費長を記録する。末尾がどの語かの3択は次出現表で更新できる。追加後に変わるのは新しい1面のみ、削除では以前からの面を読むだけ。
- **計算量:** 構築 $O(26N+P)$ 時間・空間（$P$ は容量3軸の状態数）。追加は他の2軸の現在の状態数の積、削除と照会は $O(1)$。

<a id="text-arrange-ones-to-maximize-covered-factors"></a>

## 1の在庫を配置して1を含む部分区間を最多にする

長さ $N$ と1の個数 $m$ に対し二進語を自由に作るとき、少なくとも一つ1を含む非空連続部分区間の最大個数を求める。

- **API:** `count_maximum_windows_containing_one(n,m); maximize_windows_containing_one(n,m)`。在庫が長さを超えれば不可能、最大個数がuint64を超えれば例外。
- **根拠:** 除外するのは全0区間だけ。0の隙間長 $g$ の寄与 $g(g+1)/2$ は凸なので、長い隙間から短い隙間へ1個移して差を高々1にすると損失が最少。切れ目を長さ $g+1$ の群に分けると、異なる群から切れ目を1つずつ選ぶ組数を非負項だけで計算できる。
- **計算量:** 個数のみ $O(1)$ 時間・空間。最適語の明示構築 $O(N)$ 時間・空間。

<a id="text-poman-subtract-left-parenthesization-signs"></a>

## 左値を引く二分割の括弧付けで指定値を作る

英字を順に $1,2,4,\ldots$ とし、隣接した式の左・右値を「右から左を引く」で結合する。文字順のまま括弧付けして目標値を得られるか求める。

- **API:** `poman_parenthesization_signs(s,target)`。非空の英小文字。数値域はint64、先頭の自由項の絶対値総和に安全上限あり。
- **根拠:** 最後の字は正、直前は負。他の符号は自由に実現可能：先頭が負なら単項を左に取る。正なら最初の負までを左部分式とし、この正の列と最後の負は、内部を負の列と最後の正にして符号反転すればできる。残りに同じ構成を適用する。従って先頭の自由符号の一部を正にして所要和を作る問題であり、2冪なので大きい桁から可能なだけ取れる（同額の小さい桁の束と交換可能）。
- **計算量:** $O(N+26)$ 時間・空間。

<a id="text-least-suffixes-after-one-round-of-equal-pair-deletions"></a>

## 隣接同字対の一斉削除で各接尾辞を辞書順最小化する

語の各接尾辞に対し、元々隣り合う同字対を互いに重ならないよう選んで一斉に消した後の辞書順最小語を求める。

- **API:** `OneShotPairDeletionSuffixIndex(s); length(i), prefix(i,k), last_two(i)`。削除後に初めて隣り合った対を追加で消してはならない。索引位置は空接尾辞まで許す。
- **根拠:** 各元ランで残す個数はラン長と同じ偶奇。後続の最適語の先頭に同字が続く分を飛ばし、最初の相違字が現在字より大きい場合は全て残す。それ以外は最少個数を残す。この比較は先頭のラン節点から定数時間ででき、右から全ての接尾辞を共有表現で作る。
- **計算量:** 構築 $O(N)$ 時間・空間。長さ・末尾2字は $O(1)$、先頭 $K$ 字を出す時間は出力長に比例。

<a id="text-rearrange-to-maximize-palindromic-factor-count"></a>

## 全文を並べ替えて回文部分文字列の出現数を最大化する

語の全ての文字を任意に並べ替え、回文となる連続部分区間の個数を最大化する。

- **API:** `maximize_palindromic_factors_in_bag(s)`。区間の位置が異なれば同じ文字列でも別に数える。最大値がuint64に収まらなければ例外。
- **根拠:** 回文の両端は一致する必要があるので、各文字についてその出現から両端を選ぶ組数が上界。字を昇順にまとめて置けば同じ字の両端の間は全て同字になり、上界に達する。
- **計算量:** $O(N+256)$ 時間、出力以外 $O(256)$ 空間。

<a id="text-minimum-right-rotations-to-repeated-letter-target"></a>

## 任意区間を右へ1回転する最少回数で目標語に一致させる

二語に対し、元語の任意の区間を1つ右へ循環させる操作を繰り返し、目標語に一致させる最少手数を求める。

- **API:** `minimum_right_rotations_to_word(s,t)`。文字袋の一致が必要。バイト文字、重複を許す。
- **根拠:** 一手は右にある1字を前へ運ぶ。両語を末尾から処理し、元字を有料で保留、両末尾の同字を無料で確定、目標末尾を同字の保留在庫から無料で確定、の3通りを試す。在庫は未処理目標と未処理元の文字数差で決まる。動かない字の右に元からいた字だけがその左へ移れる。逆にこの対応があれば目標を先頭から作り、保留した字のみを前へ運べる。
- **計算量:** $O(N^2+256N)$ 時間、$O(N+256)$ 空間。

## 使用例

~~~cpp
#include "daily/string/WordProgramEditPlans.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::size_t,std::size_t>> joins{ {0,1} };
    assert(binary_factor_universality_of_concats({"01","10"},joins)[0]==1);
    assert(minimum_skipped_keys_for_stack_output("a.ba.b.","abb")==2);
    assert(count_deque_builds_with_prefix("abab","ba")==12);
    assert(dictionary_pair_counts_by_seam("aaa",{"a","a"})[1]==4);
    ThreeSubsequenceDisjointEditor ed("aba",{2,2,2}); assert(ed.push(0,'a')&&ed.push(1,'a')&&!ed.push(2,'a'));
    assert(count_maximum_windows_containing_one(4,0)==0);
    assert(poman_parenthesization_signs("ba",-1).has_value());
    assert(OneShotPairDeletionSuffixIndex("abcdd").prefix(0,5)=="abc");
    assert(maximize_palindromic_factors_in_bag("aba").first==4);
    assert(minimum_right_rotations_to_word("abc","cab")==1);
}
~~~
