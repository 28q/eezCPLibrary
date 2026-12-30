---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/offline_distinct_subarray_folds.cpp
    title: benchmarks/offline_distinct_subarray_folds.cpp
  - icon: ':warning:'
    path: tests/fast_offline_distinct_subarray_folds.cpp
    title: tests/fast_offline_distinct_subarray_folds.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/data-structure/OfflineDistinctSubarrayFolds.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/OfflineDistinctSubarrayFolds.hpp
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
    \    return answer;\n}\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/OfflineDistinctSubarrayFolds.hpp\n\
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
    \    return answer;\n}\n\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/data-structure/OfflineDistinctSubarrayFolds.hpp
  requiredBy:
  - benchmarks/offline_distinct_subarray_folds.cpp
  - tests/fast_offline_distinct_subarray_folds.cpp
  timestamp: '2026-12-22 14:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/data-structure/OfflineDistinctSubarrayFolds.hpp
layout: document
title: "\u533A\u9593\u5185\u306E\u90E8\u5206\u914D\u5217\u306E\u7D50\u5408\u6F14\u7B97\
  \u306B\u3088\u308B\u96C6\u7D04\u5024\u306E\u7A2E\u985E\u6570\u30FBk\u756A\u76EE"
---

## 問題

列 $a$ と結合的な二項演算が与えられる。
各問い合わせの半開区間 $[l,r)$ に含まれる部分配列を左から順に fold し、
得られる値の種類数を求める。部分配列の長さは共通の $[A,B]$ に制限できる。

必要なら、異なる値のうち昇順で $k$ 番目と、その値を取る部分配列も返す。
例えば $a=(6,10,15)$ の区間全体では、部分配列 GCD は $$\{1,2,5,6,10,15\}$$。
一方、$a=(6,6,6)$ では部分配列は 6 個あるが、GCD は 1 種類だけ。

## API

`#include "fast/data-structure/OfflineDistinctSubarrayFolds.hpp"`、名前空間は `eez::fast`。

- `offline_distinct_subarray_folds<T>(values, op, queries, options, less)`：
  問い合わせ順に答えを返す。`op(x,y)` は左区間の fold $x$ に右区間の fold $y$ を続ける。
  単位元や可換性は不要。
- `DistinctSubarrayFoldRange{l,r,kth}`：対象位置と任意の $0$ 始まり順位。
  `kth` を省略するか、指定順位が範囲外なら、種類数だけ返す。空区間の種類数は 0。
- `DistinctSubarrayFoldOptions{min_length,max_length,max_suffix_runs}`：
  長さ範囲は両端を含む。既定は正の長さすべて、走査は合計 400 万 run まで。
  予算には、対象になる照会の最小の左端から最大の右端までの走査を含む。
- 答えの `count` は種類数。`kth` があれば `{value,l,r}` を持つ。
  証拠区間は左端が最大のもの、同じ左端なら右端が最小のもの。

`less` は狭義弱順序で、双方向に偽となる値を同じ種類として数える。等価な値に同じ右側の値を結合しても
等価であることが必要。順位の値はその等価類の代表で、証拠区間の fold がその代表と等価になる。
通常の整数比較なら fold と代表は一致する。加算などの演算は、途中結果も型の範囲に収まるものを使う。
値はコピー構築できればよく、ムーブ構築や代入は不要。

位置の範囲外は `out_of_range`、長さ 0 を含む指定や逆順の長さ範囲は `invalid_argument`。
走査が予算を超える場合や、内部の 32 ビット位置・種類番号で表せない場合は `length_error`。
長さ制限によって不可能な問い合わせは走査せず 0 を返す。
すべて短区間で部分配列の総数が少ない場合は、前処理なしで直接数える。

~~~cpp
#include "fast/data-structure/OfflineDistinctSubarrayFolds.hpp"
#include <cassert>
#include <numeric>

