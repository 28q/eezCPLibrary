---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/SubarrayFoldRuns.hpp
    title: "\u90E8\u5206\u914D\u5217\u306E GCD\u30FB\u30D3\u30C3\u30C8\u6F14\u7B97\
      \u306A\u3069\u3092\u7B49\u5024\u533A\u9593\u306B\u5727\u7E2E"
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
  bundledCode: "#line 2 \"daily/algorithm/SubarrayFoldRuns.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayFoldRuns.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Each Run covers consecutive starting indices of suffixes ending at\n\
    // the current right boundary. Op is applied in left-to-right order.\ntemplate<class\
    \ T,class Op,class Equal=std::equal_to<T>>\nclass SubarrayFoldRuns {\npublic:\n\
    \    struct Run { std::size_t first,last; T value; };\nprivate:\n    [[no_unique_address]]\
    \ Op op_;\n    [[no_unique_address]] Equal equal_;\n    std::size_t n_=0;\n  \
    \  std::vector<Run> runs_,scratch_;\npublic:\n    explicit SubarrayFoldRuns(Op\
    \ op,Equal equal=Equal{}):op_(std::move(op)),equal_(std::move(equal)) {}\n   \
    \ std::size_t size() const { return n_; }\n    std::span<const Run> runs() const\
    \ & { return runs_; }\n    std::span<const Run> runs() const &&=delete;\n    void\
    \ append(T value) {\n        if (n_==std::numeric_limits<std::size_t>::max())\
    \ throw std::length_error(\"subarray fold length\");\n        scratch_.clear();\n\
    \        auto push=[&](std::size_t l,std::size_t r,T x) {\n            if (!scratch_.empty()\
    \ && equal_(scratch_.back().value,x)) scratch_.back().last=r;\n            else\
    \ scratch_.push_back({l,r,std::move(x)});\n        };\n        for (const auto&\
    \ run:runs_) push(run.first,run.last,op_(run.value,value));\n        push(n_,n_+1,std::move(value));\n\
    \        runs_.swap(scratch_);\n        ++n_;\n    }\n    void clear() {\n   \
    \     n_=0;\n        runs_.clear();\n        scratch_.clear();\n    }\n};\n\n\
    } // namespace eez::daily\n#line 2 \"fast/data-structure/OfflineDistinctSubarrayFolds.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/fast/data-structure/OfflineDistinctSubarrayFolds.hpp.html\n\
    #include <algorithm>\n#include <cassert>\n#line 6 \"fast/data-structure/OfflineDistinctSubarrayFolds.hpp\"\
    \n#include <cstdint>\n#line 9 \"fast/data-structure/OfflineDistinctSubarrayFolds.hpp\"\
    \n#include <map>\n#include <optional>\n#line 15 \"fast/data-structure/OfflineDistinctSubarrayFolds.hpp\"\
    \n\nnamespace eez::fast {\n\nstruct DistinctSubarrayFoldRange {\n    std::size_t\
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
    \    return answer;\n}\n\n} // namespace eez::fast\n#line 4 \"benchmarks/offline_distinct_subarray_folds.cpp\"\
    \n#include <chrono>\n#line 8 \"benchmarks/offline_distinct_subarray_folds.cpp\"\
    \n#include <iomanip>\n#include <iostream>\n#include <numeric>\n#line 12 \"benchmarks/offline_distinct_subarray_folds.cpp\"\
    \n#include <random>\n#line 15 \"benchmarks/offline_distinct_subarray_folds.cpp\"\
    \n#include <string_view>\n#line 17 \"benchmarks/offline_distinct_subarray_folds.cpp\"\
    \n\nusing namespace eez::fast;\n\nnamespace {\nusing V=std::uint64_t;\nstruct\
    \ Stat {\n    std::size_t count;\n    std::optional<V> kth;\n    std::size_t l=0,r=0;\n\
    \    friend bool operator==(const Stat&,const Stat&)=default;\n};\nusing Clock=std::chrono::steady_clock;\n\
    \ntemplate<class Op>\nstd::vector<Stat> index_run(const std::vector<V>& a,Op op,\n\
    \                            const std::vector<DistinctSubarrayFoldRange>& queries,\n\
    \                            DistinctSubarrayFoldOptions options) {\n    const\
    \ auto answers=offline_distinct_subarray_folds<V>(a,op,queries,options);\n   \
    \ std::vector<Stat> out;\n    out.reserve(answers.size());\n    for (const auto&\
    \ ans:answers) {\n        if (ans.kth) out.push_back({ans.count,ans.kth->value,ans.kth->l,ans.kth->r});\n\
    \        else out.push_back({ans.count,std::nullopt});\n    }\n    return out;\n\
    }\n\ntemplate<class Op>\nstd::vector<Stat> run_scan(const std::vector<V>& a,Op\
    \ op,\n                           const std::vector<DistinctSubarrayFoldRange>&\
    \ queries,\n                           DistinctSubarrayFoldOptions options) {\n\
    \    // Stronger than enumerating all subarrays: reuse the daily compressed\n\
    \    // suffix runs, then stamp visited value IDs per query, never recopied.\n\
    \    struct Candidate { std::size_t start,code; };\n    std::vector<Candidate>\
    \ candidate;\n    std::vector<V> raw;\n    std::vector<std::size_t> offsets(a.size()+1);\n\
    \    eez::daily::SubarrayFoldRuns<V,Op> runs(op);\n    for (std::size_t i=0;i<a.size();++i)\
    \ {\n        runs.append(a[i]);\n        const auto end=i+1;\n        if (end>=options.min_length)\
    \ {\n            const auto top=end-options.min_length;\n            const auto\
    \ floor=end>options.max_length?end-options.max_length:0;\n            for (const\
    \ auto& x:runs.runs()) {\n                const auto start=std::min(top,x.last-1);\n\
    \                if (start>=std::max(floor,x.first)) {\n                    candidate.push_back({start,0});\n\
    \                    raw.push_back(x.value);\n                }\n            }\n\
    \        }\n        offsets[end]=candidate.size();\n    }\n    auto keys=raw;\n\
    \    std::sort(keys.begin(),keys.end());\n    keys.erase(std::unique(keys.begin(),keys.end()),keys.end());\n\
    \    for (std::size_t i=0;i<candidate.size();++i)\n        candidate[i].code=static_cast<std::size_t>(std::lower_bound(keys.begin(),keys.end(),raw[i])-keys.begin());\n\
    \    std::vector<std::size_t> stamps(keys.size()),last(keys.size()),finish(keys.size()),seen;\n\
    \    std::vector<Stat> out;\n    out.reserve(queries.size());\n    for (std::size_t\
    \ i=0;i<queries.size();++i) {\n        const auto [l,r,k]=queries[i];\n      \
    \  seen.clear();\n        if (r-l>=options.min_length) {\n            for (auto\
    \ end=l+options.min_length;end<=r;++end) {\n                for (auto p=offsets[end-1];p<offsets[end];++p)\
    \ {\n                    const auto [start,code]=candidate[p];\n             \
    \       if (start<l) continue;\n                    if (stamps[code]!=i+1) {\n\
    \                        stamps[code]=i+1;\n                        last[code]=start;\n\
    \                        finish[code]=end;\n                        seen.push_back(code);\n\
    \                    } else if (last[code]<start) {\n                        last[code]=start;\n\
    \                        finish[code]=end;\n                    }\n          \
    \      }\n            }\n        }\n        if (!k||*k>=seen.size()) out.push_back({seen.size(),std::nullopt});\n\
    \        else {\n            std::nth_element(seen.begin(),seen.begin()+*k,seen.end());\n\
    \            const auto code=seen[*k];\n            out.push_back({seen.size(),keys[code],last[code],finish[code]});\n\
    \        }\n    }\n    return out;\n}\n\ntemplate<class Op>\nstd::vector<Stat>\
    \ direct(const std::vector<V>& a,Op op,\n                         const std::vector<DistinctSubarrayFoldRange>&\
    \ queries,\n                         DistinctSubarrayFoldOptions options) {\n\
    \    struct Entry { V value; std::size_t l,r; };\n    std::vector<Entry> seen;\n\
    \    std::vector<Stat> out;\n    out.reserve(queries.size());\n    for (const\
    \ auto [l,r,k]:queries) {\n        seen.clear();\n        for (auto x=l;x<r;++x)\
    \ {\n            auto v=a[x];\n            for (auto y=x+1;y<=r;++y) {\n     \
    \           if (y-x>=options.min_length) seen.push_back({v,x,y});\n          \
    \      if (y==r||y-x>=options.max_length) break;\n                v=op(v,a[y]);\n\
    \            }\n        }\n        std::sort(seen.begin(),seen.end(),[](const\
    \ Entry& x,const Entry& y) {\n            if (x.value!=y.value) return x.value<y.value;\n\
    \            if (x.l!=y.l) return x.l>y.l;\n            return x.r<y.r;\n    \
    \    });\n        const auto last=std::unique(seen.begin(),seen.end(),[](const\
    \ Entry& a,const Entry& b){return a.value==b.value;});\n        const auto count=static_cast<std::size_t>(last-seen.begin());\n\
    \        if (!k||*k>=count) out.push_back({count,std::nullopt});\n        else\
    \ {\n            const auto hit=seen[*k];\n            out.push_back({count,hit.value,hit.l,hit.r});\n\
    \        }\n    }\n    return out;\n}\n\ntemplate<class F>\nauto time_it(F f)\
    \ {\n    const auto start=Clock::now();\n    auto result=f();\n    return std::pair{std::chrono::duration<double,std::milli>(Clock::now()-start).count(),std::move(result)};\n\
    }\ndouble median(std::vector<double> a) {std::sort(a.begin(),a.end());return a[a.size()/2];}\n\
    \ntemplate<class Op>\nvoid run(std::string_view name,std::size_t n,std::size_t\
    \ q,bool ranked,bool narrow,Op op) {\n    std::mt19937_64 rng(221833);\n    std::vector<V>\
    \ a(n);\n    for (auto& x:a) x=rng()&16383;\n    std::vector<DistinctSubarrayFoldRange>\
    \ queries;\n    for (std::size_t i=0;i<q;++i) {\n        auto l=rng()%(n+1),r=rng()%(n+1);\n\
    \        if (narrow) r=std::min(n,l+r%10);\n        if (l>r) std::swap(l,r);\n\
    \        queries.push_back({l,r,ranked?std::optional<std::size_t>(rng()%51):std::nullopt});\n\
    \    }\n    const DistinctSubarrayFoldOptions options{2,31};\n    std::vector<double>\
    \ indexed,run_scanner,direct_scan;\n    for (int rep=0;rep<3;++rep) {\n      \
    \  std::pair<double,std::vector<Stat>> x,y;\n        if (rep%2) {\n          \
    \  x=time_it([&]{return index_run(a,op,queries,options);});\n            y=time_it([&]{return\
    \ run_scan(a,op,queries,options);});\n        } else {\n            y=time_it([&]{return\
    \ run_scan(a,op,queries,options);});\n            x=time_it([&]{return index_run(a,op,queries,options);});\n\
    \        }\n        if (x.second!=y.second) throw std::runtime_error(\"run scanner\
    \ disagrees\");\n        indexed.push_back(x.first);\n        run_scanner.push_back(y.first);\n\
    \        if (narrow) {\n            const auto z=time_it([&]{return direct(a,op,queries,options);});\n\
    \            if (z.second!=x.second) throw std::runtime_error(\"direct enumeration\
    \ disagrees\");\n            direct_scan.push_back(z.first);\n        }\n    }\n\
    \    std::cout<<name<<\" n=\"<<n<<\" q=\"<<q<<std::fixed<<std::setprecision(2)\n\
    \             <<\" sweep=\"<<median(indexed)<<\"ms run_scan=\"<<median(run_scanner)<<\"\
    ms\";\n    if (narrow) std::cout<<\" direct=\"<<median(direct_scan)<<\"ms\";\n\
    \    std::cout<<std::endl;\n}\n\n} // namespace\n\nint main() {\n    run(\"gcd\
    \ count only\",40000,10000,false,false,[](V a,V b){return std::gcd(a,b);});\n\
    \    run(\"OR with rank\",65000,11000,true,false,std::bit_or<V>{});\n    run(\"\
    OR short\",65000,11000,true,true,std::bit_or<V>{});\n    run(\"gcd few broad\"\
    ,65000,8,true,false,[](V a,V b){return std::gcd(a,b);});\n}\n"
  code: "#include \"../daily/algorithm/SubarrayFoldRuns.hpp\"\n#include \"../fast/data-structure/OfflineDistinctSubarrayFolds.hpp\"\
    \n#include <algorithm>\n#include <chrono>\n#include <cstddef>\n#include <cstdint>\n\
    #include <functional>\n#include <iomanip>\n#include <iostream>\n#include <numeric>\n\
    #include <optional>\n#include <random>\n#include <span>\n#include <stdexcept>\n\
    #include <string_view>\n#include <vector>\n\nusing namespace eez::fast;\n\nnamespace\
    \ {\nusing V=std::uint64_t;\nstruct Stat {\n    std::size_t count;\n    std::optional<V>\
    \ kth;\n    std::size_t l=0,r=0;\n    friend bool operator==(const Stat&,const\
    \ Stat&)=default;\n};\nusing Clock=std::chrono::steady_clock;\n\ntemplate<class\
    \ Op>\nstd::vector<Stat> index_run(const std::vector<V>& a,Op op,\n          \
    \                  const std::vector<DistinctSubarrayFoldRange>& queries,\n  \
    \                          DistinctSubarrayFoldOptions options) {\n    const auto\
    \ answers=offline_distinct_subarray_folds<V>(a,op,queries,options);\n    std::vector<Stat>\
    \ out;\n    out.reserve(answers.size());\n    for (const auto& ans:answers) {\n\
    \        if (ans.kth) out.push_back({ans.count,ans.kth->value,ans.kth->l,ans.kth->r});\n\
    \        else out.push_back({ans.count,std::nullopt});\n    }\n    return out;\n\
    }\n\ntemplate<class Op>\nstd::vector<Stat> run_scan(const std::vector<V>& a,Op\
    \ op,\n                           const std::vector<DistinctSubarrayFoldRange>&\
    \ queries,\n                           DistinctSubarrayFoldOptions options) {\n\
    \    // Stronger than enumerating all subarrays: reuse the daily compressed\n\
    \    // suffix runs, then stamp visited value IDs per query, never recopied.\n\
    \    struct Candidate { std::size_t start,code; };\n    std::vector<Candidate>\
    \ candidate;\n    std::vector<V> raw;\n    std::vector<std::size_t> offsets(a.size()+1);\n\
    \    eez::daily::SubarrayFoldRuns<V,Op> runs(op);\n    for (std::size_t i=0;i<a.size();++i)\
    \ {\n        runs.append(a[i]);\n        const auto end=i+1;\n        if (end>=options.min_length)\
    \ {\n            const auto top=end-options.min_length;\n            const auto\
    \ floor=end>options.max_length?end-options.max_length:0;\n            for (const\
    \ auto& x:runs.runs()) {\n                const auto start=std::min(top,x.last-1);\n\
    \                if (start>=std::max(floor,x.first)) {\n                    candidate.push_back({start,0});\n\
    \                    raw.push_back(x.value);\n                }\n            }\n\
    \        }\n        offsets[end]=candidate.size();\n    }\n    auto keys=raw;\n\
    \    std::sort(keys.begin(),keys.end());\n    keys.erase(std::unique(keys.begin(),keys.end()),keys.end());\n\
    \    for (std::size_t i=0;i<candidate.size();++i)\n        candidate[i].code=static_cast<std::size_t>(std::lower_bound(keys.begin(),keys.end(),raw[i])-keys.begin());\n\
    \    std::vector<std::size_t> stamps(keys.size()),last(keys.size()),finish(keys.size()),seen;\n\
    \    std::vector<Stat> out;\n    out.reserve(queries.size());\n    for (std::size_t\
    \ i=0;i<queries.size();++i) {\n        const auto [l,r,k]=queries[i];\n      \
    \  seen.clear();\n        if (r-l>=options.min_length) {\n            for (auto\
    \ end=l+options.min_length;end<=r;++end) {\n                for (auto p=offsets[end-1];p<offsets[end];++p)\
    \ {\n                    const auto [start,code]=candidate[p];\n             \
    \       if (start<l) continue;\n                    if (stamps[code]!=i+1) {\n\
    \                        stamps[code]=i+1;\n                        last[code]=start;\n\
    \                        finish[code]=end;\n                        seen.push_back(code);\n\
    \                    } else if (last[code]<start) {\n                        last[code]=start;\n\
    \                        finish[code]=end;\n                    }\n          \
    \      }\n            }\n        }\n        if (!k||*k>=seen.size()) out.push_back({seen.size(),std::nullopt});\n\
    \        else {\n            std::nth_element(seen.begin(),seen.begin()+*k,seen.end());\n\
    \            const auto code=seen[*k];\n            out.push_back({seen.size(),keys[code],last[code],finish[code]});\n\
    \        }\n    }\n    return out;\n}\n\ntemplate<class Op>\nstd::vector<Stat>\
    \ direct(const std::vector<V>& a,Op op,\n                         const std::vector<DistinctSubarrayFoldRange>&\
    \ queries,\n                         DistinctSubarrayFoldOptions options) {\n\
    \    struct Entry { V value; std::size_t l,r; };\n    std::vector<Entry> seen;\n\
    \    std::vector<Stat> out;\n    out.reserve(queries.size());\n    for (const\
    \ auto [l,r,k]:queries) {\n        seen.clear();\n        for (auto x=l;x<r;++x)\
    \ {\n            auto v=a[x];\n            for (auto y=x+1;y<=r;++y) {\n     \
    \           if (y-x>=options.min_length) seen.push_back({v,x,y});\n          \
    \      if (y==r||y-x>=options.max_length) break;\n                v=op(v,a[y]);\n\
    \            }\n        }\n        std::sort(seen.begin(),seen.end(),[](const\
    \ Entry& x,const Entry& y) {\n            if (x.value!=y.value) return x.value<y.value;\n\
    \            if (x.l!=y.l) return x.l>y.l;\n            return x.r<y.r;\n    \
    \    });\n        const auto last=std::unique(seen.begin(),seen.end(),[](const\
    \ Entry& a,const Entry& b){return a.value==b.value;});\n        const auto count=static_cast<std::size_t>(last-seen.begin());\n\
    \        if (!k||*k>=count) out.push_back({count,std::nullopt});\n        else\
    \ {\n            const auto hit=seen[*k];\n            out.push_back({count,hit.value,hit.l,hit.r});\n\
    \        }\n    }\n    return out;\n}\n\ntemplate<class F>\nauto time_it(F f)\
    \ {\n    const auto start=Clock::now();\n    auto result=f();\n    return std::pair{std::chrono::duration<double,std::milli>(Clock::now()-start).count(),std::move(result)};\n\
    }\ndouble median(std::vector<double> a) {std::sort(a.begin(),a.end());return a[a.size()/2];}\n\
    \ntemplate<class Op>\nvoid run(std::string_view name,std::size_t n,std::size_t\
    \ q,bool ranked,bool narrow,Op op) {\n    std::mt19937_64 rng(221833);\n    std::vector<V>\
    \ a(n);\n    for (auto& x:a) x=rng()&16383;\n    std::vector<DistinctSubarrayFoldRange>\
    \ queries;\n    for (std::size_t i=0;i<q;++i) {\n        auto l=rng()%(n+1),r=rng()%(n+1);\n\
    \        if (narrow) r=std::min(n,l+r%10);\n        if (l>r) std::swap(l,r);\n\
    \        queries.push_back({l,r,ranked?std::optional<std::size_t>(rng()%51):std::nullopt});\n\
    \    }\n    const DistinctSubarrayFoldOptions options{2,31};\n    std::vector<double>\
    \ indexed,run_scanner,direct_scan;\n    for (int rep=0;rep<3;++rep) {\n      \
    \  std::pair<double,std::vector<Stat>> x,y;\n        if (rep%2) {\n          \
    \  x=time_it([&]{return index_run(a,op,queries,options);});\n            y=time_it([&]{return\
    \ run_scan(a,op,queries,options);});\n        } else {\n            y=time_it([&]{return\
    \ run_scan(a,op,queries,options);});\n            x=time_it([&]{return index_run(a,op,queries,options);});\n\
    \        }\n        if (x.second!=y.second) throw std::runtime_error(\"run scanner\
    \ disagrees\");\n        indexed.push_back(x.first);\n        run_scanner.push_back(y.first);\n\
    \        if (narrow) {\n            const auto z=time_it([&]{return direct(a,op,queries,options);});\n\
    \            if (z.second!=x.second) throw std::runtime_error(\"direct enumeration\
    \ disagrees\");\n            direct_scan.push_back(z.first);\n        }\n    }\n\
    \    std::cout<<name<<\" n=\"<<n<<\" q=\"<<q<<std::fixed<<std::setprecision(2)\n\
    \             <<\" sweep=\"<<median(indexed)<<\"ms run_scan=\"<<median(run_scanner)<<\"\
    ms\";\n    if (narrow) std::cout<<\" direct=\"<<median(direct_scan)<<\"ms\";\n\
    \    std::cout<<std::endl;\n}\n\n} // namespace\n\nint main() {\n    run(\"gcd\
    \ count only\",40000,10000,false,false,[](V a,V b){return std::gcd(a,b);});\n\
    \    run(\"OR with rank\",65000,11000,true,false,std::bit_or<V>{});\n    run(\"\
    OR short\",65000,11000,true,true,std::bit_or<V>{});\n    run(\"gcd few broad\"\
    ,65000,8,true,false,[](V a,V b){return std::gcd(a,b);});\n}\n"
  dependsOn:
  - daily/algorithm/SubarrayFoldRuns.hpp
  - fast/data-structure/OfflineDistinctSubarrayFolds.hpp
  isVerificationFile: false
  path: benchmarks/offline_distinct_subarray_folds.cpp
  requiredBy: []
  timestamp: '2026-12-22 14:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/offline_distinct_subarray_folds.cpp
layout: document
redirect_from:
- /library/benchmarks/offline_distinct_subarray_folds.cpp
- /library/benchmarks/offline_distinct_subarray_folds.cpp.html
title: benchmarks/offline_distinct_subarray_folds.cpp
---
