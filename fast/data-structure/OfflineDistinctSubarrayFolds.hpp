#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/OfflineDistinctSubarrayFolds.hpp
// https://28q.github.io/eezCPLibrary/fast/data-structure/OfflineDistinctSubarrayFolds.hpp.html
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <map>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

struct DistinctSubarrayFoldRange {
    std::size_t l,r;
    std::optional<std::size_t> kth=std::nullopt;
};
struct DistinctSubarrayFoldOptions {
    std::size_t min_length=1;
    std::size_t max_length=std::numeric_limits<std::size_t>::max();
    std::size_t max_suffix_runs=4000000;
};

template<class T>
struct DistinctSubarrayFoldAnswer {
    struct Witness {
        T value;
        std::size_t l,r;
    };
    std::size_t count=0;
    std::optional<Witness> kth;
};

namespace distinct_subarray_fold_detail {

using Index=std::uint32_t;
inline constexpr auto absent=std::numeric_limits<Index>::max();
struct Event { Index end,old,start,value; };
struct Request { std::size_t id; Index l,r,k; };
struct History { Index value,last=absent; };

// Reverse start coordinates: a prefix sum now counts starts >= query.l.
// An epoch resets the tree for each value-recursion node in O(1).
class Starts {
    std::size_t n_;
    std::vector<Index> counts_,used_;
    Index epoch_=0;
public:
    explicit Starts(std::size_t n):n_(n),counts_(n+1),used_(n+1) {}
    void reset() {
        if (++epoch_==0) {
            std::fill(used_.begin(),used_.end(),0);
            epoch_=1;
        }
    }
    void modify(Index start,bool insert) {
        for (std::size_t p=n_-start;p<counts_.size();) {
            if (used_[p]!=epoch_) {
                used_[p]=epoch_;
                counts_[p]=0;
            }
            if (insert) ++counts_[p];
            else {
                assert(counts_[p]);
                --counts_[p];
            }
            const auto step=p&(~p+1);
            if (step>=counts_.size()-p) break;
            p+=step;
        }
    }
    void apply(const Event& e) {
        if (e.old!=absent) modify(e.old,false);
        modify(e.start,true);
    }
    Index count(Index l) const {
        Index result=0;
        for (auto p=n_-l;p;p&=p-1)
            if (used_[p]==epoch_) result+=counts_[p];
        return result;
    }
};

template<class T,class Op,class Less>
void build_events(std::span<const T> values,Op& op,Less& less,
                  DistinctSubarrayFoldOptions options,
                  std::map<T,History,Less>& history,std::vector<Event>& events) {
    struct Run { Index l,r;T value; };
    std::vector<Run> previous,next;
    std::size_t budget=options.max_suffix_runs;
    const auto cap=static_cast<Index>(std::min(options.max_length,values.size()));
    for (std::size_t i=0;i<values.size();++i) {
        const auto end=static_cast<Index>(i+1);
        const Index earliest=end>cap?end-cap:0;
        next.clear();
        const auto push=[&](Index l,Index r,T x) {
            if (!next.empty() && !less(next.back().value,x) && !less(x,next.back().value)) {
                next.back().r=r;
            } else {
                if (!budget) throw std::length_error("distinct subarray fold suffix-run budget");
                --budget;
                next.push_back({l,r,std::move_if_noexcept(x)});
            }
        };
        for (const auto& run:previous) if (run.r>earliest)
            push(std::max(run.l,earliest),run.r,op(run.value,values[i]));
        push(end-1,end,values[i]);
        previous.swap(next);
        if (end<options.min_length) continue;
        const auto latest=static_cast<Index>(end-options.min_length);
        for (auto it=previous.rbegin();it!=previous.rend();++it) {
            if (it->l>latest) continue;
            const auto start=std::min(it->r-1,latest);
            auto [pos,inserted]=history.try_emplace(it->value);
            auto& h=pos->second;
            if (inserted) {
                if (history.size()>=static_cast<std::size_t>(absent))
                    throw std::length_error("too many distinct subarray fold values");
                h.value=static_cast<Index>(history.size()-1);
            }
            if (h.last==absent||h.last<start) {
                events.push_back({end,h.last,start,h.value});
                h.last=start;
            }
        }
    }
}

template<class T>
void ranked_answers(std::vector<Event>& events,std::vector<Request>& requests,
                    const std::vector<T>& values,Starts& starts,std::size_t offset,
                    std::vector<DistinctSubarrayFoldAnswer<T>>& answer) {
    std::vector<Event> other_events(events.size());
    std::vector<Request> other_requests(requests.size());
    std::vector<unsigned char> goes_left(requests.size());
    using Witness=typename DistinctSubarrayFoldAnswer<T>::Witness;
    auto descend=[&](auto&& self,Index lo,Index hi,
                     std::size_t el,std::size_t er,std::size_t ql,std::size_t qr,bool side)->void {
        if (ql==qr) return;
        assert(el<er);
        auto& e=side?other_events:events;
        auto& f=side?events:other_events;
        auto& q=side?other_requests:requests;
        auto& z=side?requests:other_requests;
        if (hi-lo==1) {
            auto p=el;
            for (auto i=ql;i<qr;++i) {
                while (p<er&&e[p].end<=q[i].r) ++p;
                assert(p>el&&e[p-1].start>=q[i].l);
                answer[q[i].id].kth.emplace(Witness{values[lo],offset+e[p-1].start,offset+e[p-1].end});
            }
            return;
        }
        const auto mid=lo+(hi-lo)/2;
        auto em=el;
        for (auto i=el;i<er;++i) em+=e[i].value<mid;
        auto a=el,b=em;
        for (auto i=el;i<er;++i) f[e[i].value<mid?a++:b++]=e[i];

        starts.reset();
        auto p=el,qm=ql;
        for (auto i=ql;i<qr;++i) {
            while (p<em&&f[p].end<=q[i].r) starts.apply(f[p++]);
            const auto smaller=starts.count(q[i].l);
            const bool left=q[i].k<smaller;
            goes_left[i]=left;
            qm+=left;
            if (!left) q[i].k-=smaller;
        }
        a=ql;b=qm;
        for (auto i=ql;i<qr;++i) z[goes_left[i]?a++:b++]=q[i];
        self(self,lo,mid,el,em,ql,qm,!side);
        self(self,mid,hi,em,er,qm,qr,!side);
    };
    descend(descend,0,static_cast<Index>(values.size()),0,events.size(),0,requests.size(),false);
}

template<class T,class Op,class Less>
void short_answers(std::span<const T> values,Op& op,Less& less,
                   std::span<const DistinctSubarrayFoldRange> queries,
                   const std::vector<std::size_t>& order,DistinctSubarrayFoldOptions options,
                   std::vector<DistinctSubarrayFoldAnswer<T>>& answer) {
    using Witness=typename DistinctSubarrayFoldAnswer<T>::Witness;
    std::map<T,std::pair<std::size_t,std::size_t>,Less> seen(less);
    for (auto id:order) {
        const auto [l,r,k]=queries[id];
        seen.clear();
        for (auto cursor=r-options.min_length+1;cursor!=l;) {
            const auto x=--cursor;
            std::optional<T> value(values[x]);
            for (auto y=x+1;;++y) {
                if (y-x>=options.min_length) seen.try_emplace(*value,x,y);
                if (y==r||y-x==options.max_length) break;
                T extended=op(*value,values[y]);
                value.emplace(std::move_if_noexcept(extended));
            }
        }
        answer[id].count=seen.size();
        if (k&&*k<seen.size()) {
            auto it=seen.begin();
            for (std::size_t j=0;j<*k;++j) ++it;
            answer[id].kth.emplace(Witness{it->first,it->second.first,it->second.second});
        }
    }
}

} // namespace distinct_subarray_fold_detail

