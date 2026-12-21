#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicPrefixAverage.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicPrefixAverage.hpp.html
#include <algorithm>
#include <compare>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class DynamicPrefixAverage {
    using I = std::int64_t;
    using U = std::uint64_t;
    using Len = std::uint32_t;
    struct Point { Len length; I sum; };
    struct Block {
        I sum = 0;
        std::vector<Point> lower,upper;
    };
    struct Product {
        U high,low;
        auto operator<=>(const Product&) const = default;
    };

public:
    struct Prefix {
        std::size_t end;    // Exclusive.
        I sum;
        Len length;
    };
    struct Extremes { Prefix minimum,maximum; };

    explicit DynamicPrefixAverage(std::vector<std::int32_t> values,std::size_t block_size = 0)
        : a_(std::move(values)), width_(block_size ? block_size : default_width(size())) {
        if (size() > std::numeric_limits<Len>::max()) throw std::length_error("DynamicPrefixAverage size");
        blocks_.resize(size()/width_+(size()%width_ != 0));
        for (std::size_t i = 0; i < blocks_.size(); ++i) rebuild(i);
    }

    std::size_t size() const { return a_.size(); }
    std::int32_t get(std::size_t i) const { return a_.at(i); }
    void set(std::size_t i,std::int32_t x) {
        if (a_.at(i) == x) return;
        a_[i] = x;
        rebuild(i/width_);
    }

    std::optional<Extremes> query(std::size_t l,std::size_t r,std::size_t min_length = 1) const {
        check(l,r,min_length);
        if (min_length > r-l) return std::nullopt;
        std::optional<Extremes> ans;
        const auto update = [&](const Prefix& p) {
            if (!ans) ans = Extremes{p,p};
            const auto below = compare(p.sum,p.length,ans->minimum.sum,ans->minimum.length);
            const auto above = compare(p.sum,p.length,ans->maximum.sum,ans->maximum.length);
            if (below < 0 || (below == 0 && p.end < ans->minimum.end)) ans->minimum = p;
            if (above > 0 || (above == 0 && p.end < ans->maximum.end)) ans->maximum = p;
            return false;
        };
        visit(l,r,min_length,[&](const Block& b,std::size_t i,I sum) {
            update(tangent<false>(b.lower,i,l,sum));
            update(tangent<true>(b.upper,i,l,sum));
            return false;
        },update);
        return ans;
    }

    std::optional<Prefix> first_at_least(std::size_t l,std::size_t r,I numerator,Len denominator,
                                         std::size_t min_length = 1) const {
        return first<true>(l,r,numerator,denominator,min_length);
    }

    std::optional<Prefix> first_at_most(std::size_t l,std::size_t r,I numerator,Len denominator,
                                        std::size_t min_length = 1) const {
        return first<false>(l,r,numerator,denominator,min_length);
    }

private:
    std::vector<std::int32_t> a_;
    std::size_t width_;
    std::vector<Block> blocks_;

    static std::size_t default_width(std::size_t n) {
        std::size_t s = 1;
        while (s < n/s) ++s;
        return s;
    }

    static U magnitude(I x) { return x < 0 ? U{0}-static_cast<U>(x) : static_cast<U>(x); }

    static Product multiply(U x,Len y) {
        const U a = (x & 0xffffffffULL)*y;
        const U b = (x >> 32)*y;
        const U low = a+(b << 32);
        return {(b >> 32)+(low < a),low};
    }

    static int compare(I a,Len b,I c,Len d) {
        if ((a < 0) != (c < 0)) return a < 0 ? -1 : 1;
        const auto x = multiply(magnitude(a),d),y = multiply(magnitude(c),b);
        if (x == y) return 0;
        return ((x < y) != (a < 0)) ? -1 : 1;
    }

    void check(std::size_t l,std::size_t r,std::size_t min_length) const {
        if (l > r || r > size()) throw std::out_of_range("DynamicPrefixAverage range");
        if (!min_length) throw std::invalid_argument("DynamicPrefixAverage minimum length");
    }

    template<bool Upper>
    static void add_point(std::vector<Point>& hull,Point p) {
        while (hull.size() >= 2) {
            const auto a = hull[hull.size()-2],b = hull.back();
            const auto q = compare(b.sum-a.sum,b.length-a.length,p.sum-b.sum,p.length-b.length);
            if (Upper ? q > 0 : q < 0) break;
            hull.pop_back();
        }
        hull.push_back(p);
    }

    void rebuild(std::size_t b) {
        const auto start = b*width_,len = std::min(size()-start,width_);
        auto& block = blocks_[b];
        block.lower.clear();
        block.upper.clear();
        block.lower.reserve(len);
        block.upper.reserve(len);
        I sum = 0;
        for (std::size_t i = 0; i < len; ++i) {
            sum += a_[start+i];
            const Point p{static_cast<Len>(i+1),sum};
            add_point<false>(block.lower,p);
            add_point<true>(block.upper,p);
        }
        block.sum = sum;
    }

    template<bool Upper>
    static Prefix tangent(const std::vector<Point>& hull,std::size_t i,std::size_t l,I sum) {
        const auto make = [&](Point p) {
            return Prefix{i+p.length,sum+p.sum,static_cast<Len>(i-l+p.length)};
        };
        std::size_t low = 0,high = hull.size()-1;
        while (low < high) {
            const auto m = low+(high-low)/2;
            const auto a = make(hull[m]),b = make(hull[m+1]);
            const auto q = compare(a.sum,a.length,b.sum,b.length);
            if (Upper ? q < 0 : q > 0) low = m+1;
            else high = m;
        }
        return make(hull[low]);
    }

    template<class Full,class Partial>
    void visit(std::size_t l,std::size_t r,std::size_t min_length,Full full,Partial partial) const {
        I sum = 0;
        std::size_t i = l;
        while (i < r) {
            const auto b = i/width_,start = b*width_,end = start+std::min(width_,size()-start);
            const auto stop = std::min(r,end);
            if (i == start && stop == end) {
                if (end-l < min_length ||
                    (i-l+1 >= min_length && !full(blocks_[b],i,sum))) {
                    sum += blocks_[b].sum;
                    i = stop;
                    continue;
                }
            }
            while (i < stop) {
                sum += a_[i++];
                if (i-l >= min_length && partial(Prefix{i,sum,static_cast<Len>(i-l)})) return;
            }
        }
    }

    template<bool AtLeast>
    std::optional<Prefix> first(std::size_t l,std::size_t r,I numerator,Len denominator,
                                std::size_t min_length) const {
        check(l,r,min_length);
        if (!denominator) throw std::invalid_argument("DynamicPrefixAverage denominator");
        if (min_length > r-l) return std::nullopt;
        std::optional<Prefix> answer;
        const auto accepts = [&](Prefix p) {
            const auto q = compare(p.sum,p.length,numerator,denominator);
            return AtLeast ? q >= 0 : q <= 0;
        };
        visit(l,r,min_length,[&](const Block& b,std::size_t i,I sum) {
            if constexpr (AtLeast) return accepts(tangent<true>(b.upper,i,l,sum));
            else return accepts(tangent<false>(b.lower,i,l,sum));
        },[&](Prefix p) {
            if (!accepts(p)) return false;
            answer = p;
            return true;
        });
        return answer;
    }
};

} // namespace eez::daily
