#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/AncestorClosedKnapsack.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/AncestorClosedKnapsack.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct PrerequisiteItem { int parent; std::size_t weight; std::int64_t value; };
struct PrerequisiteSelection {
    std::size_t weight;
    std::int64_t value;
    std::vector<int> vertices;
};

class AncestorClosedKnapsack {
    using Size=std::size_t;
    using Val=std::int64_t;
    Size width_;
    std::vector<PrerequisiteItem> item_;
    std::vector<int> order_;
    std::vector<Size> after_;
    std::vector<std::optional<Val>> dp_;

    static Val add(Val a,Val b) {
        if ((b>0 && a>std::numeric_limits<Val>::max()-b) ||
            (b<0 && a<std::numeric_limits<Val>::min()-b))
            throw std::overflow_error("prerequisite value sum");
        return a+b;
    }
    auto& at(Size row,Size w) { return dp_[row*width_+w]; }
    const auto& at(Size row,Size w) const { return dp_[row*width_+w]; }
    void check(Size w) const { if (w>=width_) throw std::out_of_range("prerequisite capacity"); }

public:
    AncestorClosedKnapsack(std::span<const PrerequisiteItem> items,Size capacity)
        :width_(capacity+1),item_(items.begin(),items.end()) {
        if (!width_ || items.size()>static_cast<Size>(std::numeric_limits<int>::max()) ||
            items.size()+1>dp_.max_size()/width_) throw std::length_error("prerequisite table size");
        const int n=static_cast<int>(items.size());
        std::vector<std::vector<int>> child(n);
        std::vector<int> roots;
        for (int v=0;v<n;++v) {
            const int p=items[v].parent;
            if (p< -1 || p>=n) throw std::out_of_range("prerequisite parent");
            if (p==-1) roots.push_back(v); else child[p].push_back(v);
        }
        struct Frame { int v; Size i,row; };
        std::vector<Frame> stack;
        auto push=[&](int v) {
            stack.push_back({v,0,order_.size()});
            order_.push_back(v); after_.push_back(0);
        };
        for (int r:roots) {
            push(r);
            while (!stack.empty()) {
                auto& x=stack.back();
                if (x.i==child[x.v].size()) { after_[x.row]=order_.size(); stack.pop_back(); }
                else push(child[x.v][x.i++]);
            }
        }
        if (order_.size()!=items.size()) throw std::invalid_argument("cyclic prerequisites");
        dp_.resize((order_.size()+1)*width_);
        at(order_.size(),0)=0;
        for (Size i=order_.size();i-->0;) {
            const auto [p,w,v]=item_[order_[i]]; (void)p;
            for (Size j=0;j<width_;++j) {
                auto& dst=at(i,j);
                dst=at(after_[i],j);
                if (j>=w && at(i+1,j-w)) {
                    const Val take=add(v,*at(i+1,j-w));
                    if (!dst || take>*dst) dst=take;
                }
            }
        }
    }
    std::optional<Val> exact_value(Size weight) const { check(weight); return at(0,weight); }
    std::optional<PrerequisiteSelection> exact(Size weight) const {
        const auto opt=exact_value(weight);
        if (!opt) return std::nullopt;
        PrerequisiteSelection out{weight,*opt,{}};
        for (Size i=0;i<order_.size();) {
            if (at(after_[i],weight)==at(i,weight)) i=after_[i];
            else { out.vertices.push_back(order_[i]); weight-=item_[order_[i]].weight; ++i; }
        }
        return out;
    }
    PrerequisiteSelection best_at_most(Size capacity) const {
        check(capacity);
        Size best=0;
        for (Size w=1;w<=capacity;++w)
            if (at(0,w) && *at(0,w)>*at(0,best)) best=w;
        return *exact(best);
    }
};
}  // namespace eez::daily