int main() {
    using namespace eez::fast;
    const unsigned a[]{6,10,15};
    const DistinctSubarrayFoldRange q[]{ {0,3,1}, {1,3,1}, {0,3} };
    const auto gcd=[](unsigned x,unsigned y){return std::gcd(x,y);};
    const auto result=offline_distinct_subarray_folds<unsigned>(a,gcd,q);
    assert(result[0].count==6 && result[0].kth->value==2);
    assert(result[0].kth->l==0 && result[0].kth->r==2);
    assert(result[1].count==3 && result[1].kth->value==10);
    assert(!result[2].kth);
    const auto len2=offline_distinct_subarray_folds<unsigned>(a,gcd,q,{2,2});
    assert(len2[0].count==2 && len2[0].kth->value==5);
}
~~~

## 仕組み

右端 $r$ を固定すると、始点が連続して同じ fold を与える部分を 1 つの run としてまとめられる。
右端を 1 つ進めるたびに、各 run の値に次の要素を結合し、隣接して同じ値になった run を結合する。
長さが $B$ を超える始点は、その後も対象にならないので捨てる。

各右端で、長さ $[A,B]$ を満たす始点のうち、値ごとに最大の始点だけを記録する。
右端 $R$ までに記録した最大始点が $L$ 以上なら、その値が $[L,R)$ 内に現れる。
Fenwick tree でその種類数を保つ。順位が必要な問い合わせは値を二分し、
左半分に含まれる種類数を同じ右端走査で数えて進む側を決める。
最大始点が更新された最初の右端を証拠として保持する。

## 計算量

$N$ は走査する位置数、$Q$ は問い合わせ数、$S$ は長さ $B$ 以下の suffix run 総数、
$U$ は値ごとの最大始点の更新数、$D$ は対象となる値の種類数。$U\le S$。
小さい入力でも対数項は少なくとも定数時間とする。

- 種類数だけ：$O(N+S\log D+(U+Q)\log N+Q\log Q)$。
- 有効な順位照会 $K$ 件には、さらに $O((U+K)\log D\log N)$。
- 作業領域は $O(N+U+Q)$。結合・値の比較・コピーを定数時間とした場合の計算量。

整数の GCD やビット OR・AND では右端ごとの run 数が小さくなりやすい。
一般の演算まで速くなるわけではない。例えば全要素が 1 の列を和で fold し、長さ制限がなければ
$S=\Theta(N^2)$ になる。予算を増やすより、短区間の少数の照会には各区間を直接処理する方法が向く。

出現回数を数える場合は
[OfflineSubarrayFoldCounts](https://28q.github.io/eezCPLibrary/fast/data-structure/OfflineSubarrayFoldCounts.hpp.html) を参照。

## 実測

`benchmarks/offline_distinct_subarray_folds.cpp`、GCC 14、`-O3 -DNDEBUG -mno-avx -mno-avx2`。
同じ CPU に固定した 3 回の中央値、前処理も含む。長さ $2$〜$31$。
run 走査法は全右端の suffix run を一度だけ作り、照会ごとに有効な種類を数える。
順位と証拠も含めて同じ答えになることを確認した。

| 条件 | 本実装 | run 走査法 | 直接列挙 |
| --- | ---: | ---: | ---: |
| GCD 種類数、4 万要素・1 万照会、広い区間 | 8.65 ms | 1,351 ms | 未計測 |
| OR 種類数と順位、6.5 万要素・1.1 万照会、広い区間 | 79.4 ms | 8,984 ms | 未計測 |
| OR 種類数と順位、同サイズ・長さ 0〜9 の区間 | 10.8 ms | 46.8 ms | 13.6 ms |
| GCD 種類数と順位、6.5 万要素・広い区間 8 照会 | 35.1 ms | 18.0 ms | 未計測 |

少数の照会では run を走査するだけの方が速い場合がある。短区間の行では本実装も前処理なしで直接数えている。

検索例：区間 GCD の種類数、bit OR の異なる値、部分配列 fold の順位、distinct subarray aggregates。
