#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RollbackPotentialDSU.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/RollbackPotentialDSU.hpp.html

#include <cstddef>
#include <functional>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Constraints A_u = A_v * x in an arbitrary group, not necessarily abelian.
template<class T,class Op,class Inv,class Eq=std::equal_to<T>>
class RollbackPotentialDSU {
    struct Change {
        int winner, loser, parent_winner, parent_loser, bad_count;
        bool bad_winner;
    };
    T id;
    [[no_unique_address]] Op op;
    [[no_unique_address]] Inv inv;
    [[no_unique_address]] Eq eq;
    std::vector<int> parent;
    std::vector<T> link;
    std::vector<bool> bad;
    std::vector<Change> history;
    int bad_count=0;

    static std::size_t valid_size(int n) {
        if (n<0) throw std::invalid_argument("negative DSU size");
        return std::size_t(n);
    }
    // link[v] = inverse(A_parent[v]) * A_v. Prepend while climbing.
    std::pair<int,T> locate(int v) const {
        T p=id;
        while (parent.at(v)>=0) {
            p=op(link[v],p);
            v=parent[v];
        }
        return {v,std::move(p)};
    }
    void remember(int a,int b) {
        history.push_back({a,b,parent[a],b<0?0:parent[b],bad_count,bad[a]});
    }

public:
    RollbackPotentialDSU(int n,T identity,Op multiply,Inv inverse,Eq equal={})
        : id(std::move(identity)),op(std::move(multiply)),inv(std::move(inverse)),
          eq(std::move(equal)),parent(valid_size(n),-1),link(parent.size(),id),
          bad(parent.size(),false) {}

    std::size_t snapshot() const { return history.size(); }
    void rollback(std::size_t token) {
        if (token>history.size()) throw std::out_of_range("invalid rollback depth");
        while (history.size()>token) {
            auto [a,b,pa,pb,count,old_bad]=history.back();
            history.pop_back();
            bad_count=count;
            bad[a]=old_bad;
            parent[a]=pa;
            if (b>=0) { parent[b]=pb; link[b]=id; }
        }
    }
    bool connected(int u,int v) const { return locate(u).first==locate(v).first; }
    bool consistent() const { return bad_count==0; }
    bool component_consistent(int v) const { return !bad[locate(v).first]; }

    // Retain the constraint even when contradictory. Return whether the
    // resulting component is consistent. Roll back to reject a constraint.
    bool impose(int u,int v,const T& x) {
        auto [ru,U]=locate(u);
        auto [rv,V]=locate(v);
        if (ru==rv) {
            if (!bad[ru] && !eq(U,op(V,x))) {
                remember(ru,-1);
                bad[ru]=true;
                ++bad_count;
            }
            return !bad[ru];
        }
        T rel=op(op(V,x),inv(U)); // A_rv^-1 * A_ru
        if (parent[rv]>parent[ru]) {
            std::swap(ru,rv);
            rel=inv(rel);
        }
        remember(rv,ru);
        bad_count-=int(bad[ru])+int(bad[rv]);
        bad[rv]=bad[rv] || bad[ru];
        bad_count+=int(bad[rv]);
        parent[rv]+=parent[ru];
        parent[ru]=rv;
        link[ru]=std::move(rel);
        return !bad[rv];
    }
    // A_v^-1 * A_u, or no answer when disconnected/inconsistent.
    std::optional<T> relation(int u,int v) const {
        auto [ru,U]=locate(u);
        auto [rv,V]=locate(v);
        if (ru!=rv || bad[ru]) return std::nullopt;
        return op(inv(V),U);
    }
};

} // namespace eez::daily
