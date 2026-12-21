#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicRangePresenceBitmap.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicRangePresenceBitmap.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class DynamicRangePresenceBitmap {
public:
    using Value = std::int64_t;

private:
    using Word = std::uint64_t;
    static Word mask(std::size_t k) { return k == 64 ? ~Word{0} : (Word{1}<<k)-1; }
    static Word bit(std::size_t i) { return Word{1}<<(i%64); }

public:
    class Snapshot {
        friend DynamicRangePresenceBitmap;
        std::size_t universe_;
        std::vector<Word> words_;
        std::vector<std::size_t> before_;
        Snapshot(std::size_t u,std::vector<Word> words)
            : universe_(u),words_(std::move(words)),before_(words_.size()+1) {
            for (std::size_t i = 0; i < words_.size(); ++i)
                before_[i+1] = before_[i]+std::popcount(words_[i]);
        }
        std::size_t edge(std::size_t w) const { return w >= words_.size() ? universe_ : 64*w; }
        std::optional<std::size_t> select(std::size_t k,bool present) const {
            const auto prefix = [&](std::size_t w) {
                return present ? before_[w] : edge(w)-before_[w];
            };
            if (k >= prefix(words_.size())) return std::nullopt;
            std::size_t l = 0,r = words_.size();
            while (r-l > 1) {
                const auto m = l+(r-l)/2;
                if (prefix(m) <= k) l = m;
                else r = m;
            }
            auto w = present ? words_[l] : (~words_[l] & mask(edge(l+1)-edge(l)));
            for (k -= prefix(l); k; --k) w &= w-1;
            return 64*l+std::countr_zero(w);
        }

    public:
        std::size_t universe() const { return universe_; }
        bool contains(std::size_t x) const { return x < universe_ && (words_[x/64]&bit(x)); }
        std::size_t rank_present(std::size_t r) const {
            if (r > universe_) throw std::out_of_range("presence value range");
            const auto i = r/64;
            return before_[i] + (r%64 ? std::popcount(words_[i]&mask(r%64)) : 0);
        }
        std::size_t count_present(std::size_t l,std::size_t r) const {
            if (l > r) throw std::out_of_range("presence value range");
            return rank_present(r)-rank_present(l);
        }
        std::size_t count_missing(std::size_t l,std::size_t r) const {
            return (r-l)-count_present(l,r);
        }
        std::optional<std::size_t> kth_present(std::size_t k) const { return select(k,true); }
        std::optional<std::size_t> kth_missing(std::size_t k) const { return select(k,false); }
        std::size_t mex() const { return kth_missing(0).value_or(universe_); }
    };

private:
    std::vector<Value> a_;
    std::size_t universe_,width_,blocks_,words_,base_ = 1;
    std::vector<std::map<std::size_t,std::size_t>> counts_;
    std::vector<Word> tree_;

    bool tracked(Value x) const { return x >= 0 && std::uint64_t(x) < universe_; }
    std::size_t end(std::size_t b) const {
        const auto l = b*width_;
        return l+std::min(width_,size()-l);
    }
    void write_word(std::size_t block,std::size_t x,bool on) {
        auto p = base_+block;
        const auto w = x/64;
        if (on) tree_[p*words_+w] |= bit(x);
        else tree_[p*words_+w] &= ~bit(x);
        while ((p /= 2) != 0) {
            const auto updated = tree_[(2*p)*words_+w] | tree_[(2*p+1)*words_+w];
            if (updated == tree_[p*words_+w]) break;
            tree_[p*words_+w] = updated;
        }
    }
    struct Pieces { std::vector<std::size_t> tree_nodes,fringe; };
    Pieces partition(std::size_t l,std::size_t r) const {
        if (l > r || r > size()) throw std::out_of_range("presence position range");
        Pieces p;
        const auto scan = [&](std::size_t x,std::size_t y) {
            for (; x < y; ++x) if (tracked(a_[x])) p.fringe.push_back(std::size_t(a_[x]));
        };
        const auto a = l/width_+(l%width_ != 0), b = r == size() ? blocks_ : r/width_;
        if (a >= b) scan(l,r);
        else {
            scan(l,a*width_);
            scan(end(b-1),r);
            for (auto x = base_+a,y = base_+b; x < y; x /= 2,y /= 2) {
                if (x%2) p.tree_nodes.push_back(x++);
                if (y%2) p.tree_nodes.push_back(--y);
            }
        }
        return p;
    }

