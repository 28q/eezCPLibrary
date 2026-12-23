#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ParallelBinaryTraffic.hpp
// https://28q.github.io/eezCPLibrary/daily/string/ParallelBinaryTraffic.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace eez::daily {

// Synchronous traffic on a line: one round may swap any subset of the "10"
// pairs present at the beginning of that round. Minimal number of rounds.
class ParallelBinaryTraffic {
    using S=std::size_t;
    std::vector<S> start_,target_;
    S rounds_=0;
    ParallelBinaryTraffic()=default;
public:
    static std::optional<ParallelBinaryTraffic> solve(std::string_view p,std::string_view q) {
        if (p.size()!=q.size()) return std::nullopt;
        ParallelBinaryTraffic h;
        for (S i=0;i<p.size();++i) {
            if (p[i]=='1') h.start_.push_back(i);
            else if (p[i]!='0') return std::nullopt;
            if (q[i]=='1') h.target_.push_back(i);
            else if (q[i]!='0') return std::nullopt;
        }
        const S m=h.start_.size();
        if (m!=h.target_.size()) return std::nullopt;
        for (S k=0;k<m;++k) if (h.start_[k]>h.target_[k]) return std::nullopt;

        auto a=[&](S k){return h.start_[k]-k;}; // initial zeros before token k
        std::deque<S> best; S j=0;
        for (S k=0;k<m;++k) {
            const S b=h.target_[k]-k;
            while (!best.empty() && best.front()<k) best.pop_front();
            if (j<k) j=k;
            while (j<m && a(j)<b) {
                // Compare (j-a(j)) to (u-a(u)) without signed subtraction.
                while (!best.empty() && j-best.back()>=a(j)-a(best.back())) best.pop_back();
                best.push_back(j++);
            }
            if (a(k)<b) {
                const S u=best.front();
                h.rounds_=std::max(h.rounds_,(b-a(u))+(u-k));
            }
        }
        return h;
    }
    std::size_t rounds() const { return rounds_; }
    std::uint64_t unit_swaps() const {
        std::uint64_t sum=0;
        for (S k=0;k<start_.size();++k) {
            const auto d=target_[k]-start_[k];
            if (d>std::numeric_limits<std::uint64_t>::max()-sum)
                throw std::overflow_error("binary traffic unit swap count exceeds uint64");
            sum+=static_cast<std::uint64_t>(d);
        }
        return sum;
    }
    // Exactly ticks nonempty rounds, never inserting idle rounds. This comparison
    // does not sum the full count, so it also works if the true total exceeds uint64.
    bool can_finish_in(std::uint64_t ticks) const {
        if (rounds_>ticks) return false;
        for (S k=0;k<start_.size();++k) {
            const auto d=target_[k]-start_[k];
            if (d>=ticks) return true;
            ticks-=static_cast<std::uint64_t>(d);
        }
        return ticks==0;
    }
    // Visit (zero-based round, left endpoint i of the swap [i,i+1]).
    // Calls are grouped by round; swaps of one round touch disjoint positions.
    template<class Visit> void for_each_swap(Visit visit) const {
        if (!rounds_) return;
        auto pos=start_;
        const S m=pos.size();
        std::vector<S> current,next;
        std::vector<bool> queued(m,false);
        auto movable=[&](S k) {
            return pos[k]<target_[k] && (k+1==m || pos[k+1]-pos[k]>1);
        };
        for (S k=0;k<m;++k) if (movable(k)) current.push_back(k);
        for (S tick=0;!current.empty();++tick) {
            for (auto k:current) { visit(tick,pos[k]); ++pos[k]; }
            next.clear();
            auto offer=[&](S k) {
                if (!queued[k] && movable(k)) { queued[k]=true; next.push_back(k); }
            };
            for (auto k:current) {
                offer(k);
                if (k) offer(k-1); // only a moved right neighbor can release a blocked token
            }
            for (auto k:next) queued[k]=false;
            current.swap(next);
        }
    }
    // False makes no callbacks. Otherwise emits exactly ticks nonempty rounds.
    template<class Visit> bool for_each_swap_in(std::uint64_t ticks,Visit visit) const {
        if (!can_finish_in(ticks)) return false;
        std::uint64_t splits=ticks-static_cast<std::uint64_t>(rounds_), out=0;
        S last=0; bool seen=false;
        for_each_swap([&](S round,S index) {
            if (seen && round!=last) ++out;
            else if (seen && splits) { ++out; --splits; }
            visit(out,index);
            last=round; seen=true;
        });
        return true;
    }
};
} // namespace eez::daily
