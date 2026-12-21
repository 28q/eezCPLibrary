#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RangeBitwiseStatistics.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeBitwiseStatistics.hpp.html
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <vector>

namespace eez::daily {

template<unsigned Width = 64>
class RangeBitwiseStatistics {
    static_assert(1 <= Width && Width <= 64);
public:
    using Word = std::uint64_t;
    using Count = std::uint32_t;
    static constexpr Word mask = std::numeric_limits<Word>::max()>>(64-Width);
    struct Sum {
        Word hi = 0,lo = 0;
        friend bool operator==(Sum,Sum) = default;
        std::string decimal() const {
            std::array<std::uint32_t,4> words{std::uint32_t(lo),std::uint32_t(lo>>32),
                                             std::uint32_t(hi),std::uint32_t(hi>>32)};
            std::string out;
            bool more;
            do {
                Word carry = 0;
                more = false;
                for (auto i = words.size(); i--;) {
                    const auto n = (carry<<32)|words[i];
                    words[i] = std::uint32_t(n/10);
                    carry = n%10;
                    more |= words[i] != 0;
                }
                out.push_back(char('0'+carry));
            } while (more);
            std::reverse(out.begin(),out.end());
            return out;
        }
    };
    struct Statistics {
        std::array<Count,Width> ones{};
        Sum sum;
        Word bit_or = 0,bit_and = mask;
        friend bool operator==(const Statistics&,const Statistics&) = default;
    };

private:
    struct Tag { Word keep=mask,flip=0; };
    using Counts = std::array<Count,Width>;
    struct Node { Counts counts{}; Tag pending; };
    std::size_t n_,base_ = 1;
    std::vector<Node> tree_;

    static Tag then(Tag a,Tag b) {
        return {a.keep&b.keep,(a.flip&b.keep)^b.flip};
    }
    static Count transformed(Count x,Count n,unsigned i,Tag t) {
        const bool flip = (t.flip>>i)&1;
        if (!((t.keep>>i)&1)) return flip ? n : 0;
        return flip ? n-x : x;
    }
    static void check_word(Word x) {
        if (x > mask) throw std::out_of_range("bitwise word width");
    }
    static void check_bit(unsigned bit) {
        if (bit >= Width) throw std::out_of_range("bitwise bit index");
    }
    void check(std::size_t l,std::size_t r) const {
        if (l > r || r > n_) throw std::out_of_range("bitwise range");
    }
    void pull(std::size_t p) {
        for (unsigned i = 0; i < Width; ++i)
            tree_[p].counts[i] = tree_[2*p].counts[i]+tree_[2*p+1].counts[i];
    }
    void apply(std::size_t p,std::size_t len,Tag t) {
        auto active = (mask^t.keep)|t.flip;
        while (active) {
            const auto i = unsigned(std::countr_zero(active));
            tree_[p].counts[i] = transformed(tree_[p].counts[i],Count(len),i,t);
            active &= active-1;
        }
        tree_[p].pending = then(tree_[p].pending,t);
    }
    void push(std::size_t p,std::size_t len) {
        const auto t = tree_[p].pending;
        if (t.keep == mask && t.flip == 0) return;
        apply(2*p,len/2,t);
        apply(2*p+1,len/2,t);
        tree_[p].pending = {};
    }
    void edit(std::size_t p,std::size_t a,std::size_t b,std::size_t l,std::size_t r,Tag t) {
        if (b <= l || r <= a) return;
        if (l <= a && b <= r) { apply(p,b-a,t); return; }
        push(p,b-a);
        const auto m = a+(b-a)/2;
        edit(2*p,a,m,l,r,t);
        edit(2*p+1,m,b,l,r,t);
        pull(p);
    }
    template<class Visit>
    void collect(std::size_t p,std::size_t a,std::size_t b,std::size_t l,std::size_t r,
                 Tag after,Visit& visit) const {
        if (b <= l || r <= a) return;
        if (l <= a && b <= r) { visit(tree_[p].counts,Count(b-a),after); return; }
        const auto next = then(tree_[p].pending,after);
        const auto m = a+(b-a)/2;
        collect(2*p,a,m,l,r,next,visit);
        collect(2*p+1,m,b,l,r,next,visit);
    }
    std::size_t select(std::size_t p,std::size_t a,std::size_t b,std::size_t l,std::size_t r,
                       unsigned bit,std::size_t& k,bool value,Tag after) const {
        if (b <= l || r <= a) return n_;
        if (l <= a && b <= r) {
            const auto ones = transformed(tree_[p].counts[bit],Count(b-a),bit,after);
            const auto count = value ? ones : b-a-ones;
            if (count <= k) { k -= count; return n_; }
            if (b-a == 1) return a;
        }
        const auto next = then(tree_[p].pending,after);
        const auto m = a+(b-a)/2;
        const auto x = select(2*p,a,m,l,r,bit,k,value,next);
        return x != n_ ? x : select(2*p+1,m,b,l,r,bit,k,value,next);
    }

public:
    explicit RangeBitwiseStatistics(std::span<const Word> values) : n_(values.size()) {
        if (n_ > std::numeric_limits<Count>::max()) throw std::length_error("bitwise array size");
        while (base_ < n_) {
            if (base_ > tree_.max_size()/4) throw std::length_error("bitwise tree size");
            base_ *= 2;
        }
        tree_.resize(2*base_);
        for (std::size_t i = 0; i < n_; ++i) {
            auto x = values[i];
            check_word(x);
            while (x) {
                tree_[base_+i].counts[std::countr_zero(x)] = 1;
                x &= x-1;
            }
        }
        for (auto i = base_; i > 1;) pull(--i);
    }
    std::size_t size() const { return n_; }

