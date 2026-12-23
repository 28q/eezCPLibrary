#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleElementRelocation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleElementRelocation.hpp.html
#include "LongestCommonSubsequence.hpp"
#include "LongestIncreasingSubsequence.hpp"
#include "../data-structure/FenwickTree.hpp"
#include <cstddef>
#include <functional>
#include <limits>
#include <map>
#include <optional>
#include <utility>
#include <vector>

namespace eez::daily {

// One operation: remove a single occurrence and reinsert it at any position.
// from is before removal; to is the insertion index after removal.
class SingleElementRelocation {
    using S = std::size_t;
    using Matches = std::vector<std::pair<S,S>>;
    S n_, lo_ = 0, hi_, kinds_ = 0;
    std::vector<S> p_, q_, match_j_, match_i_; // sparse match pairs in source order
    bool ok_ = false;

    Matches middle_kept() const {
        if (match_j_.empty()) return lcs_indices(p_,q_);
        Matches a;
        for (S k : longest_increasing_subsequence(match_j_).indices)
            a.emplace_back(match_i_.empty()?k:match_i_[k],match_j_[k]);
        return a;
    }
public:
    struct Move { S original_index, from, to; };
    struct Plan {
        Matches kept; // (original index, target index) for unmoved occurrences
        std::vector<Move> moves;
    };

    template<class Seq, class Compare = std::less<>>
    SingleElementRelocation(const Seq& p, const Seq& q, Compare cmp = {}) : n_(p.size()), hi_(n_) {
        if (n_ != q.size()) return;
        auto eq = [&](S i) { return !cmp(p[i],q[i]) && !cmp(q[i],p[i]); };
        while (lo_<hi_ && eq(lo_)) ++lo_;
        while (lo_<hi_ && eq(hi_-1)) --hi_;
        const S m=hi_-lo_;
        if (m==0) { ok_=true; return; }
        std::map<typename Seq::value_type,S,Compare> id(cmp);
        std::vector<S> need;
        for (S i=lo_;i<hi_;++i) {
            auto [it,fresh]=id.try_emplace(p[i],id.size());
            if (fresh) need.push_back(0);
            S x=it->second; ++need[x]; p_.push_back(x);
        }
        kinds_=id.size();
        // Only expand sparse match sets. Keep worst-case memory linear.
        const S cap=m>std::numeric_limits<S>::max()/4 ? std::numeric_limits<S>::max() : 4*m;
        S pairs=0;
        bool sparse=true;
        for (S f : need) {
            if (f>(cap-pairs)/f) { sparse=false; break; }
            pairs+=f*f;
        }
        for (S i=lo_;i<hi_;++i) {
            auto it=id.find(q[i]);
            if (it==id.end() || !need[it->second]) return;
            --need[it->second]; q_.push_back(it->second);
        }
        if (kinds_==m) {
            std::vector<S> pos(m);
            for (S j=0;j<m;++j) pos[q_[j]]=j;
            match_j_.reserve(m);
            for (S x : p_) match_j_.push_back(pos[x]);
        } else if (sparse) {
            std::vector<std::vector<S>> pos(kinds_);
            for (S j=0;j<m;++j) pos[q_[j]].push_back(j);
            match_i_.reserve(pairs); match_j_.reserve(pairs);
            for (S i=0;i<m;++i) {
                const auto& v=pos[p_[i]];
                // Descending target indices prevent an LIS from matching
                // several target occurrences with one source occurrence.
                for (auto it=v.rbegin();it!=v.rend();++it) {
                    match_i_.push_back(i); match_j_.push_back(*it);
                }
            }
        }
        ok_=true;
    }

    bool reachable() const { return ok_; }
    std::optional<S> min_moves() const {
        if (!ok_) return std::nullopt;
        return p_.size() - (match_j_.empty() ? lcs_length(p_,q_) : lis_length(match_j_));
    }

    std::optional<Plan> plan() const {
        if (!ok_) return std::nullopt;
        Plan w;
        const S m=p_.size();
        auto a=middle_kept();
        w.kept.reserve(n_-(m-a.size()));
        for (S i=0;i<lo_;++i) w.kept.emplace_back(i,i);
        for (auto [i,j] : a) w.kept.emplace_back(i+lo_,j+lo_);
        for (S i=hi_;i<n_;++i) w.kept.emplace_back(i,i);
        if (!m) return w;

        // Merge original slots with as-yet-empty target slots. Positions in a
        // matched pair share a slot. Both coordinate sequences are increasing.
        std::vector<S> src(m), dst(m), who(m,m);
        std::vector<char> fixed(m);
        S i=0,j=0,slots=0;
        for (auto [x,y] : a) {
            while (i<x) src[i++]=slots++;
            while (j<y) dst[j++]=slots++;
            fixed[x]=true; who[y]=x;
            src[i++]=dst[j++]=slots++;
        }
        while (i<m) src[i++]=slots++;
        while (j<m) dst[j++]=slots++;
        std::vector<std::vector<S>> spare(kinds_);
        std::vector<std::ptrdiff_t> occupied(slots);
        for (S x=0;x<m;++x) {
            occupied[src[x]]=1;
            if (!fixed[x]) spare[p_[x]].push_back(x);
        }
        FenwickTree<std::ptrdiff_t> live(std::move(occupied));
        w.moves.reserve(m-a.size());
        for (S y=0;y<m;++y) if (who[y]==m) {
            auto& pool=spare[q_[y]]; S x=pool.back(); pool.pop_back();
            S from=static_cast<S>(live.prefix_sum(src[x]));
            live.add(src[x],-1);
            S to=static_cast<S>(live.prefix_sum(dst[y]));
            live.add(dst[y],1);
            w.moves.push_back({lo_+x,lo_+from,lo_+to});
        }
        return w;
    }
};

} // namespace eez::daily
