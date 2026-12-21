#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/ProximityKnapsack.hpp
// https://28q.github.io/eezCPLibrary/fast/optimization/ProximityKnapsack.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast::bounded_knapsack {

struct Item { int weight; long long value,limit; };
struct Solution { __int128_t value; std::vector<long long> take; };

namespace detail {
using Wide = __int128_t;
constexpr Wide absent = -(Wide(1)<<126);
struct Piece { int id; long long count; Wide gain; };
struct Group { int weight; std::vector<Piece> pieces; };
using Groups = std::vector<Group>;

inline std::vector<Wide> costs(const Groups& g,int l,int r,int cap) {
    std::vector<Wide> a(cap+1,absent), b(cap+1);
    a[0] = 0;
    for (int j = l; j < r; ++j) {
        int w = g[j].weight;
        if (w > cap) continue;
        // In a fixed weight group the best k copies are the first k.
        std::vector<Wide> gain{0};
        int remaining = cap/w;
        for (const auto& t : g[j].pieces) {
            int num = int(std::min<long long>(remaining,t.count));
            remaining -= num;
            for (int i = 0; i < num; ++i) gain.push_back(gain.back()+t.gain);
            if (!remaining) break;
        }
        int k = int(gain.size())-1;
        for (int s = 0; s < w; ++s) {
            // Within one residue: max_i a[i] + gain[x-i]. Concavity
            // makes the first maximizing i monotone in x. An unreachable
            // row uses its first legal column as the tie-breaking argmax.
            auto rec = [&](auto&& self,int p,int q,int lo,int hi)->void {
                if (p > q) return;
                int x = p+(q-p)/2;
                int best = std::max(lo,x-k);
                Wide score = absent;
                for (int i = best; i <= std::min(hi,x); ++i) {
                    Wide prev = a[s+i*w];
                    if (prev == absent) continue;
                    Wide z = prev+gain[x-i];
                    if (z > score) { score = z; best = i; }
                }
                b[s+x*w] = score;
                self(self,p,x-1,lo,best);
                self(self,x+1,q,best,hi);
            };
            int end = (cap-s)/w;
            rec(rec,0,end,0,end);
        }
        a.swap(b);
    }
    return a;
}

// Recompute left/right tables only to the required exact subtotal.
// Parent workspaces are released before recursing on either half.
inline void recover(const Groups& g,int l,int r,int target,int sign,
                    std::vector<long long>& take) {
    if (!target) return;
    if (r-l == 1) {
        int left = target/g[l].weight;
        for (const auto& t : g[l].pieces) {
            int n = int(std::min<long long>(left,t.count));
            take[t.id] += sign*n;
            left -= n;
            if (!left) break;
        }
        return;
    }
    int m = l+(r-l)/2, split = 0;
    {
        auto a = costs(g,l,m,target), b = costs(g,m,r,target);
        Wide best = absent;
        for (int i = 0; i <= target; ++i) {
            if (a[i] == absent || b[target-i] == absent) continue;
            Wide z = a[i]+b[target-i];
            if (z > best) { best = z; split = i; }
        }
    }
    recover(g,l,m,split,sign,take);
    recover(g,m,r,target-split,sign,take);
}
} // namespace detail

// Maximize sum(value * count) subject to total weight <= capacity (or ==
// when exact). The state limit caps the number of entries in ONE DP row.
inline std::optional<Solution> solve(long long capacity,const std::vector<Item>& items,
                                     bool exact = false,int state_limit = 2000001) {
    using detail::Wide;
    if (capacity < 0 || state_limit <= 0) throw std::invalid_argument("capacity or budget");
    if (items.size() >= std::size_t(std::numeric_limits<int>::max()))
        throw std::length_error("too many items");
    std::vector<Item> all = items;
    if (!exact) all.push_back({1,0,capacity});
    std::vector<int> ids;
    int w = 1;
    for (int i = 0; i < int(all.size()); ++i) {
        if (all[i].weight <= 0 || all[i].limit < 0)
            throw std::invalid_argument("weight or limit");
        if (all[i].weight <= capacity && all[i].limit) {
            ids.push_back(i);
            w = std::max(w,all[i].weight);
        }
    }
    std::sort(ids.begin(),ids.end(),[&](int i,int j) {
        Wide a = Wide(all[i].value)*all[j].weight;
        Wide b = Wide(all[j].value)*all[i].weight;
        return a != b ? a > b : i < j;
    });
    std::vector<long long> take(all.size());
    long long slack = capacity;
    bool split = false;
    for (int i : ids) {
        take[i] = std::min(all[i].limit,slack/all[i].weight);
        slack -= take[i]*all[i].weight;
        if (take[i] < all[i].limit) { split = true; break; }
    }
    if (slack && !split) return std::nullopt;
    if (slack) {
        // Nearest optimum exchanges <=2w-1 copies with the prefix, and
        // added weight minus removed weight is slack < w. Each side <=w².
        long long bound = std::min(capacity,1LL*w*w);
        if (bound >= state_limit) throw std::length_error("proximity table budget");
        int cap = int(bound), gap = int(slack);
        auto groups = [&](bool add) {
            std::map<int,std::vector<detail::Piece>> by_weight;
            for (int j = 0; j < int(ids.size()); ++j) {
                int i = add ? ids[j] : ids[ids.size()-1-j];
                auto [weight,value,limit] = all[i];
                long long count = add ? limit-take[i] : take[i];
                if (count && weight <= cap)
                    by_weight[weight].push_back({i,count,add ? Wide(value) : -Wide(value)});
            }
            detail::Groups result;
            for (auto& [weight,v] : by_weight) result.push_back({weight,std::move(v)});
            return result;
        };
        auto minus = groups(false), plus = groups(true);
        int a = int(minus.size()), b = int(plus.size()), choice = -1;
        {
            auto x = detail::costs(minus,0,a,cap);
            auto y = detail::costs(plus,0,b,cap);
            Wide best = detail::absent;
            for (int i = 0; i <= cap-gap; ++i) {
                if (x[i] == detail::absent || y[i+gap] == detail::absent) continue;
                Wide z = x[i]+y[i+gap];
                if (z > best) { best = z; choice = i; }
            }
        }
        if (choice < 0) return std::nullopt;
        detail::recover(minus,0,a,choice,-1,take);
        detail::recover(plus,0,b,choice+gap,1,take);
    }
    take.resize(items.size());
    Wide value = 0;
    for (std::size_t i = 0; i < items.size(); ++i) value += Wide(take[i])*items[i].value;
    return Solution{value,std::move(take)};
}
} // namespace eez::fast::bounded_knapsack
