---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  - icon: ':warning:'
    path: daily/string/SuffixTree.hpp
    title: "\u5727\u7E2E\u63A5\u5C3E\u8F9E\u6728\u306E\u8FBA\u3068\u63A5\u5C3E\u8F9E\
      \u7BC4\u56F2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_43.cpp
    title: tests/sequence_text2_43.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_43_samples.cpp
    title: tests/sequence_text2_43_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/NamedWordPrefixesAndBoundaryPlans.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/NamedWordPrefixesAndBoundaryPlans.hpp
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
    \ v:it->second)force(v);}\n    return mode;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/NamedWordPrefixesAndBoundaryPlans.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/NamedWordPrefixesAndBoundaryPlans.hpp.html\n\
    #include \"SuffixTree.hpp\"\n#include <algorithm>\n#include <array>\n#include\
    \ <charconv>\n#include <cstdint>\n#include <limits>\n#include <map>\n#include\
    \ <optional>\n#include <queue>\n#include <set>\n#include <span>\n#include <stdexcept>\n\
    #include <string>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    namespace eez::daily {\ninline std::vector<std::size_t> minimum_total_distinct_name_prefix_lengths(std::span<const\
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
    \ v:it->second)force(v);}\n    return mode;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/SuffixTree.hpp
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: daily/string/NamedWordPrefixesAndBoundaryPlans.hpp
  requiredBy:
  - tests/sequence_text2_43_samples.cpp
  - tests/sequence_text2_43.cpp
  timestamp: '2026-12-27 18:41:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/NamedWordPrefixesAndBoundaryPlans.hpp
layout: document
title: "\u63A5\u982D\u8F9E\u3078\u306E\u5358\u5C04\u5272\u5F53\u30FB\u4E00\u81F4\u9806\
  \u5E8F\u30FB\u51FA\u73FE\u983B\u5EA6\u306E\u6700\u5927\u5316"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-assign-distinct-nonempty-prefixes-minimum-total-length"></a>

## 辞書文字列間で重ならない非空略称の最小総長割当

相異なる非空語それぞれを、その語の非空接頭辞に短縮する。短縮後も全て相異なるように残す総文字数の最小を実現する長さを求める。

- **API:** `minimum_total_distinct_name_prefix_lengths(words)`。他の元語の全文と一致する略称も許す。
- **根拠:** トライ木の子の達成長を併合する。語が終端する節点はその語に必要。使われない非根の節点はその部分木で最長の割当を一つここまで縮める。深さ順に並べたベクトルは最長を縮める更新で成分ごと最小となり、併合と祖先での同じ更新でも優越性を保つ。
- **計算量:** 総長L・語数D。小さい集合を大きい集合に合わせ $O(L\log^2(D+2))$ 時間、$O(L+D)$ 空間。

<a id="text-count-dyck-words-containing-bracket-literal"></a>

## 指定した括弧列を途中に含む正しい括弧語を数える

括弧対の数Nと括弧語Pを与える。Pを連続部分として一度以上含む長さ2Nの正しい括弧語を数える。

- **API:** `count_dyck_words_containing_literal(pairs,pattern)`。Pは正しい括弧列でなくてもよい。空パターンは全ての語に含まれる。
- **根拠:** 現在の深さとPの一致接頭長を状態にして括弧を一字ずつ置く。一度Pに達した状態は吸収するので複数出現や重なりでも一語一回となる。深さが負にならず最後に0であれば正しい。
- **計算量:** パターン長Mに対して $O(N^2(M+1))$ 時間、$O(N(M+1))$ 空間。

<a id="text-match-complement-alphabets-for-question-and-star"></a>

## ? と * の対になる文字集合によるワイルドカード照合

? は指定集合に属する1文字、* は同集合に属さない文字からなる任意長列、その他はリテラルを表す。各入力文字列のパターン一致可否を求める。

- **API:** `DisjointClassStarPattern(pattern,good); matches(s)`。バイト単位。星は高々一個、空列にも一致する。
- **根拠:** 星以外の消費長は全て1なので、本文長が決まると星の対応部分も決まる。前後を固定して照合し、中間で許可集合の補集合への所属を確認する。
- **計算量:** 前処理 $O(P+A)$、照合 $O(N+P)$、保持 $O(P+256)$（Pはパターン長、Aは指定文字数）。

<a id="text-order-masked-dictionary-for-prescribed-first-matches"></a>

## 各クエリに対する最初の一致候補の指定を満たす辞書順序

同じ幅の辞書行には任意一字に合う穴を置ける。本文語とその最初の一致先としたい行の一覧に対し、全条件を満たす辞書順序を一つ求める。

- **API:** `order_dictionary_patterns_for_first_matches(patterns,requests)`。幅W≤12。辞書行は相異なる。穴は下線。入力語は穴を含まない。
- **根拠:** 各入力のマスク2のW乗通りを調べ、一致する他の行全てに対して指定行が先であるという辺を張る。指定行自身が合うことと制約グラフが非巡回であることが必要十分。
- **計算量:** 辞書D・照会Q・辺Eで $O((D+Q2^W)W\log(D+1)+E)$ 時間、$O(DW+E)$ 空間。