// Associative fold, left-to-right. Appending the same value on the right
// must preserve Less-equivalence. Queries count classes, not occurrences.
template<class T,class Op,class Less=std::less<>>
std::vector<DistinctSubarrayFoldAnswer<T>> offline_distinct_subarray_folds(
        std::span<const T> values,Op op,std::span<const DistinctSubarrayFoldRange> queries,
        DistinctSubarrayFoldOptions options={},Less less={}) {
    using namespace distinct_subarray_fold_detail;
    if (options.min_length==0||options.min_length>options.max_length)
        throw std::invalid_argument("distinct subarray fold lengths");
    std::vector<DistinctSubarrayFoldAnswer<T>> answer(queries.size());
    std::size_t base=values.size(),end=0;
    std::vector<std::size_t> order;
    for (std::size_t i=0;i<queries.size();++i) {
        const auto [l,r,k]=queries[i];
        (void)k;
        if (l>r||r>values.size()) throw std::out_of_range("distinct subarray fold interval");
        if (r-l<options.min_length) continue;
        base=std::min(base,l);
        end=std::max(end,r);
        order.push_back(i);
    }
    if (order.empty()) return answer;
    const auto n=end-base;
    if (n>=static_cast<std::size_t>(absent))
        throw std::length_error("distinct subarray fold positions");
    std::uint64_t short_budget=std::min<std::uint64_t>(8*std::uint64_t(n),options.max_suffix_runs);
    bool use_short=true;
    for (auto id:order) {
        const auto width=queries[id].r-queries[id].l;
        if (width>16||width*(width+1)/2>short_budget) { use_short=false;break; }
        short_budget-=width*(width+1)/2;
    }
    if (use_short) {
        short_answers(values,op,less,queries,order,options,answer);
        return answer;
    }
    std::sort(order.begin(),order.end(),[&](std::size_t a,std::size_t b){return queries[a].r<queries[b].r;});
    std::vector<Event> events;
    std::map<T,History,Less> history(less);
    build_events(values.subspan(base,n),op,less,options,history,events);

    Starts starts(n);
    starts.reset();
    std::vector<Request> requests;
    std::size_t at=0;
    for (auto id:order) {
        const auto [l,r,k]=queries[id];
        const auto a=static_cast<Index>(l-base),b=static_cast<Index>(r-base);
        while (at<events.size()&&events[at].end<=b) starts.apply(events[at++]);
        const auto d=starts.count(a);
        answer[id].count=d;
        if (k&&*k<d) requests.push_back({id,a,b,static_cast<Index>(*k)});
    }
    if (requests.empty()) return answer;
    std::vector<Index> remap(history.size());
    std::vector<T> keys;
    keys.reserve(history.size());
    for (const auto& [value,h]:history) {
        remap[h.value]=static_cast<Index>(keys.size());
        keys.push_back(value);
    }
    history.clear();
    for (auto& event:events) event.value=remap[event.value];
    ranked_answers(events,requests,keys,starts,base,answer);
    return answer;
}

} // namespace eez::fast
