#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicSubarrayBudget.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicSubarrayBudget.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class DynamicSubarrayBudget {
    using U = std::uint64_t;
    using Len = std::uint32_t;
    struct Entry {
        U count = 0;
        Len prefix = 0, suffix = 0, best = 0, begin = 0;
        void offer(Len length, Len start) {
            if (length > best || (length == best && start < begin)) {
                best = length;
                begin = start;
            }
        }
    };
    struct Summary {
        Len length = 0;
        unsigned total = 0;
        std::vector<Entry> budget;
        explicit Summary(unsigned cap) : budget(cap+1) {}
    };

public:
    struct Interval {
        std::size_t l, r;
    };
    struct Result {
        U count;
        std::optional<Interval> longest;
    };

    DynamicSubarrayBudget(std::vector<U> costs, unsigned cap, std::size_t block_size = 32)
        : a_(std::move(costs)), cap_(cap) {
        if (cap_ > 64 || !block_size) throw std::invalid_argument("DynamicSubarrayBudget settings");
        if (size() > std::numeric_limits<Len>::max()) throw std::length_error("DynamicSubarrayBudget size");
        width_ = std::min(block_size,std::max<std::size_t>(1,size()));
        const auto blocks = size()/width_ + (size()%width_ != 0);
        while (base_ < blocks) {
            if (base_ > tree_.max_size()/4) throw std::length_error("DynamicSubarrayBudget tree");
            base_ *= 2;
        }
        tree_.reserve(2*base_);
        for (std::size_t i = 0; i < 2*base_; ++i) tree_.emplace_back(cap_);
        for (std::size_t b = 0; b < blocks; ++b) tree_[base_+b] = build(edge(b),edge(b+1));
        for (auto p = base_-1; p; --p) pull(p);
    }

    std::size_t size() const { return a_.size(); }
    unsigned budget_cap() const { return cap_; }
    U get(std::size_t i) const { return a_.at(i); }

    void set(std::size_t i, U cost) {
        if (a_.at(i) == cost) return;
        const auto b = i/width_;
        a_[i] = cost;
        tree_[base_+b] = build(edge(b),edge(b+1));
        for (auto p = (base_+b)/2; p; p /= 2) pull(p);
    }

    Result query(std::size_t l, std::size_t r, unsigned budget) const {
        if (l > r || r > size()) throw std::out_of_range("DynamicSubarrayBudget range");
        if (budget > cap_) throw std::out_of_range("DynamicSubarrayBudget budget");
        if (l == r) return {0,std::nullopt};
        const auto first = l/width_ + (l%width_ != 0), last = r/width_;
        Summary summary(cap_);
        if (first >= last) summary = build(l,r);
        else {
            auto left = build(l,first*width_), right = build(last*width_,r);
            for (auto a = first+base_, b = last+base_; a < b; a /= 2, b /= 2) {
                if (a%2) left = join(left,tree_[a++]);
                if (b%2) right = join(tree_[--b],right);
            }
            summary = join(left,right);
        }
        const auto& x = summary.budget[budget];
        if (!x.best) return {x.count,std::nullopt};
        return {x.count,Interval{l+x.begin,l+x.begin+x.best}};
    }

private:
    std::vector<U> a_;
    unsigned cap_;
    std::size_t width_ = 1, base_ = 1;
    std::vector<Summary> tree_;

    std::size_t edge(std::size_t block) const {
        return block > size()/width_ ? size() : block*width_;
    }

    unsigned penalty(std::size_t i) const {
        return static_cast<unsigned>(std::min(a_[i],U{cap_+1}));
    }

    Summary build(std::size_t l,std::size_t r) const {
        Summary out(cap_);
        out.length = static_cast<Len>(r-l);
        for (std::size_t i = l; i < r && out.total <= cap_; ++i)
            out.total = std::min(cap_+1,out.total+penalty(i));
        for (unsigned k = 0; k <= cap_; ++k) {
            auto& x = out.budget[k];
            unsigned sum = 0;
            auto left = l;
            for (auto j = l; j < r; ++j) {
                sum += penalty(j);
                while (sum > k) sum -= penalty(left++);
                const auto len = static_cast<Len>(j+1-left);
                if (left == l) x.prefix = len;
                if (j+1 == r) x.suffix = len;
                x.count += len;
                x.offer(len,static_cast<Len>(left-l));
            }
        }
        return out;
    }

    Summary join(const Summary& a,const Summary& b) const {
        if (!a.length) return b;
        if (!b.length) return a;
        Summary out(cap_);
        out.length = a.length+b.length;
        out.total = std::min(cap_+1,a.total+b.total);
        for (unsigned k = 0; k <= cap_; ++k) {
            const auto& p = a.budget[k];
            const auto& q = b.budget[k];
            auto& x = out.budget[k];
            x.prefix = a.total > k ? p.prefix : a.length+b.budget[k-a.total].prefix;
            x.suffix = b.total > k ? q.suffix : b.length+a.budget[k-b.total].suffix;
            x.count = p.count+q.count;
            x.offer(p.best,p.begin);
            x.offer(q.best,a.length+q.begin);
            Len previous = 0;
            for (unsigned i = 0; i <= k; ++i) {
                const Len left = a.budget[i].suffix;
                const Len right = b.budget[k-i].prefix;
                // Suffix lengths 1..left all fit; their newly admitted count is left-previous.
                x.count += U(left-previous)*right;
                previous = left;
                if (left && right) x.offer(left+right,a.length-left);
            }
        }
        return out;
    }

    void pull(std::size_t p) { tree_[p] = join(tree_[2*p],tree_[2*p+1]); }
};

} // namespace eez::daily