<a id="text-maximize-factor-length-times-allowed-ending-frequency"></a>

## 許可終端での部分文字列出現数とその長さの積の最大化

本文と禁止終端マスクを与える。非空部分語の長さと、禁止されていない位置で終わるその語の出現数の積を最大化する。

- **API:** `longest_times_allowed_end_frequency(s,forbidden)`。マスク0は許可、1は禁止。正の達成値がなければ空区間と0。
- **根拠:** 逆順テキストの許可始点を接尾辞順位上で累積する。圧縮接尾辞木の辺の内部では出現集合が変わらず、深いほど積が大きいから全節点だけで十分。許可されている実際の代表終端も復元する。
- **計算量:** 索引込み $O(N\log N)$ 時間・空間。

<a id="text-shortest-abbreviation-with-two-prefix-suffix-cuts"></a>

## 二通り以上に切れる接頭辞と接尾辞の最短略語を求める

二語S,Tに対し、非空なSの接頭辞と非空なTの接尾辞の連結として異なる二分位置を二つ以上持つ最短語を求める。

- **API:** `shortest_ambiguous_prefix_suffix_abbreviation(s,t)`。分ける二片は各々非空。
- **根拠:** 二箇所で切れるなら間の全境界でも切れるため、隣接する二つの境界があれば十分。それらの間の一文字を共有し、左片の1文字以上と右片の1文字以上を残す。Sの各該当位置に対しTで最も右の適格な一致位置が最短。
- **計算量:** $O(N+M)$ 時間、出力以外 $O(256)$ 空間。

<a id="text-group-preorder-arity-forest-labels-by-depth"></a>

## 前順走査の節点名・子数列から深さ別の森を復元

英字名,子数の組を各木の前順で並べたカンマ区切り表記を与える。元の兄弟順を保って深さ別に名前を取り出す。

- **API:** `preorder_arity_labels_by_depth(text)`。複数根および空の森を許す。子数は非負整数。
- **根拠:** まだ子を待つ祖先の残数をスタックに保存する。子を置く前に使い切った祖先を除くとスタック長が新しい深さとなる。最後の不足や余計な区切りも検出する。
- **計算量:** 入力長Nで $O(N)$ 時間・空間。

<a id="text-minimum-letter-changes-to-eliminate-all-nontrivial-palindromes"></a>

## 長さ2以上の回文を残さない最少置換と修復語を求める

英小文字列を一文字ずつ置換して、長さ2以上の連続回文がどこにもない語にする。最少置換箇所と結果を求める。

- **API:** `minimum_replacements_avoiding_short_palindromes(s)`。26英小文字を使用。
- **根拠:** 全ての非自明回文は長さ2か3の回文を内包する。各元文字について距離3以上で最大数の位置を残す問題になり、最左から距離を空けて採用するのが最適。残さない位置には左右2文字との衝突を避ける字を入れられる。
- **計算量:** $O(N)$ 時間、出力 $O(N)$ 空間。

<a id="text-find-a-factor-violating-full-alphabet-frequency-balance"></a>

## すべての区間で文字頻度差が1以内か反例区間を求める

本文中に一度でも現れる文字を対象とする。全ての非空部分文字列で任意の二字の出現数の差が1以内かを判定し、違反すればその区間を求める。

- **API:** `factor_disproving_full_alphabet_balance(s)`。ある区間内で現れない文字も0回として比較。
- **根拠:** 種類数をDとする。長さDの区間に全種類が1回ずつ現れるなら、隣の窓は同じ字を出し入れするため語は順列の繰り返しの一部になる。よって任意長でも出現数差は1以下。そうでない長さDの窓には0回と2回以上の文字がある。
- **計算量:** $O(N)$ 時間、$O(256)$ 空間。

<a id="text-assign-distinct-team-names-with-collective-primary-ban"></a>

## 同じ第一候補の一括使用禁止を守る略号を割り当てる

各対象に第一と第二の略号候補を与える。全て相異なる略号を選び、ある対象が第二を使った場合は同じ第一候補をもつ誰も第一を使わない条件を満たす割当を求める。

- **API:** `assign_team_codes_with_reserved_primaries(codes)`。各略号は任意の文字列。候補が同じ文字列でも選んだ方式を区別。
- **根拠:** 第一候補の重複群は一人だけ第一にしても第二を使う者が残るので全員が第二に確定。確定した第二を第一とする対象も第二に確定する。確定した第二同士が重ならなければ残りは全員第一で条件を満たす。
- **計算量:** 略号長上限W・対象数Dで $O(D(W+1)\log(D+1))$ 時間、$O(D(W+1))$ 空間。

## 使用例

~~~cpp
#include "daily/string/NamedWordPrefixesAndBoundaryPlans.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto w=shortest_ambiguous_prefix_suffix_abbreviation("sarana","olahraga");
    assert(w && w->size()==4);
    assert(count_dyck_words_containing_literal(2,"((")==1);
    assert(!factor_disproving_full_alphabet_balance("abcab"));
}
~~~
