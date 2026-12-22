#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/RankedIntervalScheduleIndex.hpp
// https://28q.github.io/eezCPLibrary/fast/optimization/RankedIntervalScheduleIndex.hpp.html
#include "../../daily/optimization/KBestIntervalSchedules.hpp"
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

class RankedIntervalScheduleIndex {
public:
    using Interval = eez::daily::RankedScheduleInterval;
    using Weight = __int128_t;

    enum class WitnessMode { keep, scores_only };
    struct Result {
        Weight weight;
        std::optional<std::size_t> handle;
    };

private:
    struct Job {
        std::int64_t start,end,weight;
        std::size_t id;
    };
    struct State {
        Weight best=0,gap=0;
        int next=0,alternate=0,depth=0,first_take=0,root_minimum=0;
        bool take=false;
    };
    struct Jump { int ancestor=0,minimum=0; };

    std::vector<std::size_t> ids_; // State i uses input job ids_[i-1].
    std::vector<State> state_;
    std::vector<std::vector<Jump>> jump_;

    int root() const { return static_cast<int>(ids_.size()); }
    int preferred(int a,int b) const {
        if (!a) return b;
        if (!b) return a;
        return std::pair{state_[a].gap,a}<std::pair{state_[b].gap,b} ? a : b;
    }

    // The slice starts at v and contains len non-root policy-tree vertices.
    int argmin(int v,int len) const {
        if (len==state_[v].depth) return state_[v].root_minimum;
        int answer=0;
        for (unsigned rest=static_cast<unsigned>(len);rest;rest&=rest-1) {
            const auto x=jump_[std::countr_zero(rest)][v];
            answer=preferred(answer,x.minimum);
            v=x.ancestor;
        }
        return answer;
    }

public:
    explicit RankedIntervalScheduleIndex(std::span<const Interval> intervals) {
        if (intervals.size()>=static_cast<std::size_t>(std::numeric_limits<int>::max()))
            throw std::length_error("ranked schedule index size");
        const int n=static_cast<int>(intervals.size());
        ids_.resize(n);
        state_.resize(intervals.size()+1);
        {
            std::vector<Job> sorted;
            sorted.reserve(n);
            for (int i=0;i<n;++i) {
                const auto [l,r,w]=intervals[i];
                if (l>=r) throw std::invalid_argument("empty ranked schedule interval");
                sorted.push_back({l,r,w,static_cast<std::size_t>(i)});
            }
            std::sort(sorted.begin(),sorted.end(),[](auto x,auto y) {
                return std::pair{x.end,x.id}<std::pair{y.end,y.id};
            });
            std::vector<std::int64_t> ends;
            ends.reserve(n);
            for (const auto& x:sorted) ends.push_back(x.end);
            for (int i=1;i<=n;++i) {
                const auto& x=sorted[i-1];
                ids_[i-1]=x.id;
                const int p=static_cast<int>(std::upper_bound(ends.begin(),ends.end(),x.start)-ends.begin());
                const Weight take=state_[p].best+x.weight,skip=state_[i-1].best;
                auto& s=state_[i];
                s.take=take>skip; // Default to skip on a tie.
                s.best=s.take?take:skip;
                s.gap=s.best-(s.take?skip:take);
                s.next=s.take?p:i-1;
                s.alternate=s.take?i-1:p;
                s.depth=state_[s.next].depth+1;
                s.first_take=s.take?i:state_[s.next].first_take;
                s.root_minimum=preferred(i,state_[s.next].root_minimum);
            }
        }
        if (!n) return;

        const int levels=static_cast<int>(std::bit_width(static_cast<unsigned>(n)));
        jump_.resize(levels);
        for (auto& layer:jump_) layer.resize(intervals.size()+1);
        for (int i=1;i<=n;++i) jump_[0][i]={state_[i].next,i};
        for (int j=1;j<levels;++j)
            for (int i=1;i<=n;++i) {
                const auto x=jump_[j-1][i],y=jump_[j-1][x.ancestor];
                jump_[j][i]={y.ancestor,preferred(x.minimum,y.minimum)};
            }
    }

    RankedIntervalScheduleIndex(const RankedIntervalScheduleIndex&)=default;
    RankedIntervalScheduleIndex(RankedIntervalScheduleIndex&&) noexcept=default;
    RankedIntervalScheduleIndex& operator=(const RankedIntervalScheduleIndex&)=delete;
    RankedIntervalScheduleIndex& operator=(RankedIntervalScheduleIndex&&)=delete;

    std::size_t size() const { return ids_.size(); }
    Weight optimal_weight() const { return state_.back().best; }

