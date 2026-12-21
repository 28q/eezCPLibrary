---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/PeriodicSubstringQueries.hpp
    title: "\u9023\u7D9A\u533A\u9593\u306E\u77ED\u3044\u6700\u5C0F\u5468\u671F\u3092\
      \u4E00\u62EC\u691C\u7D22 (PeriodicSubstringQueries)"
  - icon: ':heavy_check_mark:'
    path: daily/string/Runs.hpp
    title: "\u6700\u5927\u5468\u671F\u533A\u9593\uFF08runs\uFF09\u3068\u6700\u9577\
      \ Lyndon \u63A5\u982D\u8F9E"
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/PeriodicSubstringQueries.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PeriodicSubstringQueries.hpp.html\n\
    \n#line 2 \"daily/string/Runs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/Runs.hpp.html\n\
    \n#line 2 \"daily/string/SuffixIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/SuffixIndex.hpp.html\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/string/Runs.hpp\"\n\n\
    #line 7 \"daily/string/Runs.hpp\"\n#include <compare>\n#line 12 \"daily/string/Runs.hpp\"\
    \n#include <string>\n#line 14 \"daily/string/Runs.hpp\"\n#include <type_traits>\n\
    #line 16 \"daily/string/Runs.hpp\"\n\nnamespace eez::daily {\n\nstruct Run {\n\
    \    int period,left,right;\n    auto operator<=>(const Run&) const = default;\n\
    };\n\n// Longest Lyndon word starting at each position, in the index's symbol\
    \ order.\ninline std::vector<int> lyndon_prefix_lengths(const SuffixIndex& index)\
    \ {\n    const int n=index.size();\n    const auto rank=index.inverse_ranks();\n\
    \    std::vector<int> lengths(n),stack{n}; // sentinel is smaller than any suffix\n\
    \    for(int i=n;i-- > 0;) {\n        while(stack.back()!=n && rank[stack.back()]>rank[i])\
    \ stack.pop_back();\n        lengths[i]=stack.back()-i;\n        stack.push_back(i);\n\
    \    }\n    return lengths;\n}\n\nnamespace runs_detail {\ninline void collect(const\
    \ SuffixIndex& index,const SuffixIndex& reverse,std::vector<Run>& out) {\n   \
    \ const int n=index.size();\n    const auto lengths=lyndon_prefix_lengths(index);\n\
    \    for(int i=0;i<n;++i) {\n        const int p=lengths[i],j=i+p;\n        int\
    \ left=reverse.lce(n-i,n-j),right=index.lce(i,j);\n        if(left+right>=p) out.push_back({p,i-left,j+right});\n\
    \    }\n}\ntemplate<class Make>\nstd::vector<Run> enumerate(const SuffixIndex&\
    \ reverse,Make make_index) {\n    std::vector<Run> out;\n    collect(make_index(false),reverse,out);\n\
    \    collect(make_index(true),reverse,out);\n    std::sort(out.begin(),out.end());\n\
    \    out.erase(std::unique(out.begin(),out.end()),out.end());\n    return out;\n\
    }\n} // namespace runs_detail\n\n// Intervals are half-open and use their minimum\
    \ period. Returned once each,\n// sorted by (period,left,right).\ninline std::vector<Run>\
    \ enumerate_runs(std::string_view text) {\n    if(text.size()<2) return {};\n\
    \    if(text.size()>=std::size_t(std::numeric_limits<int>::max()))\n        throw\
    \ std::length_error(\"run index too large\");\n    std::string reversed(text.rbegin(),text.rend());\n\
    \    SuffixIndex rev(reversed);\n    return runs_detail::enumerate(rev,[&](bool\
    \ desc){return SuffixIndex(text,desc);});\n}\n\ntemplate<std::integral I,std::size_t\
    \ E>\nstd::vector<Run> enumerate_runs(std::span<I,E> text) {\n    if(text.size()<2)\
    \ return {};\n    if(text.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"run index too large\");\n    using Base=std::remove_cv_t<I>;\n\
    \    using Value=std::conditional_t<std::is_same_v<Base,bool>,unsigned char,Base>;\n\
    \    std::vector<Value> reversed;\n    reversed.reserve(text.size());\n    for(auto\
    \ i=text.rbegin();i!=text.rend();++i) reversed.push_back(Value(*i));\n    SuffixIndex\
    \ rev{std::span<const Value>(reversed)};\n    return runs_detail::enumerate(rev,[&](bool\
    \ desc){return SuffixIndex(text,desc);});\n}\n\n} // namespace eez::daily\n#line\
    \ 5 \"daily/string/PeriodicSubstringQueries.hpp\"\n\n#line 10 \"daily/string/PeriodicSubstringQueries.hpp\"\
    \n#include <optional>\n#line 16 \"daily/string/PeriodicSubstringQueries.hpp\"\n\
    \nnamespace eez::daily {\n\n// Precondition: runs contains the true maximal runs\
    \ of the sequence.\n// Returns a covering run of minimum period when [l,r) has\
    \ at least two\n// repetitions' worth of characters (length >= 2*period).\ninline\
    \ std::vector<std::optional<Run>> periodic_substring_queries(\n    int n,std::span<const\
    \ Run> runs,std::span<const std::pair<int,int>> queries) {\n    if(n<0) throw\
    \ std::invalid_argument(\"negative sequence size\");\n    std::vector<int> right;\n\
    \    right.reserve(runs.size());\n    for(auto [p,l,r]:runs) {\n        if(l<0\
    \ || l>r || r>n || p<=0 || p>(r-l)/2)\n            throw std::invalid_argument(\"\
    invalid run structure\");\n        right.push_back(r);\n    }\n    for(auto [l,r]:queries)\
    \ if(l<0 || l>r || r>n)\n        throw std::out_of_range(\"invalid substring range\"\
    );\n    std::sort(right.begin(),right.end());\n    right.erase(std::unique(right.begin(),right.end()),right.end());\n\
    \    std::vector<std::size_t> rs(runs.size()),qs(queries.size());\n    std::iota(rs.begin(),rs.end(),std::size_t{0});\n\
    \    std::iota(qs.begin(),qs.end(),std::size_t{0});\n    std::sort(rs.begin(),rs.end(),[&](auto\
    \ a,auto b){return runs[a].left<runs[b].left;});\n    std::sort(qs.begin(),qs.end(),[&](auto\
    \ a,auto b){return queries[a].first<queries[b].first;});\n    const auto none=runs.size();\n\
    \    std::vector<std::size_t> bit(right.size()+1,none);\n    auto better=[&](auto\
    \ a,auto b) {\n        if(a==none) return b;\n        if(b==none) return a;\n\
    \        return runs[a]<runs[b]?a:b;\n    };\n    // Reverse compression turns\
    \ right >= x into a Fenwick prefix query.\n    auto rank=[&](int x) {\n      \
    \  return std::size_t(right.end()-std::lower_bound(right.begin(),right.end(),x));\n\
    \    };\n    std::vector<std::optional<Run>> ans(queries.size());\n    std::size_t\
    \ j=0;\n    for(auto qi:qs) {\n        auto [l,r]=queries[qi];\n        if(r-l<2)\
    \ continue;\n        while(j<rs.size() && runs[rs[j]].left<=l) {\n           \
    \ auto id=rs[j++];\n            for(auto i=rank(runs[id].right);i<bit.size();i+=i&-i)\n\
    \                bit[i]=better(bit[i],id);\n        }\n        auto best=none;\n\
    \        for(auto i=rank(r);i;i-=i&-i) best=better(best,bit[i]);\n        if(best!=none\
    \ && runs[best].period<=(r-l)/2) ans[qi]=runs[best];\n    }\n    return ans;\n\
    }\n\ninline std::vector<std::optional<Run>> periodic_substring_queries(\n    std::string_view\
    \ text,std::span<const std::pair<int,int>> queries) {\n    if(text.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"periodic substring index too large\");\n  \
    \  auto runs=enumerate_runs(text);\n    return periodic_substring_queries(int(text.size()),runs,queries);\n\
    }\n\n} // namespace eez::daily\n#line 2 \"tests/periodic_substring_queries.cpp\"\
    \n\n#include <cassert>\n#include <climits>\n#include <random>\n#line 7 \"tests/periodic_substring_queries.cpp\"\
    \n\nusing eez::daily::Run;\nusing eez::daily::periodic_substring_queries;\nusing\
    \ Query=std::pair<int,int>;\n\ntemplate<class I,std::size_t E> static int naive(std::span<I,E>\
    \ a,int l,int r) {\n    for(int p=1;p<=(r-l)/2;++p) {\n        bool ok=true;\n\
    \        for(int i=l+p;i<r;++i) if(a[i]!=a[i-p]) {ok=false;break;}\n        if(ok)\
    \ return p;\n    }\n    return 0;\n}\ntemplate<class I,std::size_t E>\nstatic\
    \ void check(std::span<I,E> text,const std::vector<Query>& qs,\n             \
    \     const std::vector<std::optional<Run>>& answers) {\n    assert(qs.size()==answers.size());\n\
    \    for(std::size_t i=0;i<qs.size();++i) {\n        auto [l,r]=qs[i];\n     \
    \   int p=naive(text,l,r);\n        assert(answers[i].has_value()==(p!=0));\n\
    \        if(auto a=answers[i]) {\n            assert(a->period==p && a->left<=l\
    \ && r<=a->right);\n            assert(naive(text,a->left,a->right)==p);\n   \
    \         assert(a->left==0 || text[a->left-1]!=text[a->left-1+p]);\n        \
    \    assert(a->right==int(text.size()) || text[a->right]!=text[a->right-p]);\n\
    \        }\n    }\n}\n\nint main() {\n    for(int alphabet:{2,3}) {\n        const\
    \ int max_n=alphabet==2?11:8;\n        for(int n=0,count=1;n<=max_n;++n,count*=alphabet)\
    \ {\n            std::vector<Query> qs;\n            for(int r=n;r>=0;--r) for(int\
    \ l=0;l<=r;++l) qs.emplace_back(l,r);\n            for(int v=0;v<count;++v) {\n\
    \                std::string text(n,'a');\n                int k=v;\n        \
    \        for(char& c:text) { c=char(c+k%alphabet); k/=alphabet; }\n          \
    \      check(std::span<const char>(text.data(),text.size()),qs,\n            \
    \          periodic_substring_queries(text,qs));\n            }\n        }\n \
    \   }\n    std::mt19937 rng(95178);\n    for(int t=0;t<900;++t) {\n        int\
    \ n=1+rng()%85;\n        std::vector<long long> text(n);\n        for(auto& x:text)\
    \ {\n            int k=rng()%7;\n            x=k==0?LLONG_MIN:k==1?LLONG_MAX:k;\n\
    \        }\n        std::vector<Query> qs;\n        for(int i=0;i<90;++i) {\n\
    \            int l=rng()%(n+1),r=rng()%(n+1);\n            if(l>r) std::swap(l,r);\n\
    \            qs.emplace_back(l,r);\n        }\n        auto runs=eez::daily::enumerate_runs(std::span(text));\n\
    \        std::shuffle(runs.begin(),runs.end(),rng);\n        for(int i=0;i<3 &&\
    \ !runs.empty();++i) runs.push_back(runs.front());\n        check(std::span(text),qs,periodic_substring_queries(n,runs,qs));\n\
    \    }\n    const int n=200000;\n    std::string text(n,'a');\n    for(int i=0;i<n;++i)\
    \ text[i]=char('a'+i%3);\n    std::vector<Query> qs;\n    for(int i=0;i<500000;++i)\
    \ {\n        int l=rng()%(n+1),r=rng()%(n+1);\n        if(i%5==0) r=std::min(n,l+int(rng()%9));\n\
    \        if(l>r) std::swap(l,r);\n        qs.emplace_back(l,r);\n    }\n    auto\
    \ ans=periodic_substring_queries(text,qs);\n    for(std::size_t i=0;i<qs.size();++i)\
    \ {\n        auto [l,r]=qs[i];\n        assert(ans[i].has_value()==(r-l>=6));\n\
    \        if(ans[i]) assert((*ans[i]==Run{3,0,n}));\n    }\n    // Conceptual integer\
    \ sequence 0,0,1,1,...: each identical pair is a run.\n    std::vector<Run> many;\n\
    \    std::vector<Query> range_queries;\n    for(int i=0;i<n;i+=2) {\n        many.push_back({1,i,i+2});\n\
    \        range_queries.emplace_back(i,i+2);\n        range_queries.emplace_back(i,std::min(n,i+21));\n\
    \    }\n    std::shuffle(many.begin(),many.end(),rng);\n    std::shuffle(range_queries.begin(),range_queries.end(),rng);\n\
    \    auto many_answer=periodic_substring_queries(n,many,range_queries);\n    for(std::size_t\
    \ i=0;i<range_queries.size();++i) {\n        auto [l,r]=range_queries[i];\n  \
    \      if(r-l==2) assert((many_answer[i]==Run{1,l,r}));\n        else assert(!many_answer[i]);\n\
    \    }\n    const std::vector<Run> rare{{2,INT_MAX-5,INT_MAX}};\n    const std::vector<Query>\
    \ interval{{INT_MAX-4,INT_MAX}};\n    assert((periodic_substring_queries(INT_MAX,rare,interval)[0]==rare[0]));\n\
    \    const std::vector<Run> malformed{{3,0,4}};\n    bool rejected=false;\n  \
    \  try { periodic_substring_queries(4,malformed,{}); }\n    catch(const std::invalid_argument&)\
    \ {rejected=true;}\n    assert(rejected);\n    rejected=false;\n    const std::vector<Query>\
    \ bad{{2,1}};\n    try { periodic_substring_queries(3,{},bad); }\n    catch(const\
    \ std::out_of_range&) {rejected=true;}\n    assert(rejected);\n}\n"
  code: "#include \"../daily/string/PeriodicSubstringQueries.hpp\"\n\n#include <cassert>\n\
    #include <climits>\n#include <random>\n#include <string>\n\nusing eez::daily::Run;\n\
    using eez::daily::periodic_substring_queries;\nusing Query=std::pair<int,int>;\n\
    \ntemplate<class I,std::size_t E> static int naive(std::span<I,E> a,int l,int\
    \ r) {\n    for(int p=1;p<=(r-l)/2;++p) {\n        bool ok=true;\n        for(int\
    \ i=l+p;i<r;++i) if(a[i]!=a[i-p]) {ok=false;break;}\n        if(ok) return p;\n\
    \    }\n    return 0;\n}\ntemplate<class I,std::size_t E>\nstatic void check(std::span<I,E>\
    \ text,const std::vector<Query>& qs,\n                  const std::vector<std::optional<Run>>&\
    \ answers) {\n    assert(qs.size()==answers.size());\n    for(std::size_t i=0;i<qs.size();++i)\
    \ {\n        auto [l,r]=qs[i];\n        int p=naive(text,l,r);\n        assert(answers[i].has_value()==(p!=0));\n\
    \        if(auto a=answers[i]) {\n            assert(a->period==p && a->left<=l\
    \ && r<=a->right);\n            assert(naive(text,a->left,a->right)==p);\n   \
    \         assert(a->left==0 || text[a->left-1]!=text[a->left-1+p]);\n        \
    \    assert(a->right==int(text.size()) || text[a->right]!=text[a->right-p]);\n\
    \        }\n    }\n}\n\nint main() {\n    for(int alphabet:{2,3}) {\n        const\
    \ int max_n=alphabet==2?11:8;\n        for(int n=0,count=1;n<=max_n;++n,count*=alphabet)\
    \ {\n            std::vector<Query> qs;\n            for(int r=n;r>=0;--r) for(int\
    \ l=0;l<=r;++l) qs.emplace_back(l,r);\n            for(int v=0;v<count;++v) {\n\
    \                std::string text(n,'a');\n                int k=v;\n        \
    \        for(char& c:text) { c=char(c+k%alphabet); k/=alphabet; }\n          \
    \      check(std::span<const char>(text.data(),text.size()),qs,\n            \
    \          periodic_substring_queries(text,qs));\n            }\n        }\n \
    \   }\n    std::mt19937 rng(95178);\n    for(int t=0;t<900;++t) {\n        int\
    \ n=1+rng()%85;\n        std::vector<long long> text(n);\n        for(auto& x:text)\
    \ {\n            int k=rng()%7;\n            x=k==0?LLONG_MIN:k==1?LLONG_MAX:k;\n\
    \        }\n        std::vector<Query> qs;\n        for(int i=0;i<90;++i) {\n\
    \            int l=rng()%(n+1),r=rng()%(n+1);\n            if(l>r) std::swap(l,r);\n\
    \            qs.emplace_back(l,r);\n        }\n        auto runs=eez::daily::enumerate_runs(std::span(text));\n\
    \        std::shuffle(runs.begin(),runs.end(),rng);\n        for(int i=0;i<3 &&\
    \ !runs.empty();++i) runs.push_back(runs.front());\n        check(std::span(text),qs,periodic_substring_queries(n,runs,qs));\n\
    \    }\n    const int n=200000;\n    std::string text(n,'a');\n    for(int i=0;i<n;++i)\
    \ text[i]=char('a'+i%3);\n    std::vector<Query> qs;\n    for(int i=0;i<500000;++i)\
    \ {\n        int l=rng()%(n+1),r=rng()%(n+1);\n        if(i%5==0) r=std::min(n,l+int(rng()%9));\n\
    \        if(l>r) std::swap(l,r);\n        qs.emplace_back(l,r);\n    }\n    auto\
    \ ans=periodic_substring_queries(text,qs);\n    for(std::size_t i=0;i<qs.size();++i)\
    \ {\n        auto [l,r]=qs[i];\n        assert(ans[i].has_value()==(r-l>=6));\n\
    \        if(ans[i]) assert((*ans[i]==Run{3,0,n}));\n    }\n    // Conceptual integer\
    \ sequence 0,0,1,1,...: each identical pair is a run.\n    std::vector<Run> many;\n\
    \    std::vector<Query> range_queries;\n    for(int i=0;i<n;i+=2) {\n        many.push_back({1,i,i+2});\n\
    \        range_queries.emplace_back(i,i+2);\n        range_queries.emplace_back(i,std::min(n,i+21));\n\
    \    }\n    std::shuffle(many.begin(),many.end(),rng);\n    std::shuffle(range_queries.begin(),range_queries.end(),rng);\n\
    \    auto many_answer=periodic_substring_queries(n,many,range_queries);\n    for(std::size_t\
    \ i=0;i<range_queries.size();++i) {\n        auto [l,r]=range_queries[i];\n  \
    \      if(r-l==2) assert((many_answer[i]==Run{1,l,r}));\n        else assert(!many_answer[i]);\n\
    \    }\n    const std::vector<Run> rare{{2,INT_MAX-5,INT_MAX}};\n    const std::vector<Query>\
    \ interval{{INT_MAX-4,INT_MAX}};\n    assert((periodic_substring_queries(INT_MAX,rare,interval)[0]==rare[0]));\n\
    \    const std::vector<Run> malformed{{3,0,4}};\n    bool rejected=false;\n  \
    \  try { periodic_substring_queries(4,malformed,{}); }\n    catch(const std::invalid_argument&)\
    \ {rejected=true;}\n    assert(rejected);\n    rejected=false;\n    const std::vector<Query>\
    \ bad{{2,1}};\n    try { periodic_substring_queries(3,{},bad); }\n    catch(const\
    \ std::out_of_range&) {rejected=true;}\n    assert(rejected);\n}\n"
  dependsOn:
  - daily/string/PeriodicSubstringQueries.hpp
  - daily/string/Runs.hpp
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: tests/periodic_substring_queries.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/periodic_substring_queries.cpp
layout: document
redirect_from:
- /library/tests/periodic_substring_queries.cpp
- /library/tests/periodic_substring_queries.cpp.html
title: tests/periodic_substring_queries.cpp
---
