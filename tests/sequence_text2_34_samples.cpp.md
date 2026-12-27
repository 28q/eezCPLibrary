---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/NestedWordOperationsAndSubsequenceClasses.hpp
    title: "\u5165\u308C\u5B50\u306E\u6587\u5B57\u4EA4\u63DB\u30FB\u90E8\u5206\u5217\
      \u306E\u4E00\u610F\u6027\u30FB\u518D\u5E30\u8A9E\u306E\u64CD\u4F5C"
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  - icon: ':warning:'
    path: daily/string/SuffixTree.hpp
    title: "\u5727\u7E2E\u63A5\u5C3E\u8F9E\u6728\u306E\u8FBA\u3068\u63A5\u5C3E\u8F9E\
      \u7BC4\u56F2"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/NestedWordOperationsAndSubsequenceClasses.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/NestedWordOperationsAndSubsequenceClasses.hpp.html\n\
    #line 2 \"daily/string/SuffixTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/SuffixTree.hpp.html\n\
    #line 2 \"daily/string/SuffixIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/SuffixIndex.hpp.html\n\
    \n#include <algorithm>\n#include <bit>\n#include <concepts>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <numeric>\n#include <span>\n#include\
    \ <stdexcept>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass SuffixIndex {\n    static constexpr int block=64;\n\
    \    std::vector<int> sa_,rank_,lcp_;\n    std::vector<std::uint64_t> masks;\n\
    \    std::vector<std::vector<int>> top;\n\n    static int checked_size(std::size_t\
    \ n) {\n        if(n>=std::size_t(std::numeric_limits<int>::max()))\n        \
    \    throw std::length_error(\"suffix index too large\");\n        return int(n);\n\
    \    }\n    int partial(int l,int r) const {\n        const auto mask=masks[r]\
    \ & (~std::uint64_t(0) << (l%block));\n        return lcp_[r-r%block+std::countr_zero(mask)];\n\
    \    }\n    int range_min(int l,int r) const {\n        int a=l/block,b=r/block;\n\
    \        if(a==b) return partial(l,r);\n        int ans=std::min(partial(l,(a+1)*block-1),partial(b*block,r));\n\
    \        if(a+1<b) {\n            int k=std::bit_width(unsigned(b-a-1))-1;\n \
    \           ans=std::min({ans,top[k][a+1],top[k][b-(1<<k)]});\n        }\n   \
    \     return ans;\n    }\n    void build(const std::vector<int>& symbols,int alphabet)\
    \ {\n        const int n=int(symbols.size());\n        if(!n) return;\n      \
    \  sa_.resize(n);\n        rank_.resize(n);\n        {\n            std::vector<int>\
    \ tmp(n),new_rank(n),count(std::max(n,alphabet));\n            auto sort_by=[&](const\
    \ std::vector<int>& key,int classes) {\n                std::fill_n(count.begin(),classes,0);\n\
    \                for(int x:tmp) ++count[key[x]];\n                int sum=0;\n\
    \                for(int k=0;k<classes;++k) {\n                    int x=count[k];\
    \ count[k]=sum; sum+=x;\n                }\n                for(int x:tmp) sa_[count[key[x]]++]=x;\n\
    \            };\n            std::iota(tmp.begin(),tmp.end(),0);\n           \
    \ sort_by(symbols,alphabet);\n            int classes=1;\n            rank_[sa_[0]]=0;\n\
    \            for(int i=1;i<n;++i) {\n                classes+=symbols[sa_[i]]!=symbols[sa_[i-1]];\n\
    \                rank_[sa_[i]]=classes-1;\n            }\n            for(int\
    \ len=1;len<n && classes<n;) {\n                // Sort by the second half using\
    \ the previous suffix order.\n                int k=0;\n                for(int\
    \ x=n-len;x<n;++x) tmp[k++]=x;\n                for(int x:sa_) if(x>=len) tmp[k++]=x-len;\n\
    \                sort_by(rank_,classes);\n                auto second=[&](int\
    \ x){return x<n-len ? rank_[x+len] : -1;};\n                classes=1;\n     \
    \           new_rank[sa_[0]]=0;\n                for(int i=1;i<n;++i) {\n    \
    \                int x=sa_[i],y=sa_[i-1];\n                    classes+=rank_[x]!=rank_[y]\
    \ || second(x)!=second(y);\n                    new_rank[x]=classes-1;\n     \
    \           }\n                rank_.swap(new_rank);\n                if(len>=n-len)\
    \ break;\n                len*=2;\n            }\n        }\n        lcp_.resize(n-1);\n\
    \        for(int i=0,k=0;i<n;++i) {\n            int r=rank_[i];\n           \
    \ if(!r) { k=0; continue; }\n            int j=sa_[r-1];\n            while(k<n-i\
    \ && k<n-j && symbols[i+k]==symbols[j+k]) ++k;\n            lcp_[r-1]=k;\n   \
    \         if(k) --k;\n        }\n\n        const int m=n-1;\n        masks.resize(m);\n\
    \        std::vector<int> bottom;\n        for(int l=0;l<m;) {\n            int\
    \ end=l+std::min(block,m-l);\n            std::uint64_t stack=0;\n           \
    \ for(int i=l;i<end;++i) {\n                while(stack) {\n                 \
    \   int j=std::bit_width(stack)-1;\n                    if(lcp_[l+j]<lcp_[i])\
    \ break;\n                    stack^=std::uint64_t(1)<<j;\n                }\n\
    \                stack|=std::uint64_t(1)<<(i-l);\n                masks[i]=stack;\n\
    \            }\n            bottom.push_back(partial(l,end-1));\n            l=end;\n\
    \        }\n        if(bottom.empty()) return;\n        int blocks=int(bottom.size());\n\
    \        top.push_back(std::move(bottom));\n        for(int h=1;h<=blocks/2;h*=2)\
    \ {\n            const auto& prev=top.back();\n            std::vector<int> row(blocks-2*h+1);\n\
    \            for(int i=0;i<int(row.size());++i) row[i]=std::min(prev[i],prev[i+h]);\n\
    \            top.push_back(std::move(row));\n        }\n    }\n    void check_pos(int\
    \ x) const {\n        if(x<0 || x>size()) throw std::out_of_range(\"invalid suffix\
    \ position\");\n    }\n\npublic:\n    explicit SuffixIndex(std::string_view s,bool\
    \ descending=false) {\n        const int n=checked_size(s.size());\n        std::vector<int>\
    \ key(n);\n        for(int i=0;i<n;++i) {\n            int x=static_cast<unsigned\
    \ char>(s[i]);\n            key[i]=descending?255-x:x;\n        }\n        build(key,256);\n\
    \    }\n    template<std::integral I,std::size_t E>\n    explicit SuffixIndex(std::span<I,E>\
    \ s,bool descending=false) {\n        const int n=checked_size(s.size());\n  \
    \      std::vector<int> ids(n), key(n);\n        std::iota(ids.begin(),ids.end(),0);\n\
    \        std::sort(ids.begin(),ids.end(),[&](int a,int b) {\n            return\
    \ descending?s[b]<s[a]:s[a]<s[b];\n        });\n        int classes=0;\n     \
    \   for(int j=0;j<n;++j) {\n            if(j==0 || s[ids[j]]!=s[ids[j-1]]) ++classes;\n\
    \            key[ids[j]]=classes-1;\n        }\n        build(key,classes);\n\
    \    }\n\n    int size() const { return int(sa_.size()); }\n    std::span<const\
    \ int> suffix_array() const { return sa_; }\n    std::span<const int> inverse_ranks()\
    \ const { return rank_; }\n    // adjacent_lcp()[i] = LCP of suffix_array()[i]\
    \ and suffix_array()[i+1].\n    std::span<const int> adjacent_lcp() const { return\
    \ lcp_; }\n\n    int rank(int i) const { check_pos(i); return i==size()?-1:rank_[i];\
    \ }\n    int lce(int x,int y) const {\n        check_pos(x); check_pos(y);\n \
    \       if(x==size() || y==size()) return 0;\n        if(x==y) return size()-x;\n\
    \        int a=rank_[x],b=rank_[y];\n        if(a>b) std::swap(a,b);\n       \
    \ return range_min(a,b-1);\n    }\n    // Return -1, 0, +1 for lexicographic comparison\
    \ of [l,r) and [a,b).\n    int compare(int l,int r,int a,int b) const {\n    \
    \    check_pos(l); check_pos(r); check_pos(a); check_pos(b);\n        if(l>r ||\
    \ a>b) throw std::out_of_range(\"inverted substring range\");\n        int x=r-l,y=b-a;\n\
    \        if(lce(l,a)>=std::min(x,y)) return (x>y)-(x<y);\n        return rank_[l]<rank_[a]?-1:1;\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 13 \"daily/string/SuffixTree.hpp\"\
    \n\nnamespace eez::daily {\n\nclass SuffixTree {\npublic:\n    struct Node {\n\
    \        int parent, depth, edge_begin, suffix_start, rank_begin, rank_end;\n\
    \        std::vector<int> children;\n    };\nprivate:\n    std::vector<Node> nodes_;\n\
    \    std::vector<int> sa_, terminal_;\n    static int checked_size(std::size_t\
    \ n) {\n        if (n > std::size_t(std::numeric_limits<int>::max() / 2 - 1))\n\
    \            throw std::length_error(\"suffix tree too large\");\n        return\
    \ int(n);\n    }\n    void build(const SuffixIndex& index, int n) {\n        sa_.reserve(std::size_t(n)\
    \ + 1);\n        sa_.push_back(n);\n        const auto nonempty = index.suffix_array(),\
    \ lcp = index.adjacent_lcp();\n        sa_.insert(sa_.end(), nonempty.begin(),\
    \ nonempty.end());\n        terminal_.resize(std::size_t(n) + 1);\n        nodes_.push_back({-1,\
    \ 0, 0, n, 0, 1, {}});\n        terminal_[n] = 0;\n        std::vector<int> path{0};\n\
    \        for (int rank = 1; rank <= n; ++rank) {\n            const int common\
    \ = rank >= 2 ? lcp[rank - 2] : 0;\n            while (nodes_[path.back()].depth\
    \ > common) path.pop_back();\n            int p = path.back();\n            if\
    \ (nodes_[p].depth < common) {\n                const int child = nodes_[p].children.back(),\
    \ mid = int(nodes_.size());\n                const int edge = nodes_[child].edge_begin,\
    \ offset = common - nodes_[p].depth;\n                nodes_[p].children.back()\
    \ = mid;\n                nodes_[child].parent = mid;\n                nodes_[child].edge_begin\
    \ += offset;\n                nodes_.push_back({p, common, edge, -1, n + 1, 0,\
    \ {child}});\n                p = mid;\n                path.push_back(mid);\n\
    \            }\n            const int start = sa_[rank], leaf = int(nodes_.size());\n\
    \            const int edge = start + nodes_[p].depth;\n            nodes_[p].children.push_back(leaf);\n\
    \            nodes_.push_back({p, n - start, edge, start, rank, rank + 1, {}});\n\
    \            path.push_back(leaf);\n            terminal_[start] = leaf;\n   \
    \     }\n        std::vector<int> order{0};\n        for (std::size_t p = 0; p\
    \ < order.size(); ++p)\n            for (int child : nodes_[order[p]].children)\
    \ order.push_back(child);\n        for (std::size_t i = order.size(); i > 1; --i)\
    \ {\n            const auto& node = nodes_[order[i - 1]];\n            auto& parent\
    \ = nodes_[node.parent];\n            parent.rank_begin = std::min(parent.rank_begin,\
    \ node.rank_begin);\n            parent.rank_end = std::max(parent.rank_end, node.rank_end);\n\
    \        }\n    }\npublic:\n    explicit SuffixTree(std::string_view s) {\n  \
    \      const int n = checked_size(s.size());\n        build(SuffixIndex(s), n);\n\
    \    }\n    template<std::integral T, std::size_t E>\n    explicit SuffixTree(std::span<T,\
    \ E> s) {\n        const int n = checked_size(s.size());\n        build(SuffixIndex(s),\
    \ n);\n    }\n    std::span<const Node> nodes() const { return nodes_; }\n   \
    \ std::span<const int> suffix_array() const { return sa_; }\n    int suffix_node(int\
    \ pos) const { return terminal_.at(pos); }\n    std::pair<int, int> edge(int v)\
    \ const {\n        const auto& x = nodes_.at(v);\n        if (v == 0) return {0,\
    \ 0};\n        return {x.edge_begin, x.edge_begin + (x.depth - nodes_[x.parent].depth)};\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/string/NestedWordOperationsAndSubsequenceClasses.hpp\"\
    \n#include <array>\n#line 9 \"daily/string/NestedWordOperationsAndSubsequenceClasses.hpp\"\
    \n#include <map>\n#include <optional>\n#include <set>\n#line 14 \"daily/string/NestedWordOperationsAndSubsequenceClasses.hpp\"\
    \n#include <string>\n#line 18 \"daily/string/NestedWordOperationsAndSubsequenceClasses.hpp\"\
    \n\nnamespace eez::daily {\nnamespace nested_words_detail {\nconstexpr int mod=998244353;\n\
    inline int size(std::size_t n){if(n>std::size_t(std::numeric_limits<int>::max()/2-1))throw\
    \ std::length_error(\"word index\");return int(n);}\ninline int add(int a,int\
    \ b){a+=b;if(a<0)a+=mod;if(a>=mod)a-=mod;return a;}\n}\ninline int count_uniquely_embedded_subsequences(std::span<const\
    \ int> a){\n    using namespace nested_words_detail;\n    int n=nested_words_detail::size(a.size());std::vector<int>\
    \ prev(n,-1),next(n,n),bit(n+1),dp(n);std::map<int,int> last;\n    for(int i=0;i<n;++i){auto\
    \ it=last.find(a[i]);if(it!=last.end()){prev[i]=it->second;next[it->second]=i;}last[a[i]]=i;}\n\
    \    auto apply=[&](int i,int x){for(++i;i<=n;i+=i&-i)bit[i]=add(bit[i],x);};\n\
    \    auto pref=[&](int i){int sum=0;for(;i;i-=i&-i)sum=add(sum,bit[i]);return\
    \ sum;};\n    int ans=0;for(int i=0;i<n;++i){\n        if(i&&prev[i-1]>=0)apply(prev[i-1],-dp[prev[i-1]]);\n\
    \        dp[i]=add(add(pref(i),-pref(std::max(0,prev[i]))),prev[i]<0);apply(i,dp[i]);if(next[i]==n)ans=add(ans,dp[i]);\n\
    \    }return ans;\n}\nstruct NestedLetterSwapPlan{std::string word;std::vector<std::pair<int,int>>\
    \ pairs;};\ninline NestedLetterSwapPlan least_word_by_one_subsequence_reversal(std::string\
    \ s){\n    int r=nested_words_detail::size(s.size());std::set<std::pair<unsigned\
    \ char,int>> bag;\n    for(int i=0;i<r;++i)bag.emplace(static_cast<unsigned char>(s[i]),-i);\n\
    \    std::vector<std::pair<int,int>> pairs;\n    for(int l=0;l<r;++l){\n     \
    \   bag.erase({static_cast<unsigned char>(s[l]),-l});\n        if(bag.empty()||bag.begin()->first>=static_cast<unsigned\
    \ char>(s[l]))continue;\n        int t=-bag.begin()->second;while(r>t){--r;bag.erase({static_cast<unsigned\
    \ char>(s[r]),-r});}\n        pairs.emplace_back(l,t);std::swap(s[l],s[t]);\n\
    \    }return {std::move(s),std::move(pairs)};\n}\ninline int longest_subsequence_of_distinct_equal_pairs(std::span<const\
    \ int> a,int alphabet){\n    if(alphabet<0||alphabet>20)throw std::invalid_argument(\"\
    alphabet must fit 20 bits\");\n    int n=nested_words_detail::size(a.size());for(int\
    \ c:a)if(c<0||c>=alphabet)throw std::invalid_argument(\"letter\");\n    std::vector<std::vector<int>>\
    \ after(alphabet,std::vector<int>(n+1,n+1));std::vector<int> first(alphabet,n),second(alphabet,n);\n\
    \    for(int i=n;i-->0;){int c=a[i];second[c]=first[c];first[c]=i;for(int j=0;j<alphabet;++j)after[j][i]=second[j]+1;}\n\
    \    int states=1<<alphabet;std::vector<int> end(states,n+1);end[0]=0;int best=0;\n\
    \    for(unsigned m=0;m<unsigned(states);++m)if(end[m]<=n){\n        best=std::max(best,2*std::popcount(m));unsigned\
    \ free=(states-1)^m;\n        while(free){unsigned b=free&-free;free-=b;end[m|b]=std::min(end[m|b],after[std::countr_zero(b)][end[m]]);}\n\
    \    }\n    return best;\n}\ninline std::uint64_t count_factors_with_three_distinct_frequencies(std::string_view\
    \ s){\n    nested_words_detail::size(s.size());std::map<int,int> ab,bc,ac;std::map<std::pair<int,int>,int>\
    \ all;\n    int x=0,y=0,seen=1;ab[0]=bc[0]=ac[0]=all[{0,0}]=1;std::uint64_t ans=0;\n\
    \    for(char c:s){if(c=='A')++x;else if(c=='B'){--x;++y;}else if(c=='C')--y;else\
    \ throw std::invalid_argument(\"ABC\");\n        auto& both=all[{x,y}];auto& p=ab[x];auto&\
    \ q=bc[y];auto& r=ac[x+y];ans+=seen-both-(p-both)-(q-both)-(r-both);\n       \
    \ ++both;++p;++q;++r;++seen;\n    }return ans;\n}\ninline std::optional<std::vector<std::string>>\
    \ minimax_column_balanced_words(std::size_t n,std::size_t width,int radix=3){\n\
    \    if(!width||radix<2||radix>10)throw std::invalid_argument(\"positive width,\
    \ radix 2..10\");\n    if(!n)return std::vector<std::string>{};\n    auto bound=n-1;for(std::size_t\
    \ j=1;j<width&&bound;++j)bound/=radix;if(bound)return {};\n    if(n>std::vector<std::string>{}.max_size()/radix)throw\
    \ std::length_error(\"output\");\n    std::vector<std::string> out;out.reserve(n*radix);\n\
    \    for(std::size_t i=0;i<n;++i){std::string w(width,'0');w[0]=char('0'+radix-1);auto\
    \ k=i;\n        for(auto j=width;j>1&&k;){--j;w[j]=char('0'+k%radix);k/=radix;}\n\
    \        for(int h=0;h<radix;++h){out.push_back(w);for(char& c:w)c=char('0'+(c-'0'+1)%radix);}\n\
    \    }return out;\n}\ninline std::optional<std::uint64_t> minimum_left_toggle_burns(std::string_view\
    \ s,std::string_view t){\n    if(s.size()!=t.size())throw std::invalid_argument(\"\
    equal lengths\");\n    int n=nested_words_detail::size(s.size());std::vector<int>\
    \ p;for(int i=0;i<n;++i){if(s[i]=='1')p.push_back(i);else if(s[i]!='0')throw std::invalid_argument(\"\
    binary\");if(t[i]!='0'&&t[i]!='1')throw std::invalid_argument(\"binary\");}\n\
    \    std::uint64_t out=0;std::size_t k=0;for(int i=0;i<n;++i){\n        if(t[i]=='1'){if(k==p.size())return\
    \ {};out+=p[k++]-i;}\n        else if(k<p.size()&&p[k]==i){if(k+1==p.size())return\
    \ {};out+=p[k+1]-i;k+=2;}\n    }return out;\n}\nclass FibonacciWordLetterCounts{\n\
    \    using U=std::uint64_t;using Counts=std::array<U,26>;using Positions=std::array<std::vector<U>,26>;\n\
    \    std::array<Positions,2> pos_;std::vector<U> lengths_;std::vector<Counts>\
    \ counts_;int root_=0;\n    static int id(char c){if(c<'a'||c>'z')throw std::invalid_argument(\"\
    lowercase\");return c-'a';}\n    U prefix(U r,int c)const{int v=root_;U acc=0;while(v>=2){if(r<=lengths_[v-1])--v;else{r-=lengths_[v-1];acc+=counts_[v-1][c];v-=2;}}\n\
    \        auto& p=pos_[v][c];return acc+(std::lower_bound(p.begin(),p.end(),r)-p.begin());}\n\
    public:\n    FibonacciWordLetterCounts(std::string_view x,std::string_view y,U\
    \ term,U horizon){\n        if(!term||x.empty()||y.empty())throw std::invalid_argument(\"\
    positive term, nonempty seeds\");\n        for(auto w:{x,y}){auto i=lengths_.size();lengths_.push_back(std::min<U>(w.size(),horizon));counts_.emplace_back();\n\
    \            for(std::size_t j=0;j<w.size();++j){int c=id(w[j]);if(j<lengths_.back()){pos_[i][c].push_back(j);++counts_.back()[c];}}}\n\
    \        auto add=[&](U a,U b){return a>=horizon-b?horizon:a+b;};\n        if(term>=2){root_=1;while(U(root_+1)<term&&lengths_[root_]<horizon){\n\
    \            auto u=root_;lengths_.push_back(add(lengths_[u],lengths_[u-1]));Counts\
    \ cc{};\n            for(int c=0;c<26;++c)cc[c]=add(counts_[u][c],counts_[u-1][c]);\n\
    \            counts_.push_back(cc);++root_;\n        }}\n    }\n    U size()const{return\
    \ lengths_[root_];}\n    U count(U l,U r,char c)const{int letter=id(c);if(l>r||r>size())throw\
    \ std::out_of_range(\"Fibonacci word range\");return prefix(r,letter)-prefix(l,letter);}\n\
    };\ninline std::string winning_first_letters_in_substring_game(std::string_view\
    \ s){\n    SuffixTree st(s);auto nodes=st.nodes();std::vector<int> order{0};for(std::size_t\
    \ i=0;i<order.size();++i)for(int v:nodes[order[i]].children)order.push_back(v);\n\
    \    std::vector<bool> win(nodes.size());std::string letters;\n    for(auto i=order.size();i-->0;){int\
    \ u=order[i];for(int v:nodes[u].children){int delta=nodes[v].depth-nodes[u].depth;\n\
    \            if(win[v]!=bool(delta%2)){win[u]=true;if(!u)letters.push_back(s[nodes[v].edge_begin]);}}}\n\
    \    return letters;\n}\ninline int count_balanced_factor_mirror_words(std::string_view\
    \ s){\n    using namespace nested_words_detail;\n    if(s.size()/2>=mod)throw\
    \ std::length_error(\"factorials\");\n    const int n=int(s.size()/2);std::vector<int>\
    \ fac(n+1,1),inv(n+1,1),invfac(n+1,1);\n    for(int i=2;i<=n;++i){fac[i]=int(std::int64_t(fac[i-1])*i%mod);inv[i]=int(mod-std::int64_t(mod/i)*inv[mod%i]%mod);invfac[i]=int(std::int64_t(invfac[i-1])*inv[i]%mod);}\n\
    \    std::map<std::vector<int>,int> ids;std::vector<std::vector<int>> open(1);std::int64_t\
    \ ans=1;\n    auto finish=[&](auto& kids){std::sort(kids.begin(),kids.end());ans=ans*fac[kids.size()]%mod;\n\
    \        for(std::size_t l=0,r;l<kids.size();l=r){r=l+1;while(r<kids.size()&&kids[r]==kids[l])++r;ans=ans*invfac[r-l]%mod;}\n\
    \        return ids.emplace(kids,int(ids.size())).first->second;};\n    for(char\
    \ c:s){if(c=='(')open.emplace_back();else if(c==')'&&open.size()>1){int shape=finish(open.back());open.pop_back();open.back().push_back(shape);}\n\
    \        else throw std::invalid_argument(\"Dyck word\");}if(open.size()!=1)throw\
    \ std::invalid_argument(\"Dyck word\");finish(open.back());return int(ans);\n\
    }\ninline char last_letter_after_successor_partitions(std::string_view s){\n \
    \   if(s.empty()||s.find_first_not_of(\"AB\")!=s.npos)throw std::invalid_argument(\"\
    nonempty AB word\");\n    return s.back()=='B'&&s.find(\"BA\")==s.npos?'B':'A';\n\
    }\n} // namespace eez::daily\n#line 2 \"tests/sequence_text2_34_samples.cpp\"\n\
    #include <iostream>\nusing namespace eez::daily;\nint main(int argc,char** argv){if(argc!=2)return\
    \ 2;std::string op=argv[1],s,t;int n,m;\nif(op==\"arc125_d\"||op==\"abc381_f\"\
    ){std::cin>>n;std::vector<int>a(n);for(auto& v:a){std::cin>>v;--v;}std::cout<<(op==\"\
    arc125_d\"?count_uniquely_embedded_subsequences(a):longest_subsequence_of_distinct_equal_pairs(a,20));}\n\
    else if(op==\"arc134_b\"){std::cin>>n>>s;std::cout<<least_word_by_one_subsequence_reversal(s).word;}\n\
    else if(op==\"abc455_e\"){std::cin>>n>>s;std::cout<<count_factors_with_three_distinct_frequencies(s);}\n\
    else if(op==\"arc127_b\"){std::cin>>n>>m;auto w=minimax_column_balanced_words(n,m);for(auto&\
    \ v:*w)std::cout<<v<<' ';}\nelse if(op==\"agc049_b\"){std::cin>>n>>s>>t;auto v=minimum_left_toggle_burns(s,t);if(v)std::cout<<*v;else\
    \ std::cout<<-1;}\nelse if(op==\"abc450_e\"){std::cin>>s>>t>>n;FibonacciWordLetterCounts\
    \ ix(s,t,1000000000000000000ULL,1000000000000000000ULL);while(n--){std::uint64_t\
    \ l,r;char c;std::cin>>l>>r>>c;std::cout<<ix.count(l-1,r,c)<<' ';}}\nelse if(op==\"\
    abc433_g\"){std::cin>>n;while(n--){std::cin>>s;std::cout<<(winning_first_letters_in_substring_game(s).empty()?\"\
    Bob\":\"Alice\")<<' ';}}\nelse if(op==\"arc194_d\"){std::cin>>n>>s;std::cout<<count_balanced_factor_mirror_words(s);}\n\
    else if(op==\"agc062_a\"){std::cin>>n;while(n--){std::cin>>m>>s;std::cout<<last_letter_after_successor_partitions(s)<<'\
    \ ';}}\nelse return 3;}\n"
  code: '#include "../daily/string/NestedWordOperationsAndSubsequenceClasses.hpp"

    #include <iostream>

    using namespace eez::daily;

    int main(int argc,char** argv){if(argc!=2)return 2;std::string op=argv[1],s,t;int
    n,m;

    if(op=="arc125_d"||op=="abc381_f"){std::cin>>n;std::vector<int>a(n);for(auto&
    v:a){std::cin>>v;--v;}std::cout<<(op=="arc125_d"?count_uniquely_embedded_subsequences(a):longest_subsequence_of_distinct_equal_pairs(a,20));}

    else if(op=="arc134_b"){std::cin>>n>>s;std::cout<<least_word_by_one_subsequence_reversal(s).word;}

    else if(op=="abc455_e"){std::cin>>n>>s;std::cout<<count_factors_with_three_distinct_frequencies(s);}

    else if(op=="arc127_b"){std::cin>>n>>m;auto w=minimax_column_balanced_words(n,m);for(auto&
    v:*w)std::cout<<v<<'' '';}

    else if(op=="agc049_b"){std::cin>>n>>s>>t;auto v=minimum_left_toggle_burns(s,t);if(v)std::cout<<*v;else
    std::cout<<-1;}

    else if(op=="abc450_e"){std::cin>>s>>t>>n;FibonacciWordLetterCounts ix(s,t,1000000000000000000ULL,1000000000000000000ULL);while(n--){std::uint64_t
    l,r;char c;std::cin>>l>>r>>c;std::cout<<ix.count(l-1,r,c)<<'' '';}}

    else if(op=="abc433_g"){std::cin>>n;while(n--){std::cin>>s;std::cout<<(winning_first_letters_in_substring_game(s).empty()?"Bob":"Alice")<<''
    '';}}

    else if(op=="arc194_d"){std::cin>>n>>s;std::cout<<count_balanced_factor_mirror_words(s);}

    else if(op=="agc062_a"){std::cin>>n;while(n--){std::cin>>m>>s;std::cout<<last_letter_after_successor_partitions(s)<<''
    '';}}

    else return 3;}

    '
  dependsOn:
  - daily/string/NestedWordOperationsAndSubsequenceClasses.hpp
  - daily/string/SuffixTree.hpp
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: tests/sequence_text2_34_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:58:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_34_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_34_samples.cpp
- /library/tests/sequence_text2_34_samples.cpp.html
title: tests/sequence_text2_34_samples.cpp
---
