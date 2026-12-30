---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  - icon: ':warning:'
    path: daily/string/WordSamplingAndLocalMoves.hpp
    title: "\u7B49\u5DEE\u6DFB\u5B57\u5217\u30FB\u90E8\u5206\u5217\u30FB\u90E8\u5206\
      \u6587\u5B57\u5217\u306E\u5C40\u6240\u64CD\u4F5C"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/WordSamplingAndLocalMoves.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WordSamplingAndLocalMoves.hpp.html\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/string/WordSamplingAndLocalMoves.hpp\"\
    \n#include <array>\n#line 11 \"daily/string/WordSamplingAndLocalMoves.hpp\"\n\
    #include <optional>\n#line 13 \"daily/string/WordSamplingAndLocalMoves.hpp\"\n\
    #include <string>\n#line 17 \"daily/string/WordSamplingAndLocalMoves.hpp\"\nnamespace\
    \ eez::daily {\ninline std::string normalize_chase_pair(std::string_view s,char\
    \ left='W',char mover='A',char trail='C'){\n    if(left==mover||left==trail||mover==trail)throw\
    \ std::invalid_argument(\"three distinct bytes required\");\n    std::string out;out.reserve(s.size());std::size_t\
    \ run=0;\n    for(char c:s){if(c==left)++run;else if(c==mover){out+=mover;out.append(run,trail);run=0;}else{out.append(run,left);run=0;out+=c;}}\n\
    \    out.append(run,left);return out;\n}\ninline char repeated_case_complement_letter(std::string_view\
    \ validated_base,std::uint64_t zero_based){\n    if(validated_base.empty())throw\
    \ std::invalid_argument(\"nonempty base required\");\n    auto n=validated_base.size();char\
    \ c=validated_base[zero_based%n];bool flip=std::popcount(zero_based/n)%2!=0;\n\
    \    if(c>='a'&&c<='z')return flip?char('A'+(c-'a')):c;\n    if(c>='A'&&c<='Z')return\
    \ flip?char('a'+(c-'A')):c;\n    throw std::invalid_argument(\"queried base symbol\
    \ is not an ASCII letter\");\n}\ninline std::uint32_t distinct_nonadjacent_source_subsequences(std::string_view\
    \ s,std::uint32_t mod=1'000'000'007){\n    if(!mod)throw std::invalid_argument(\"\
    positive modulus\");\n    std::array<std::uint32_t,256> ends{};std::uint32_t total=1%mod,earlier=total;\n\
    \    for(unsigned char c:s){auto next=static_cast<std::uint32_t>((std::uint64_t(total)+mod-ends[c]+earlier)%mod);ends[c]=earlier;earlier=total;total=next;}\n\
    \    return static_cast<std::uint32_t>((std::uint64_t(total)+mod-1)%mod);\n}\n\
    class PrefixBlockedWordInventory {\n    struct Node{std::array<int,26> next{};std::size_t\
    \ free=0;bool blocked=false;};std::vector<Node> nodes_{1};\n    static void check(std::string_view\
    \ s){for(char c:s)if(c<'a'||c>'z')throw std::invalid_argument(\"lowercase required\"\
    );}\n    std::optional<std::vector<int>> path(std::string_view s){\n        check(s);int\
    \ v=0;std::vector<int> p{v};if(nodes_[v].blocked)return {};\n        for(char\
    \ c:s){auto k=c-'a';int u=nodes_[v].next[k];if(!u){\n            if(nodes_.size()>=std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"trie too large\");\n            u=int(nodes_.size());nodes_.emplace_back();nodes_[v].next[k]=u;}v=u;if(nodes_[v].blocked)return\
    \ {};p.push_back(v);}\n        return p;\n    }\npublic:\n    std::size_t count()const{return\
    \ nodes_[0].free;}\n    std::size_t add_word(std::string_view s){auto p=path(s);if(!p)return\
    \ count();\n        if(count()==std::numeric_limits<std::size_t>::max())throw\
    \ std::overflow_error(\"word multiplicity\");\n        for(int v:*p)++nodes_[v].free;\n\
    \        return count();}\n    std::size_t block_prefix(std::string_view s){auto\
    \ p=path(s);if(!p)return count();\n        int v=p->back();auto n=nodes_[v].free;nodes_[v].blocked=true;for(int\
    \ x:*p)nodes_[x].free-=n;return count();}\n};\nstruct RotateSingleWordInterval\
    \ {std::size_t left,right;std::string word;};\ninline RotateSingleWordInterval\
    \ least_after_one_left_interval_rotation(std::string s){\n    auto n=s.size();std::size_t\
    \ l=0;while(l+1<n&&static_cast<unsigned char>(s[l])<=static_cast<unsigned char>(s[l+1]))++l;\n\
    \    if(l+1>=n)return {0,n?1u:0u,std::move(s)};\n    std::size_t r=l+1;while(r<n&&static_cast<unsigned\
    \ char>(s[r])<=static_cast<unsigned char>(s[l]))++r;\n    std::rotate(s.begin()+l,s.begin()+l+1,s.begin()+r);return\
    \ {l,r,std::move(s)};\n}\ninline std::uint64_t count_substrings_avoiding_subsequence(std::string_view\
    \ s,std::string_view t){\n    using U=std::uint64_t;if(t.empty())return 0;std::array<std::vector<std::size_t>,256>\
    \ ranks;\n    for(std::size_t j=t.size();j-- >0;)ranks[static_cast<unsigned char>(t[j])].push_back(j);\n\
    \    std::vector<std::size_t> newest(t.size());U ans=0;for(std::size_t i=0;i<s.size();++i){\n\
    \        for(auto j:ranks[static_cast<unsigned char>(s[i])])newest[j]=j?newest[j-1]:i+1;\n\
    \        auto extra=i+1-newest.back();if(extra>std::numeric_limits<U>::max()-ans)throw\
    \ std::overflow_error(\"substring count\");ans+=extra;}\n    return ans;\n}\n\
    inline std::uint64_t count_substrings_repairable_by_one_mirror_change(std::string_view\
    \ s){\n    if(s.size()>=std::size_t(std::numeric_limits<int>::max())/2)throw std::length_error(\"\
    mirror LCE input limit\");\n    const int n=static_cast<int>(s.size());std::string\
    \ joined(s);joined.append(s.rbegin(),s.rend());SuffixIndex idx(joined);\n    auto\
    \ radius=[&](int left,int right){\n        int bound=std::min(left,n-right);if(!bound)return\
    \ 0;\n        int rev=2*n-left;int a=std::min(bound,idx.lce(rev,right));if(a==bound)return\
    \ a;\n        ++a;if(a<bound)a+=std::min(bound-a,idx.lce(rev+a,right+a));return\
    \ a;};\n    std::uint64_t ans=n;for(int i=0;i<n;++i){ans+=radius(i,i+1);ans+=radius(i,i);}return\
    \ ans;\n}\ninline std::string exact_sum_of_decimal_substrings(std::string_view\
    \ s){\n    using U=std::uint64_t;constexpr auto top=std::numeric_limits<U>::max();\n\
    \    U active=0;for(std::size_t j=0;j<s.size();++j){if(s[j]<'0'||s[j]>'9')throw\
    \ std::invalid_argument(\"decimal digits required\");\n        U d=s[j]-'0';if(d&&(j+1)>(top-active)/d)throw\
    \ std::overflow_error(\"decimal column accumulator\");\n        active+=U(j+1)*d;}\n\
    \    U carry=0;std::string rev;for(std::size_t j=s.size();j>0;--j){\n        //\
    \ Split into tens/ones before summing to avoid overflow in active+carry.\n   \
    \     U ones=active%10+carry%10;rev+=char('0'+ones%10);carry=active/10+carry/10+ones/10;active-=U(j)*U(s[j-1]-'0');}\n\
    \    while(carry){rev+=char('0'+carry%10);carry/=10;}while(rev.size()>1&&rev.back()=='0')rev.pop_back();\n\
    \    if(rev.empty())return \"0\";\n    return std::string(rev.rbegin(),rev.rend());\n\
    }\ninline std::optional<std::uint64_t> shortest_common_regular_sampling_length(std::string_view\
    \ a,std::string_view b){\n    if(a.empty()||b.empty())throw std::invalid_argument(\"\
    nonempty sampled words required\");\n    auto n=a.size(),m=b.size(),g=std::gcd(n,m);\n\
    \    for(std::size_t i=0;i<g;++i)if(a[i*(n/g)]!=b[i*(m/g)])return {};\n    if(n/g>std::numeric_limits<std::uint64_t>::max()/m)throw\
    \ std::overflow_error(\"sampling period\");\n    return std::uint64_t(n/g)*m;\n\
    }\nstruct SplitCDirectedSwaps {std::string converted;std::uint64_t adjacent_swaps;};\n\
    inline std::optional<SplitCDirectedSwaps> convert_c_then_slide_a_right(std::string_view\
    \ x,std::string_view y){\n    if(x.find_first_not_of(\"ABC\")!=x.npos||y.find_first_not_of(\"\
    ABC\")!=y.npos)throw std::invalid_argument(\"ABC words required\");\n    if(x.size()!=y.size())return\
    \ {};\n    std::string w(x);std::uint64_t moves=0;std::size_t l=0;for(std::size_t\
    \ r=0;r<=w.size();++r){\n        if(r<w.size()&&y[r]!='C')continue;\n        if(r<w.size()&&w[r]!='C')return\
    \ {};\n        std::size_t src=0,tgt=0,supply=0;for(auto j=l;j<r;++j){src+=w[j]=='A';supply+=w[j]=='C';tgt+=y[j]=='A';}\n\
    \        if(src>tgt||tgt-src>supply)return {};\n        auto need=tgt-src;for(auto\
    \ j=l;j<r;++j)if(w[j]=='C'){if(need){w[j]='A';--need;}else w[j]='B';}\n      \
    \  std::size_t next=l;for(auto j=l;j<r;++j)if(y[j]=='A'){\n            while(next<r&&w[next]!='A')++next;\n\
    \            if(next>j)return {};\n            if(j-next>std::numeric_limits<std::uint64_t>::max()-moves)throw\
    \ std::overflow_error(\"swap count\");\n            moves+=j-next;++next;}\n \
    \       if(r==w.size())break;\n        l=r+1;\n    }return SplitCDirectedSwaps{std::move(w),moves};\n\
    }\n}\n#line 2 \"tests/sequence_text2_17.cpp\"\n#include <cassert>\n#include <iostream>\n\
    #include <random>\n#include <set>\nusing namespace eez::daily;using S=std::string;using\
    \ W=std::vector<S>;using U=std::uint64_t;static std::size_t tests;\ntemplate<class\
    \ F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\n\
    static void locals(){\n    words(\"WAXC\",7,[](auto s){auto w=s;while(true){auto\
    \ i=w.find(\"WA\");if(i==w.npos)break;w.replace(i,2,\"AC\");}\n        assert(normalize_chase_pair(s)==w);++tests;});\n\
    \    words(\"aBZ\",3,[](auto s){if(s.empty())return;auto w=s;for(int i=0;i<6;++i){auto\
    \ z=w;for(auto& c:z)c=(c>='a'&&c<='z')?char(c-'a'+'A'):char(c-'A'+'a');w+=z;}\n\
    \        for(std::size_t k=0;k<w.size();++k){assert(repeated_case_complement_letter(s,k)==w[k]);++tests;}});\n\
    \    words(\"abc\",7,[](auto s){std::set<S> variants;for(unsigned m=1;m<(1u<<s.size());++m)if(!(m&(m<<1))){S\
    \ x;for(std::size_t i=0;i<s.size();++i)if(m>>i&1)x+=s[i];variants.insert(x);}\n\
    \        assert(distinct_nonadjacent_source_subsequences(s,19)==variants.size()%19);++tests;\n\
    \        S best=s;for(std::size_t i=0;i<s.size();++i)for(std::size_t r=i+1;r<=s.size();++r){S\
    \ w=s;std::rotate(w.begin()+i,w.begin()+i+1,w.begin()+r);best=std::min(best,w);}\n\
    \        auto q=least_after_one_left_interval_rotation(s);assert(q.word==best);auto\
    \ w=s;if(!w.empty())std::rotate(w.begin()+q.left,w.begin()+q.left+1,w.begin()+q.right);assert(w==best);++tests;\n\
    \        U cnt=0;for(std::size_t i=0;i<s.size();++i)for(std::size_t j=i+1;j<=s.size();++j){auto\
    \ x=s.substr(i,j-i);std::size_t diff=0;for(std::size_t z=0;z<x.size()/2;++z)diff+=x[z]!=x[x.size()-1-z];cnt+=diff<=1;}\n\
    \        assert(count_substrings_repairable_by_one_mirror_change(s)==cnt);++tests;});\n\
    \    words(\"0129\",6,[](auto s){U sum=0;for(std::size_t i=0;i<s.size();++i)for(std::size_t\
    \ r=i+1;r<=s.size();++r)sum+=std::stoull(s.substr(i,r-i));\n        assert(exact_sum_of_decimal_substrings(s)==std::to_string(sum));++tests;});\n\
    \    words(\"abc\",5,[](auto s){words(\"abc\",3,[&](auto t){U count=0;for(std::size_t\
    \ i=0;i<s.size();++i)for(std::size_t j=i+1;j<=s.size();++j){\n            std::size_t\
    \ k=0;for(auto z=i;z<j&&k<t.size();++z)if(s[z]==t[k])++k;count+=k<t.size();}\n\
    \        assert(count_substrings_avoiding_subsequence(s,t)==count);++tests;});});\n\
    }\nstatic void inventories(){\n    std::mt19937 rng(9853);W bank;words(\"ab\"\
    ,3,[&](auto w){bank.push_back(w);});\n    for(unsigned z=0;z<1000;++z){PrefixBlockedWordInventory\
    \ inv;W bans,items;for(int q=0;q<40;++q){auto s=bank[rng()%bank.size()];bool forbid=rng()%4==0;if(forbid)bans.push_back(s);else\
    \ items.push_back(s);\n        const auto observed=forbid?inv.block_prefix(s):inv.add_word(s);std::size_t\
    \ want=0;for(auto& word:items){bool ok=true;for(auto& b:bans)if(word.starts_with(b))ok=false;want+=ok;}\n\
    \        assert(want==observed&&want==inv.count());++tests;}}\n    for(auto& a:bank)for(auto&\
    \ b:bank)if(!a.empty()&&!b.empty()){\n        std::optional<std::size_t> best;for(std::size_t\
    \ n=1;n<=a.size()*b.size()&&!best;++n)if(n%a.size()==0&&n%b.size()==0){\n    \
    \        words(\"ab\",int(n),[&](auto w){if(w.size()!=n)return;S x,y;for(std::size_t\
    \ j=0;j<n;j+=n/a.size())x+=w[j];for(std::size_t j=0;j<n;j+=n/b.size())y+=w[j];if(x==a&&y==b)best=n;});}\n\
    \        assert(shortest_common_regular_sampling_length(a,b)==best);++tests;}\n\
    \    words(\"ABC\",5,[](auto s){std::set<S> seen{s};W queue{s};for(std::size_t\
    \ k=0;k<queue.size();++k){\n        auto x=queue[k];for(std::size_t j=0;j<x.size();++j){auto\
    \ add=[&](S t){if(seen.insert(t).second)queue.push_back(std::move(t));};if(x[j]=='C')for(char\
    \ c:{'A','B'}){auto w=x;w[j]=c;add(w);}\n            if(j+1<x.size()&&x[j]=='A'&&x[j+1]=='B'){auto\
    \ w=x;std::swap(w[j],w[j+1]);add(w);}}}\n        words(\"ABC\",int(s.size()),[&](auto\
    \ t){if(t.size()!=s.size())return;auto p=convert_c_then_slide_a_right(s,t);assert(bool(p)==seen.contains(t));\n\
    \            if(p){auto w=p->converted;for(std::size_t i=0;i<w.size();++i)assert(w[i]==s[i]||s[i]=='C');U\
    \ steps=0;\n                for(std::size_t i=t.size();i-- >0;)if(w[i]!=t[i]){assert(t[i]=='A'&&w[i]=='B');auto\
    \ j=i;while(j&&w[j]!='A'){assert(w[j]=='B');--j;}assert(w[j]=='A');while(j<i){std::swap(w[j],w[j+1]);++j;++steps;}}\n\
    \                assert(w==t&&steps==p->adjacent_swaps);}\n            ++tests;});});\n\
    }\nint main(){locals();inventories();std::cout<<tests<<\" independent comparisons\\\
    n\";}\n"
  code: "#include \"../daily/string/WordSamplingAndLocalMoves.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <random>\n#include <set>\nusing namespace eez::daily;using\
    \ S=std::string;using W=std::vector<S>;using U=std::uint64_t;static std::size_t\
    \ tests;\ntemplate<class F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char\
    \ c:a)words(a,n-1,f,s+c);}\nstatic void locals(){\n    words(\"WAXC\",7,[](auto\
    \ s){auto w=s;while(true){auto i=w.find(\"WA\");if(i==w.npos)break;w.replace(i,2,\"\
    AC\");}\n        assert(normalize_chase_pair(s)==w);++tests;});\n    words(\"\
    aBZ\",3,[](auto s){if(s.empty())return;auto w=s;for(int i=0;i<6;++i){auto z=w;for(auto&\
    \ c:z)c=(c>='a'&&c<='z')?char(c-'a'+'A'):char(c-'A'+'a');w+=z;}\n        for(std::size_t\
    \ k=0;k<w.size();++k){assert(repeated_case_complement_letter(s,k)==w[k]);++tests;}});\n\
    \    words(\"abc\",7,[](auto s){std::set<S> variants;for(unsigned m=1;m<(1u<<s.size());++m)if(!(m&(m<<1))){S\
    \ x;for(std::size_t i=0;i<s.size();++i)if(m>>i&1)x+=s[i];variants.insert(x);}\n\
    \        assert(distinct_nonadjacent_source_subsequences(s,19)==variants.size()%19);++tests;\n\
    \        S best=s;for(std::size_t i=0;i<s.size();++i)for(std::size_t r=i+1;r<=s.size();++r){S\
    \ w=s;std::rotate(w.begin()+i,w.begin()+i+1,w.begin()+r);best=std::min(best,w);}\n\
    \        auto q=least_after_one_left_interval_rotation(s);assert(q.word==best);auto\
    \ w=s;if(!w.empty())std::rotate(w.begin()+q.left,w.begin()+q.left+1,w.begin()+q.right);assert(w==best);++tests;\n\
    \        U cnt=0;for(std::size_t i=0;i<s.size();++i)for(std::size_t j=i+1;j<=s.size();++j){auto\
    \ x=s.substr(i,j-i);std::size_t diff=0;for(std::size_t z=0;z<x.size()/2;++z)diff+=x[z]!=x[x.size()-1-z];cnt+=diff<=1;}\n\
    \        assert(count_substrings_repairable_by_one_mirror_change(s)==cnt);++tests;});\n\
    \    words(\"0129\",6,[](auto s){U sum=0;for(std::size_t i=0;i<s.size();++i)for(std::size_t\
    \ r=i+1;r<=s.size();++r)sum+=std::stoull(s.substr(i,r-i));\n        assert(exact_sum_of_decimal_substrings(s)==std::to_string(sum));++tests;});\n\
    \    words(\"abc\",5,[](auto s){words(\"abc\",3,[&](auto t){U count=0;for(std::size_t\
    \ i=0;i<s.size();++i)for(std::size_t j=i+1;j<=s.size();++j){\n            std::size_t\
    \ k=0;for(auto z=i;z<j&&k<t.size();++z)if(s[z]==t[k])++k;count+=k<t.size();}\n\
    \        assert(count_substrings_avoiding_subsequence(s,t)==count);++tests;});});\n\
    }\nstatic void inventories(){\n    std::mt19937 rng(9853);W bank;words(\"ab\"\
    ,3,[&](auto w){bank.push_back(w);});\n    for(unsigned z=0;z<1000;++z){PrefixBlockedWordInventory\
    \ inv;W bans,items;for(int q=0;q<40;++q){auto s=bank[rng()%bank.size()];bool forbid=rng()%4==0;if(forbid)bans.push_back(s);else\
    \ items.push_back(s);\n        const auto observed=forbid?inv.block_prefix(s):inv.add_word(s);std::size_t\
    \ want=0;for(auto& word:items){bool ok=true;for(auto& b:bans)if(word.starts_with(b))ok=false;want+=ok;}\n\
    \        assert(want==observed&&want==inv.count());++tests;}}\n    for(auto& a:bank)for(auto&\
    \ b:bank)if(!a.empty()&&!b.empty()){\n        std::optional<std::size_t> best;for(std::size_t\
    \ n=1;n<=a.size()*b.size()&&!best;++n)if(n%a.size()==0&&n%b.size()==0){\n    \
    \        words(\"ab\",int(n),[&](auto w){if(w.size()!=n)return;S x,y;for(std::size_t\
    \ j=0;j<n;j+=n/a.size())x+=w[j];for(std::size_t j=0;j<n;j+=n/b.size())y+=w[j];if(x==a&&y==b)best=n;});}\n\
    \        assert(shortest_common_regular_sampling_length(a,b)==best);++tests;}\n\
    \    words(\"ABC\",5,[](auto s){std::set<S> seen{s};W queue{s};for(std::size_t\
    \ k=0;k<queue.size();++k){\n        auto x=queue[k];for(std::size_t j=0;j<x.size();++j){auto\
    \ add=[&](S t){if(seen.insert(t).second)queue.push_back(std::move(t));};if(x[j]=='C')for(char\
    \ c:{'A','B'}){auto w=x;w[j]=c;add(w);}\n            if(j+1<x.size()&&x[j]=='A'&&x[j+1]=='B'){auto\
    \ w=x;std::swap(w[j],w[j+1]);add(w);}}}\n        words(\"ABC\",int(s.size()),[&](auto\
    \ t){if(t.size()!=s.size())return;auto p=convert_c_then_slide_a_right(s,t);assert(bool(p)==seen.contains(t));\n\
    \            if(p){auto w=p->converted;for(std::size_t i=0;i<w.size();++i)assert(w[i]==s[i]||s[i]=='C');U\
    \ steps=0;\n                for(std::size_t i=t.size();i-- >0;)if(w[i]!=t[i]){assert(t[i]=='A'&&w[i]=='B');auto\
    \ j=i;while(j&&w[j]!='A'){assert(w[j]=='B');--j;}assert(w[j]=='A');while(j<i){std::swap(w[j],w[j+1]);++j;++steps;}}\n\
    \                assert(w==t&&steps==p->adjacent_swaps);}\n            ++tests;});});\n\
    }\nint main(){locals();inventories();std::cout<<tests<<\" independent comparisons\\\
    n\";}\n"
  dependsOn:
  - daily/string/WordSamplingAndLocalMoves.hpp
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: tests/sequence_text2_17.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:10:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_17.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_17.cpp
- /library/tests/sequence_text2_17.cpp.html
title: tests/sequence_text2_17.cpp
---
