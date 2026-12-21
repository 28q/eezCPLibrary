#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/ClampedWalkIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/ClampedWalkIndex.hpp.html
#include "SegmentTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// Fixed timeline of shifts followed by optional clipping. Values are
// integer states in the closed universe [0,capacity].
class ClampedWalkIndex {
public:
    using Value=std::uint64_t;
    struct Bounds {
        Value lo,hi;
        bool operator==(const Bounds&) const=default;
    };
    enum class Direction { add,subtract };
    struct Step {
        Value amount;
        Direction direction=Direction::add;
        std::optional<Bounds> bounds=std::nullopt;
        static Step shift(std::int64_t delta,std::optional<Bounds> b=std::nullopt) {
            return delta<0?Step{0-Value(delta),Direction::subtract,b}:Step{Value(delta),Direction::add,b};
        }
    };
    class Transfer {
        friend class ClampedWalkIndex;
        Value capacity_,start_,lo_,hi_;

        Transfer(Value capacity,Value start,Value lo,Value hi)
            :capacity_(capacity),start_(start),lo_(lo),hi_(hi) {}
        Value unchecked(Value x) const {
            return lo_+std::min(hi_-lo_,x-std::min(start_,x));
        }
    public:
        static Transfer identity(Value capacity) { return Transfer(capacity,0,0,capacity); }
        Value capacity() const { return capacity_; }
        Bounds image() const { return {lo_,hi_}; }
        Value apply(Value start_value) const {
            if (start_value>capacity_) throw std::out_of_range("clamped walk start value");
            return unchecked(start_value);
        }
        // Closed interval of inputs giving outputs in the specified interval.
        std::optional<Bounds> preimage(Bounds y) const {
            if (y.lo>y.hi || y.hi>capacity_) throw std::out_of_range("clamped walk output bounds");
            if (y.hi<lo_ || y.lo>hi_) return std::nullopt;
            return Bounds{y.lo<=lo_?0:start_+(y.lo-lo_),y.hi>=hi_?capacity_:start_+(y.hi-lo_)};
        }
        // Apply this transfer first, then 'after'.
        Transfer then(const Transfer& after) const {
            if (capacity_!=after.capacity_) throw std::invalid_argument("clamped walk capacities");
            const auto lo=after.unchecked(lo_),hi=after.unchecked(hi_);
            if (lo==hi) return Transfer(capacity_,0,lo,hi);
            const auto extra=after.start_-std::min(after.start_,lo_);
            return Transfer(capacity_,start_+extra,lo,hi);
        }
    };
    static Transfer single(Value capacity,const Step& step) {
        const auto bounds=step.bounds.value_or(Bounds{0,capacity});
        if (bounds.lo>bounds.hi || bounds.hi>capacity) throw std::out_of_range("clamped walk step bounds");
        const auto amount=std::min(step.amount,capacity);
        const auto shift=step.direction==Direction::add?Transfer(capacity,0,amount,capacity)
                                                      :Transfer(capacity,amount,0,capacity-amount);
        return shift.then(Transfer(capacity,bounds.lo,bounds.lo,bounds.hi));
    }
private:
    struct Compose {
        Transfer operator()(const Transfer& a,const Transfer& b) const { return a.then(b); }
    };
    Value capacity_;
    SegmentTree<Transfer,Compose> tree_;

    static std::vector<Transfer> initial(Value capacity,std::span<const Step> steps) {
        std::vector<Transfer> out;
        out.reserve(steps.size());
        for (const auto& step:steps) out.push_back(single(capacity,step));
        return out;
    }
public:
    ClampedWalkIndex(Value capacity,std::span<const Step> steps)
        :capacity_(capacity),tree_(initial(capacity,steps),Transfer::identity(capacity),Compose{}) {}
    Value capacity() const { return capacity_; }
    std::size_t size() const { return tree_.size(); }
    void set(std::size_t i,const Step& step) { tree_.set(i,single(capacity_,step)); }
    Transfer query(std::size_t l,std::size_t r) const { return tree_.fold(l,r); }
    Transfer all() const { return tree_.all_fold(); }
};

} // namespace eez::daily
