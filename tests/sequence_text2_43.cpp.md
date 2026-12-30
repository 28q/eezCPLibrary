---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/NamedWordPrefixesAndBoundaryPlans.hpp
    title: "\u63A5\u982D\u8F9E\u3078\u306E\u5358\u5C04\u5272\u5F53\u30FB\u4E00\u81F4\
      \u9806\u5E8F\u30FB\u51FA\u73FE\u983B\u5EA6\u306E\u6700\u5927\u5316"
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
  bundledCode: "#line 2 \"daily/string/NamedWordPrefixesAndBoundaryPlans.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/string/NamedWordPrefixesAndBoundaryPlans.hpp.html\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/string/NamedWordPrefixesAndBoundaryPlans.hpp\"\
    \n#include <array>\n#include <charconv>\n#line 9 \"daily/string/NamedWordPrefixesAndBoundaryPlans.hpp\"\
    \n#include <map>\n#include <optional>\n#include <queue>\n#include <set>\n#line\
    \ 15 \"daily/string/NamedWordPrefixesAndBoundaryPlans.hpp\"\n#include <string>\n\
    #line 19 \"daily/string/NamedWordPrefixesAndBoundaryPlans.hpp\"\nnamespace eez::daily\
    \ {\ninline std::vector<std::size_t> minimum_total_distinct_name_prefix_lengths(std::span<const\
    \ std::string> words){\n    using Z=std::size_t;const auto none=words.size();struct\
    \ Node{std::map<unsigned char,Z> child;Z depth,id;};\n    std::vector<Node> tr{{{},0,none}};for(Z\
    \ i=0;i<words.size();++i){Z p=0;if(words[i].empty())throw std::invalid_argument(\"\
    empty name\");\n        for(unsigned char c:words[i]){auto at=tr[p].child.find(c);if(at==tr[p].child.end()){auto\
    \ next=tr.size();auto depth=tr[p].depth+1;tr[p].child[c]=next;tr.push_back({{},depth,none});p=next;}else\
    \ p=at->second;}\n        if(tr[p].id!=none)throw std::invalid_argument(\"duplicate\
    \ name\");\n        tr[p].id=i;\n    }\n    std::vector<std::set<std::pair<Z,Z>>>\
    \ bag(tr.size());\n    for(auto p=tr.size();p--;){for(auto [c,v]:tr[p].child){(void)c;if(bag[p].size()<bag[v].size())bag[p].swap(bag[v]);bag[p].merge(bag[v]);}\n\
    \        if(tr[p].id!=none)bag[p].emplace(tr[p].depth,tr[p].id);else if(p&&!bag[p].empty()){auto\
    \ it=std::prev(bag[p].end());auto id=it->second;bag[p].erase(it);bag[p].emplace(tr[p].depth,id);}\n\
    \    }\n    std::vector<Z> lens(none);for(auto [depth,id]:bag[0])lens[id]=depth;return\
    \ lens;\n}\ninline int count_dyck_words_containing_literal(int pairs,std::string_view\
    \ w){\n    constexpr int mod=1000000007;if(pairs<0||pairs>std::numeric_limits<int>::max()/2)throw\
    \ std::invalid_argument(\"invalid pair count\");\n    for(char c:w)if(c!='('&&c!=')')throw\
    \ std::invalid_argument(\"not a bracket\");\n    if(w.size()>std::size_t(2*pairs))return\
    \ 0;\n    int m=int(w.size());std::vector<int> pf(m);for(int i=1,j=0;i<m;++i){while(j&&w[i]!=w[j])j=pf[j-1];if(w[i]==w[j])++j;pf[i]=j;}\n\
    \    std::vector<std::array<int,2>> tr(m+1);for(int j=0;j<m;++j)for(int k=0;k<2;++k){char\
    \ c=k?')':'(';tr[j][k]=c==w[j]?j+1:(j?tr[pf[j-1]][k]:0);}tr[m]={m,m};\n    auto\
    \ idx=[&](int b,int j){return std::size_t(b)*(m+std::size_t(1))+j;};\n    std::vector<int>\
    \ a(idx(pairs,m)+1),b(a.size());a[0]=1;for(int t=0;t<2*pairs;++t){std::fill(b.begin(),b.end(),0);for(int\
    \ h=0;h<=pairs;++h)for(int j=0;j<=m;++j){int val=a[idx(h,j)];if(!val)continue;\n\
    \        auto add=[&](int d,int k){auto& dest=b[idx(d,tr[j][k])];dest+=val;if(dest>=mod)dest-=mod;};if(h<pairs)add(h+1,0);if(h>0)add(h-1,1);\n\
    \    }\n    a.swap(b);}\n    return a[idx(0,m)];\n}\nclass DisjointClassStarPattern{\n\
    \    std::array<bool,256> good_{};std::string p_;std::size_t star_;\npublic:\n\
    \    DisjointClassStarPattern(std::string pattern,std::string_view good):p_(std::move(pattern)),star_(p_.find('*')){\n\
    \        if(star_!=p_.npos&&p_.find('*',star_+1)!=p_.npos)throw std::invalid_argument(\"\
    multiple stars\");\n        for(unsigned char c:good)good_[c]=true;\n    }\n \
    \   bool matches(std::string_view s)const{auto fits=[&](std::size_t i,std::size_t\
    \ j){return p_[i]=='?'?good_[static_cast<unsigned char>(s[j])]:p_[i]==s[j];};\n\
    \        auto have=star_!=p_.npos;auto len=p_.size()-have;if(s.size()<len||(!have&&s.size()!=len))return\
    \ false;auto prefix=have?star_:p_.size();for(std::size_t i=0;i<prefix;++i)if(!fits(i,i))return\
    \ false;\n        if(!have)return true;\n        auto middle=s.size()-len;for(std::size_t\
    \ j=star_;j<star_+middle;++j)if(good_[static_cast<unsigned char>(s[j])])return\
    \ false;\n        for(auto i=star_+1;i<p_.size();++i)if(!fits(i,i-1+middle))return\
    \ false;\n        return true;\n    }\n};\ninline std::optional<std::vector<std::size_t>>\
    \ order_dictionary_patterns_for_first_matches(std::span<const std::string> patterns,std::span<const\
    \ std::pair<std::string,std::size_t>> requests){\n    using Z=std::size_t;Z n=patterns.size(),w=n?patterns[0].size():0;if(w>12)throw\
    \ std::length_error(\"pattern width exceeds 12\");std::map<std::string,Z> ids;\n\
    \    for(Z i=0;i<n;++i){if(patterns[i].size()!=w||!ids.emplace(patterns[i],i).second)throw\
    \ std::invalid_argument(\"invalid dictionary\");}\n    std::vector<std::vector<Z>>\
    \ g(n);std::vector<Z> in(n);\n    for(auto& [word,first]:requests){if(first>=n||word.size()!=w||word.find('_')!=word.npos)throw\
    \ std::invalid_argument(\"bad first-match request\");bool own=false;\n       \
    \ for(unsigned m=0;m<(1u<<w);++m){auto key=word;for(Z j=0;j<w;++j)if(m>>j&1)key[j]='_';auto\
    \ it=ids.find(key);if(it==ids.end())continue;auto v=it->second;if(v==first)own=true;else{g[first].push_back(v);++in[v];}}if(!own)return\
    \ {};\n    }\n    std::vector<Z> order;for(Z i=0;i<n;++i)if(!in[i])order.push_back(i);for(Z\
    \ j=0;j<order.size();++j)for(auto v:g[order[j]])if(--in[v]==0)order.push_back(v);if(order.size()!=n)return\
    \ {};return order;\n}\nstruct AllowedEndFactorScore{std::uint64_t score;int l,r,count;};\n\
    inline AllowedEndFactorScore longest_times_allowed_end_frequency(std::string_view\
    \ s,std::string_view forbidden){\n    if(forbidden.size()!=s.size())throw std::invalid_argument(\"\
    mask length\");\n    for(char c:forbidden)if(c!='0'&&c!='1')throw std::invalid_argument(\"\
    invalid mask\");\n    SuffixTree tree{std::string(s.rbegin(),s.rend())};int n=int(s.size());auto\
    \ sa=tree.suffix_array();std::vector<int> prefix(sa.size()+1),next(sa.size()+1,int(sa.size()));\n\
    \    for(auto i=sa.size();i--;){bool yes=sa[i]!=n&&forbidden[n-1-sa[i]]=='0';next[i]=yes?int(i):next[i+1];}\n\
    \    for(std::size_t i=0;i<sa.size();++i)prefix[i+1]=prefix[i]+(next[i]==int(i));\n\
    \    AllowedEndFactorScore best{0,0,0,0};for(auto& node:tree.nodes()){\n     \
    \   int cnt=prefix[node.rank_end]-prefix[node.rank_begin];auto score=std::uint64_t(node.depth)*cnt;if(score>best.score){int\
    \ end=n-sa[next[node.rank_begin]];best={score,end-node.depth,end,cnt};}\n    }return\
    \ best;\n}\ninline std::optional<std::string> shortest_ambiguous_prefix_suffix_abbreviation(std::string_view\
    \ a,std::string_view b){\n    if(a.size()<2||b.size()<2)return {};\n    std::array<std::size_t,256>\
    \ last;last.fill(b.npos);for(std::size_t j=0;j+1<b.size();++j)last[static_cast<unsigned\
    \ char>(b[j])]=j;\n    std::optional<std::pair<std::size_t,std::size_t>> best;for(std::size_t\
    \ i=1;i<a.size();++i){auto j=last[static_cast<unsigned char>(a[i])];if(j==b.npos)continue;\n\
    \        if(!best||i+(b.size()-j)<best->first+(b.size()-best->second))best=std::pair{i,j};\n\
    \    }if(!best)return {};return std::string(a.substr(0,best->first))+std::string(b.substr(best->second));\n\
    }\ninline std::vector<std::vector<std::string>> preorder_arity_labels_by_depth(std::string_view\
    \ text){\n    std::vector<std::vector<std::string>> levels;std::vector<std::size_t>\
    \ pending;\n    if(text.empty())return levels;\n    std::size_t p=0;while(p<text.size()){auto\
    \ comma=text.find(',',p);if(comma==text.npos||comma==p)throw std::invalid_argument(\"\
    expected label and arity\");auto name=text.substr(p,comma-p);for(char c:name)if(!(c>='a'&&c<='z')&&!(c>='A'&&c<='Z'))throw\
    \ std::invalid_argument(\"nonletter\");\n        p=comma+1;comma=text.find(',',p);auto\
    \ end=comma==text.npos?text.size():comma;std::size_t children;auto parsed=std::from_chars(text.data()+p,text.data()+end,children);\n\
    \        if(p==end||parsed.ec!=std::errc{}||parsed.ptr!=text.data()+end)throw\
    \ std::invalid_argument(\"invalid arity\");\n        while(!pending.empty()&&!pending.back())pending.pop_back();\n\
    \        auto d=pending.size();if(d==levels.size())levels.emplace_back();\n  \
    \      levels[d].emplace_back(name);if(!pending.empty())--pending.back();if(children)pending.push_back(children);if(comma==text.npos)break;p=end+1;if(p==text.size())throw\
    \ std::invalid_argument(\"trailing separator\");\n    }\n    for(auto x:pending)if(x)throw\
    \ std::invalid_argument(\"missing children\");\n    return levels;\n}\nstruct\
    \ ShortPalindromeLetterRepairs{std::string word;std::vector<std::size_t> edited;};\n\
    inline ShortPalindromeLetterRepairs minimum_replacements_avoiding_short_palindromes(std::string_view\
    \ s){\n    std::array<std::size_t,26> prev;prev.fill(s.npos);ShortPalindromeLetterRepairs\
    \ p{std::string(s),{}};\n    for(std::size_t i=0;i<s.size();++i){char c=s[i];if(c<'a'||c>'z')throw\
    \ std::invalid_argument(\"expected lowercase\");auto& v=prev[c-'a'];if(v!=s.npos&&i-v<=2)p.edited.push_back(i);else\
    \ v=i;}\n    for(auto i:p.edited){for(char c='a';c<='z';++c){if(c==s[i]||(i&&p.word[i-1]==c)||(i>=2&&p.word[i-2]==c)||(s.size()-i>1&&p.word[i+1]==c)||(s.size()-i>2&&p.word[i+2]==c))continue;p.word[i]=c;break;}}\n\
    \    return p;\n}\ninline std::optional<std::pair<std::size_t,std::size_t>> factor_disproving_full_alphabet_balance(std::string_view\
    \ s){\n    std::array<bool,256> used{};std::size_t kinds=0;for(unsigned char c:s)if(!used[c]){used[c]=true;++kinds;}if(!kinds)return\
    \ {};\n    std::array<std::size_t,256> freq{};std::size_t have=0;for(std::size_t\
    \ i=0;i<s.size();++i){have+=freq[static_cast<unsigned char>(s[i])]++==0;if(i>=kinds)have-=--freq[static_cast<unsigned\
    \ char>(s[i-kinds])]==0;if(i+1>=kinds&&have!=kinds)return std::pair{i+1-kinds,i+1};}return\
    \ {};\n}\ninline std::optional<std::vector<int>> assign_team_codes_with_reserved_primaries(std::span<const\
    \ std::pair<std::string,std::string>> codes){\n    std::map<std::string,std::vector<std::size_t>>\
    \ by;for(std::size_t i=0;i<codes.size();++i)by[codes[i].first].push_back(i);std::vector<int>\
    \ mode(codes.size());std::vector<std::size_t> q;\n    auto force=[&](std::size_t\
    \ i){if(!mode[i]){mode[i]=1;q.push_back(i);}};for(auto& [k,ids]:by){(void)k;if(ids.size()>1)for(auto\
    \ i:ids)force(i);}\n    std::set<std::string> taken;for(std::size_t j=0;j<q.size();++j){auto&\
    \ second=codes[q[j]].second;if(!taken.insert(second).second)return {};auto it=by.find(second);if(it!=by.end())for(auto\
    \ v:it->second)force(v);}\n    return mode;\n}\n} // namespace eez::daily\n#line\
    \ 2 \"tests/sequence_text2_43.cpp\"\n#include <cassert>\n#include <iostream>\n\
    #line 5 \"tests/sequence_text2_43.cpp\"\n#include <random>\nusing namespace eez::daily;using\
    \ Z=std::size_t;using S=std::string;static Z checks;\ntemplate<class F>static\
    \ void words(const S&abc,int n,F&& f,S w={}){f(w);if(n)for(char c:abc)words(abc,n-1,f,w+c);}\n\
    static void prefixes(){std::vector<S> dict;words(\"ab\",3,[&](S s){if(!s.empty())dict.push_back(s);});std::mt19937\
    \ g(2943);for(int z=0;z<1500;++z){std::shuffle(dict.begin(),dict.end(),g);int\
    \ n=g()%8;auto ws=std::span<const S>(dict.data(),n);auto lens=minimum_total_distinct_name_prefix_lengths(ws);std::set<S>\
    \ used;Z best=100;\n    auto rec=[&](auto&& self,int i,Z cost)->void{if(cost>=best)return;if(i==n){best=cost;return;}for(Z\
    \ j=1;j<=ws[i].size();++j){auto p=ws[i].substr(0,j);if(!used.insert(p).second)continue;self(self,i+1,cost+j);used.erase(p);}};rec(rec,0,0);assert(std::accumulate(lens.begin(),lens.end(),Z{})==best);for(int\
    \ i=0;i<n;++i)assert(lens[i]&&lens[i]<=ws[i].size()&&used.insert(ws[i].substr(0,lens[i])).second);++checks;}\n\
    \    for(int k=0;k<=6;++k){std::vector<S> bal;words(\"()\",2*k,[&](S w){if(int(w.size())!=2*k)return;int\
    \ b=0;for(char c:w){b+=c=='('?1:-1;if(b<0)return;}if(!b)bal.push_back(w);});words(\"\
    ()\",5,[&](S s){int c=0;for(auto& w:bal)c+=w.find(s)!=s.npos;assert(count_dyck_words_containing_literal(k,s)==c);++checks;});}\n\
    }\nstatic void patterns(){words(\"ab?*\",4,[](S p){if(std::count(p.begin(),p.end(),'*')>1)return;DisjointClassStarPattern\
    \ match(p,\"a\");words(\"ab\",5,[&](S s){auto rec=[&](auto&&self,Z i,Z j)->bool{if(i==p.size())return\
    \ j==s.size();if(p[i]=='*')return self(self,i+1,j)||(j<s.size()&&s[j]=='b'&&self(self,i,j+1));return\
    \ j<s.size()&&(p[i]==s[j]||(p[i]=='?'&&s[j]=='a'))&&self(self,i+1,j+1);};assert(match.matches(s)==rec(rec,0,0));++checks;});});\n\
    \    std::mt19937 g(643);std::vector<S> pool;words(\"ab_\",2,[&](S w){if(w.size()==2)pool.push_back(w);});for(int\
    \ z=0;z<1450;++z){std::shuffle(pool.begin(),pool.end(),g);Z n=1+g()%6;auto ws=std::span<const\
    \ S>(pool.data(),n);std::vector<std::pair<S,Z>> queries(g()%7);for(auto& [w,i]:queries){w=S{char('a'+g()%2),char('a'+g()%2)};i=g()%n;}\n\
    \        auto valid=[&](const std::vector<Z>& ord){for(auto& [w,i]:queries){Z\
    \ first=n;for(auto a:ord){if((ws[a][0]=='_'||ws[a][0]==w[0])&&(ws[a][1]=='_'||ws[a][1]==w[1])){first=a;break;}}if(first!=i)return\
    \ false;}return true;};\n        std::vector<Z> perm(n);std::iota(perm.begin(),perm.end(),0);bool\
    \ any=false;do{if(valid(perm)){any=true;break;}}while(std::next_permutation(perm.begin(),perm.end()));auto\
    \ got=order_dictionary_patterns_for_first_matches(ws,queries);assert(bool(got)==any);if(got)assert(valid(*got));++checks;}\n\
    }\nstatic void factors(){words(\"ab\",7,[](S s){for(unsigned m=0;m<(1u<<s.size());++m){S\
    \ mask(s.size(),'0');std::map<S,int> freq;for(Z r=0;r<s.size();++r){if(m>>r&1){mask[r]='1';continue;}for(Z\
    \ l=0;l<=r;++l)++freq[s.substr(l,r+1-l)];}Z best=0;for(auto& [w,f]:freq)best=std::max(best,w.size()*f);auto\
    \ p=longest_times_allowed_end_frequency(s,mask);assert(p.score==best);if(best){auto\
    \ w=s.substr(p.l,p.r-p.l);assert(mask[p.r-1]=='0'&&freq[w]==p.count&&p.score==w.size()*p.count);}++checks;}});\n\
    \    words(\"ab\",5,[](S a){words(\"ab\",5,[&](S b){std::map<S,int> ways;for(Z\
    \ i=1;i<=a.size();++i)for(Z j=0;j<b.size();++j)++ways[a.substr(0,i)+b.substr(j)];Z\
    \ best=S::npos;for(auto& [w,c]:ways)if(c>=2)best=std::min(best,w.size());auto\
    \ opt=shortest_ambiguous_prefix_suffix_abbreviation(a,b);assert(bool(opt)==(best!=S::npos));if(opt)assert(ways[*opt]>=2&&opt->size()==best);++checks;});});\n\
    }\nstatic void labels(){std::mt19937 g(431);for(int z=0;z<1550;++z){S encoded;std::vector<std::vector<S>>levels;auto\
    \ make=[&](auto&& self,int depth)->void{int n=depth<4?int(g()%3):0;if(int(levels.size())<=depth)levels.emplace_back();S\
    \ w(1,char('A'+g()%5));levels[depth].push_back(w);if(!encoded.empty())encoded+=',';encoded+=w+','+std::to_string(n);while(n--)self(self,depth+1);};int\
    \ n=g()%5;while(n--)make(make,0);assert(preorder_arity_labels_by_depth(encoded)==levels);++checks;}\n\
    \    for(auto s:{\"a,1\",\"a,0,\",\"a,2,b,0\",\"1,0\",\"a,-1\",\"a,,1\",\"a,9999999999999999999999999\"\
    ,\"a,1,x,0,b\"}){bool bad=false;try{(void)preorder_arity_labels_by_depth(s);}catch(const\
    \ std::invalid_argument&){bad=true;}assert(bad);++checks;}\n    words(\"abc\"\
    ,7,[](S s){int keep=0;for(unsigned m=0;m<(1u<<s.size());++m){bool ok=true;int\
    \ cnt=0;for(Z i=0;i<s.size();++i)if((m>>i)&1){++cnt;for(auto j=i+1;j<s.size()&&j<=i+2;++j)if(m>>j&1&&s[i]==s[j])ok=false;}if(ok)keep=std::max(keep,cnt);}auto\
    \ plan=minimum_replacements_avoiding_short_palindromes(s);assert(plan.word.size()==s.size()&&plan.edited.size()==s.size()-keep);std::vector<Z>\
    \ edited;for(Z i=0;i<s.size();++i){if(s[i]!=plan.word[i])edited.push_back(i);if(i)assert(plan.word[i]!=plan.word[i-1]);if(i>1)assert(plan.word[i]!=plan.word[i-2]);}assert(edited==plan.edited);++checks;\n\
    \        auto bad=[&](Z l,Z r){std::map<char,int> f;for(char c:s)f[c]=0;for(auto\
    \ i=l;i<r;++i)++f[s[i]];for(auto x:f)for(auto y:f)if(x.second>y.second+1)return\
    \ true;return false;};bool no=false;for(Z l=0;l<s.size();++l)for(auto r=l+1;r<=s.size();++r)no|=bad(l,r);auto\
    \ p=factor_disproving_full_alphabet_balance(s);assert(bool(p)==no);if(p)assert(bad(p->first,p->second));++checks;});\n\
    \    for(int z=0;z<3600;++z){Z n=g()%8;std::vector<std::pair<S,S>> codes(n);for(auto&\
    \ [a,b]:codes){a=S(1,char('A'+g()%5));b=S(1,char('A'+g()%5));}auto valid=[&](unsigned\
    \ m){std::set<S> used,forbid;for(Z j=0;j<n;++j)if(m>>j&1)forbid.insert(codes[j].first);for(Z\
    \ j=0;j<n;++j){bool mode=m>>j&1;if(!mode&&forbid.contains(codes[j].first))return\
    \ false;if(!used.insert(mode?codes[j].second:codes[j].first).second)return false;}return\
    \ true;};bool any=false;for(unsigned m=0;m<(1u<<n);++m)any|=valid(m);auto got=assign_team_codes_with_reserved_primaries(codes);assert(bool(got)==any);if(got){unsigned\
    \ m=0;for(Z j=0;j<n;++j)m|=unsigned((*got)[j])<<j;assert(valid(m));}++checks;}\n\
    }\nint main(){prefixes();patterns();factors();labels();std::cout<<checks<<\" independent\
    \ checks\\n\";}\n"
  code: "#include \"../daily/string/NamedWordPrefixesAndBoundaryPlans.hpp\"\n#include\
    \ <cassert>\n#include <iostream>\n#include <numeric>\n#include <random>\nusing\
    \ namespace eez::daily;using Z=std::size_t;using S=std::string;static Z checks;\n\
    template<class F>static void words(const S&abc,int n,F&& f,S w={}){f(w);if(n)for(char\
    \ c:abc)words(abc,n-1,f,w+c);}\nstatic void prefixes(){std::vector<S> dict;words(\"\
    ab\",3,[&](S s){if(!s.empty())dict.push_back(s);});std::mt19937 g(2943);for(int\
    \ z=0;z<1500;++z){std::shuffle(dict.begin(),dict.end(),g);int n=g()%8;auto ws=std::span<const\
    \ S>(dict.data(),n);auto lens=minimum_total_distinct_name_prefix_lengths(ws);std::set<S>\
    \ used;Z best=100;\n    auto rec=[&](auto&& self,int i,Z cost)->void{if(cost>=best)return;if(i==n){best=cost;return;}for(Z\
    \ j=1;j<=ws[i].size();++j){auto p=ws[i].substr(0,j);if(!used.insert(p).second)continue;self(self,i+1,cost+j);used.erase(p);}};rec(rec,0,0);assert(std::accumulate(lens.begin(),lens.end(),Z{})==best);for(int\
    \ i=0;i<n;++i)assert(lens[i]&&lens[i]<=ws[i].size()&&used.insert(ws[i].substr(0,lens[i])).second);++checks;}\n\
    \    for(int k=0;k<=6;++k){std::vector<S> bal;words(\"()\",2*k,[&](S w){if(int(w.size())!=2*k)return;int\
    \ b=0;for(char c:w){b+=c=='('?1:-1;if(b<0)return;}if(!b)bal.push_back(w);});words(\"\
    ()\",5,[&](S s){int c=0;for(auto& w:bal)c+=w.find(s)!=s.npos;assert(count_dyck_words_containing_literal(k,s)==c);++checks;});}\n\
    }\nstatic void patterns(){words(\"ab?*\",4,[](S p){if(std::count(p.begin(),p.end(),'*')>1)return;DisjointClassStarPattern\
    \ match(p,\"a\");words(\"ab\",5,[&](S s){auto rec=[&](auto&&self,Z i,Z j)->bool{if(i==p.size())return\
    \ j==s.size();if(p[i]=='*')return self(self,i+1,j)||(j<s.size()&&s[j]=='b'&&self(self,i,j+1));return\
    \ j<s.size()&&(p[i]==s[j]||(p[i]=='?'&&s[j]=='a'))&&self(self,i+1,j+1);};assert(match.matches(s)==rec(rec,0,0));++checks;});});\n\
    \    std::mt19937 g(643);std::vector<S> pool;words(\"ab_\",2,[&](S w){if(w.size()==2)pool.push_back(w);});for(int\
    \ z=0;z<1450;++z){std::shuffle(pool.begin(),pool.end(),g);Z n=1+g()%6;auto ws=std::span<const\
    \ S>(pool.data(),n);std::vector<std::pair<S,Z>> queries(g()%7);for(auto& [w,i]:queries){w=S{char('a'+g()%2),char('a'+g()%2)};i=g()%n;}\n\
    \        auto valid=[&](const std::vector<Z>& ord){for(auto& [w,i]:queries){Z\
    \ first=n;for(auto a:ord){if((ws[a][0]=='_'||ws[a][0]==w[0])&&(ws[a][1]=='_'||ws[a][1]==w[1])){first=a;break;}}if(first!=i)return\
    \ false;}return true;};\n        std::vector<Z> perm(n);std::iota(perm.begin(),perm.end(),0);bool\
    \ any=false;do{if(valid(perm)){any=true;break;}}while(std::next_permutation(perm.begin(),perm.end()));auto\
    \ got=order_dictionary_patterns_for_first_matches(ws,queries);assert(bool(got)==any);if(got)assert(valid(*got));++checks;}\n\
    }\nstatic void factors(){words(\"ab\",7,[](S s){for(unsigned m=0;m<(1u<<s.size());++m){S\
    \ mask(s.size(),'0');std::map<S,int> freq;for(Z r=0;r<s.size();++r){if(m>>r&1){mask[r]='1';continue;}for(Z\
    \ l=0;l<=r;++l)++freq[s.substr(l,r+1-l)];}Z best=0;for(auto& [w,f]:freq)best=std::max(best,w.size()*f);auto\
    \ p=longest_times_allowed_end_frequency(s,mask);assert(p.score==best);if(best){auto\
    \ w=s.substr(p.l,p.r-p.l);assert(mask[p.r-1]=='0'&&freq[w]==p.count&&p.score==w.size()*p.count);}++checks;}});\n\
    \    words(\"ab\",5,[](S a){words(\"ab\",5,[&](S b){std::map<S,int> ways;for(Z\
    \ i=1;i<=a.size();++i)for(Z j=0;j<b.size();++j)++ways[a.substr(0,i)+b.substr(j)];Z\
    \ best=S::npos;for(auto& [w,c]:ways)if(c>=2)best=std::min(best,w.size());auto\
    \ opt=shortest_ambiguous_prefix_suffix_abbreviation(a,b);assert(bool(opt)==(best!=S::npos));if(opt)assert(ways[*opt]>=2&&opt->size()==best);++checks;});});\n\
    }\nstatic void labels(){std::mt19937 g(431);for(int z=0;z<1550;++z){S encoded;std::vector<std::vector<S>>levels;auto\
    \ make=[&](auto&& self,int depth)->void{int n=depth<4?int(g()%3):0;if(int(levels.size())<=depth)levels.emplace_back();S\
    \ w(1,char('A'+g()%5));levels[depth].push_back(w);if(!encoded.empty())encoded+=',';encoded+=w+','+std::to_string(n);while(n--)self(self,depth+1);};int\
    \ n=g()%5;while(n--)make(make,0);assert(preorder_arity_labels_by_depth(encoded)==levels);++checks;}\n\
    \    for(auto s:{\"a,1\",\"a,0,\",\"a,2,b,0\",\"1,0\",\"a,-1\",\"a,,1\",\"a,9999999999999999999999999\"\
    ,\"a,1,x,0,b\"}){bool bad=false;try{(void)preorder_arity_labels_by_depth(s);}catch(const\
    \ std::invalid_argument&){bad=true;}assert(bad);++checks;}\n    words(\"abc\"\
    ,7,[](S s){int keep=0;for(unsigned m=0;m<(1u<<s.size());++m){bool ok=true;int\
    \ cnt=0;for(Z i=0;i<s.size();++i)if((m>>i)&1){++cnt;for(auto j=i+1;j<s.size()&&j<=i+2;++j)if(m>>j&1&&s[i]==s[j])ok=false;}if(ok)keep=std::max(keep,cnt);}auto\
    \ plan=minimum_replacements_avoiding_short_palindromes(s);assert(plan.word.size()==s.size()&&plan.edited.size()==s.size()-keep);std::vector<Z>\
    \ edited;for(Z i=0;i<s.size();++i){if(s[i]!=plan.word[i])edited.push_back(i);if(i)assert(plan.word[i]!=plan.word[i-1]);if(i>1)assert(plan.word[i]!=plan.word[i-2]);}assert(edited==plan.edited);++checks;\n\
    \        auto bad=[&](Z l,Z r){std::map<char,int> f;for(char c:s)f[c]=0;for(auto\
    \ i=l;i<r;++i)++f[s[i]];for(auto x:f)for(auto y:f)if(x.second>y.second+1)return\
    \ true;return false;};bool no=false;for(Z l=0;l<s.size();++l)for(auto r=l+1;r<=s.size();++r)no|=bad(l,r);auto\
    \ p=factor_disproving_full_alphabet_balance(s);assert(bool(p)==no);if(p)assert(bad(p->first,p->second));++checks;});\n\
    \    for(int z=0;z<3600;++z){Z n=g()%8;std::vector<std::pair<S,S>> codes(n);for(auto&\
    \ [a,b]:codes){a=S(1,char('A'+g()%5));b=S(1,char('A'+g()%5));}auto valid=[&](unsigned\
    \ m){std::set<S> used,forbid;for(Z j=0;j<n;++j)if(m>>j&1)forbid.insert(codes[j].first);for(Z\
    \ j=0;j<n;++j){bool mode=m>>j&1;if(!mode&&forbid.contains(codes[j].first))return\
    \ false;if(!used.insert(mode?codes[j].second:codes[j].first).second)return false;}return\
    \ true;};bool any=false;for(unsigned m=0;m<(1u<<n);++m)any|=valid(m);auto got=assign_team_codes_with_reserved_primaries(codes);assert(bool(got)==any);if(got){unsigned\
    \ m=0;for(Z j=0;j<n;++j)m|=unsigned((*got)[j])<<j;assert(valid(m));}++checks;}\n\
    }\nint main(){prefixes();patterns();factors();labels();std::cout<<checks<<\" independent\
    \ checks\\n\";}\n"
  dependsOn:
  - daily/string/NamedWordPrefixesAndBoundaryPlans.hpp
  - daily/string/SuffixTree.hpp
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: tests/sequence_text2_43.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:41:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_43.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_43.cpp
- /library/tests/sequence_text2_43.cpp.html
title: tests/sequence_text2_43.cpp
---
