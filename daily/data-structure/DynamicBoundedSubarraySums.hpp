#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicBoundedSubarraySums.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicBoundedSubarraySums.hpp.html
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
#include <tuple>
#include <vector>

namespace eez::daily {

class DynamicBoundedSubarraySums {
public:
    using Value = std::int64_t;
    struct Sum {
        // Signed 128-bit value represented by two unsigned two's-complement limbs.
        std::uint64_t hi = 0,lo = 0;
        static constexpr auto sign = std::uint64_t{1}<<63;
        static Sum from(Value x) { return {x < 0 ? std::uint64_t(-1) : 0,std::uint64_t(x)}; }
        friend Sum operator+(Sum a,Sum b) {
            const auto low = a.lo+b.lo;
            return {a.hi+b.hi+(low<a.lo),low};
        }
        friend bool operator==(Sum,Sum) = default;
        friend std::strong_ordering operator<=>(Sum a,Sum b) {
            if (a.hi != b.hi) return (a.hi^sign) <=> (b.hi^sign);
            return a.lo <=> b.lo;
        }
        std::string decimal() const {
            const bool negative = (hi&sign) != 0;
            const auto l = negative ? std::uint64_t{0}-lo : lo;
            const auto h = negative ? ~hi+(l==0) : hi;
            std::array<std::uint32_t,4> digits{std::uint32_t(l),std::uint32_t(l>>32),
                                               std::uint32_t(h),std::uint32_t(h>>32)};
            std::string out;
            bool more;
            do {
                std::uint64_t carry = 0;
                more = false;
                for (auto i = digits.size(); i--;) {
                    const auto v = (carry<<32)|digits[i];
                    digits[i] = std::uint32_t(v/10);
                    carry = v%10;
                    more |= digits[i] != 0;
                }
                out.push_back(char('0'+carry));
            } while (more);
            if (negative) out.push_back('-');
            std::reverse(out.begin(),out.end());
            return out;
        }
        std::optional<Value> as_int64() const {
            if (!hi && lo < sign) return Value(lo);
            if (hi == std::uint64_t(-1) && lo >= sign)
                return std::numeric_limits<Value>::min()+Value(lo-sign);
            return std::nullopt;
        }
    };
    struct Witness {
        Sum sum;
        std::size_t left,right;
        friend bool operator==(const Witness&,const Witness&) = default;
    };
    struct Result {
        std::optional<Witness> minimum,maximum;
        friend bool operator==(const Result&,const Result&) = default;
    };

private:
    struct Node {
        std::size_t left = 0,right = 0;
        std::vector<Sum> prefix,suffix;
        Result best;
    };
    std::size_t n_,lo_,hi_,base_ = 1;
    std::vector<Node> tree_;

    static void take(std::optional<Witness>& out,Witness x,bool max) {
        if (!out || (max ? x.sum > out->sum : x.sum < out->sum) ||
            (x.sum == out->sum && std::tie(x.left,x.right) < std::tie(out->left,out->right))) out=x;
    }
    Node single(std::size_t i,Value x) const {
        const auto y = Sum::from(x);
        const Witness w{y,i,i+1};
        return {i,i+1,{y},{y},lo_ == 1 ? Result{w,w} : Result{}};
    }
    Node join(const Node& a,const Node& b) const {
        if (a.left == a.right) return b;
        if (b.left == b.right) return a;
        Node s{a.left,b.right,{},{},a.best};
        if (b.best.minimum) take(s.best.minimum,*b.best.minimum,false);
        if (b.best.maximum) take(s.best.maximum,*b.best.maximum,true);
        const auto na=a.right-a.left, nb=b.right-b.left, k=std::min(hi_,s.right-s.left);
        s.prefix.reserve(k);
        s.suffix.reserve(k);
        for (std::size_t i = 1; i <= k; ++i) {
            s.prefix.push_back(i <= na ? a.prefix[i-1] : a.prefix.back()+b.prefix[i-na-1]);
            s.suffix.push_back(i <= nb ? b.suffix[i-1] : a.suffix[i-nb-1]+b.suffix.back());
        }
        if (hi_ < 2 || s.right-s.left < lo_) return s;
        std::vector<std::size_t> mins,maxs;
        mins.reserve(b.prefix.size());
        maxs.reserve(b.prefix.size());
        std::size_t ml=0,mh=0,j=1;
        for (auto i = std::min(hi_-1,a.suffix.size()); i; --i) {
            const auto l = lo_ > i ? lo_-i : 1;
            const auto r = std::min(hi_-i,b.prefix.size());
            while (j <= r) {
                const auto x = b.prefix[j-1];
                while (mins.size() > ml && b.prefix[mins.back()-1] > x) mins.pop_back();
                while (maxs.size() > mh && b.prefix[maxs.back()-1] < x) maxs.pop_back();
                mins.push_back(j);
                maxs.push_back(j++);
            }
            while (ml < mins.size() && mins[ml] < l) ++ml;
            while (mh < maxs.size() && maxs[mh] < l) ++mh;
            const auto x = a.suffix[i-1];
            if (ml < mins.size()) take(s.best.minimum,{x+b.prefix[mins[ml]-1],a.right-i,b.left+mins[ml]},false);
            if (mh < maxs.size()) take(s.best.maximum,{x+b.prefix[maxs[mh]-1],a.right-i,b.left+maxs[mh]},true);
        }
        return s;
    }

public:
    explicit DynamicBoundedSubarraySums(std::span<const Value> a,std::size_t min_len,std::size_t max_len)
        : n_(a.size()),lo_(min_len),hi_(std::min(max_len,a.size())) {
        if (!min_len || min_len > max_len) throw std::invalid_argument("bounded subarray lengths");
        if (n_ > std::numeric_limits<std::uint32_t>::max())
            throw std::length_error("bounded subarray size");
        while (base_ < n_) {
            if (base_ > tree_.max_size()/4) throw std::length_error("bounded subarray tree");
            base_ *= 2;
        }
        tree_.resize(2*base_);
        for (std::size_t i = 0; i < n_; ++i) tree_[base_+i] = single(i,a[i]);
        for (auto i = base_; i > 1;) { --i; tree_[i] = join(tree_[2*i],tree_[2*i+1]); }
    }
    std::size_t size() const { return n_; }
    void set(std::size_t i,Value x) {
        if (i >= n_) throw std::out_of_range("bounded subarray point");
        auto p = base_+i;
        tree_[p] = single(i,x);
        while ((p /= 2) != 0) tree_[p] = join(tree_[2*p],tree_[2*p+1]);
    }
    Result query(std::size_t l,std::size_t r) const {
        if (l > r || r > n_) throw std::out_of_range("bounded subarray range");
        if (r-l < lo_) return {};
        Node a,b;
        for (l += base_,r += base_; l < r; l /= 2,r /= 2) {
            if (l%2) a = join(a,tree_[l++]);
            if (r%2) b = join(tree_[--r],b);
        }
        return join(a,b).best;
    }
};

}  // namespace eez::daily