public:
    explicit DynamicRangePresenceBitmap(std::vector<Value> values,std::size_t universe,
                                        std::size_t block_width = 256)
        : a_(std::move(values)),universe_(universe),width_(block_width) {
        if (!width_) throw std::invalid_argument("presence block width");
        if (size() > std::numeric_limits<std::uint32_t>::max() ||
            universe_ > std::numeric_limits<std::uint32_t>::max())
            throw std::length_error("presence bitmap size");
        blocks_ = size()/width_ + (size()%width_ != 0);
        words_ = universe_/64 + (universe_%64 != 0);
        while (base_ < blocks_) {
            if (base_ > std::numeric_limits<std::size_t>::max()/4)
                throw std::length_error("presence bitmap tree");
            base_ *= 2;
        }
        if (words_ && 2*base_ > tree_.max_size()/words_)
            throw std::length_error("presence bitmap tree");
        tree_.resize(2*base_*words_);
        counts_.resize(blocks_);
        for (std::size_t i = 0; i < size(); ++i) if (tracked(a_[i])) {
            const auto b=i/width_,x=std::size_t(a_[i]);
            ++counts_[b][x];
            tree_[(base_+b)*words_+x/64] |= bit(x);
        }
        for (auto i = base_; i > 1;) {
            --i;
            for (std::size_t w = 0; w < words_; ++w)
                tree_[i*words_+w] = tree_[2*i*words_+w] | tree_[(2*i+1)*words_+w];
        }
    }

    std::size_t size() const { return a_.size(); }
    std::size_t universe() const { return universe_; }
    Value get(std::size_t i) const { return a_.at(i); }
    void set(std::size_t i,Value value) {
        auto& old = a_.at(i);
        if (old == value) return;
        const auto b = i/width_;
        auto& counts = counts_[b];
        if (tracked(value)) {
            const auto x = std::size_t(value);
            if (++counts[x] == 1) write_word(b,x,true);
        }
        if (tracked(old)) {
            const auto x = std::size_t(old);
            const auto it = counts.find(x);
            if (--it->second == 0) { counts.erase(it); write_word(b,x,false); }
        }
        old = value;
    }

    bool contains(std::size_t l,std::size_t r,std::size_t x) const {
        const auto p = partition(l,r);
        if (x >= universe_) return false;
        for (auto n : p.tree_nodes) if (tree_[n*words_+x/64]&bit(x)) return true;
        return std::find(p.fringe.begin(),p.fringe.end(),x) != p.fringe.end();
    }
    Snapshot snapshot(std::size_t l,std::size_t r) const {
        const auto p = partition(l,r);
        std::vector<Word> w(words_);
        for (auto n : p.tree_nodes)
            for (std::size_t j = 0; j < words_; ++j) w[j] |= tree_[n*words_+j];
        for (auto x : p.fringe) w[x/64] |= bit(x);
        return Snapshot(universe_,std::move(w));
    }
    std::size_t mex(std::size_t l,std::size_t r) const {
        auto p = partition(l,r);
        std::sort(p.fringe.begin(),p.fringe.end());
        auto i = p.fringe.begin();
        for (std::size_t w = 0; w < words_; ++w) {
            Word present = 0;
            for (auto n : p.tree_nodes) present |= tree_[n*words_+w];
            while (i != p.fringe.end() && *i/64 == w) present |= bit(*i++);
            const auto absent = ~present & mask(std::min(std::size_t{64},universe_-64*w));
            if (absent) return 64*w+std::countr_zero(absent);
        }
        return universe_;
    }
};

}  // namespace eez::daily
