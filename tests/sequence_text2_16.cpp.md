---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/AhoCorasick.hpp
    title: "\u8907\u6570\u30D1\u30BF\u30FC\u30F3\u306E\u7167\u5408\uFF08Aho\u2013\
      Corasick\uFF09"
  - icon: ':warning:'
    path: daily/string/PlacedPatternsAndDyckChoices.hpp
    title: "\u6307\u5B9A\u30D1\u30BF\u30FC\u30F3\u306E\u914D\u7F6E\u30FB\u51FA\u73FE\
      \u7834\u58CA\u30FB\u6B63\u5247\u62EC\u5F27\u5217\u88DC\u5B8C"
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
  bundledCode: "#line 2 \"daily/string/PlacedPatternsAndDyckChoices.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PlacedPatternsAndDyckChoices.hpp.html\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/string/PrefixFunction.hpp\"\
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
    #line 5 \"daily/string/PlacedPatternsAndDyckChoices.hpp\"\n#include <algorithm>\n\
    #line 8 \"daily/string/PlacedPatternsAndDyckChoices.hpp\"\n#include <cstdint>\n\
    #line 10 \"daily/string/PlacedPatternsAndDyckChoices.hpp\"\n#include <optional>\n\
    #include <set>\n#line 13 \"daily/string/PlacedPatternsAndDyckChoices.hpp\"\n#include\
    \ <string>\n#line 17 \"daily/string/PlacedPatternsAndDyckChoices.hpp\"\nnamespace\
    \ eez::daily {\nstruct RequiredWordPlacement {std::size_t position,word_id;};\n\
    inline std::optional<std::string> least_word_with_placed_patterns(std::size_t\
    \ n,const std::vector<std::string>& words,\n                                 \
    \                                  std::vector<RequiredWordPlacement> places){\n\
    \    AhoCorasick ac(words);std::vector<int> terminal;for(auto& w:words){int v=0;for(char\
    \ c:w)v=ac.advance(v,c);terminal.push_back(v);}\n    for(auto [p,id]:places)if(id>=words.size()||p>n||words[id].size()>n-p)throw\
    \ std::out_of_range(\"word placement\");\n    std::sort(places.begin(),places.end(),[](auto\
    \ a,auto b){return a.position<b.position;});\n    std::string out(n,'a');std::size_t\
    \ fixed=0;\n    for(auto [p,id]:places){auto& w=words[id];auto r=p+w.size();for(auto\
    \ i=std::max(p,fixed);i<r;++i)out[i]=w[i-p];fixed=std::max(fixed,r);}\n    std::vector<std::vector<int>>\
    \ child(ac.states());for(int i=1;i<ac.states();++i)child[ac.failure(i)].push_back(i);\n\
    \    std::vector<int> in(ac.states()),end(ac.states());int time=0;std::vector<std::pair<int,bool>>\
    \ stack{ {0,false} };\n    while(!stack.empty()){auto [v,close]=stack.back();stack.pop_back();if(close)end[v]=time;\n\
    \        else{in[v]=time++;stack.emplace_back(v,true);for(int t:child[v])stack.emplace_back(t,false);}}\n\
    \    std::vector<int> state(n+1);for(std::size_t i=0;i<n;++i)state[i+1]=ac.advance(state[i],out[i]);\n\
    \    for(auto [p,id]:places){int t=terminal[id],v=state[p+words[id].size()];if(in[v]<in[t]||in[v]>=end[t])return\
    \ {};}\n    return out;\n}\ninline std::vector<std::uint32_t> balanced_word_placements_by_start(std::size_t\
    \ n,std::string_view block,\n                                                \
    \                    std::uint32_t mod=1'000'000'007,std::size_t cell_cap=10'000'000){\n\
    \    if(!mod||block.find_first_not_of(\"()\")!=block.npos)throw std::invalid_argument(\"\
    bracket block and positive modulus required\");\n    if(block.size()>n)return\
    \ {};\n    std::size_t gap=n-block.size();if(gap==std::numeric_limits<std::size_t>::max()||gap+1>cell_cap/(gap+1))throw\
    \ std::length_error(\"walk table capacity\");\n    std::size_t need=0,open=0;for(char\
    \ c:block){if(c=='(')++open;else if(open)--open;else ++need;}\n    auto width=gap+1;std::vector<std::uint32_t>\
    \ walk(width*width),out(width);walk[0]=1%mod;\n    for(std::size_t t=1;t<=gap;++t)for(std::size_t\
    \ h=0;h<=t;++h){\n        std::uint64_t x=h?walk[(t-1)*width+h-1]:0;if(h<gap)x+=walk[(t-1)*width+h+1];walk[t*width+h]=static_cast<std::uint32_t>(x%mod);}\n\
    \    for(std::size_t l=0;l<=gap;++l)for(std::size_t h=need;h<=l;++h){\n      \
    \  auto r=gap-l;if(open>r||h-need>r-open)continue;auto end=h-need+open;\n    \
    \    out[l]=static_cast<std::uint32_t>((std::uint64_t(walk[l*width+h])*walk[r*width+end]+out[l])%mod);}\n\
    \    return out;\n}\ninline std::vector<std::string> possible_unequal_suffix_chunks(std::string_view\
    \ s,std::size_t skip=5){\n    auto n=s.size();if(skip>n)return {};std::vector<std::array<bool,2>>\
    \ good(n+1);std::set<std::string> ans;\n    for(auto i=n;i-- >skip;)for(std::size_t\
    \ v=0;v<2;++v){auto w=v+2;if(w>n-i)continue;auto j=i+w;\n        bool ok=j==n;for(std::size_t\
    \ u=0;u<2;++u)if(good[j][u]&&(u!=v||s.substr(i,w)!=s.substr(j,w)))ok=true;\n \
    \       if(ok){good[i][v]=true;ans.emplace(s.substr(i,w));}}\n    return {ans.begin(),ans.end()};\n\
    }\nstruct AppendTandem {std::size_t start,half;};\ninline AppendTandem max_tandem_after_appending(std::string_view\
    \ s,std::size_t k){\n    if(k>std::numeric_limits<std::size_t>::max()-s.size())throw\
    \ std::length_error(\"extension length\");\n    auto n=s.size()+k;if(n/2>=s.size())return\
    \ {0,n/2};\n    for(auto half=n/2;half;--half){std::size_t match=0;for(std::size_t\
    \ i=0;i<n-half;++i){\n        if(i+half>=s.size()||s[i]==s[i+half])++match;else\
    \ match=0;\n        if(match==half)return {i+1-half,half};\n    }}return {0,0};\n\
    }\ninline std::uint64_t maximum_prefix_diversity_in_binary_interval(std::string_view\
    \ lo,std::string_view hi,std::uint64_t k){\n    if(lo.size()!=hi.size()||lo>hi||lo.find_first_not_of(\"\
    01\")!=lo.npos||hi.find_first_not_of(\"01\")!=hi.npos)throw std::invalid_argument(\"\
    ordered equal-width binary bounds required\");\n    if(!k)return 0;\n    using\
    \ U=std::uint64_t;U ans=0,cnt=1;for(std::size_t i=0;i<lo.size();++i){\n      \
    \  // At depth i+1 there are 2*(cnt-1)+1+(hi_bit-lo_bit) prefixes.\n        //\
    \ Once the true count reaches k it cannot fall below k again.\n        if(cnt<k){U\
    \ d=cnt-1;U extra=1+U(hi[i]-'0')-U(lo[i]-'0');\n            if(extra>=k||d>(k-extra)/2)cnt=k;else\
    \ cnt=2*d+extra;\n        }\n        if(ans>std::numeric_limits<U>::max()-cnt)throw\
    \ std::overflow_error(\"prefix diversity\");\n        ans+=cnt;\n    }return ans;\n\
    }\nstruct PatternErasureOptimum {std::size_t minimum;std::uint32_t ways;};\ninline\
    \ PatternErasureOptimum erase_all_occurrences_by_disjoint_marks(std::string_view\
    \ s,std::string_view p,std::uint32_t mod=1'000'000'007){\n    if(p.empty()||!mod)throw\
    \ std::invalid_argument(\"nonempty pattern and positive modulus required\");\n\
    \    auto a=kmp_occurrences(s,p);auto n=a.size();if(!n)return {0,1%mod};\n   \
    \ using Node=PatternErasureOptimum;Node none{n+1,0};auto merge=[&](Node x,Node\
    \ y){if(x.minimum!=y.minimum)return x.minimum<y.minimum?x:y;\n        return Node{x.minimum,static_cast<std::uint32_t>((std::uint64_t(x.ways)+y.ways)%mod)};};\n\
    \    std::size_t sz=1;while(sz<n)sz*=2;std::vector<Node> tree(2*sz,none),dp(n+1,none);dp[n]={0,1%mod};\n\
    \    auto set=[&](std::size_t i,Node x){tree[i+=sz]=x;while(i>1){i/=2;tree[i]=merge(tree[2*i],tree[2*i+1]);}};\n\
    \    auto get=[&](std::size_t l,std::size_t r){Node best=none;for(l+=sz,r+=sz;l<r;l/=2,r/=2){if(l%2)best=merge(best,tree[l++]);if(r%2)best=merge(best,tree[--r]);}return\
    \ best;};\n    for(std::size_t i=n;i-- >0;){auto j=static_cast<std::size_t>(std::lower_bound(a.begin()+i,a.end(),a[i]+p.size())-a.begin());\n\
    \        set(i,dp[j]);dp[i]=get(i,j);++dp[i].minimum;}\n    return dp.front();\n\
    }\nstruct BracketChoiceExamples {std::optional<std::string> first,second;};\n\
    inline BracketChoiceExamples distinguish_balanced_wildcard_completions(std::string\
    \ s){\n    if(s.find_first_not_of(\"()?\")!=s.npos)throw std::invalid_argument(\"\
    bracket wildcard word required\");\n    auto n=s.size();if(n%2)return {};auto\
    \ opens=std::size_t(std::count(s.begin(),s.end(),'('));\n    if(opens>n/2||std::size_t(std::count(s.begin(),s.end(),')'))>n/2)return\
    \ {};\n    auto need=n/2-opens;std::size_t l=n,r=n;for(std::size_t i=0;i<n;++i)if(s[i]=='?'){if(need){s[i]='(';l=i;--need;}else{s[i]=')';if(r==n)r=i;}}\n\
    \    auto ok=[](const std::string& w){std::size_t h=0;for(char c:w){if(c=='(')++h;else\
    \ if(!h)return false;else --h;}return !h;};\n    if(!ok(s))return {};\n    BracketChoiceExamples\
    \ out{s,{}};if(l<n&&r<n){std::swap(s[l],s[r]);if(ok(s))out.second=std::move(s);}\n\
    \    return out;\n}\ninline std::string maximum_after_one_decimal_neighbor_sum(std::string_view\
    \ s){\n    if(s.size()<2||s.find_first_not_of(\"0123456789\")!=s.npos)throw std::invalid_argument(\"\
    at least two decimal digits required\");\n    std::size_t j=0;for(std::size_t\
    \ i=1;i<s.size();++i)if((s[i]-'0')+(s[i-1]-'0')>=10)j=i-1;\n    std::string out(s.substr(0,j));out+=std::to_string((s[j]-'0')+(s[j+1]-'0'));out+=s.substr(j+2);return\
    \ out;\n}\ninline std::string least_prefix_and_its_mirror(std::string_view s){\n\
    \    if(s.empty())throw std::invalid_argument(\"nonempty word required\");\n \
    \   std::size_t n=1;if(s.size()>1&&static_cast<unsigned char>(s[1])<static_cast<unsigned\
    \ char>(s[0])){\n        while(n<s.size()&&static_cast<unsigned char>(s[n])<=static_cast<unsigned\
    \ char>(s[n-1]))++n;}\n    std::string out(s.substr(0,n));if(n>out.max_size()/2)throw\
    \ std::length_error(\"prefix reflection length\");\n    for(std::size_t i=n;i--\
    \ >0;)out+=s[i];\n    return out;\n}\nstruct PredecessorErasure {std::size_t rounds;std::string\
    \ remaining;};\ninline PredecessorErasure parallel_erase_before_special(std::string_view\
    \ s,char special){\n    // A special with a special to its right may itself disappear,\
    \ but its left-going wave continues.\n    auto n=s.size();std::size_t gap=0,last=0;bool\
    \ seen=false;for(std::size_t i=0;i<n;++i)if(s[i]==special){\n        gap=std::max(gap,seen?i-last:i);last=i;seen=true;}\n\
    \    return {gap,std::string(s.substr(seen?last:0))};\n}\n}\n#line 2 \"tests/sequence_text2_16.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <random>\nusing namespace\
    \ eez::daily;using S=std::string;using W=std::vector<S>;using U=std::uint64_t;static\
    \ std::size_t tests;\ntemplate<class F>static void words(const S&a,int n,F f,S\
    \ s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\nstatic bool balanced(const\
    \ S&s){int h=0;for(char c:s){h+=c=='('?1:-1;if(h<0)return false;}return !h;}\n\
    static void placements(){\n    std::mt19937 rng(9125);W bank{\"a\",\"b\",\"ab\"\
    ,\"aab\",\"baba\",\"bab\",\"ba\",\"abb\",\"aaa\",\"\"};\n    for(int z=0;z<1500;++z){unsigned\
    \ n=rng()%8;std::vector<RequiredWordPlacement> req;for(unsigned q=0,m=rng()%8;q<m;++q){\n\
    \        unsigned id=rng()%bank.size();auto len=bank[id].size();if(len<=n)req.push_back({rng()%(n-len+1),id});}\n\
    \        std::optional<S> best;words(\"ab\",int(n),[&](auto s){if(s.size()!=n)return;for(auto\
    \ [p,id]:req)if(s.substr(p,bank[id].size())!=bank[id])return;if(!best||s<*best)best=s;});\n\
    \        assert(least_word_with_placed_patterns(n,bank,req)==best);++tests;}\n\
    \    for(unsigned n=0;n<=8;++n)words(\"()\",4,[&](auto p){std::vector<std::uint32_t>\
    \ count(n<p.size()?0:n-p.size()+1);\n        words(\"()\",int(n),[&](auto s){if(s.size()!=n||!balanced(s))return;for(std::size_t\
    \ j=0;j+p.size()<=s.size();++j)if(s.compare(j,p.size(),p)==0)count[j]=(count[j]+1)%7;});\n\
    \        assert(balanced_word_placements_by_start(n,p,7)==count);++tests;});\n\
    \    words(\"()?\",7,[](auto s){W all;int m=int(std::count(s.begin(),s.end(),'?'));for(int\
    \ mask=0;mask<(1<<m);++mask){auto w=s;int j=0;for(char& c:w)if(c=='?')c=(mask>>j++&1)?'(':')';if(balanced(w))all.push_back(w);}\n\
    \        auto p=distinguish_balanced_wildcard_completions(s);assert(bool(p.first)==!all.empty()&&bool(p.second)==(all.size()>=2));\n\
    \        if(p.first)assert(std::find(all.begin(),all.end(),*p.first)!=all.end());\n\
    \        if(p.second)assert(*p.second!=*p.first&&std::find(all.begin(),all.end(),*p.second)!=all.end());\n\
    \        ++tests;});\n    words(\"ab\",9,[](auto s){for(std::size_t skip=0;skip<=std::min<std::size_t>(5,s.size());++skip){std::set<S>\
    \ good;\n        for(std::size_t l=skip;l<s.size();++l){auto suffix=s.substr(l);for(unsigned\
    \ mask=0;mask<(1u<<(suffix.size()-1));++mask){\n            W parts;std::size_t\
    \ start=0;bool ok=true;for(std::size_t j=0;j<suffix.size();++j)if((mask>>j&1)||j+1==suffix.size()){\n\
    \                auto w=suffix.substr(start,j+1-start);if(w.size()<2||w.size()>3||(!parts.empty()&&parts.back()==w))ok=false;parts.push_back(w);start=j+1;}\n\
    \            if(ok)good.insert(parts.begin(),parts.end());}}\n        auto actual=possible_unequal_suffix_chunks(s,skip);assert(W(good.begin(),good.end())==actual);++tests;}});\n\
    }\nstatic void selection(){\n    words(\"ab\",6,[](auto s){for(int k=0;k<=5;++k){std::size_t\
    \ best=0;words(\"ab\",k,[&](auto ext){if(ext.size()!=std::size_t(k))return;auto\
    \ x=s+ext;\n        for(std::size_t i=0;i<x.size();++i)for(std::size_t h=1;i+2*h<=x.size();++h)if(x.compare(i,h,x,i+h,h)==0)best=std::max(best,h);});\n\
    \        auto p=max_tandem_after_appending(s,k);assert(p.half==best&&p.start+2*p.half<=s.size()+std::size_t(k));for(std::size_t\
    \ j=0;j<p.half;++j)if(p.start+j+p.half<s.size())assert(s[p.start+j]==s[p.start+j+p.half]);++tests;}});\n\
    \    for(int n=0;n<=3;++n){W w;words(\"01\",n,[&](auto s){if(int(s.size())==n)w.push_back(s);});\n\
    \        for(std::size_t l=0;l<w.size();++l)for(std::size_t r=l;r<w.size();++r)for(std::size_t\
    \ k=0;k<=r-l+2;++k){\n            std::size_t best=0;for(unsigned m=0;m<(1u<<(r-l+1));++m){std::size_t\
    \ chosen=0;std::set<S> keys;\n                for(std::size_t j=l;j<=r;++j)if(m>>(j-l)&1){++chosen;for(int\
    \ i=1;i<=n;++i)keys.insert(w[j].substr(0,std::size_t(i)));}\n                if(chosen<=k)best=std::max(best,keys.size());}\n\
    \            assert(maximum_prefix_diversity_in_binary_interval(w[l],w[r],k)==best);++tests;}}\n\
    \    words(\"ab\",7,[](auto s){words(\"ab\",3,[&](auto p){if(p.empty())return;std::vector<std::size_t>\
    \ occ;\n        for(std::size_t i=0;i+p.size()<=s.size();++i)if(s.compare(i,p.size(),p)==0)occ.push_back(i);\n\
    \        std::size_t best=s.size()+1,ways=0;for(unsigned m=0;m<(1u<<occ.size());++m){bool\
    \ ok=true;std::size_t count=0;\n            for(std::size_t i=0;i<occ.size();++i){bool\
    \ pick=(m>>i)&1;count+=pick;int intersections=0;\n                for(std::size_t\
    \ j=0;j<occ.size();++j)if(m>>j&1)intersections+=std::max(occ[i],occ[j])-std::min(occ[i],occ[j])<p.size();\n\
    \                if(!intersections||(pick&&intersections!=1))ok=false;}if(ok&&count<=best){if(count<best)ways=0;best=count;++ways;}}\n\
    \        auto ans=erase_all_occurrences_by_disjoint_marks(s,p,17);assert(ans.minimum==best&&ans.ways==ways%17);++tests;});});\n\
    }\nstatic void local(){\n    words(\"0189\",6,[](auto s){if(s.size()<2)return;S\
    \ best;for(std::size_t i=0;i+1<s.size();++i){auto w=s.substr(0,i)+std::to_string(s[i]-'0'+s[i+1]-'0')+s.substr(i+2);\n\
    \        if(w.size()>best.size()||(w.size()==best.size()&&w>best))best=w;}assert(maximum_after_one_decimal_neighbor_sum(s)==best);++tests;});\n\
    \    words(\"abc\",8,[](auto s){if(s.empty())return;S best;for(std::size_t k=1;k<=s.size();++k){auto\
    \ w=s.substr(0,k);w+=S(w.rbegin(),w.rend());if(best.empty()||w<best)best=w;}\n\
    \        assert(least_prefix_and_its_mirror(s)==best);++tests;S t=s;std::size_t\
    \ rounds=0;\n        while(true){S nx;for(std::size_t j=0;j<t.size();++j)if(j+1==t.size()||t[j+1]!='a')nx+=t[j];if(nx==t)break;t=nx;++rounds;}\n\
    \        auto p=parallel_erase_before_special(s,'a');assert(p.rounds==rounds&&p.remaining==t);++tests;});\n\
    }\nint main(){placements();selection();local();std::cout<<tests<<\" independent\
    \ comparisons\\n\";}\n"
  code: "#include \"../daily/string/PlacedPatternsAndDyckChoices.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <random>\nusing namespace eez::daily;using S=std::string;using\
    \ W=std::vector<S>;using U=std::uint64_t;static std::size_t tests;\ntemplate<class\
    \ F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\n\
    static bool balanced(const S&s){int h=0;for(char c:s){h+=c=='('?1:-1;if(h<0)return\
    \ false;}return !h;}\nstatic void placements(){\n    std::mt19937 rng(9125);W\
    \ bank{\"a\",\"b\",\"ab\",\"aab\",\"baba\",\"bab\",\"ba\",\"abb\",\"aaa\",\"\"\
    };\n    for(int z=0;z<1500;++z){unsigned n=rng()%8;std::vector<RequiredWordPlacement>\
    \ req;for(unsigned q=0,m=rng()%8;q<m;++q){\n        unsigned id=rng()%bank.size();auto\
    \ len=bank[id].size();if(len<=n)req.push_back({rng()%(n-len+1),id});}\n      \
    \  std::optional<S> best;words(\"ab\",int(n),[&](auto s){if(s.size()!=n)return;for(auto\
    \ [p,id]:req)if(s.substr(p,bank[id].size())!=bank[id])return;if(!best||s<*best)best=s;});\n\
    \        assert(least_word_with_placed_patterns(n,bank,req)==best);++tests;}\n\
    \    for(unsigned n=0;n<=8;++n)words(\"()\",4,[&](auto p){std::vector<std::uint32_t>\
    \ count(n<p.size()?0:n-p.size()+1);\n        words(\"()\",int(n),[&](auto s){if(s.size()!=n||!balanced(s))return;for(std::size_t\
    \ j=0;j+p.size()<=s.size();++j)if(s.compare(j,p.size(),p)==0)count[j]=(count[j]+1)%7;});\n\
    \        assert(balanced_word_placements_by_start(n,p,7)==count);++tests;});\n\
    \    words(\"()?\",7,[](auto s){W all;int m=int(std::count(s.begin(),s.end(),'?'));for(int\
    \ mask=0;mask<(1<<m);++mask){auto w=s;int j=0;for(char& c:w)if(c=='?')c=(mask>>j++&1)?'(':')';if(balanced(w))all.push_back(w);}\n\
    \        auto p=distinguish_balanced_wildcard_completions(s);assert(bool(p.first)==!all.empty()&&bool(p.second)==(all.size()>=2));\n\
    \        if(p.first)assert(std::find(all.begin(),all.end(),*p.first)!=all.end());\n\
    \        if(p.second)assert(*p.second!=*p.first&&std::find(all.begin(),all.end(),*p.second)!=all.end());\n\
    \        ++tests;});\n    words(\"ab\",9,[](auto s){for(std::size_t skip=0;skip<=std::min<std::size_t>(5,s.size());++skip){std::set<S>\
    \ good;\n        for(std::size_t l=skip;l<s.size();++l){auto suffix=s.substr(l);for(unsigned\
    \ mask=0;mask<(1u<<(suffix.size()-1));++mask){\n            W parts;std::size_t\
    \ start=0;bool ok=true;for(std::size_t j=0;j<suffix.size();++j)if((mask>>j&1)||j+1==suffix.size()){\n\
    \                auto w=suffix.substr(start,j+1-start);if(w.size()<2||w.size()>3||(!parts.empty()&&parts.back()==w))ok=false;parts.push_back(w);start=j+1;}\n\
    \            if(ok)good.insert(parts.begin(),parts.end());}}\n        auto actual=possible_unequal_suffix_chunks(s,skip);assert(W(good.begin(),good.end())==actual);++tests;}});\n\
    }\nstatic void selection(){\n    words(\"ab\",6,[](auto s){for(int k=0;k<=5;++k){std::size_t\
    \ best=0;words(\"ab\",k,[&](auto ext){if(ext.size()!=std::size_t(k))return;auto\
    \ x=s+ext;\n        for(std::size_t i=0;i<x.size();++i)for(std::size_t h=1;i+2*h<=x.size();++h)if(x.compare(i,h,x,i+h,h)==0)best=std::max(best,h);});\n\
    \        auto p=max_tandem_after_appending(s,k);assert(p.half==best&&p.start+2*p.half<=s.size()+std::size_t(k));for(std::size_t\
    \ j=0;j<p.half;++j)if(p.start+j+p.half<s.size())assert(s[p.start+j]==s[p.start+j+p.half]);++tests;}});\n\
    \    for(int n=0;n<=3;++n){W w;words(\"01\",n,[&](auto s){if(int(s.size())==n)w.push_back(s);});\n\
    \        for(std::size_t l=0;l<w.size();++l)for(std::size_t r=l;r<w.size();++r)for(std::size_t\
    \ k=0;k<=r-l+2;++k){\n            std::size_t best=0;for(unsigned m=0;m<(1u<<(r-l+1));++m){std::size_t\
    \ chosen=0;std::set<S> keys;\n                for(std::size_t j=l;j<=r;++j)if(m>>(j-l)&1){++chosen;for(int\
    \ i=1;i<=n;++i)keys.insert(w[j].substr(0,std::size_t(i)));}\n                if(chosen<=k)best=std::max(best,keys.size());}\n\
    \            assert(maximum_prefix_diversity_in_binary_interval(w[l],w[r],k)==best);++tests;}}\n\
    \    words(\"ab\",7,[](auto s){words(\"ab\",3,[&](auto p){if(p.empty())return;std::vector<std::size_t>\
    \ occ;\n        for(std::size_t i=0;i+p.size()<=s.size();++i)if(s.compare(i,p.size(),p)==0)occ.push_back(i);\n\
    \        std::size_t best=s.size()+1,ways=0;for(unsigned m=0;m<(1u<<occ.size());++m){bool\
    \ ok=true;std::size_t count=0;\n            for(std::size_t i=0;i<occ.size();++i){bool\
    \ pick=(m>>i)&1;count+=pick;int intersections=0;\n                for(std::size_t\
    \ j=0;j<occ.size();++j)if(m>>j&1)intersections+=std::max(occ[i],occ[j])-std::min(occ[i],occ[j])<p.size();\n\
    \                if(!intersections||(pick&&intersections!=1))ok=false;}if(ok&&count<=best){if(count<best)ways=0;best=count;++ways;}}\n\
    \        auto ans=erase_all_occurrences_by_disjoint_marks(s,p,17);assert(ans.minimum==best&&ans.ways==ways%17);++tests;});});\n\
    }\nstatic void local(){\n    words(\"0189\",6,[](auto s){if(s.size()<2)return;S\
    \ best;for(std::size_t i=0;i+1<s.size();++i){auto w=s.substr(0,i)+std::to_string(s[i]-'0'+s[i+1]-'0')+s.substr(i+2);\n\
    \        if(w.size()>best.size()||(w.size()==best.size()&&w>best))best=w;}assert(maximum_after_one_decimal_neighbor_sum(s)==best);++tests;});\n\
    \    words(\"abc\",8,[](auto s){if(s.empty())return;S best;for(std::size_t k=1;k<=s.size();++k){auto\
    \ w=s.substr(0,k);w+=S(w.rbegin(),w.rend());if(best.empty()||w<best)best=w;}\n\
    \        assert(least_prefix_and_its_mirror(s)==best);++tests;S t=s;std::size_t\
    \ rounds=0;\n        while(true){S nx;for(std::size_t j=0;j<t.size();++j)if(j+1==t.size()||t[j+1]!='a')nx+=t[j];if(nx==t)break;t=nx;++rounds;}\n\
    \        auto p=parallel_erase_before_special(s,'a');assert(p.rounds==rounds&&p.remaining==t);++tests;});\n\
    }\nint main(){placements();selection();local();std::cout<<tests<<\" independent\
    \ comparisons\\n\";}\n"
  dependsOn:
  - daily/string/PlacedPatternsAndDyckChoices.hpp
  - daily/string/AhoCorasick.hpp
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: tests/sequence_text2_16.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:10:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_16.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_16.cpp
- /library/tests/sequence_text2_16.cpp.html
title: tests/sequence_text2_16.cpp
---
