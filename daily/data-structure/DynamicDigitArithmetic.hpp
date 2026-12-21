#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicDigitArithmetic.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicDigitArithmetic.hpp.html
#include <algorithm>
#include <array>
#include <compare>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace eez::daily {

// Both operands have the same fixed length, least significant digit first.
class DynamicDigitArithmetic {
public:
    using Word = std::uint64_t;
    enum class Operation { add, subtract };
    struct Sum {
        Word hi = 0,lo = 0;
        friend bool operator==(Sum,Sum) = default;
        std::string decimal() const {
            std::array<std::uint32_t,4> words{std::uint32_t(lo),std::uint32_t(lo>>32),
                                             std::uint32_t(hi),std::uint32_t(hi>>32)};
            std::string s;
            bool more;
            do {
                Word rem = 0;
                more = false;
                for (auto i = words.size(); i--;) {
                    const auto v = (rem<<32)|words[i];
                    words[i] = std::uint32_t(v/10);
                    rem = v%10;
                    more |= words[i] != 0;
                }
                s.push_back(char('0'+rem));
            } while (more);
            std::reverse(s.begin(),s.end());
            return s;
        }
    };
    struct Slice {
        Sum digit_sum;
        std::size_t nonzero = 0;
        bool outgoing = false;
        friend bool operator==(Slice,Slice) = default;
    };

private:
    using Transfer = std::array<Slice,2>;
    using Node = std::array<Transfer,2>;
    Word radix_;
    std::size_t base_ = 1;
    std::vector<std::pair<Word,Word>> digits_;
    std::vector<Node> tree_;

    static unsigned id(Operation op) { return op == Operation::add ? 0 : 1; }
    static Transfer identity() { return {Slice{},Slice{{},0,true}}; }
    static Sum add(Sum a,Sum b) {
        const auto lo = a.lo+b.lo;
        return {a.hi+b.hi+(lo<a.lo),lo};
    }
    static Transfer then(const Transfer& a,const Transfer& b) {
        Transfer out;
        for (unsigned i = 0; i < 2; ++i) {
            const auto x = a[i],y = b[x.outgoing];
            out[i] = {add(x.digit_sum,y.digit_sum),x.nonzero+y.nonzero,y.outgoing};
        }
        return out;
    }
    void check_digit(Word x) const {
        if (x >= radix_) throw std::out_of_range("digit outside radix");
    }
    void bounds(std::size_t l,std::size_t r) const {
        if (l > r || r > size()) throw std::out_of_range("digit slice");
    }
    std::pair<Word,bool> single(Word a,Word b,Operation op,bool incoming) const {
        if (op == Operation::subtract) {
            bool borrow = a < b;
            auto digit = borrow ? radix_-(b-a) : a-b;
            if (incoming) {
                if (!digit) return {radix_-1,true};
                --digit;
            }
            return {digit,borrow};
        }
        const bool carry = a >= radix_-b;
        auto digit = carry ? a-(radix_-b) : a+b;
        if (incoming) {
            if (digit == radix_-1) return {0,true};
            ++digit;
        }
        return {digit,carry};
    }
    Node point(Word a,Word b) const {
        Node n;
        for (unsigned s = 0; s < 2; ++s) for (unsigned i = 0; i < 2; ++i) {
            const auto [v,out] = single(a,b,s ? Operation::subtract : Operation::add,i != 0);
            n[s][i] = {{0,v},std::size_t(v!=0),out};
        }
        return n;
    }
    void pull(std::size_t p) {
        for (unsigned s = 0; s < 2; ++s) tree_[p][s] = then(tree_[2*p][s],tree_[2*p+1][s]);
    }
    Slice range(std::size_t l,std::size_t r,unsigned s,bool incoming) const {
        Transfer a = identity(), b = identity();
        for (l += base_,r += base_; l < r; l /= 2,r /= 2) {
            if (l%2) a = then(a,tree_[l++][s]);
            if (r%2) b = then(tree_[--r][s],b);
        }
        return then(a,b)[incoming];
    }
    std::size_t pick(std::size_t p,std::size_t a,std::size_t b,std::size_t l,std::size_t r,
                     unsigned s,bool& incoming,std::size_t& k) const {
        if (b <= l || r <= a) return size();
        if (l <= a && b <= r) {
            const auto x = tree_[p][s][incoming];
            if (k >= x.nonzero) { k -= x.nonzero; incoming = x.outgoing; return size(); }
            if (b-a == 1) return a;
        }
        const auto m = a+(b-a)/2;
        const auto x = pick(2*p,a,m,l,r,s,incoming,k);
        return x == size() ? pick(2*p+1,m,b,l,r,s,incoming,k) : x;
    }

public:
    explicit DynamicDigitArithmetic(Word radix,std::span<const Word> left,std::span<const Word> right)
        : radix_(radix) {
        if (radix_ < 2 || left.size() != right.size()) throw std::invalid_argument("digit arithmetic shape");
        if (left.size() > std::numeric_limits<std::uint32_t>::max()) throw std::length_error("digit length");
        digits_.reserve(left.size());
        for (std::size_t i = 0; i < left.size(); ++i) {
            check_digit(left[i]);
            check_digit(right[i]);
            digits_.emplace_back(left[i],right[i]);
        }
        while (base_ < size()) {
            if (base_ > tree_.max_size()/4) throw std::length_error("digit arithmetic tree");
            base_ *= 2;
        }
        tree_.resize(2*base_,Node{identity(),identity()});
        for (std::size_t i = 0; i < size(); ++i)
            tree_[base_+i] = point(digits_[i].first,digits_[i].second);
        for (auto p = base_; p > 1;) pull(--p);
    }
    std::size_t size() const { return digits_.size(); }
    Word radix() const { return radix_; }

    void set(std::size_t i,Word a,Word b) {
        check_digit(a);
        check_digit(b);
        digits_.at(i) = {a,b};
        auto p = base_+i;
        tree_[p] = point(a,b);
        while ((p /= 2) != 0) pull(p);
    }
    void set_left(std::size_t i,Word x) { set(i,x,digits_.at(i).second); }
    void set_right(std::size_t i,Word x) { set(i,digits_.at(i).first,x); }

    Slice total(Operation op = Operation::add) const { return tree_[1][id(op)][0]; }
    Slice summarize(std::size_t l,std::size_t r,Operation op = Operation::add,bool incoming = false) const {
        bounds(l,r);
        return range(l,r,id(op),incoming);
    }
    Slice result_slice(std::size_t l,std::size_t r,Operation op = Operation::add) const {
        bounds(l,r);
        const auto s = id(op);
        return range(l,r,s,range(0,l,s,false).outgoing);
    }
    Word digit(std::size_t i,Operation op = Operation::add) const {
        const auto [a,b] = digits_.at(i);
        return single(a,b,op,range(0,i,id(op),false).outgoing).first;
    }
    std::optional<std::size_t> kth_nonzero(std::size_t l,std::size_t r,std::size_t k,
                                           Operation op = Operation::add) const {
        bounds(l,r);
        if (l == r) return std::nullopt;
        const auto s = id(op);
        bool incoming = range(0,l,s,false).outgoing;
        const auto i = pick(1,0,base_,l,r,s,incoming,k);
        if (i == size()) return std::nullopt;
        return i;
    }
    std::strong_ordering compare() const {
        const auto s = total(Operation::subtract);
        if (s.outgoing) return std::strong_ordering::less;
        return s.nonzero ? std::strong_ordering::greater : std::strong_ordering::equal;
    }
};

}  // namespace eez::daily
