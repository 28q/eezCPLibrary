---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/AhoCorasick.hpp
    title: "\u8907\u6570\u30D1\u30BF\u30FC\u30F3\u306E\u7167\u5408\uFF08Aho\u2013\
      Corasick\uFF09"
  - icon: ':warning:'
    path: daily/string/WordProgramEditPlans.hpp
    title: "\u9023\u7D50\u3067\u751F\u3058\u308B\u90E8\u5206\u8A9E\u30FB\u30B9\u30BF\
      \u30C3\u30AF\u7DE8\u96C6\u30FB\u8F9E\u66F8\u9806\u306E\u69CB\u6210"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \ char>(s[i-1])];dp.swap(next);}\n}\n}\n#line 2 \"tests/sequence_text2_25.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <map>\n#include <random>\n\
    #include <set>\nusing namespace eez::daily;using S=std::string;using W=std::vector<S>;using\
    \ U=std::uint64_t;static std::size_t checks;\ntemplate<class F>static void words(const\
    \ S& a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\nstatic void\
    \ program(){\n    std::mt19937 rng(382);for(int z=0;z<500;++z){W all;for(unsigned\
    \ i=0;i<3;++i){S s;for(unsigned n=rng()%7;n--;)s+=char('0'+rng()%2);all.push_back(s);}auto\
    \ seed=all;std::vector<std::pair<std::size_t,std::size_t>> q;std::vector<unsigned>\
    \ answer;\n        for(int j=0;j<8;++j){auto a=rng()%all.size(),b=rng()%all.size();q.emplace_back(a,b);all.push_back(all[a]+all[b]);unsigned\
    \ k=0;for(unsigned m=1;;++m){std::set<S> hits;auto& s=all.back();\n          \
    \      for(std::size_t i=0;i+m<=s.size();++i)hits.insert(s.substr(i,m));\n   \
    \             if(hits.size()!=(std::size_t{1}<<m))break;\n                k=m;}answer.push_back(k);}assert(binary_factor_universality_of_concats(seed,q)==answer);++checks;}\n\
    \    W goals;words(\"ab\",4,[&](S s){goals.push_back(s);});words(\"ab.\",7,[&](S\
    \ s){std::map<S,std::size_t> all;for(unsigned m=0;m<(1u<<s.size());++m){S w;bool\
    \ ok=true;\n        for(std::size_t i=0;i<s.size();++i)if(m>>i&1){if(s[i]!='.')w+=s[i];else\
    \ if(w.empty()){ok=false;break;}else w.pop_back();}\n        if(ok){auto v=s.size()-std::popcount(m);auto\
    \ [it,ins]=all.emplace(w,v);if(!ins)it->second=std::min(it->second,v);}}\n   \
    \     for(auto& t:goals){auto p=minimum_skipped_keys_for_stack_output(s,t);assert(bool(p)==bool(all.count(t)));if(p)assert(*p==all[t]);++checks;}});\n\
    \    words(\"ab\",6,[&](S s){std::map<S,unsigned> count;auto rec=[&](auto&& self,std::size_t\
    \ i,S w)->void{for(std::size_t p=0;p<=w.size();++p)++count[w.substr(0,p)];\n \
    \       if(i<s.size()){self(self,i+1,s[i]+w);self(self,i+1,w+s[i]);}};rec(rec,0,\"\
    \");for(auto& t:goals){assert(count_deque_builds_with_prefix(s,t,13)==count[t]%13);++checks;}});\n\
    \    for(int z=0;z<1500;++z){S s;for(int i=0,n=int(rng()%15);i<n;++i)s+=char('a'+rng()%2);W\
    \ dict;for(int i=0,n=int(rng()%12);i<n;++i)dict.push_back(goals[1+rng()%(goals.size()-1)]);\n\
    \        std::vector<U> score(s.size()+1);for(auto& a:dict)for(auto& b:dict)for(std::size_t\
    \ j=0;j+a.size()+b.size()<=s.size();++j)score[j+a.size()]+=s.compare(j,a.size()+b.size(),a+b)==0;\n\
    \        assert(dictionary_pair_counts_by_seam(s,dict)==score);++checks;}\n  \
    \  for(int z=0;z<200;++z){S s;for(int i=0,n=int(rng()%9);i<n;++i)s+=char('a'+rng()%3);ThreeSubsequenceDisjointEditor\
    \ ed(s,{3,3,3});std::array<S,3> w;\n        for(int j=0;j<35;++j){auto c=rng()%3;bool\
    \ got;if(w[c].empty()||(w[c].size()<3&&rng()%2)){char a=char('a'+rng()%3);got=ed.push(c,a);w[c]+=a;}else{got=ed.pop(c);w[c].pop_back();}\n\
    \            std::array<std::size_t,3> take{};auto rec=[&](auto&& self,std::size_t\
    \ i)->bool{if(i==s.size()){for(int h=0;h<3;++h)if(take[h]!=w[h].size())return\
    \ false;return true;}if(self(self,i+1))return true;\n                for(int h=0;h<3;++h)if(take[h]<w[h].size()&&w[h][take[h]]==s[i]){++take[h];bool\
    \ ok=self(self,i+1);--take[h];if(ok)return true;}\n                return false;};\n\
    \            assert(got==rec(rec,0));++checks;}}\n}\nstatic void numeric(){\n\
    \    for(std::size_t n=0;n<=12;++n){std::vector<U> best(n+1);for(unsigned m=0;m<(1u<<n);++m){U\
    \ c=0;for(std::size_t l=0;l<n;++l){bool yes=false;for(std::size_t r=l;r<n;++r){yes|=bool(m>>r&1);c+=yes;}}best[std::popcount(m)]=std::max(best[std::popcount(m)],c);}\n\
    \        for(std::size_t k=0;k<=n;++k){auto v=maximize_windows_containing_one(n,k);assert(v&&v->count==best[k]&&count_maximum_windows_containing_one(n,k)==best[k]&&std::count(v->word.begin(),v->word.end(),'1')==std::ptrdiff_t(k));++checks;}}\n\
    \    bool threw=false;try{(void)count_maximum_windows_containing_one(100000000000ULL,1);}catch(const\
    \ std::overflow_error&){threw=true;}assert(threw);\n    words(\"abc\",6,[&](S\
    \ s){if(s.empty())return;auto rec=[&](auto&& self,std::size_t l,std::size_t r)->std::set<int>{if(r-l==1)return\
    \ {1<<(s[l]-'a')};\n            std::set<int> result;for(std::size_t i=l+1;i<r;++i)for(auto\
    \ a:self(self,l,i))for(auto b:self(self,i,r))result.insert(b-a);return result;};\n\
    \        auto values=rec(rec,0,s.size());for(int t=-26;t<=26;++t){auto p=poman_parenthesization_signs(s,t);assert(bool(p)==bool(values.count(t)));if(p){int\
    \ sum=0;for(std::size_t i=0;i<s.size();++i)sum+=(*p)[i]*(1<<(s[i]-'a'));assert(sum==t);}++checks;}});\n\
    \    words(\"abc\",8,[&](S s){OneShotPairDeletionSuffixIndex idx(s);for(std::size_t\
    \ l=0;l<=s.size();++l){auto t=s.substr(l),opt=t;auto rec=[&](auto&& self,std::size_t\
    \ i,S w)->void{\n                if(i==t.size()){opt=std::min(opt,w);return;}self(self,i+1,w+t[i]);if(i+1<t.size()&&t[i]==t[i+1])self(self,i+2,w);};rec(rec,0,\"\
    \");\n            assert(idx.length(l)==opt.size()&&idx.prefix(l,s.size())==opt&&idx.last_two(l)==opt.substr(opt.size()>2?opt.size()-2:0));++checks;}});\n\
    \    words(\"abc\",6,[&](S s){S w=s;std::sort(w.begin(),w.end());U best=0;auto\
    \ count=[](const S& v){U n=0;for(std::size_t i=0;i<v.size();++i)for(std::size_t\
    \ j=i+1;j<=v.size();++j){auto x=v.substr(i,j-i);n+=std::equal(x.begin(),x.end(),x.rbegin());}return\
    \ n;};\n        do{best=std::max(best,count(w));}while(std::next_permutation(w.begin(),w.end()));auto\
    \ p=maximize_palindromic_factors_in_bag(s);assert(p.first==best&&count(p.second)==best);++checks;});\n\
    \    words(\"abc\",5,[&](S s){std::map<S,std::size_t> d{{s,0}};W q{s};for(std::size_t\
    \ h=0;h<q.size();++h){auto x=q[h];for(std::size_t l=0;l<x.size();++l)for(std::size_t\
    \ r=l+2;r<=x.size();++r){\n                auto y=x;std::rotate(y.begin()+l,y.begin()+r-1,y.begin()+r);if(d.emplace(y,d[x]+1).second)q.push_back(y);}}\n\
    \        for(auto& [y,c]:d){assert(minimum_right_rotations_to_word(s,y)==c);++checks;}});\n\
    }\nint main(){program();numeric();std::cout<<checks<<\" independent comparisons\\\
    n\";}\n"
  code: "#include \"../daily/string/WordProgramEditPlans.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <map>\n#include <random>\n#include <set>\nusing\
    \ namespace eez::daily;using S=std::string;using W=std::vector<S>;using U=std::uint64_t;static\
    \ std::size_t checks;\ntemplate<class F>static void words(const S& a,int n,F f,S\
    \ s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\nstatic void program(){\n\
    \    std::mt19937 rng(382);for(int z=0;z<500;++z){W all;for(unsigned i=0;i<3;++i){S\
    \ s;for(unsigned n=rng()%7;n--;)s+=char('0'+rng()%2);all.push_back(s);}auto seed=all;std::vector<std::pair<std::size_t,std::size_t>>\
    \ q;std::vector<unsigned> answer;\n        for(int j=0;j<8;++j){auto a=rng()%all.size(),b=rng()%all.size();q.emplace_back(a,b);all.push_back(all[a]+all[b]);unsigned\
    \ k=0;for(unsigned m=1;;++m){std::set<S> hits;auto& s=all.back();\n          \
    \      for(std::size_t i=0;i+m<=s.size();++i)hits.insert(s.substr(i,m));\n   \
    \             if(hits.size()!=(std::size_t{1}<<m))break;\n                k=m;}answer.push_back(k);}assert(binary_factor_universality_of_concats(seed,q)==answer);++checks;}\n\
    \    W goals;words(\"ab\",4,[&](S s){goals.push_back(s);});words(\"ab.\",7,[&](S\
    \ s){std::map<S,std::size_t> all;for(unsigned m=0;m<(1u<<s.size());++m){S w;bool\
    \ ok=true;\n        for(std::size_t i=0;i<s.size();++i)if(m>>i&1){if(s[i]!='.')w+=s[i];else\
    \ if(w.empty()){ok=false;break;}else w.pop_back();}\n        if(ok){auto v=s.size()-std::popcount(m);auto\
    \ [it,ins]=all.emplace(w,v);if(!ins)it->second=std::min(it->second,v);}}\n   \
    \     for(auto& t:goals){auto p=minimum_skipped_keys_for_stack_output(s,t);assert(bool(p)==bool(all.count(t)));if(p)assert(*p==all[t]);++checks;}});\n\
    \    words(\"ab\",6,[&](S s){std::map<S,unsigned> count;auto rec=[&](auto&& self,std::size_t\
    \ i,S w)->void{for(std::size_t p=0;p<=w.size();++p)++count[w.substr(0,p)];\n \
    \       if(i<s.size()){self(self,i+1,s[i]+w);self(self,i+1,w+s[i]);}};rec(rec,0,\"\
    \");for(auto& t:goals){assert(count_deque_builds_with_prefix(s,t,13)==count[t]%13);++checks;}});\n\
    \    for(int z=0;z<1500;++z){S s;for(int i=0,n=int(rng()%15);i<n;++i)s+=char('a'+rng()%2);W\
    \ dict;for(int i=0,n=int(rng()%12);i<n;++i)dict.push_back(goals[1+rng()%(goals.size()-1)]);\n\
    \        std::vector<U> score(s.size()+1);for(auto& a:dict)for(auto& b:dict)for(std::size_t\
    \ j=0;j+a.size()+b.size()<=s.size();++j)score[j+a.size()]+=s.compare(j,a.size()+b.size(),a+b)==0;\n\
    \        assert(dictionary_pair_counts_by_seam(s,dict)==score);++checks;}\n  \
    \  for(int z=0;z<200;++z){S s;for(int i=0,n=int(rng()%9);i<n;++i)s+=char('a'+rng()%3);ThreeSubsequenceDisjointEditor\
    \ ed(s,{3,3,3});std::array<S,3> w;\n        for(int j=0;j<35;++j){auto c=rng()%3;bool\
    \ got;if(w[c].empty()||(w[c].size()<3&&rng()%2)){char a=char('a'+rng()%3);got=ed.push(c,a);w[c]+=a;}else{got=ed.pop(c);w[c].pop_back();}\n\
    \            std::array<std::size_t,3> take{};auto rec=[&](auto&& self,std::size_t\
    \ i)->bool{if(i==s.size()){for(int h=0;h<3;++h)if(take[h]!=w[h].size())return\
    \ false;return true;}if(self(self,i+1))return true;\n                for(int h=0;h<3;++h)if(take[h]<w[h].size()&&w[h][take[h]]==s[i]){++take[h];bool\
    \ ok=self(self,i+1);--take[h];if(ok)return true;}\n                return false;};\n\
    \            assert(got==rec(rec,0));++checks;}}\n}\nstatic void numeric(){\n\
    \    for(std::size_t n=0;n<=12;++n){std::vector<U> best(n+1);for(unsigned m=0;m<(1u<<n);++m){U\
    \ c=0;for(std::size_t l=0;l<n;++l){bool yes=false;for(std::size_t r=l;r<n;++r){yes|=bool(m>>r&1);c+=yes;}}best[std::popcount(m)]=std::max(best[std::popcount(m)],c);}\n\
    \        for(std::size_t k=0;k<=n;++k){auto v=maximize_windows_containing_one(n,k);assert(v&&v->count==best[k]&&count_maximum_windows_containing_one(n,k)==best[k]&&std::count(v->word.begin(),v->word.end(),'1')==std::ptrdiff_t(k));++checks;}}\n\
    \    bool threw=false;try{(void)count_maximum_windows_containing_one(100000000000ULL,1);}catch(const\
    \ std::overflow_error&){threw=true;}assert(threw);\n    words(\"abc\",6,[&](S\
    \ s){if(s.empty())return;auto rec=[&](auto&& self,std::size_t l,std::size_t r)->std::set<int>{if(r-l==1)return\
    \ {1<<(s[l]-'a')};\n            std::set<int> result;for(std::size_t i=l+1;i<r;++i)for(auto\
    \ a:self(self,l,i))for(auto b:self(self,i,r))result.insert(b-a);return result;};\n\
    \        auto values=rec(rec,0,s.size());for(int t=-26;t<=26;++t){auto p=poman_parenthesization_signs(s,t);assert(bool(p)==bool(values.count(t)));if(p){int\
    \ sum=0;for(std::size_t i=0;i<s.size();++i)sum+=(*p)[i]*(1<<(s[i]-'a'));assert(sum==t);}++checks;}});\n\
    \    words(\"abc\",8,[&](S s){OneShotPairDeletionSuffixIndex idx(s);for(std::size_t\
    \ l=0;l<=s.size();++l){auto t=s.substr(l),opt=t;auto rec=[&](auto&& self,std::size_t\
    \ i,S w)->void{\n                if(i==t.size()){opt=std::min(opt,w);return;}self(self,i+1,w+t[i]);if(i+1<t.size()&&t[i]==t[i+1])self(self,i+2,w);};rec(rec,0,\"\
    \");\n            assert(idx.length(l)==opt.size()&&idx.prefix(l,s.size())==opt&&idx.last_two(l)==opt.substr(opt.size()>2?opt.size()-2:0));++checks;}});\n\
    \    words(\"abc\",6,[&](S s){S w=s;std::sort(w.begin(),w.end());U best=0;auto\
    \ count=[](const S& v){U n=0;for(std::size_t i=0;i<v.size();++i)for(std::size_t\
    \ j=i+1;j<=v.size();++j){auto x=v.substr(i,j-i);n+=std::equal(x.begin(),x.end(),x.rbegin());}return\
    \ n;};\n        do{best=std::max(best,count(w));}while(std::next_permutation(w.begin(),w.end()));auto\
    \ p=maximize_palindromic_factors_in_bag(s);assert(p.first==best&&count(p.second)==best);++checks;});\n\
    \    words(\"abc\",5,[&](S s){std::map<S,std::size_t> d{{s,0}};W q{s};for(std::size_t\
    \ h=0;h<q.size();++h){auto x=q[h];for(std::size_t l=0;l<x.size();++l)for(std::size_t\
    \ r=l+2;r<=x.size();++r){\n                auto y=x;std::rotate(y.begin()+l,y.begin()+r-1,y.begin()+r);if(d.emplace(y,d[x]+1).second)q.push_back(y);}}\n\
    \        for(auto& [y,c]:d){assert(minimum_right_rotations_to_word(s,y)==c);++checks;}});\n\
    }\nint main(){program();numeric();std::cout<<checks<<\" independent comparisons\\\
    n\";}\n"
  dependsOn:
  - daily/string/WordProgramEditPlans.hpp
  - daily/string/AhoCorasick.hpp
  isVerificationFile: false
  path: tests/sequence_text2_25.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:30:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_25.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_25.cpp
- /library/tests/sequence_text2_25.cpp.html
title: tests/sequence_text2_25.cpp
---
