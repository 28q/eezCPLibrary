#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/LayeredHistogramIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/LayeredHistogramIndex.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <set>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace eez::daily {

class LayeredHistogramIndex {
    using U = std::uint64_t;
    using Height = std::uint32_t;
    using Len = std::uint32_t;

    struct Run {
        U count = 0;
        Len prefix = 0, suffix = 0, length = 0, begin = 0;
        void offer(Len candidate,Len start) {
            if (candidate > length || (candidate == length && start < begin)) {
                length = candidate;
                begin = start;
            }
        }
    };
    struct Summary {
        Len length = 0;
        std::vector<Run> runs;
        explicit Summary(unsigned k) : runs(k) {}
        void append(const Summary& b) {
            for (std::size_t i = 0; i < runs.size(); ++i) {
                auto& x = runs[i];
                const auto& y = b.runs[i];
                x.count += y.count+U(x.suffix)*y.prefix;
                x.offer(y.length,length+y.begin);
                x.offer(x.suffix+y.prefix,length-x.suffix);
                x.prefix = x.prefix == length ? length+y.prefix : x.prefix;
                x.suffix = y.suffix == b.length ? b.length+x.suffix : y.suffix;
            }
            length += b.length;
        }
    };

public:
    struct Interval { std::size_t l,r; };
    struct ThresholdResult { U count; std::optional<Interval> longest; };
    struct Rectangle { U area; std::size_t l,r; Height height; };

    explicit LayeredHistogramIndex(const std::vector<Height>& values,
            const std::vector<Height>& extra_heights = {},std::size_t block_size = 32) {
        if (!block_size) throw std::invalid_argument("LayeredHistogramIndex block size");
        if (values.size() > std::numeric_limits<Len>::max())
            throw std::length_error("LayeredHistogramIndex length");
        std::set<Height> registered{0};
        for (const auto* initial : {&values,&extra_heights})
            for (const auto h : *initial) {
                registered.insert(h);
                if (registered.size() > 65) throw std::invalid_argument("LayeredHistogramIndex levels");
            }
        levels_.assign(registered.begin(),registered.end());
        k_ = static_cast<unsigned>(levels_.size()-1);
        a_.reserve(values.size());
        for (const auto h : values) a_.push_back(code(h));
        width_ = std::min(block_size,std::max<std::size_t>(1,size()));
        const std::size_t blocks = size()/width_+(size()%width_ != 0);
        while (base_ < blocks) {
            if (base_ > tree_.max_size()/4) throw std::length_error("LayeredHistogramIndex tree");
            base_ *= 2;
        }
        tree_.reserve(2*base_);
        for (std::size_t i = 0; i < 2*base_; ++i) tree_.emplace_back(k_);
        for (std::size_t b = 0; b < blocks; ++b)
            tree_[base_+b].sum = build(edge(b),edge(b+1));
        for (auto p = base_-1; p; --p) pull(p);
    }

    std::size_t size() const { return a_.size(); }

    void clamp(std::size_t l,std::size_t r,Height low,Height high) {
        check(l,r);
        const auto a = code(low), b = code(high);
        if (low > high) throw std::invalid_argument("LayeredHistogramIndex clamp");
        if (l != r && (a != 0 || b != k_)) update(1,0,base_,l,r,a,b);
    }
    void chmin(std::size_t l,std::size_t r,Height high) { clamp(l,r,0,high); }
    void chmax(std::size_t l,std::size_t r,Height low) { clamp(l,r,low,levels_.back()); }
    void assign(std::size_t l,std::size_t r,Height h) { clamp(l,r,h,h); }

    ThresholdResult at_least(std::size_t l,std::size_t r,Height threshold) {
        check(l,r);
        if (l == r || threshold > levels_.back()) return {0,std::nullopt};
        if (!threshold) return {all_count(static_cast<Len>(r-l)),Interval{l,r}};
        const auto t = static_cast<std::size_t>(
            std::lower_bound(levels_.begin(),levels_.end(),threshold)-levels_.begin()-1);
        const auto s = query(l,r);
        const auto& x = s.runs[t];
        if (!x.length) return {0,std::nullopt};
        return {x.count,Interval{l+x.begin,l+x.begin+x.length}};
    }

