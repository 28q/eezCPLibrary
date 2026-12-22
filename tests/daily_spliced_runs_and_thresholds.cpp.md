---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/SubarraySumThreshold.hpp
    title: "\u548C\u304C\u95BE\u5024\u4EE5\u4E0A\u30FB\u4EE5\u4E0B\u306B\u306A\u308B\
      \u6700\u77ED\u533A\u9593\u3068\u6700\u9577\u533A\u9593"
  - icon: ':warning:'
    path: daily/algorithm/detail/SignedPrefixSum.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u7D2F\u7A4D\u548C\u306E\u5185\u90E8\u88DC\u52A9"
  - icon: ':warning:'
    path: daily/data-structure/SpliceableRunSequence.hpp
    title: "\u540C\u5024\u306E\u9023\u7D9A\u533A\u9593\u3092\u5727\u7E2E\u3059\u308B\
      \u5207\u308A\u8CBC\u308A\u5217"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/SubarraySumThreshold.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SubarraySumThreshold.hpp.html\n\
    #line 2 \"daily/algorithm/detail/SignedPrefixSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/SignedPrefixSum.hpp.html\n\
    #include <cstdint>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily::signed_prefix_detail {\nusing I = std::int64_t;\n\
    constexpr I lo = std::numeric_limits<I>::min(), hi = std::numeric_limits<I>::max();\n\
    \ninline I checked_add(I x, I y) {\n    if ((y > 0 && x > hi - y) || (y < 0 &&\
    \ x < lo - y))\n        throw std::overflow_error(\"signed prefix sum\");\n  \
    \  return x + y;\n}\n\n// Compares x-y to k without forming a potentially overflowing\
    \ difference.\ninline bool difference_less(I x, I y, I k) {\n    if (y > 0 &&\
    \ x < lo + y) return true;\n    if (y < 0 && x > hi + y) return false;\n    return\
    \ x - y < k;\n}\ninline bool difference_greater(I x, I y, I k) {\n    if (y >\
    \ 0 && x < lo + y) return false;\n    if (y < 0 && x > hi + y) return true;\n\
    \    return x - y > k;\n}\ninline I checked_difference(I x, I y) {\n    if ((y\
    \ > 0 && x < lo + y) || (y < 0 && x > hi + y))\n        throw std::overflow_error(\"\
    signed subarray sum\");\n    return x - y;\n}\ninline std::vector<I> prefix(std::span<const\
    \ I> a) {\n    std::vector<I> p{0};\n    for (auto x : a) p.push_back(checked_add(p.back(),\
    \ x));\n    return p;\n}\n} // namespace eez::daily::signed_prefix_detail\n#line\
    \ 4 \"daily/algorithm/SubarraySumThreshold.hpp\"\n#include <cstddef>\n#line 6\
    \ \"daily/algorithm/SubarraySumThreshold.hpp\"\n#include <deque>\n#include <optional>\n\
    #line 10 \"daily/algorithm/SubarraySumThreshold.hpp\"\n\nnamespace eez::daily\
    \ {\n\nenum class SumThreshold { at_least,at_most };\nstruct SubarrayThresholdWitness\
    \ {\n    std::size_t l,r;\n    bool operator==(const SubarrayThresholdWitness&)\
    \ const=default;\n};\nstruct SubarrayThresholdExtrema {\n    std::optional<SubarrayThresholdWitness>\
    \ shortest,longest;\n};\n\n// Nonempty intervals satisfying the inclusive bound.\
    \ A tie in length\n// goes to the earliest interval. Only prefix sums must fit\
    \ int64_t.\ninline SubarrayThresholdExtrema subarray_sum_threshold(\n    std::span<const\
    \ std::int64_t> a,std::int64_t k,SumThreshold bound=SumThreshold::at_least) {\n\
    \    const auto p=signed_prefix_detail::prefix(a);\n    const bool lower=bound==SumThreshold::at_least;\n\
    \    auto good=[&](std::size_t l,std::size_t r) {\n        return lower?!signed_prefix_detail::difference_less(p[r],p[l],k)\n\
    \                    :!signed_prefix_detail::difference_greater(p[r],p[l],k);\n\
    \    };\n    auto better=[&](auto x,auto y) { return lower?p[x]<p[y]:p[x]>p[y];\
    \ };\n    SubarrayThresholdExtrema result;\n    {\n        std::deque<std::size_t>\
    \ candidates;\n        for (std::size_t r=0;r<p.size();++r) {\n            while\
    \ (!candidates.empty() && good(candidates.front(),r)) {\n                const\
    \ auto l=candidates.front();\n                candidates.pop_front();\n      \
    \          const auto old=result.shortest;\n                if (!old || r-l<old->r-old->l\
    \ || (r-l==old->r-old->l && l<old->l))\n                    result.shortest=SubarrayThresholdWitness{l,r};\n\
    \            }\n            while (!candidates.empty() && !better(candidates.back(),r))\
    \ candidates.pop_back();\n            candidates.push_back(r);\n        }\n  \
    \  }\n    std::vector<std::size_t> records;\n    for (std::size_t i=0;i+1<p.size();++i)\n\
    \        if (records.empty() || better(i,records.back())) records.push_back(i);\n\
    \    for (std::size_t r=p.size();--r;) {\n        while (!records.empty() && records.back()>=r)\
    \ records.pop_back();\n        while (!records.empty() && good(records.back(),r))\
    \ {\n            const auto l=records.back();\n            records.pop_back();\n\
    \            const auto old=result.longest;\n            if (!old || r-l>old->r-old->l\
    \ || (r-l==old->r-old->l && l<old->l))\n                result.longest=SubarrayThresholdWitness{l,r};\n\
    \        }\n    }\n    return result;\n}\n\n} // namespace eez::daily\n#line 2\
    \ \"daily/data-structure/SpliceableRunSequence.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SpliceableRunSequence.hpp.html\n\
    #include <algorithm>\n#include <atomic>\n#line 6 \"daily/data-structure/SpliceableRunSequence.hpp\"\
    \n#include <functional>\n#line 8 \"daily/data-structure/SpliceableRunSequence.hpp\"\
    \n#include <memory>\n#line 11 \"daily/data-structure/SpliceableRunSequence.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\n\n// Mutable run-length sequence.\
    \ One treap node per maximal run.\ntemplate<class T,class Equal=std::equal_to<T>>\n\
    class SpliceableRunSequence {\npublic:\n    using Index=std::uint64_t;\n    struct\
    \ Run { Index l,r; T value; };\nprivate:\n    struct Best { Index pos=0,len=0;\
    \ };\n    struct Node;\n    using Ptr=std::unique_ptr<Node>;\n    struct Node\
    \ {\n        T value;\n        Index len,total,priority,runs=1;\n        Best\
    \ best;\n        Ptr left,right;\n        Node(const T& x,Index n,Index p):value(x),len(n),total(n),priority(p),best{0,n}\
    \ {}\n    };\n    [[no_unique_address]] Equal eq_;\n    Index state_;\n    Ptr\
    \ root_;\n    inline static std::atomic<Index> next_{0xbea4eae3ad13f321ULL};\n\
    \    static constexpr Index step=0x9e3779b97f4a7c15ULL;\n    static Index hash(Index\
    \ x) {\n        x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;\n        x=(x^(x>>27))*0x94d049bb133111ebULL;\n\
    \        return x^(x>>31);\n    }\n    Index random() { return hash(state_+=step);\
    \ }\n    static Index length(const Ptr& p) { return p?p->total:0; }\n    static\
    \ Index run_count(const Ptr& p) { return p?p->runs:0; }\n    static Best choose(Best\
    \ a,Best b) {\n        return a.len>b.len || (a.len==b.len && a.pos<b.pos)?a:b;\n\
    \    }\n    static void pull(Node& p) {\n        const auto l=length(p.left),right=l+p.len;\n\
    \        p.total=right+length(p.right);\n        p.runs=1+run_count(p.left)+run_count(p.right);\n\
    \        p.best={l,p.len};\n        if (p.left) p.best=choose(p.best,p.left->best);\n\
    \        if (p.right) p.best=choose(p.best,{right+p.right->best.pos,p.right->best.len});\n\
    \    }\n    Ptr node(const T& value,Index len) { return std::make_unique<Node>(value,len,random());\
    \ }\n    static Ptr join(Ptr a,Ptr b) {\n        if (!a || !b) return a?std::move(a):std::move(b);\n\
    \        if (a->priority>b->priority) {\n            a->right=join(std::move(a->right),std::move(b));\n\
    \            pull(*a); return a;\n        }\n        b->left=join(std::move(a),std::move(b->left));\n\
    \        pull(*b); return b;\n    }\n    static Ptr extract_first(Ptr& p) {\n\
    \        if (p->left) { auto t=extract_first(p->left); pull(*p); return t; }\n\
    \        auto t=std::move(p);\n        p=std::move(t->right);\n        pull(*t);\n\
    \        return t;\n    }\n    static Ptr extract_last(Ptr& p) {\n        if (p->right)\
    \ { auto t=extract_last(p->right); pull(*p); return t; }\n        auto t=std::move(p);\n\
    \        p=std::move(t->left);\n        pull(*t);\n        return t;\n    }\n\
    \    static const Node& edge(const Ptr& p,bool last) {\n        const auto* q=p.get();\n\
    \        while (const auto* child=last?q->right.get():q->left.get()) q=child;\n\
    \        return *q;\n    }\n    Ptr concat(Ptr a,Ptr b) {\n        if (!a || !b)\
    \ return a?std::move(a):std::move(b);\n        if (!eq_(edge(a,true).value,edge(b,false).value))\
    \ return join(std::move(a),std::move(b));\n        auto x=extract_last(a),y=extract_first(b);\n\
    \        auto middle=node(x->value,x->len+y->len);\n        return join(join(std::move(a),std::move(middle)),std::move(b));\n\
    \    }\n    static std::pair<const Node*,Index> locate(const Ptr& p,Index i) {\n\
    \        auto* x=p.get();\n        Index base=0;\n        while (x) {\n      \
    \      const auto l=base+length(x->left);\n            if (i<l) x=x->left.get();\n\
    \            else if (i-l<x->len) return {x,l};\n            else { base=l+x->len;\
    \ x=x->right.get(); }\n        }\n        return {};\n    }\n    // Split only\
    \ on a run boundary, so priorities are preserved.\n    static std::pair<Ptr,Ptr>\
    \ split_boundary(Ptr p,Index k) {\n        if (!p) return {};\n        const auto\
    \ l=length(p->left);\n        if (k<=l) {\n            auto [a,b]=split_boundary(std::move(p->left),k);\n\
    \            p->left=std::move(b); pull(*p);\n            return {std::move(a),std::move(p)};\n\
    \        }\n        auto [a,b]=split_boundary(std::move(p->right),k-l-p->len);\n\
    \        p->right=std::move(a); pull(*p);\n        return {std::move(p),std::move(b)};\n\
    \    }\n    std::pair<Ptr,Ptr> split(Ptr p,Index k) {\n        if (!k) return\
    \ {nullptr,std::move(p)};\n        if (k==length(p)) return {std::move(p),nullptr};\n\
    \        const auto start=locate(p,k).second;\n        auto [a,b]=split_boundary(std::move(p),start);\n\
    \        if (start==k) return {std::move(a),std::move(b)};\n        auto q=extract_first(b);\n\
    \        auto left=node(q->value,k-start),right=node(q->value,q->len-(k-start));\n\
    \        return {join(std::move(a),std::move(left)),join(std::move(right),std::move(b))};\n\
    \    }\n    static Best longest(const Ptr& p,Index start,Index l,Index r) {\n\
    \        if (!p || start>=r || start+p->total<=l) return {};\n        if (l<=start\
    \ && start+p->total<=r) return {start+p->best.pos,p->best.len};\n        const\
    \ auto a=start+length(p->left),b=a+p->len;\n        auto best=choose(longest(p->left,start,l,r),longest(p->right,b,l,r));\n\
    \        const auto s=std::max(a,l),t=std::min(b,r);\n        if (s<t) best=choose(best,{s,t-s});\n\
    \        return best;\n    }\n    template<class Emit>\n    static void visit(const\
    \ Ptr& p,Index start,Index l,Index r,Emit& emit) {\n        if (!p || start>=r\
    \ || start+p->total<=l) return;\n        const auto a=start+length(p->left),b=a+p->len;\n\
    \        visit(p->left,start,l,r,emit);\n        const auto s=std::max(a,l),t=std::min(b,r);\n\
    \        if (s<t) emit(s,t,p->value);\n        visit(p->right,b,l,r,emit);\n \
    \   }\n    void check(Index l,Index r) const {\n        if (l>r || r>size()) throw\
    \ std::out_of_range(\"run sequence interval\");\n    }\n    void check_growth(Index\
    \ count) const {\n        if (count>std::numeric_limits<Index>::max()-size())\
    \ throw std::length_error(\"run sequence length\");\n    }\npublic:\n    explicit\
    \ SpliceableRunSequence(Equal eq=Equal{})\n        :eq_(std::move(eq)),state_(hash(next_.fetch_add(step,std::memory_order_relaxed)))\
    \ {}\n    SpliceableRunSequence(Index count,const T& value,Equal eq=Equal{}):SpliceableRunSequence(std::move(eq))\
    \ {\n        if (count) root_=node(value,count);\n    }\n    Index size() const\
    \ { return length(root_); }\n    Index runs() const { return run_count(root_);\
    \ }\n    Run run_at(Index i) const {\n        if (i>=size()) throw std::out_of_range(\"\
    run sequence position\");\n        const auto [p,l]=locate(root_,i);\n       \
    \ return {l,l+p->len,p->value};\n    }\n    T at(Index i) const { return run_at(i).value;\
    \ }\n    void insert(Index i,Index count,const T& value) {\n        check(i,i);\
    \ check_growth(count);\n        if (!count) return;\n        auto m=node(value,count);\n\
    \        auto [a,b]=split(std::move(root_),i);\n        root_=concat(concat(std::move(a),std::move(m)),std::move(b));\n\
    \    }\n    SpliceableRunSequence cut(Index l,Index r) {\n        check(l,r);\n\
    \        SpliceableRunSequence result(eq_);\n        if (l==r) return result;\n\
    \        auto [ab,c]=split(std::move(root_),r);\n        auto [a,b]=split(std::move(ab),l);\n\
    \        result.root_=std::move(b);\n        root_=concat(std::move(a),std::move(c));\n\
    \        return result;\n    }\n    void erase(Index l,Index r) { (void)cut(l,r);\
    \ }\n    void fill(Index l,Index r,const T& x) {\n        check(l,r);\n      \
    \  if (l==r) return;\n        auto m=node(x,r-l);\n        auto [ab,c]=split(std::move(root_),r);\n\
    \        auto [a,b]=split(std::move(ab),l);\n        root_=concat(concat(std::move(a),std::move(m)),std::move(c));\n\
    \    }\n    // Both sequences must use the same equivalence relation.\n    void\
    \ splice(Index i,SpliceableRunSequence& other) {\n        if (this==&other) throw\
    \ std::invalid_argument(\"cannot splice into itself\");\n        check(i,i); check_growth(other.size());\n\
    \        if (!other.size()) return;\n        auto [a,b]=split(std::move(root_),i);\n\
    \        root_=concat(concat(std::move(a),std::move(other.root_)),std::move(b));\n\
    \    }\n    std::optional<Run> longest_run(Index l,Index r) const {\n        check(l,r);\n\
    \        if (l==r) return std::nullopt;\n        const auto q=longest(root_,0,l,r);\n\
    \        return Run{q.pos,q.pos+q.len,at(q.pos)};\n    }\n    template<class Emit>\n\
    \    void visit_runs(Index l,Index r,Emit emit) const {\n        check(l,r);\n\
    \        if (l<r) visit(root_,0,l,r,emit);\n    }\n};\n\n} // namespace eez::daily\n\
    #line 4 \"tests/daily_spliced_runs_and_thresholds.cpp\"\n#include <cassert>\n\
    #line 8 \"tests/daily_spliced_runs_and_thresholds.cpp\"\n#include <random>\n#include\
    \ <tuple>\n#line 11 \"tests/daily_spliced_runs_and_thresholds.cpp\"\n\nusing namespace\
    \ eez::daily;\nusing U=std::uint64_t;\nusing S=std::int64_t;\nstd::mt19937_64\
    \ rng(472892);\nint pick(int n) { return static_cast<int>(rng()%n); }\nvoid runs()\
    \ {\n    using Seq=SpliceableRunSequence<int>;\n    for(int t=0;t<310;++t) {\n\
    \        std::vector<Seq> actual(12);\n        std::vector<std::vector<int>> expected(12);\n\
    \        for(int q=0;q<700;++q) {\n            int i=pick(12),j=(i+1+pick(11))%12;\n\
    \            auto& a=actual[i]; auto& b=actual[j];\n            auto& x=expected[i];\
    \ auto& y=expected[j];\n            int l=pick(x.size()+1),r=pick(x.size()+1),v=pick(7);\n\
    \            if(l>r) std::swap(l,r);\n            if(q%7==0 && x.size()<210) {\n\
    \                int n=pick(23);\n                a.insert(l,n,v); x.insert(x.begin()+l,n,v);\n\
    \            } else if(q%7==1) {\n                a.fill(l,r,v);\n           \
    \     std::fill(x.begin()+l,x.begin()+r,v);\n            } else if(q%7==2) {\n\
    \                a.erase(l,r);\n                x.erase(x.begin()+l,x.begin()+r);\n\
    \            } else if(q%7==3) {\n                b=a.cut(l,r);\n            \
    \    y.assign(x.begin()+l,x.begin()+r);\n                x.erase(x.begin()+l,x.begin()+r);\n\
    \            } else if(q%7==4 && x.size()+y.size()<250) {\n                a.splice(l,b);\n\
    \                x.insert(x.begin()+l,y.begin(),y.end());\n                y.clear();\n\
    \                assert(b.size()==0 && b.runs()==0);\n            } else {\n \
    \               std::vector<std::tuple<U,U,int>> found,want;\n               \
    \ U max_len=0,start=0;\n                int value=-1;\n                for(int\
    \ p=l;p<r;) {\n                    int k=p+1;\n                    while(k<r &&\
    \ x[k]==x[p]) ++k;\n                    want.emplace_back(p,k,x[p]);\n       \
    \             if(U(k-p)>max_len) { max_len=k-p; start=p; value=x[p]; }\n     \
    \               p=k;\n                }\n                a.visit_runs(l,r,[&](U\
    \ s,U e,int value){found.emplace_back(s,e,value);});\n                assert(found==want);\n\
    \                auto z=a.longest_run(l,r);\n                if(!max_len) assert(!z);\n\
    \                else assert(z && z->l==start && z->r==start+max_len && z->value==value);\n\
    \            }\n            assert(a.size()==x.size() && b.size()==y.size());\n\
    \            U cnt=0;\n            for(std::size_t k=0;k<x.size();++k) cnt+=(k==0\
    \ || x[k]!=x[k-1]);\n            assert(a.runs()==cnt);\n            if(!x.empty())\
    \ {\n                int k=pick(x.size()),s=k,e=k+1;\n                auto z=a.run_at(k);\n\
    \                while(s && x[s-1]==x[k]) --s;\n                while(e<static_cast<int>(x.size())\
    \ && x[e]==x[k]) ++e;\n                assert(z.l==U(s) && z.r==U(e) && z.value==x[k]);\n\
    \            }\n        }\n    }\n    constexpr U m=std::numeric_limits<U>::max();\n\
    \    Seq huge(m,5);\n    huge.fill(9,m-2,7);\n    assert(huge.size()==m && huge.runs()==3\
    \ && huge.longest_run(0,m)->l==9);\n    auto mid=huge.cut(9,m-2);\n    assert(huge.size()==11\
    \ && huge.runs()==1 && mid.size()==m-11);\n    huge.splice(4,mid);\n    assert(huge.size()==m\
    \ && huge.runs()==3 && huge.at(4)==7 && huge.at(m-1)==5);\n    bool bad=false;\n\
    \    try { huge.insert(9,1,8); } catch (const std::length_error&) { bad=true;\
    \ }\n    assert(bad && huge.size()==m);\n    for (int i=0;i<20000;++i) {\n   \
    \     // Independent one-run lists must not all share an initial priority.\n \
    \       Seq x(1,i%2);\n        if(!i) mid=std::move(x); else mid.splice(mid.size(),x);\n\
    \    }\n    assert(mid.runs()==20000 && mid.longest_run(8,4000)->l==8);\n    auto\
    \ parity=[](int a,int b) { return a%2==b%2; };\n    SpliceableRunSequence<int,decltype(parity)>\
    \ equivalent(3,2,parity);\n    equivalent.insert(1,4,4);\n    assert(equivalent.runs()==1\
    \ && equivalent.size()==7 && equivalent.at(3)%2==0);\n}\nSubarrayThresholdExtrema\
    \ brute(const std::vector<S>& a,S k,bool lower) {\n    SubarrayThresholdExtrema\
    \ result;\n    for(std::size_t l=0;l<a.size();++l) {\n        S sum=0;\n     \
    \   for(auto r=l+1;r<=a.size();++r) {\n            sum+=a[r-1];\n            if(lower?sum<k:sum>k)\
    \ continue;\n            if(!result.shortest || r-l<result.shortest->r-result.shortest->l)\
    \ result.shortest=SubarrayThresholdWitness{l,r};\n            if(!result.longest\
    \ || r-l>result.longest->r-result.longest->l) result.longest=SubarrayThresholdWitness{l,r};\n\
    \        }\n    }\n    return result;\n}\nvoid limits() {\n    for(int t=0;t<8500;++t)\
    \ {\n        std::vector<S> a(pick(95));\n        for(auto& x:a) x=pick(45)-22;\n\
    \        S k=pick(1100)-550;\n        for(bool lower:{false,true}) {\n       \
    \     const auto got=subarray_sum_threshold(a,k,lower?SumThreshold::at_least:SumThreshold::at_most);\n\
    \            const auto ref=brute(a,k,lower);\n            assert(got.shortest==ref.shortest\
    \ && got.longest==ref.longest);\n        }\n    }\n    constexpr S lo=std::numeric_limits<S>::min(),hi=std::numeric_limits<S>::max();\n\
    \    const std::vector<S> pos{lo,hi,1},neg{hi,lo,-1};\n    auto x=subarray_sum_threshold(pos,hi),y=subarray_sum_threshold(neg,lo,SumThreshold::at_most);\n\
    \    assert((x.shortest==SubarrayThresholdWitness{1,2} && y.shortest==SubarrayThresholdWitness{1,2}));\n\
    \    assert((x.longest==SubarrayThresholdWitness{1,3} && y.longest==SubarrayThresholdWitness{1,3}));\n\
    \    bool bad=false;\n    try { (void)subarray_sum_threshold(std::vector<S>{hi,1},3);\
    \ } catch(const std::overflow_error&) { bad=true; }\n    assert(bad);\n    std::vector<S>\
    \ a(300000,1);\n    auto full=subarray_sum_threshold(a,1000);\n    assert((full.shortest==SubarrayThresholdWitness{0,1000}\
    \ && full.longest==SubarrayThresholdWitness{0,300000}));\n}\nint main(){ runs();\
    \ limits(); }\n"
  code: "#include \"../daily/algorithm/SubarraySumThreshold.hpp\"\n#include \"../daily/data-structure/SpliceableRunSequence.hpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <random>\n#include <tuple>\n#include <vector>\n\n\
    using namespace eez::daily;\nusing U=std::uint64_t;\nusing S=std::int64_t;\nstd::mt19937_64\
    \ rng(472892);\nint pick(int n) { return static_cast<int>(rng()%n); }\nvoid runs()\
    \ {\n    using Seq=SpliceableRunSequence<int>;\n    for(int t=0;t<310;++t) {\n\
    \        std::vector<Seq> actual(12);\n        std::vector<std::vector<int>> expected(12);\n\
    \        for(int q=0;q<700;++q) {\n            int i=pick(12),j=(i+1+pick(11))%12;\n\
    \            auto& a=actual[i]; auto& b=actual[j];\n            auto& x=expected[i];\
    \ auto& y=expected[j];\n            int l=pick(x.size()+1),r=pick(x.size()+1),v=pick(7);\n\
    \            if(l>r) std::swap(l,r);\n            if(q%7==0 && x.size()<210) {\n\
    \                int n=pick(23);\n                a.insert(l,n,v); x.insert(x.begin()+l,n,v);\n\
    \            } else if(q%7==1) {\n                a.fill(l,r,v);\n           \
    \     std::fill(x.begin()+l,x.begin()+r,v);\n            } else if(q%7==2) {\n\
    \                a.erase(l,r);\n                x.erase(x.begin()+l,x.begin()+r);\n\
    \            } else if(q%7==3) {\n                b=a.cut(l,r);\n            \
    \    y.assign(x.begin()+l,x.begin()+r);\n                x.erase(x.begin()+l,x.begin()+r);\n\
    \            } else if(q%7==4 && x.size()+y.size()<250) {\n                a.splice(l,b);\n\
    \                x.insert(x.begin()+l,y.begin(),y.end());\n                y.clear();\n\
    \                assert(b.size()==0 && b.runs()==0);\n            } else {\n \
    \               std::vector<std::tuple<U,U,int>> found,want;\n               \
    \ U max_len=0,start=0;\n                int value=-1;\n                for(int\
    \ p=l;p<r;) {\n                    int k=p+1;\n                    while(k<r &&\
    \ x[k]==x[p]) ++k;\n                    want.emplace_back(p,k,x[p]);\n       \
    \             if(U(k-p)>max_len) { max_len=k-p; start=p; value=x[p]; }\n     \
    \               p=k;\n                }\n                a.visit_runs(l,r,[&](U\
    \ s,U e,int value){found.emplace_back(s,e,value);});\n                assert(found==want);\n\
    \                auto z=a.longest_run(l,r);\n                if(!max_len) assert(!z);\n\
    \                else assert(z && z->l==start && z->r==start+max_len && z->value==value);\n\
    \            }\n            assert(a.size()==x.size() && b.size()==y.size());\n\
    \            U cnt=0;\n            for(std::size_t k=0;k<x.size();++k) cnt+=(k==0\
    \ || x[k]!=x[k-1]);\n            assert(a.runs()==cnt);\n            if(!x.empty())\
    \ {\n                int k=pick(x.size()),s=k,e=k+1;\n                auto z=a.run_at(k);\n\
    \                while(s && x[s-1]==x[k]) --s;\n                while(e<static_cast<int>(x.size())\
    \ && x[e]==x[k]) ++e;\n                assert(z.l==U(s) && z.r==U(e) && z.value==x[k]);\n\
    \            }\n        }\n    }\n    constexpr U m=std::numeric_limits<U>::max();\n\
    \    Seq huge(m,5);\n    huge.fill(9,m-2,7);\n    assert(huge.size()==m && huge.runs()==3\
    \ && huge.longest_run(0,m)->l==9);\n    auto mid=huge.cut(9,m-2);\n    assert(huge.size()==11\
    \ && huge.runs()==1 && mid.size()==m-11);\n    huge.splice(4,mid);\n    assert(huge.size()==m\
    \ && huge.runs()==3 && huge.at(4)==7 && huge.at(m-1)==5);\n    bool bad=false;\n\
    \    try { huge.insert(9,1,8); } catch (const std::length_error&) { bad=true;\
    \ }\n    assert(bad && huge.size()==m);\n    for (int i=0;i<20000;++i) {\n   \
    \     // Independent one-run lists must not all share an initial priority.\n \
    \       Seq x(1,i%2);\n        if(!i) mid=std::move(x); else mid.splice(mid.size(),x);\n\
    \    }\n    assert(mid.runs()==20000 && mid.longest_run(8,4000)->l==8);\n    auto\
    \ parity=[](int a,int b) { return a%2==b%2; };\n    SpliceableRunSequence<int,decltype(parity)>\
    \ equivalent(3,2,parity);\n    equivalent.insert(1,4,4);\n    assert(equivalent.runs()==1\
    \ && equivalent.size()==7 && equivalent.at(3)%2==0);\n}\nSubarrayThresholdExtrema\
    \ brute(const std::vector<S>& a,S k,bool lower) {\n    SubarrayThresholdExtrema\
    \ result;\n    for(std::size_t l=0;l<a.size();++l) {\n        S sum=0;\n     \
    \   for(auto r=l+1;r<=a.size();++r) {\n            sum+=a[r-1];\n            if(lower?sum<k:sum>k)\
    \ continue;\n            if(!result.shortest || r-l<result.shortest->r-result.shortest->l)\
    \ result.shortest=SubarrayThresholdWitness{l,r};\n            if(!result.longest\
    \ || r-l>result.longest->r-result.longest->l) result.longest=SubarrayThresholdWitness{l,r};\n\
    \        }\n    }\n    return result;\n}\nvoid limits() {\n    for(int t=0;t<8500;++t)\
    \ {\n        std::vector<S> a(pick(95));\n        for(auto& x:a) x=pick(45)-22;\n\
    \        S k=pick(1100)-550;\n        for(bool lower:{false,true}) {\n       \
    \     const auto got=subarray_sum_threshold(a,k,lower?SumThreshold::at_least:SumThreshold::at_most);\n\
    \            const auto ref=brute(a,k,lower);\n            assert(got.shortest==ref.shortest\
    \ && got.longest==ref.longest);\n        }\n    }\n    constexpr S lo=std::numeric_limits<S>::min(),hi=std::numeric_limits<S>::max();\n\
    \    const std::vector<S> pos{lo,hi,1},neg{hi,lo,-1};\n    auto x=subarray_sum_threshold(pos,hi),y=subarray_sum_threshold(neg,lo,SumThreshold::at_most);\n\
    \    assert((x.shortest==SubarrayThresholdWitness{1,2} && y.shortest==SubarrayThresholdWitness{1,2}));\n\
    \    assert((x.longest==SubarrayThresholdWitness{1,3} && y.longest==SubarrayThresholdWitness{1,3}));\n\
    \    bool bad=false;\n    try { (void)subarray_sum_threshold(std::vector<S>{hi,1},3);\
    \ } catch(const std::overflow_error&) { bad=true; }\n    assert(bad);\n    std::vector<S>\
    \ a(300000,1);\n    auto full=subarray_sum_threshold(a,1000);\n    assert((full.shortest==SubarrayThresholdWitness{0,1000}\
    \ && full.longest==SubarrayThresholdWitness{0,300000}));\n}\nint main(){ runs();\
    \ limits(); }\n"
  dependsOn:
  - daily/algorithm/SubarraySumThreshold.hpp
  - daily/algorithm/detail/SignedPrefixSum.hpp
  - daily/data-structure/SpliceableRunSequence.hpp
  isVerificationFile: false
  path: tests/daily_spliced_runs_and_thresholds.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_spliced_runs_and_thresholds.cpp
layout: document
redirect_from:
- /library/tests/daily_spliced_runs_and_thresholds.cpp
- /library/tests/daily_spliced_runs_and_thresholds.cpp.html
title: tests/daily_spliced_runs_and_thresholds.cpp
---
