#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicArithmeticSubarrays.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicArithmeticSubarrays.hpp.html
#include "SegmentTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Point replacement; count and find the longest nonempty arithmetic
// subarrays wholly contained in a half-open query interval.
class DynamicArithmeticSubarrays {
public:
    using Value=std::int64_t;
    struct Stats {
        std::uint64_t count=0;
        std::optional<std::pair<std::size_t,std::size_t>> longest;
        bool operator==(const Stats&) const=default;
    };
private:
    using N=std::uint32_t;
    struct Difference {
        std::uint64_t magnitude=0;
        bool negative=false;
        bool operator==(const Difference&) const=default;
    };
    static Difference difference(Value after,Value before) {
        const auto a=std::uint64_t(after),b=std::uint64_t(before);
        // Magnitude can exceed INT64_MAX. Distinct opposite signs must
        // not collide even if their unsigned low words are equal.
        return after<before?Difference{b-a,true}:Difference{a-b,false};
    }
    struct Summary {
        Difference first,last;
        std::uint64_t count=0;
        N len=0,pre=0,suf=0,best=0,pos=0;
        void consider(N length,N start) {
            if (length>best || (length==best && start<pos)) { best=length; pos=start; }
        }
    };
    struct Join {
        Summary operator()(const Summary& a,const Summary& b) const {
            if (!a.len) return b;
            if (!b.len) return a;
            Summary c{a.first,b.last,a.count+b.count,a.len+b.len,a.pre,b.suf,a.best,a.pos};
            c.consider(b.best,a.len+b.pos);
            if (a.last==b.first) {
                c.count+=std::uint64_t(a.suf)*b.pre;
                if (a.pre==a.len) c.pre+=b.pre;
                if (b.suf==b.len) c.suf+=a.suf;
                c.consider(a.suf+b.pre,a.len-a.suf);
            }
            return c;
        }
    };
    static Summary leaf(Value a,Value b) {
        auto x=difference(b,a);
        return {x,x,1,1,1,1,1,0};
    }
    static std::vector<Value> initial(std::span<const Value> a) {
        if (a.size()>std::numeric_limits<N>::max()) throw std::length_error("arithmetic subarray length");
        return {a.begin(),a.end()};
    }
    static std::vector<Summary> make(std::span<const Value> a) {
        std::vector<Summary> d;
        if (a.size()>1) d.reserve(a.size()-1);
        for (std::size_t i=1;i<a.size();++i) d.push_back(leaf(a[i-1],a[i]));
        return d;
    }
    static Stats stats(const Summary& d,std::size_t l,std::size_t size) {
        if (!size) return {};
        auto i=l+d.pos;
        return {d.count+size,std::pair{i,i+d.best+1}};
    }
    std::vector<Value> values_;
    SegmentTree<Summary,Join> tree_;
public:
    explicit DynamicArithmeticSubarrays(std::span<const Value> a)
        :values_(initial(a)),tree_(make(values_),Summary{},Join{}) {}
    std::size_t size() const { return values_.size(); }
    Value get(std::size_t i) const { return values_.at(i); }
    void set(std::size_t i,Value x) {
        auto& v=values_.at(i);
        if (v==x) return;
        v=x;
        if (i) tree_.set(i-1,leaf(values_[i-1],x));
        if (i+1<size()) tree_.set(i,leaf(x,values_[i+1]));
    }
    Stats all() const { return stats(tree_.all_fold(),0,size()); }
    Stats query(std::size_t l,std::size_t r) const {
        if (l>r || r>size()) throw std::out_of_range("arithmetic subarray range");
        if (l==r) return {};
        return stats(tree_.fold(l,r-1),l,r-l);
    }
};

} // namespace eez::daily
