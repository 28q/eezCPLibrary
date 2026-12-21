#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/ForwardJumpSequence.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/ForwardJumpSequence.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T,class Op>
class ForwardJumpSequence {
    using Index = std::size_t;
    struct Shortcut {
        Index destination,last,steps;
        T aggregate;
    };

public:
    struct Walk {
        Index destination,steps;
        std::optional<Index> last_source;
        T aggregate;
    };

    ForwardJumpSequence(std::vector<Index> next,std::vector<T> label,Op op,T identity,
                        Index block_size = 0)
        : next_(std::move(next)),label_(std::move(label)),op_(std::move(op)),
          identity_(std::move(identity)),width_(block_size ? block_size : default_width(size())) {
        if (label_.size() != size()) throw std::invalid_argument("ForwardJumpSequence labels size");
        for (Index i = 0; i < size(); ++i) validate_edge(i,next_[i]);
        jump_.resize(size(),Shortcut{0,0,0,identity_});
        for (Index start = 0; start < size();) {
            const Index stop = start+std::min(size()-start,width_);
            rebuild(start,stop);
            start = stop;
        }
    }

    Index size() const { return next_.size(); }
    Index next(Index i) const { return next_.at(i); }
    decltype(auto) label(Index i) const { return label_.at(i); }

    void set(Index i,Index j,T value) {
        validate_edge(i,j);
        next_[i] = j;
        label_[i] = std::move(value);
        rebuild_block(i);
    }

    void set_next(Index i,Index j) {
        validate_edge(i,j);
        if (next_[i] == j) return;
        next_[i] = j;
        rebuild_block(i);
    }

    void set_label(Index i,T value) {
        label_.at(i) = std::move(value);
        rebuild_block(i);
    }

    Walk walk(Index start,std::uint64_t steps) const {
        validate_start(start);
        Walk answer{start,0,std::nullopt,identity_};
        while (steps && answer.destination != size()) {
            const auto& q = jump_[answer.destination];
            if (q.steps <= steps) {
                steps -= q.steps;
                append(answer,q);
            } else {
                // Once a full shortcut is too long, the walk ends in this block.
                for (std::uint64_t j = 0; j < steps; ++j) step(answer);
                break;
            }
        }
        return answer;
    }

    Walk exit(Index start,Index limit) const {
        validate_start(start);
        validate_start(limit);
        Walk answer{start,0,std::nullopt,identity_};
        while (answer.destination < limit) {
            const auto i = answer.destination;
            if (block_end(i) <= limit) append(answer,jump_[i]);
            else step(answer);
        }
        return answer;
    }

    template<class Pred>
    Walk max_prefix(Index start,Pred accept) const {
        validate_start(start);
        if (!std::invoke(accept,identity_)) throw std::invalid_argument("ForwardJumpSequence predicate identity");
        Walk answer{start,0,std::nullopt,identity_};
        while (answer.destination != size()) {
            const auto i = answer.destination;
            const auto& q = jump_[i];
            T next = std::invoke(op_,answer.aggregate,q.aggregate);
            if (std::invoke(accept,next)) {
                answer.aggregate = std::move(next);
                answer.destination = q.destination;
                answer.steps += q.steps;
                answer.last_source = q.last;
            } else {
                const auto stop = block_end(i);
                while (answer.destination < stop) {
                    const auto source = answer.destination;
                    next = std::invoke(op_,answer.aggregate,label_[source]);
                    if (!std::invoke(accept,next)) return answer;
                    answer.aggregate = std::move(next);
                    answer.destination = next_[source];
                    ++answer.steps;
                    answer.last_source = source;
                }
            }
        }
        return answer;
    }

private:
    std::vector<Index> next_;
    std::vector<T> label_;
    Op op_;
    T identity_;
    Index width_;
    std::vector<Shortcut> jump_;

    static Index default_width(Index n) {
        Index s = 1;
        while (s < n/s) ++s;
        return s;
    }

    Index block_end(Index i) const {
        const Index start = i-i%width_;
        return start+std::min(size()-start,width_);
    }

    void validate_edge(Index i,Index j) const {
        if (i >= size() || j <= i || j > size()) throw std::out_of_range("ForwardJumpSequence edge");
    }

    void validate_start(Index i) const {
        if (i > size()) throw std::out_of_range("ForwardJumpSequence position");
    }

    void rebuild(Index start,Index stop) {
        for (Index i = stop; i != start;) {
            --i;
            const Index j = next_[i];
            if (j >= stop) jump_[i] = {j,i,1,label_[i]};
            else {
                const auto& q = jump_[j];
                jump_[i] = {q.destination,q.last,q.steps+1,std::invoke(op_,label_[i],q.aggregate)};
            }
        }
    }

    void rebuild_block(Index i) { rebuild(i-i%width_,block_end(i)); }

    void step(Walk& out) const {
        const Index i = out.destination;
        out.aggregate = std::invoke(op_,out.aggregate,label_[i]);
        out.destination = next_[i];
        ++out.steps;
        out.last_source = i;
    }

    void append(Walk& out,const Shortcut& q) const {
        out.aggregate = std::invoke(op_,out.aggregate,q.aggregate);
        out.destination = q.destination;
        out.steps += q.steps;
        out.last_source = q.last;
    }
};

} // namespace eez::daily