    std::optional<Rectangle> largest_rectangle(std::size_t l,std::size_t r) {
        check(l,r);
        if (l == r) return std::nullopt;
        const auto s = query(l,r);
        std::optional<Rectangle> result;
        for (unsigned i = 0; i < k_; ++i) {
            const auto& x = s.runs[i];
            if (!x.length) continue;
            const auto height = levels_[i+1];
            const Rectangle candidate{U(height)*x.length,l+x.begin,l+x.begin+x.length,height};
            if (!result || candidate.area > result->area ||
                (candidate.area == result->area &&
                 std::tie(candidate.l,candidate.r,candidate.height) <
                 std::tie(result->l,result->r,result->height))) result = candidate;
        }
        return result;
    }

private:
    struct Node {
        explicit Node(unsigned k) : sum(k), high(k) {}
        Summary sum;
        unsigned low = 0,high;
    };
    std::vector<Height> levels_;
    std::vector<unsigned> a_;
    unsigned k_ = 0;
    std::size_t width_ = 1,base_ = 1;
    std::vector<Node> tree_;

    static U all_count(Len n) { return U(n)*(U(n)+1)/2; }

    void check(std::size_t l,std::size_t r) const {
        if (l > r || r > size()) throw std::out_of_range("LayeredHistogramIndex range");
    }
    unsigned code(Height h) const {
        const auto it = std::lower_bound(levels_.begin(),levels_.end(),h);
        if (it == levels_.end() || *it != h) throw std::out_of_range("LayeredHistogramIndex unregistered height");
        return static_cast<unsigned>(it-levels_.begin());
    }
    std::size_t edge(std::size_t block) const {
        return block > size()/width_ ? size() : block*width_;
    }

    Summary build(std::size_t start,std::size_t stop) const {
        Summary out(k_);
        out.length = static_cast<Len>(stop-start);
        for (unsigned t = 1; t <= k_; ++t) {
            auto& run = out.runs[t-1];
            for (auto i = start; i < stop; ++i) {
                if (a_[i] >= t) {
                    ++run.suffix;
                    const auto used = static_cast<Len>(i-start+1);
                    if (run.suffix == used) ++run.prefix;
                    run.count += run.suffix;
                    run.offer(run.suffix,used-run.suffix);
                } else run.suffix = 0;
            }
        }
        return out;
    }
    void pull(std::size_t p) {
        tree_[p].sum = tree_[2*p].sum;
        tree_[p].sum.append(tree_[2*p+1].sum);
    }
    void apply(std::size_t p,unsigned low,unsigned high) {
        auto& node = tree_[p];
        const auto len = node.sum.length;
        for (unsigned t = 0; t < low; ++t)
            node.sum.runs[t] = Run{all_count(len),len,len,len,0};
        for (unsigned t = high; t < k_; ++t) node.sum.runs[t] = {};
        node.low = std::clamp(node.low,low,high);
        node.high = std::clamp(node.high,low,high);
    }
    void push(std::size_t p,std::size_t start,std::size_t stop) {
        auto& node = tree_[p];
        if (node.low == 0 && node.high == k_) return;
        if (p < base_) {
            apply(2*p,node.low,node.high);
            apply(2*p+1,node.low,node.high);
        } else {
            for (auto i = start; i < stop; ++i)
                a_[i] = std::clamp(a_[i],node.low,node.high);
        }
        node.low = 0;
        node.high = k_;
    }
    void update(std::size_t p,std::size_t a,std::size_t b,std::size_t l,std::size_t r,
                unsigned low,unsigned high) {
        const auto start = edge(a),stop = edge(b);
        if (r <= start || stop <= l) return;
        if (l <= start && stop <= r) {
            apply(p,low,high);
            return;
        }
        push(p,start,stop);
        if (p >= base_) {
            for (auto i = std::max(l,start); i < std::min(r,stop); ++i)
                a_[i] = std::clamp(a_[i],low,high);
            tree_[p].sum = build(start,stop);
        } else {
            const auto m = a+(b-a)/2;
            update(2*p,a,m,l,r,low,high);
            update(2*p+1,m,b,l,r,low,high);
            pull(p);
        }
    }
    void visit(std::size_t p,std::size_t a,std::size_t b,std::size_t l,std::size_t r,Summary& out) {
        const auto start = edge(a),stop = edge(b);
        if (r <= start || stop <= l) return;
        if (l <= start && stop <= r) {
            out.append(tree_[p].sum);
            return;
        }
        push(p,start,stop);
        if (p >= base_) out.append(build(std::max(l,start),std::min(r,stop)));
        else {
            const auto m = a+(b-a)/2;
            visit(2*p,a,m,l,r,out);
            visit(2*p+1,m,b,l,r,out);
        }
    }
    Summary query(std::size_t l,std::size_t r) {
        Summary out(k_);
        visit(1,0,base_,l,r,out);
        return out;
    }
};

} // namespace eez::daily
