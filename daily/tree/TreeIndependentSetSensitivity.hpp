#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeIndependentSetSensitivity.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/TreeIndependentSetSensitivity.hpp.html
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
struct TreeIndependentSet { std::int64_t weight; std::vector<int> vertices; };

class TreeIndependentSetSensitivity {
    using Val=std::int64_t;
    std::vector<int> root_,parent_,order_;
    std::vector<Val> down0_,down1_,all0_,all1_;
    Val total_=0;
    static Val add(Val a,Val b) {
        if ((b>0 && a>std::numeric_limits<Val>::max()-b) ||
            (b<0 && a<std::numeric_limits<Val>::min()-b)) throw std::overflow_error("independent set weight");
        return a+b;
    }
    void check(int v) const {
        if (v<0 || static_cast<std::size_t>(v)>=root_.size()) throw std::out_of_range("independent set vertex");
    }
    Val fresh_best(int v) const { return std::max(down0_[v],down1_[v]); }
    std::pair<Val,Val> without_child(int p,int v) const {
        return {all0_[p]-fresh_best(v),all1_[p]-down0_[v]};
    }
public:
    TreeIndependentSetSensitivity(std::span<const Val> weight,std::span<const std::pair<int,int>> edges) {
        if (weight.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()))
            throw std::length_error("independent set vertices");
        const int n=static_cast<int>(weight.size());
        root_.assign(n,-1); parent_.assign(n,-1);
        std::vector<std::vector<int>> g(n);
        for (auto [u,v]:edges) { check(u); check(v); g[u].push_back(v); g[v].push_back(u); }
        for (int r=0;r<n;++r) if (root_[r]==-1) {
            std::size_t start=order_.size();
            root_[r]=r; order_.push_back(r);
            for (auto i=start;i<order_.size();++i) {
                const int v=order_[i];
                for (int w:g[v]) if (w!=parent_[v]) {
                    if (root_[w]!=-1) throw std::invalid_argument("expected an independent-set forest");
                    root_[w]=r; parent_[w]=v; order_.push_back(w);
                }
            }
        }
        down0_.assign(n,0); down1_.assign(weight.begin(),weight.end());
        for (std::size_t i=order_.size();i-->0;) {
            const int v=order_[i],p=parent_[v];
            if (p==-1) total_=add(total_,fresh_best(v));
            else { down0_[p]=add(down0_[p],fresh_best(v)); down1_[p]=add(down1_[p],down0_[v]); }
        }
        all0_=down0_; all1_=down1_;
        for (int v:order_) if (parent_[v]!=-1) {
            const auto [a,b]=without_child(parent_[v],v);
            all0_[v]=add(down0_[v],std::max(a,b)); all1_[v]=add(down1_[v],a);
        }
    }
    Val optimum() const { return total_; }
    Val pinned_value(int v,bool included) const {
        check(v);
        return add(total_-fresh_best(root_[v]),included ? all1_[v] : all0_[v]);
    }
    TreeIndependentSet witness(std::optional<std::pair<int,bool>> pin=std::nullopt) const {
        std::vector<int> placed(root_.size(),-1);
        TreeIndependentSet out{total_,{}};
        if (pin) {
            auto [v,choose]=*pin;
            out.weight=pinned_value(v,choose);
            while (true) {
                placed[v]=int(choose);
                const int p=parent_[v];
                if (p==-1) break;
                const auto [a,b]=without_child(p,v);
                choose=!choose && b>a;
                v=p;
            }
        }
        for (int v:order_) {
            const int p=parent_[v];
            if (placed[v]<0) placed[v]=int((p==-1 || !placed[p]) && down1_[v]>down0_[v]);
            if (placed[v]) out.vertices.push_back(v);
        }
        return out;
    }
};
}  // namespace eez::daily