    // x -> (x & keep) ^ flip.
    void transform(std::size_t l,std::size_t r,Word keep,Word flip) {
        check(l,r);
        check_word(keep);
        check_word(flip);
        if (l != r) edit(1,0,base_,l,r,{keep,flip});
    }
    void range_and(std::size_t l,std::size_t r,Word x) { transform(l,r,x,0); }
    void range_or(std::size_t l,std::size_t r,Word x) { transform(l,r,mask^x,x); }
    void range_xor(std::size_t l,std::size_t r,Word x) { transform(l,r,mask,x); }
    void assign(std::size_t l,std::size_t r,Word x) { transform(l,r,0,x); }

    Statistics query(std::size_t l,std::size_t r) const {
        check(l,r);
        Statistics out;
        if (l == r) return out;
        auto visit = [&](const Counts& a,Count len,Tag t) {
            for (unsigned i = 0; i < Width; ++i) out.ones[i] += transformed(a[i],len,i,t);
        };
        collect(1,0,base_,l,r,{},visit);
        for (unsigned i = 0; i < Width; ++i) {
            const Word n = out.ones[i];
            if (n) out.bit_or |= Word{1}<<i;
            if (n != r-l) out.bit_and &= ~(Word{1}<<i);
            const auto low = n<<i;
            const auto sum = out.sum.lo+low;
            out.sum.hi += (i ? n>>(64-i) : 0)+(sum<out.sum.lo);
            out.sum.lo = sum;
        }
        return out;
    }
    Count count_bit(std::size_t l,std::size_t r,unsigned bit,bool value = true) const {
        check(l,r);
        check_bit(bit);
        if (l == r) return 0;
        Count sum = 0;
        auto visit = [&](const Counts& a,Count len,Tag t) { sum += transformed(a[bit],len,bit,t); };
        collect(1,0,base_,l,r,{},visit);
        return value ? sum : Count(r-l)-sum;
    }
    std::optional<std::size_t> kth_bit(std::size_t l,std::size_t r,unsigned bit,std::size_t k,
                                       bool value = true) const {
        check(l,r);
        check_bit(bit);
        if (l == r) return std::nullopt;
        const auto i = select(1,0,base_,l,r,bit,k,value,{});
        if (i == n_) return std::nullopt;
        return i;
    }
};

}  // namespace eez::daily
