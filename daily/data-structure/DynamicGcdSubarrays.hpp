#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicGcdSubarrays.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicGcdSubarrays.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Nonempty subarrays whose GCD equals one fixed target.
class DynamicGcdSubarrays {
public:
    using Value=std::uint64_t;
    struct Stats { std::uint64_t count=0; std::size_t longest=0; bool operator==(const Stats&) const=default; };
private:
    struct Bucket { Value gcd; std::size_t count; };
    struct Node {
        std::vector<Bucket> pre,suf;
        bool all=true;
        Value whole=0;
        Stats stats{};
    };
    Value target_;
    std::size_t n_,base_=1;
    std::vector<Node> tree_;

    static void push(std::vector<Bucket>& runs,Value x,std::size_t count) {
        if (!runs.empty() && runs.back().gcd==x) runs.back().count+=count;
        else runs.push_back({x,count});
    }
    Node leaf(Value x) const {
        Node out;
        if (target_?x%target_!=0:x!=0) { out.all=false; return out; }
        const Value v=target_?x/target_:0;
        out.pre.push_back({v,1});
        out.suf.push_back({v,1});
        out.whole=v;
        if (v==wanted()) out.stats={1,1};
        return out;
    }
    Value wanted() const { return target_?1:0; }

    Node merge(const Node& a,const Node& b) const {
        Node out;
        out.stats={a.stats.count+b.stats.count,std::max(a.stats.longest,b.stats.longest)};
        std::size_t x=0;
        for (const auto& left:a.suf) {
            x+=left.count;
            std::size_t y=0;
            for (const auto& right:b.pre) {
                y+=right.count;
                if (std::gcd(left.gcd,right.gcd)!=wanted()) continue;
                out.stats.count+=std::uint64_t(left.count)*right.count;
                out.stats.longest=std::max(out.stats.longest,x+y);
            }
        }
        out.all=a.all && b.all;
        if (out.all) out.whole=std::gcd(a.whole,b.whole);
        out.pre=a.pre;
        out.suf=b.suf;
        if (a.all)
            for (const auto& e:b.pre) push(out.pre,std::gcd(a.whole,e.gcd),e.count);
        if (b.all)
            for (const auto& e:a.suf) push(out.suf,std::gcd(b.whole,e.gcd),e.count);
        return out;
    }
public:
    explicit DynamicGcdSubarrays(std::span<const Value> values,Value target)
        :target_(target),n_(values.size()) {
        // n(n+1)/2 is then always representable in uint64_t.
        if (n_>std::numeric_limits<std::uint32_t>::max()) throw std::length_error("GCD array length");
        while (base_<n_) {
            if (base_>tree_.max_size()/2) throw std::length_error("GCD array length");
            base_*=2;
        }
        if (base_>tree_.max_size()/2) throw std::length_error("GCD array length");
        tree_.resize(base_*2);
        for (std::size_t i=0;i<n_;++i) tree_[base_+i]=leaf(values[i]);
        for (auto p=base_;--p;) tree_[p]=merge(tree_[2*p],tree_[2*p+1]);
    }
    std::size_t size() const { return n_; }
    Stats all() const { return tree_[1].stats; }
    void set(std::size_t i,Value x) {
        if (i>=n_) throw std::out_of_range("GCD array position");
        auto p=base_+i;
        tree_[p]=leaf(x);
        while ((p/=2)!=0) tree_[p]=merge(tree_[2*p],tree_[2*p+1]);
    }
    Stats query(std::size_t l,std::size_t r) const {
        if (l>r || r>n_) throw std::out_of_range("GCD array range");
        Node left,right;
        for (l+=base_,r+=base_;l<r;l/=2,r/=2) {
            if (l%2) left=merge(left,tree_[l++]);
            if (r%2) right=merge(tree_[--r],right);
        }
        return merge(left,right).stats;
    }
};

} // namespace eez::daily
