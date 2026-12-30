---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/data-structure/OfflineDistinctSubarrayFolds.hpp
    title: "\u533A\u9593\u5185\u306E\u90E8\u5206\u914D\u5217\u306E\u7D50\u5408\u6F14\
      \u7B97\u306B\u3088\u308B\u96C6\u7D04\u5024\u306E\u7A2E\u985E\u6570\u30FBk\u756A\
      \u76EE"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/data-structure/OfflineDistinctSubarrayFolds.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/fast/data-structure/OfflineDistinctSubarrayFolds.hpp.html\n\
    #include <algorithm>\n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n\
    #include <functional>\n#include <limits>\n#include <map>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast {\n\nstruct DistinctSubarrayFoldRange {\n    std::size_t\
    \ l,r;\n    std::optional<std::size_t> kth=std::nullopt;\n};\nstruct DistinctSubarrayFoldOptions\
    \ {\n    std::size_t min_length=1;\n    std::size_t max_length=std::numeric_limits<std::size_t>::max();\n\
    \    std::size_t max_suffix_runs=4000000;\n};\n\ntemplate<class T>\nstruct DistinctSubarrayFoldAnswer\
    \ {\n    struct Witness {\n        T value;\n        std::size_t l,r;\n    };\n\
    \    std::size_t count=0;\n    std::optional<Witness> kth;\n};\n\nnamespace distinct_subarray_fold_detail\
    \ {\n\nusing Index=std::uint32_t;\ninline constexpr auto absent=std::numeric_limits<Index>::max();\n\
    struct Event { Index end,old,start,value; };\nstruct Request { std::size_t id;\
    \ Index l,r,k; };\nstruct History { Index value,last=absent; };\n\n// Reverse\
    \ start coordinates: a prefix sum now counts starts >= query.l.\n// An epoch resets\
    \ the tree for each value-recursion node in O(1).\nclass Starts {\n    std::size_t\
    \ n_;\n    std::vector<Index> counts_,used_;\n    Index epoch_=0;\npublic:\n \
    \   explicit Starts(std::size_t n):n_(n),counts_(n+1),used_(n+1) {}\n    void\
    \ reset() {\n        if (++epoch_==0) {\n            std::fill(used_.begin(),used_.end(),0);\n\
    \            epoch_=1;\n        }\n    }\n    void modify(Index start,bool insert)\
    \ {\n        for (std::size_t p=n_-start;p<counts_.size();) {\n            if\
    \ (used_[p]!=epoch_) {\n                used_[p]=epoch_;\n                counts_[p]=0;\n\
    \            }\n            if (insert) ++counts_[p];\n            else {\n  \
    \              assert(counts_[p]);\n                --counts_[p];\n          \
    \  }\n            const auto step=p&(~p+1);\n            if (step>=counts_.size()-p)\
    \ break;\n            p+=step;\n        }\n    }\n    void apply(const Event&\
    \ e) {\n        if (e.old!=absent) modify(e.old,false);\n        modify(e.start,true);\n\
    \    }\n    Index count(Index l) const {\n        Index result=0;\n        for\
    \ (auto p=n_-l;p;p&=p-1)\n            if (used_[p]==epoch_) result+=counts_[p];\n\
    \        return result;\n    }\n};\n\ntemplate<class T,class Op,class Less>\n\
    void build_events(std::span<const T> values,Op& op,Less& less,\n             \
    \     DistinctSubarrayFoldOptions options,\n                  std::map<T,History,Less>&\
    \ history,std::vector<Event>& events) {\n    struct Run { Index l,r;T value; };\n\
    \    std::vector<Run> previous,next;\n    std::size_t budget=options.max_suffix_runs;\n\
    \    const auto cap=static_cast<Index>(std::min(options.max_length,values.size()));\n\
    \    for (std::size_t i=0;i<values.size();++i) {\n        const auto end=static_cast<Index>(i+1);\n\
    \        const Index earliest=end>cap?end-cap:0;\n        next.clear();\n    \
    \    const auto push=[&](Index l,Index r,T x) {\n            if (!next.empty()\
    \ && !less(next.back().value,x) && !less(x,next.back().value)) {\n           \
    \     next.back().r=r;\n            } else {\n                if (!budget) throw\
    \ std::length_error(\"distinct subarray fold suffix-run budget\");\n         \
    \       --budget;\n                next.push_back({l,r,std::move_if_noexcept(x)});\n\
    \            }\n        };\n        for (const auto& run:previous) if (run.r>earliest)\n\
    \            push(std::max(run.l,earliest),run.r,op(run.value,values[i]));\n \
    \       push(end-1,end,values[i]);\n        previous.swap(next);\n        if (end<options.min_length)\
    \ continue;\n        const auto latest=static_cast<Index>(end-options.min_length);\n\
    \        for (auto it=previous.rbegin();it!=previous.rend();++it) {\n        \
    \    if (it->l>latest) continue;\n            const auto start=std::min(it->r-1,latest);\n\
    \            auto [pos,inserted]=history.try_emplace(it->value);\n           \
    \ auto& h=pos->second;\n            if (inserted) {\n                if (history.size()>=static_cast<std::size_t>(absent))\n\
    \                    throw std::length_error(\"too many distinct subarray fold\
    \ values\");\n                h.value=static_cast<Index>(history.size()-1);\n\
    \            }\n            if (h.last==absent||h.last<start) {\n            \
    \    events.push_back({end,h.last,start,h.value});\n                h.last=start;\n\
    \            }\n        }\n    }\n}\n\ntemplate<class T>\nvoid ranked_answers(std::vector<Event>&\
    \ events,std::vector<Request>& requests,\n                    const std::vector<T>&\
    \ values,Starts& starts,std::size_t offset,\n                    std::vector<DistinctSubarrayFoldAnswer<T>>&\
    \ answer) {\n    std::vector<Event> other_events(events.size());\n    std::vector<Request>\
    \ other_requests(requests.size());\n    std::vector<unsigned char> goes_left(requests.size());\n\
    \    using Witness=typename DistinctSubarrayFoldAnswer<T>::Witness;\n    auto\
    \ descend=[&](auto&& self,Index lo,Index hi,\n                     std::size_t\
    \ el,std::size_t er,std::size_t ql,std::size_t qr,bool side)->void {\n       \
    \ if (ql==qr) return;\n        assert(el<er);\n        auto& e=side?other_events:events;\n\
    \        auto& f=side?events:other_events;\n        auto& q=side?other_requests:requests;\n\
    \        auto& z=side?requests:other_requests;\n        if (hi-lo==1) {\n    \
    \        auto p=el;\n            for (auto i=ql;i<qr;++i) {\n                while\
    \ (p<er&&e[p].end<=q[i].r) ++p;\n                assert(p>el&&e[p-1].start>=q[i].l);\n\
    \                answer[q[i].id].kth.emplace(Witness{values[lo],offset+e[p-1].start,offset+e[p-1].end});\n\
    \            }\n            return;\n        }\n        const auto mid=lo+(hi-lo)/2;\n\
    \        auto em=el;\n        for (auto i=el;i<er;++i) em+=e[i].value<mid;\n \
    \       auto a=el,b=em;\n        for (auto i=el;i<er;++i) f[e[i].value<mid?a++:b++]=e[i];\n\
    \n        starts.reset();\n        auto p=el,qm=ql;\n        for (auto i=ql;i<qr;++i)\
    \ {\n            while (p<em&&f[p].end<=q[i].r) starts.apply(f[p++]);\n      \
    \      const auto smaller=starts.count(q[i].l);\n            const bool left=q[i].k<smaller;\n\
    \            goes_left[i]=left;\n            qm+=left;\n            if (!left)\
    \ q[i].k-=smaller;\n        }\n        a=ql;b=qm;\n        for (auto i=ql;i<qr;++i)\
    \ z[goes_left[i]?a++:b++]=q[i];\n        self(self,lo,mid,el,em,ql,qm,!side);\n\
    \        self(self,mid,hi,em,er,qm,qr,!side);\n    };\n    descend(descend,0,static_cast<Index>(values.size()),0,events.size(),0,requests.size(),false);\n\
    }\n\ntemplate<class T,class Op,class Less>\nvoid short_answers(std::span<const\
    \ T> values,Op& op,Less& less,\n                   std::span<const DistinctSubarrayFoldRange>\
    \ queries,\n                   const std::vector<std::size_t>& order,DistinctSubarrayFoldOptions\
    \ options,\n                   std::vector<DistinctSubarrayFoldAnswer<T>>& answer)\
    \ {\n    using Witness=typename DistinctSubarrayFoldAnswer<T>::Witness;\n    std::map<T,std::pair<std::size_t,std::size_t>,Less>\
    \ seen(less);\n    for (auto id:order) {\n        const auto [l,r,k]=queries[id];\n\
    \        seen.clear();\n        for (auto cursor=r-options.min_length+1;cursor!=l;)\
    \ {\n            const auto x=--cursor;\n            std::optional<T> value(values[x]);\n\
    \            for (auto y=x+1;;++y) {\n                if (y-x>=options.min_length)\
    \ seen.try_emplace(*value,x,y);\n                if (y==r||y-x==options.max_length)\
    \ break;\n                T extended=op(*value,values[y]);\n                value.emplace(std::move_if_noexcept(extended));\n\
    \            }\n        }\n        answer[id].count=seen.size();\n        if (k&&*k<seen.size())\
    \ {\n            auto it=seen.begin();\n            for (std::size_t j=0;j<*k;++j)\
    \ ++it;\n            answer[id].kth.emplace(Witness{it->first,it->second.first,it->second.second});\n\
    \        }\n    }\n}\n\n} // namespace distinct_subarray_fold_detail\n\n// Associative\
    \ fold, left-to-right. Appending the same value on the right\n// must preserve\
    \ Less-equivalence. Queries count classes, not occurrences.\ntemplate<class T,class\
    \ Op,class Less=std::less<>>\nstd::vector<DistinctSubarrayFoldAnswer<T>> offline_distinct_subarray_folds(\n\
    \        std::span<const T> values,Op op,std::span<const DistinctSubarrayFoldRange>\
    \ queries,\n        DistinctSubarrayFoldOptions options={},Less less={}) {\n \
    \   using namespace distinct_subarray_fold_detail;\n    if (options.min_length==0||options.min_length>options.max_length)\n\
    \        throw std::invalid_argument(\"distinct subarray fold lengths\");\n  \
    \  std::vector<DistinctSubarrayFoldAnswer<T>> answer(queries.size());\n    std::size_t\
    \ base=values.size(),end=0;\n    std::vector<std::size_t> order;\n    for (std::size_t\
    \ i=0;i<queries.size();++i) {\n        const auto [l,r,k]=queries[i];\n      \
    \  (void)k;\n        if (l>r||r>values.size()) throw std::out_of_range(\"distinct\
    \ subarray fold interval\");\n        if (r-l<options.min_length) continue;\n\
    \        base=std::min(base,l);\n        end=std::max(end,r);\n        order.push_back(i);\n\
    \    }\n    if (order.empty()) return answer;\n    const auto n=end-base;\n  \
    \  if (n>=static_cast<std::size_t>(absent))\n        throw std::length_error(\"\
    distinct subarray fold positions\");\n    std::uint64_t short_budget=std::min<std::uint64_t>(8*std::uint64_t(n),options.max_suffix_runs);\n\
    \    bool use_short=true;\n    for (auto id:order) {\n        const auto width=queries[id].r-queries[id].l;\n\
    \        if (width>16||width*(width+1)/2>short_budget) { use_short=false;break;\
    \ }\n        short_budget-=width*(width+1)/2;\n    }\n    if (use_short) {\n \
    \       short_answers(values,op,less,queries,order,options,answer);\n        return\
    \ answer;\n    }\n    std::sort(order.begin(),order.end(),[&](std::size_t a,std::size_t\
    \ b){return queries[a].r<queries[b].r;});\n    std::vector<Event> events;\n  \
    \  std::map<T,History,Less> history(less);\n    build_events(values.subspan(base,n),op,less,options,history,events);\n\
    \n    Starts starts(n);\n    starts.reset();\n    std::vector<Request> requests;\n\
    \    std::size_t at=0;\n    for (auto id:order) {\n        const auto [l,r,k]=queries[id];\n\
    \        const auto a=static_cast<Index>(l-base),b=static_cast<Index>(r-base);\n\
    \        while (at<events.size()&&events[at].end<=b) starts.apply(events[at++]);\n\
    \        const auto d=starts.count(a);\n        answer[id].count=d;\n        if\
    \ (k&&*k<d) requests.push_back({id,a,b,static_cast<Index>(*k)});\n    }\n    if\
    \ (requests.empty()) return answer;\n    std::vector<Index> remap(history.size());\n\
    \    std::vector<T> keys;\n    keys.reserve(history.size());\n    for (const auto&\
    \ [value,h]:history) {\n        remap[h.value]=static_cast<Index>(keys.size());\n\
    \        keys.push_back(value);\n    }\n    history.clear();\n    for (auto& event:events)\
    \ event.value=remap[event.value];\n    ranked_answers(events,requests,keys,starts,base,answer);\n\
    \    return answer;\n}\n\n} // namespace eez::fast\n#line 3 \"tests/fast_offline_distinct_subarray_folds.cpp\"\
    \n#include <array>\n#line 8 \"tests/fast_offline_distinct_subarray_folds.cpp\"\
    \n#include <iostream>\n#include <iterator>\n#line 12 \"tests/fast_offline_distinct_subarray_folds.cpp\"\
    \n#include <numeric>\n#include <random>\n#line 18 \"tests/fast_offline_distinct_subarray_folds.cpp\"\
    \n\nusing namespace eez::fast;\n\nnamespace {\n\ntemplate<class T,class Op,class\
    \ Less=std::less<>>\nstd::size_t check(const std::vector<T>& a,Op op,const std::vector<DistinctSubarrayFoldRange>&\
    \ q,\n                  DistinctSubarrayFoldOptions opt={},Less less={}) {\n \
    \   const auto got=offline_distinct_subarray_folds<T>(a,op,q,opt,less);\n    std::size_t\
    \ witnessed=0;\n    for (std::size_t id=0;id<q.size();++id) {\n        const auto\
    \ [l,r,k]=q[id];\n        std::map<T,std::pair<std::size_t,std::size_t>,Less>\
    \ seen(less);\n        for (auto x=l;x<r;++x) {\n            T value=a[x];\n \
    \           for (auto y=x+1;y<=r;++y) {\n                if (y-x>=opt.min_length)\
    \ {\n                    auto [it,was_new]=seen.try_emplace(value,x,y);\n    \
    \                if (!was_new && it->second.first<x) it->second={x,y};\n     \
    \           }\n                if (y==r||y-x>=opt.max_length) break;\n       \
    \         value=op(value,a[y]);\n            }\n        }\n        assert(got[id].count==seen.size());\n\
    \        if (!k || *k>=seen.size()) {\n            assert(!got[id].kth);\n   \
    \         continue;\n        }\n        ++witnessed;\n        auto it=seen.begin();\n\
    \        std::advance(it,static_cast<std::ptrdiff_t>(*k));\n        const auto&\
    \ hit=*got[id].kth;\n        assert(!less(hit.value,it->first)&&!less(it->first,hit.value));\n\
    \        assert(hit.l==it->second.first&&hit.r==it->second.second);\n        assert(hit.l>=l&&hit.r<=r&&hit.r-hit.l>=opt.min_length&&hit.r-hit.l<=opt.max_length);\n\
    \        auto actual=a[hit.l];\n        for (auto x=hit.l+1;x<hit.r;++x) actual=op(actual,a[x]);\n\
    \        assert(!less(hit.value,actual)&&!less(actual,hit.value));\n    }\n  \
    \  return witnessed;\n}\n\ntemplate<class Error,class F>\nvoid throws(F f) {\n\
    \    try { f();assert(false); }\n    catch (const Error&) {}\n}\n\nvoid boundary_tests()\
    \ {\n    const auto sum=std::plus<int>{};\n    const int small[]{1,1,1};\n   \
    \ const DistinctSubarrayFoldRange q[]{ {0,3,0}, {0,3,1}, {0,3,2}, {0,3,3}, {1,1},\
    \ {1,3,1} };\n    const auto a=offline_distinct_subarray_folds<int>(small,sum,q);\n\
    \    assert(a[0].count==3&&a[0].kth->value==1&&a[0].kth->l==2&&a[0].kth->r==3);\n\
    \    assert(a[1].kth->value==2&&a[1].kth->l==1&&a[1].kth->r==3);\n    assert(a[2].kth->value==3&&a[2].kth->l==0&&a[2].kth->r==3);\n\
    \    assert(a[3].count==3&&!a[3].kth&&a[4].count==0&&!a[4].kth);\n    assert(a[5].count==2&&a[5].kth->value==2);\n\
    \    const auto constant=[](int x,int y){return std::min(x,y);};\n    const auto\
    \ b=offline_distinct_subarray_folds<int>(small,constant,q);\n    assert(b[0].count==1);\
    \ // There are six nonempty occurrences, not six distinct folds.\n\n    const\
    \ DistinctSubarrayFoldRange empty[]{ {0,0,0} };\n    assert(offline_distinct_subarray_folds<int>({},sum,empty,{1,1,0})[0].count==0);\n\
    \    const auto large=std::numeric_limits<std::size_t>::max();\n    const DistinctSubarrayFoldRange\
    \ outside_k[]{ {0,3,large}, {0,3} };\n    const auto c=offline_distinct_subarray_folds<int>(small,sum,outside_k,{1,large,10});\n\
    \    assert(c[0].count==3&&!c[0].kth&&c[1].count==3&&!c[1].kth);\n    const auto\
    \ d=offline_distinct_subarray_folds<int>(small,sum,q,{large,large,0});\n    for\
    \ (const auto& x:d) assert(x.count==0&&!x.kth);\n\n    const DistinctSubarrayFoldRange\
    \ reversed[]{ {2,1} },out_of_bounds[]{ {0,4} };\n    throws<std::invalid_argument>([&]{(void)offline_distinct_subarray_folds<int>(small,sum,q,{0,3});});\n\
    \    throws<std::invalid_argument>([&]{(void)offline_distinct_subarray_folds<int>(small,sum,q,{2,1});});\n\
    \    throws<std::out_of_range>([&]{(void)offline_distinct_subarray_folds<int>(small,sum,reversed);});\n\
    \    throws<std::out_of_range>([&]{(void)offline_distinct_subarray_folds<int>(small,sum,out_of_bounds);});\n\
    \    const std::vector<int> many(100,1);\n    const DistinctSubarrayFoldRange\
    \ whole[]{ {0,many.size(),2} };\n    const auto bounded=offline_distinct_subarray_folds<int>(many,sum,whole,{1,3,297});\n\
    \    assert(bounded[0].count==3&&bounded[0].kth->l==97&&bounded[0].kth->r==100);\n\
    \    throws<std::length_error>([&]{(void)offline_distinct_subarray_folds<int>(many,sum,whole,{1,3,296});});\n\
    \    throws<std::length_error>([&]{(void)offline_distinct_subarray_folds<int>(many,sum,whole,{1,large,400});});\n\
    \n    const auto min_i=std::numeric_limits<std::int64_t>::min(),max_i=std::numeric_limits<std::int64_t>::max();\n\
    \    const auto max_u=std::numeric_limits<std::uint64_t>::max();\n    const std::vector<DistinctSubarrayFoldRange>\
    \ queries{{1,5,0},{1,5,1},{1,5,2},{2,4,99},{3,6,1},{1,5,3}};\n    (void)check<std::int64_t>({min_i,0,max_i,-1,min_i,max_i},\n\
    \          [](auto x,auto y){return std::max(x,y);},queries,{1,large},std::greater<>());\n\
    \    (void)check<std::uint64_t>({0,max_u,max_u-1,1,0,max_u},\n          std::bit_or<std::uint64_t>{},queries,{1,3});\n\
    \n    struct Tagged {\n        int score,tag;\n        Tagged()=delete;\n    \
    \    Tagged(int s,int t):score(s),tag(t){}\n    };\n    const auto less=[](const\
    \ Tagged& x,const Tagged& y){return x.score<y.score;};\n    // Taking the leftmost\
    \ minimum is associative; score-only order is a congruence.\n    const auto first_min=[&](const\
    \ Tagged& x,const Tagged& y){return less(y,x)?y:x;};\n    (void)check<Tagged>({{3,0},{1,1},{2,2},{1,3},{2,4},{2,5}},first_min,queries,{},less);\n\
    \n    std::vector<int> wide(2000,1);\n    const std::vector<DistinctSubarrayFoldRange>\
    \ short_ranges{{0,8,4},{1992,2000,0},{900,905,99}};\n    (void)check(wide,sum,short_ranges,{2,7});\n\
    \    struct Immutable {\n        const int value;\n        explicit Immutable(int\
    \ x):value(x){}\n        Immutable(const Immutable&)=default;\n        Immutable(Immutable&&)=delete;\n\
    \    };\n    const std::vector<Immutable> immutable(30,Immutable{1});\n    const\
    \ auto plus=[](Immutable x,Immutable y){return Immutable{x.value+y.value};};\n\
    \    const auto lt=[](Immutable x,Immutable y){return x.value<y.value;};\n   \
    \ const DistinctSubarrayFoldRange short_only[]{{0,2,1},{27,30,0}};\n    const\
    \ auto static_no_assign=offline_distinct_subarray_folds<Immutable>(immutable,plus,short_only,{},lt);\n\
    \    assert(static_no_assign[0].kth->value.value==2&&static_no_assign[1].kth->l==29);\n\
    \    const DistinctSubarrayFoldRange long_only[]{{0,30,14}};\n    const auto rank_no_assign=offline_distinct_subarray_folds<Immutable>(immutable,plus,long_only,{},lt);\n\
    \    assert(rank_no_assign[0].count==30&&rank_no_assign[0].kth->value.value==15);\n\
    }\n\nstd::pair<std::size_t,std::size_t> structured() {\n    constexpr std::size_t\
    \ n=145000,p=157,min_len=5;\n    std::vector<int> a(n);\n    for (std::size_t\
    \ i=0;i<n;++i) a[i]=static_cast<int>(i%p);\n    std::mt19937_64 rng(20261222);\n\
    \    std::vector<DistinctSubarrayFoldRange> q;\n    for (int i=0;i<7500;++i) {\n\
    \        auto l=rng()%(n+1),r=rng()%(n+1);\n        if (l>r) std::swap(l,r);\n\
    \        if (i%7==0) r=std::min(n,l+r%12);\n        q.push_back({l,r,i%3?std::optional<std::size_t>(rng()%(p+5)):std::nullopt});\n\
    \    }\n    const auto right=[](int,int y){return y;};\n    const auto got=offline_distinct_subarray_folds<int>(a,right,q,{min_len,25});\n\
    \    std::size_t witnessed=0;\n    for (std::size_t i=0;i<q.size();++i) {\n  \
    \      const auto [l,r,k]=q[i];\n        const auto d=r-l<min_len?0:std::min(p,r-l-min_len+1);\n\
    \        assert(got[i].count==d);\n        if (!k||*k>=d) {\n            assert(!got[i].kth);\n\
    \            continue;\n        }\n        ++witnessed;\n        auto left=*k;\n\
    \        for (std::size_t v=0;v<p;++v) {\n            const auto back=(r-1+p-v)%p;\n\
    \            if (back>r-l-min_len) continue;\n            if (left) {--left;continue;}\n\
    \            const auto end=r-back;\n            assert(got[i].kth->value==static_cast<int>(v)&&got[i].kth->r==end&&got[i].kth->l==end-min_len);\n\
    \            break;\n        }\n    }\n    return {q.size(),witnessed};\n}\n\n\
    } // namespace\n\nint main() {\n    boundary_tests();\n    auto [tested,witnessed]=structured();\n\
    \    for (std::size_t n=0,number=1;n<=5;++n,number*=3) {\n        for (std::size_t\
    \ id=0;id<number;++id) {\n            std::vector<unsigned> a;\n            for\
    \ (auto k=id; a.size()<n; k/=3) a.push_back(static_cast<unsigned>(k%3));\n   \
    \         std::vector<DistinctSubarrayFoldRange> q;\n            for (std::size_t\
    \ r=0;r<=n;++r) for (std::size_t l=0;l<=r;++l)\n                for (std::size_t\
    \ k=0;k<4;++k) q.push_back({l,r,k});\n            for (auto [low,high]:{std::pair<std::size_t,std::size_t>{1,8},{2,3},{3,3}})\
    \ {\n                witnessed+=check(a,std::bit_or<unsigned>{},q,{low,high});\n\
    \                witnessed+=check(a,std::bit_xor<unsigned>{},q,{low,high});\n\
    \                tested+=2*q.size();\n            }\n        }\n    }\n    std::mt19937_64\
    \ rng(221715);\n    for (int rep=0;rep<2100;++rep) {\n        const auto n=rng()%35;\n\
    \        const auto low=1+rng()%9, high=low+rng()%25;\n        std::vector<DistinctSubarrayFoldRange>\
    \ q;\n        for (int i=0;i<35;++i) {\n            auto l=rng()%(n+1),r=rng()%(n+1);\n\
    \            if (l>r) std::swap(l,r);\n            q.push_back({l,r,i%3?std::optional<std::size_t>(rng()%21):std::nullopt});\n\
    \        }\n        if (rep%3==0) {\n            using Fn=std::array<int,4>;\n\
    \            std::vector<Fn> a(n);\n            for (auto& f:a) for (auto& x:f)\
    \ x=static_cast<int>(rng()%4);\n            const auto compose=[](Fn x,Fn y){return\
    \ Fn{y[x[0]],y[x[1]],y[x[2]],y[x[3]]};};\n            witnessed+=check(a,compose,q,{low,high});\n\
    \        } else {\n            std::vector<std::uint64_t> a(n);\n            for\
    \ (auto& x:a) x=rng()%65536;\n            if (rep%2) witnessed+=check(a,[](auto\
    \ x,auto y){return std::gcd(x,y);},q,{low,high});\n            else witnessed+=check(a,std::bit_and<std::uint64_t>{},q,{low,high});\n\
    \        }\n        tested+=q.size();\n    }\n    std::cout<<tested<<\" exact\
    \ distinct fold queries, \"<<witnessed<<\" ranked witnesses\\n\";\n}\n"
  code: "#include \"../fast/data-structure/OfflineDistinctSubarrayFolds.hpp\"\n#include\
    \ <algorithm>\n#include <array>\n#include <cassert>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <functional>\n#include <iostream>\n#include <iterator>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <random>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nusing\
    \ namespace eez::fast;\n\nnamespace {\n\ntemplate<class T,class Op,class Less=std::less<>>\n\
    std::size_t check(const std::vector<T>& a,Op op,const std::vector<DistinctSubarrayFoldRange>&\
    \ q,\n                  DistinctSubarrayFoldOptions opt={},Less less={}) {\n \
    \   const auto got=offline_distinct_subarray_folds<T>(a,op,q,opt,less);\n    std::size_t\
    \ witnessed=0;\n    for (std::size_t id=0;id<q.size();++id) {\n        const auto\
    \ [l,r,k]=q[id];\n        std::map<T,std::pair<std::size_t,std::size_t>,Less>\
    \ seen(less);\n        for (auto x=l;x<r;++x) {\n            T value=a[x];\n \
    \           for (auto y=x+1;y<=r;++y) {\n                if (y-x>=opt.min_length)\
    \ {\n                    auto [it,was_new]=seen.try_emplace(value,x,y);\n    \
    \                if (!was_new && it->second.first<x) it->second={x,y};\n     \
    \           }\n                if (y==r||y-x>=opt.max_length) break;\n       \
    \         value=op(value,a[y]);\n            }\n        }\n        assert(got[id].count==seen.size());\n\
    \        if (!k || *k>=seen.size()) {\n            assert(!got[id].kth);\n   \
    \         continue;\n        }\n        ++witnessed;\n        auto it=seen.begin();\n\
    \        std::advance(it,static_cast<std::ptrdiff_t>(*k));\n        const auto&\
    \ hit=*got[id].kth;\n        assert(!less(hit.value,it->first)&&!less(it->first,hit.value));\n\
    \        assert(hit.l==it->second.first&&hit.r==it->second.second);\n        assert(hit.l>=l&&hit.r<=r&&hit.r-hit.l>=opt.min_length&&hit.r-hit.l<=opt.max_length);\n\
    \        auto actual=a[hit.l];\n        for (auto x=hit.l+1;x<hit.r;++x) actual=op(actual,a[x]);\n\
    \        assert(!less(hit.value,actual)&&!less(actual,hit.value));\n    }\n  \
    \  return witnessed;\n}\n\ntemplate<class Error,class F>\nvoid throws(F f) {\n\
    \    try { f();assert(false); }\n    catch (const Error&) {}\n}\n\nvoid boundary_tests()\
    \ {\n    const auto sum=std::plus<int>{};\n    const int small[]{1,1,1};\n   \
    \ const DistinctSubarrayFoldRange q[]{ {0,3,0}, {0,3,1}, {0,3,2}, {0,3,3}, {1,1},\
    \ {1,3,1} };\n    const auto a=offline_distinct_subarray_folds<int>(small,sum,q);\n\
    \    assert(a[0].count==3&&a[0].kth->value==1&&a[0].kth->l==2&&a[0].kth->r==3);\n\
    \    assert(a[1].kth->value==2&&a[1].kth->l==1&&a[1].kth->r==3);\n    assert(a[2].kth->value==3&&a[2].kth->l==0&&a[2].kth->r==3);\n\
    \    assert(a[3].count==3&&!a[3].kth&&a[4].count==0&&!a[4].kth);\n    assert(a[5].count==2&&a[5].kth->value==2);\n\
    \    const auto constant=[](int x,int y){return std::min(x,y);};\n    const auto\
    \ b=offline_distinct_subarray_folds<int>(small,constant,q);\n    assert(b[0].count==1);\
    \ // There are six nonempty occurrences, not six distinct folds.\n\n    const\
    \ DistinctSubarrayFoldRange empty[]{ {0,0,0} };\n    assert(offline_distinct_subarray_folds<int>({},sum,empty,{1,1,0})[0].count==0);\n\
    \    const auto large=std::numeric_limits<std::size_t>::max();\n    const DistinctSubarrayFoldRange\
    \ outside_k[]{ {0,3,large}, {0,3} };\n    const auto c=offline_distinct_subarray_folds<int>(small,sum,outside_k,{1,large,10});\n\
    \    assert(c[0].count==3&&!c[0].kth&&c[1].count==3&&!c[1].kth);\n    const auto\
    \ d=offline_distinct_subarray_folds<int>(small,sum,q,{large,large,0});\n    for\
    \ (const auto& x:d) assert(x.count==0&&!x.kth);\n\n    const DistinctSubarrayFoldRange\
    \ reversed[]{ {2,1} },out_of_bounds[]{ {0,4} };\n    throws<std::invalid_argument>([&]{(void)offline_distinct_subarray_folds<int>(small,sum,q,{0,3});});\n\
    \    throws<std::invalid_argument>([&]{(void)offline_distinct_subarray_folds<int>(small,sum,q,{2,1});});\n\
    \    throws<std::out_of_range>([&]{(void)offline_distinct_subarray_folds<int>(small,sum,reversed);});\n\
    \    throws<std::out_of_range>([&]{(void)offline_distinct_subarray_folds<int>(small,sum,out_of_bounds);});\n\
    \    const std::vector<int> many(100,1);\n    const DistinctSubarrayFoldRange\
    \ whole[]{ {0,many.size(),2} };\n    const auto bounded=offline_distinct_subarray_folds<int>(many,sum,whole,{1,3,297});\n\
    \    assert(bounded[0].count==3&&bounded[0].kth->l==97&&bounded[0].kth->r==100);\n\
    \    throws<std::length_error>([&]{(void)offline_distinct_subarray_folds<int>(many,sum,whole,{1,3,296});});\n\
    \    throws<std::length_error>([&]{(void)offline_distinct_subarray_folds<int>(many,sum,whole,{1,large,400});});\n\
    \n    const auto min_i=std::numeric_limits<std::int64_t>::min(),max_i=std::numeric_limits<std::int64_t>::max();\n\
    \    const auto max_u=std::numeric_limits<std::uint64_t>::max();\n    const std::vector<DistinctSubarrayFoldRange>\
    \ queries{{1,5,0},{1,5,1},{1,5,2},{2,4,99},{3,6,1},{1,5,3}};\n    (void)check<std::int64_t>({min_i,0,max_i,-1,min_i,max_i},\n\
    \          [](auto x,auto y){return std::max(x,y);},queries,{1,large},std::greater<>());\n\
    \    (void)check<std::uint64_t>({0,max_u,max_u-1,1,0,max_u},\n          std::bit_or<std::uint64_t>{},queries,{1,3});\n\
    \n    struct Tagged {\n        int score,tag;\n        Tagged()=delete;\n    \
    \    Tagged(int s,int t):score(s),tag(t){}\n    };\n    const auto less=[](const\
    \ Tagged& x,const Tagged& y){return x.score<y.score;};\n    // Taking the leftmost\
    \ minimum is associative; score-only order is a congruence.\n    const auto first_min=[&](const\
    \ Tagged& x,const Tagged& y){return less(y,x)?y:x;};\n    (void)check<Tagged>({{3,0},{1,1},{2,2},{1,3},{2,4},{2,5}},first_min,queries,{},less);\n\
    \n    std::vector<int> wide(2000,1);\n    const std::vector<DistinctSubarrayFoldRange>\
    \ short_ranges{{0,8,4},{1992,2000,0},{900,905,99}};\n    (void)check(wide,sum,short_ranges,{2,7});\n\
    \    struct Immutable {\n        const int value;\n        explicit Immutable(int\
    \ x):value(x){}\n        Immutable(const Immutable&)=default;\n        Immutable(Immutable&&)=delete;\n\
    \    };\n    const std::vector<Immutable> immutable(30,Immutable{1});\n    const\
    \ auto plus=[](Immutable x,Immutable y){return Immutable{x.value+y.value};};\n\
    \    const auto lt=[](Immutable x,Immutable y){return x.value<y.value;};\n   \
    \ const DistinctSubarrayFoldRange short_only[]{{0,2,1},{27,30,0}};\n    const\
    \ auto static_no_assign=offline_distinct_subarray_folds<Immutable>(immutable,plus,short_only,{},lt);\n\
    \    assert(static_no_assign[0].kth->value.value==2&&static_no_assign[1].kth->l==29);\n\
    \    const DistinctSubarrayFoldRange long_only[]{{0,30,14}};\n    const auto rank_no_assign=offline_distinct_subarray_folds<Immutable>(immutable,plus,long_only,{},lt);\n\
    \    assert(rank_no_assign[0].count==30&&rank_no_assign[0].kth->value.value==15);\n\
    }\n\nstd::pair<std::size_t,std::size_t> structured() {\n    constexpr std::size_t\
    \ n=145000,p=157,min_len=5;\n    std::vector<int> a(n);\n    for (std::size_t\
    \ i=0;i<n;++i) a[i]=static_cast<int>(i%p);\n    std::mt19937_64 rng(20261222);\n\
    \    std::vector<DistinctSubarrayFoldRange> q;\n    for (int i=0;i<7500;++i) {\n\
    \        auto l=rng()%(n+1),r=rng()%(n+1);\n        if (l>r) std::swap(l,r);\n\
    \        if (i%7==0) r=std::min(n,l+r%12);\n        q.push_back({l,r,i%3?std::optional<std::size_t>(rng()%(p+5)):std::nullopt});\n\
    \    }\n    const auto right=[](int,int y){return y;};\n    const auto got=offline_distinct_subarray_folds<int>(a,right,q,{min_len,25});\n\
    \    std::size_t witnessed=0;\n    for (std::size_t i=0;i<q.size();++i) {\n  \
    \      const auto [l,r,k]=q[i];\n        const auto d=r-l<min_len?0:std::min(p,r-l-min_len+1);\n\
    \        assert(got[i].count==d);\n        if (!k||*k>=d) {\n            assert(!got[i].kth);\n\
    \            continue;\n        }\n        ++witnessed;\n        auto left=*k;\n\
    \        for (std::size_t v=0;v<p;++v) {\n            const auto back=(r-1+p-v)%p;\n\
    \            if (back>r-l-min_len) continue;\n            if (left) {--left;continue;}\n\
    \            const auto end=r-back;\n            assert(got[i].kth->value==static_cast<int>(v)&&got[i].kth->r==end&&got[i].kth->l==end-min_len);\n\
    \            break;\n        }\n    }\n    return {q.size(),witnessed};\n}\n\n\
    } // namespace\n\nint main() {\n    boundary_tests();\n    auto [tested,witnessed]=structured();\n\
    \    for (std::size_t n=0,number=1;n<=5;++n,number*=3) {\n        for (std::size_t\
    \ id=0;id<number;++id) {\n            std::vector<unsigned> a;\n            for\
    \ (auto k=id; a.size()<n; k/=3) a.push_back(static_cast<unsigned>(k%3));\n   \
    \         std::vector<DistinctSubarrayFoldRange> q;\n            for (std::size_t\
    \ r=0;r<=n;++r) for (std::size_t l=0;l<=r;++l)\n                for (std::size_t\
    \ k=0;k<4;++k) q.push_back({l,r,k});\n            for (auto [low,high]:{std::pair<std::size_t,std::size_t>{1,8},{2,3},{3,3}})\
    \ {\n                witnessed+=check(a,std::bit_or<unsigned>{},q,{low,high});\n\
    \                witnessed+=check(a,std::bit_xor<unsigned>{},q,{low,high});\n\
    \                tested+=2*q.size();\n            }\n        }\n    }\n    std::mt19937_64\
    \ rng(221715);\n    for (int rep=0;rep<2100;++rep) {\n        const auto n=rng()%35;\n\
    \        const auto low=1+rng()%9, high=low+rng()%25;\n        std::vector<DistinctSubarrayFoldRange>\
    \ q;\n        for (int i=0;i<35;++i) {\n            auto l=rng()%(n+1),r=rng()%(n+1);\n\
    \            if (l>r) std::swap(l,r);\n            q.push_back({l,r,i%3?std::optional<std::size_t>(rng()%21):std::nullopt});\n\
    \        }\n        if (rep%3==0) {\n            using Fn=std::array<int,4>;\n\
    \            std::vector<Fn> a(n);\n            for (auto& f:a) for (auto& x:f)\
    \ x=static_cast<int>(rng()%4);\n            const auto compose=[](Fn x,Fn y){return\
    \ Fn{y[x[0]],y[x[1]],y[x[2]],y[x[3]]};};\n            witnessed+=check(a,compose,q,{low,high});\n\
    \        } else {\n            std::vector<std::uint64_t> a(n);\n            for\
    \ (auto& x:a) x=rng()%65536;\n            if (rep%2) witnessed+=check(a,[](auto\
    \ x,auto y){return std::gcd(x,y);},q,{low,high});\n            else witnessed+=check(a,std::bit_and<std::uint64_t>{},q,{low,high});\n\
    \        }\n        tested+=q.size();\n    }\n    std::cout<<tested<<\" exact\
    \ distinct fold queries, \"<<witnessed<<\" ranked witnesses\\n\";\n}\n"
  dependsOn:
  - fast/data-structure/OfflineDistinctSubarrayFolds.hpp
  isVerificationFile: false
  path: tests/fast_offline_distinct_subarray_folds.cpp
  requiredBy: []
  timestamp: '2026-12-22 14:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/fast_offline_distinct_subarray_folds.cpp
layout: document
redirect_from:
- /library/tests/fast_offline_distinct_subarray_folds.cpp
- /library/tests/fast_offline_distinct_subarray_folds.cpp.html
title: tests/fast_offline_distinct_subarray_folds.cpp
---