    class Enumerator {
        friend class RankedIntervalScheduleIndex;
        const RankedIntervalScheduleIndex* index_;
        WitnessMode mode_;
        bool started_=false;
        struct Path { std::size_t previous; int state; };
        // Handle 0 is the all-policy path. Score-only enumerators keep no history.
        std::vector<Path> history_;
        struct Task {
            Weight loss;
            std::size_t serial,previous;
            int begin,length,selected;
        };
        struct Later {
            bool operator()(const Task& a,const Task& b) const {
                return a.loss!=b.loss ? a.loss>b.loss : a.serial>b.serial;
            }
        };
        std::vector<Task> pending_;
        std::size_t serial_=0;

        Enumerator(const RankedIntervalScheduleIndex& index,WitnessMode mode)
            : index_(&index),mode_(mode) {}

        template<class T>
        static void reserve_extra(std::vector<T>& list,std::size_t count) {
            const auto limit=list.max_size();
            if (count>limit-list.size())
                throw std::length_error("ranked schedule enumeration size");
            const auto needed=list.size()+count;
            if (needed<=list.capacity()) return;
            const auto current=list.capacity();
            const auto growth=std::min(current/2,limit-current);
            list.reserve(std::max(needed,current+growth));
        }

        void prepare(std::size_t offers,bool keep) {
            if (offers>std::numeric_limits<std::size_t>::max()-serial_)
                throw std::length_error("ranked schedule enumeration size");
            // Allocate before consuming a queue item so a failed allocation
            // does not skip a result or issue a handle.
            reserve_extra(pending_,offers);
            if (keep) reserve_extra(history_,1);
        }

        void offer(Weight base,int v,int len,std::size_t previous) {
            if (!len) return;
            const int x=index_->argmin(v,len);
            pending_.push_back({base+index_->state_[x].gap,serial_++,previous,v,len,x});
            std::push_heap(pending_.begin(),pending_.end(),Later{});
        }

    public:
        Enumerator(const Enumerator&)=delete;
        Enumerator& operator=(const Enumerator&)=delete;
        Enumerator(Enumerator&&) noexcept=default;
        Enumerator& operator=(Enumerator&&) noexcept=default;

        std::optional<Result> next() {
            const bool keep=mode_==WitnessMode::keep;
            if (!started_) {
                const int v=index_->root();
                prepare(v!=0,keep);
                started_=true;
                if (keep) history_.push_back({0,0});
                offer(0,v,index_->state_[v].depth,0);
                return Result{index_->optimal_weight(),keep ? std::optional<std::size_t>{0} : std::nullopt};
            }
            if (pending_.empty()) return std::nullopt;
            const auto task=pending_.front();
            const int x=task.selected;
            const auto& s=index_->state_[x];
            const int before=index_->state_[task.begin].depth-s.depth;
            const int after=task.length-before-1;
            prepare(std::size_t(before!=0)+(after!=0)+(s.alternate!=0),keep);
            std::pop_heap(pending_.begin(),pending_.end(),Later{});
            pending_.pop_back();
            const Weight base=task.loss-s.gap;
            const auto handle=history_.size();
            if (keep) history_.push_back({task.previous,x});
            // Partition the unused next-alternative choices around x.
            offer(base,task.begin,before,task.previous);
            offer(base,s.next,after,task.previous);
            // Choose one further alternative after taking x's non-policy edge.
            offer(task.loss,s.alternate,index_->state_[s.alternate].depth,keep ? handle : 0);
            return Result{index_->optimal_weight()-task.loss,
                          keep ? std::optional<std::size_t>{handle} : std::nullopt};
        }

        std::vector<std::size_t> indices(std::size_t handle) const {
            if (mode_!=WitnessMode::keep) throw std::logic_error("scores-only ranked schedule enumerator");
            if (handle>=history_.size()) throw std::out_of_range("ranked schedule handle");
            std::vector<int> alternatives;
            while (handle) {
                const auto x=history_[handle];
                alternatives.push_back(x.state);
                handle=x.previous;
            }
            std::vector<std::size_t> ids;
            int v=index_->root();
            const auto follow=[&](int stop) {
                // All state IDs decrease along one best-policy path.
                while (index_->state_[v].first_take>stop) {
                    const int x=index_->state_[v].first_take;
                    ids.push_back(index_->ids_[x-1]);
                    v=index_->state_[x].next;
                }
            };
            for (auto it=alternatives.rbegin();it!=alternatives.rend();++it) {
                const int x=*it;
                follow(x);
                const auto& s=index_->state_[x];
                if (!s.take) ids.push_back(index_->ids_[x-1]);
                v=s.alternate;
            }
            follow(0);
            std::reverse(ids.begin(),ids.end());
            return ids;
        }
    };

    // Keep the immutable index alive and unmoved while using its enumerators.
    Enumerator enumerate(WitnessMode mode=WitnessMode::keep) const & { return Enumerator(*this,mode); }
    Enumerator enumerate(WitnessMode mode=WitnessMode::keep) const && =delete;
};

} // namespace eez::fast
