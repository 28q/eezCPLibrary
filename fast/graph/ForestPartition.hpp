#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/ForestPartition.hpp
// https://28q.github.io/eezCPLibrary/fast/graph/ForestPartition.hpp.html
#include <algorithm>
#include <climits>
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>
#include "../linear-algebra/MinorIndex.hpp"

namespace eez::fast {

// Real vertices 0,...,n-1; n is an external sink. Weighted rooted forests
// are spanning trees after joining the roots to the sink. Directed edges
// point TOWARD the sink. Query IDs always refer to the original edge list.
template<class F>
class ForestPartition {
public:
    enum class Mode { directed, undirected };
    struct Edge { int u, v; F weight; };
    struct Change { int id; F weight; };

private:
    using Index = MinorIndex<F>;
    using Edit = typename Index::Edit;
    int n_, cap_;
    Mode mode_;
    std::vector<Edge> edges_;
    Index index_;

    static int capacity(int n, int k) {
        if (n<0 || k < -1 || k>n) throw std::invalid_argument("ForestPartition dimension");
        if (k==-1) k=n;
        if (n>INT_MAX/4-k) throw std::length_error("ForestPartition dimension");
        return k;
    }
    const Edge& edge(int i) const {
        if (i<0 || i>=int(edges_.size())) throw std::out_of_range("ForestPartition ID");
        return edges_[i];
    }
    bool active(const Edge& e) const {
        return e.u!=e.v && (mode_==Mode::undirected || e.u!=n_);
    }
    // M=sum_i weight_i a_i b_i^T; e_n=0,
    // b_i=e_u-e_v, a_i=e_u (directed) or b_i (undirected).
    template<class Visit>
    void entries(const Edge& e, F w, Visit put) const {
        if (!active(e)) return;
        if (e.u!=n_) {
            put(e.u,e.u,w);
            if (e.v!=n_) put(e.u,e.v,F(0)-w);
        }
        if (mode_==Mode::undirected && e.v!=n_) {
            put(e.v,e.v,w);
            if (e.u!=n_) put(e.v,e.u,F(0)-w);
        }
    }
    typename Index::Matrix matrix() const {
        if (mode_!=Mode::directed && mode_!=Mode::undirected)
            throw std::invalid_argument("ForestPartition mode");
        if (edges_.size()>INT_MAX) throw std::length_error("ForestPartition edges");
        for (const auto& e : edges_)
            if (e.u<0 || e.u>n_ || e.v<0 || e.v>n_)
                throw std::out_of_range("ForestPartition vertex");
        int s=n_+cap_;
        typename Index::Matrix a(s,typename Index::Row(s,F(0)));
        for (int i=n_;i<s;++i) a[i][i]=F(1);
        for (const auto& e : edges_)
            entries(e,e.weight,[&](int i,int j,F x){ a[i][j]=a[i][j]+x; });
        return a;
    }
    // Use the first k dormant rows/columns of diag(M,I). The border
    // [ M A ; -B^T 0 ] selects the squarefree coefficient of all k IDs.
    F evaluate(const std::vector<int>& need,const std::vector<Change>& changes) const {
        if (need.size()>std::size_t(n_)) return F(0);
        if (need.size()>std::size_t(cap_)) throw std::length_error("ForestPartition border");
        if (need.size()>(INT_MAX/4)/5 || changes.size()>(INT_MAX/4-5*need.size())/4)
            throw std::length_error("ForestPartition edits");
        if (std::size_t(n_+cap_-index_.rank())>need.size()+changes.size()) return F(0);
        std::vector<Edit> edits;
        auto add=[&](int i,int j,F x){ edits.push_back({i,j,x}); };
        const F pos(1), neg=F(0)-pos;
        int z=n_;
        for (int id : need) {
            const auto& e=edges_[id];
            if (!active(e)) return F(0);
            add(z,z,neg);
            if (e.u!=n_) { add(e.u,z,pos); add(z,e.u,neg); }
            if (e.v!=n_) {
                if (mode_==Mode::undirected) add(e.v,z,neg);
                add(z,e.v,pos);
            }
            ++z;
        }
        for (const auto& c : changes) {
            const auto& e=edges_[c.id];
            entries(e,c.weight-e.weight,add);
        }
        return index_.minor({}, {}, edits);
    }
    bool normalize(std::vector<int>& ids) const {
        for (int id : ids) edge(id);
        std::sort(ids.begin(),ids.end());
        auto end=std::unique(ids.begin(),ids.end());
        bool distinct=end==ids.end();
        ids.erase(end,ids.end());
        return distinct;
    }

public:
    // capacity=-1 reserves n simultaneous required IDs. Use 0 if only
    // totals, single derivatives and weight substitutions are needed.
    ForestPartition(int n, std::vector<Edge> edges, Mode mode=Mode::directed, int capacity_limit=-1)
        : n_(n), cap_(capacity(n,capacity_limit)), mode_(mode), edges_(std::move(edges)),
          index_(n_+cap_,matrix()) {}

    F total() const { return index_.minor({},{}); }

    // Single formal partial derivative, even if the base partition is zero.
    F derivative(int id) const {
        const auto& e=edge(id);
        F result(0);
        entries(e,F(1),[&](int i,int j,F sign){
            result=result+sign*index_.adjugate(j,i);
        });
        return result;
    }

    // Independent absolute weight substitutions, then take the indicated
    // mixed partial (omit all required factors). Repeated partials are zero.
    F mixed(std::vector<int> required, const std::vector<Change>& changes={}) const {
        std::vector<int> ids;
        for (const auto& c : changes) ids.push_back(c.id);
        if (!normalize(ids)) throw std::invalid_argument("ForestPartition repeated change");
        if (!normalize(required)) return F(0);
        return evaluate(required,changes);
    }

    // Both lists are sets. An ID in both makes the answer zero.
    F constrained(std::vector<int> required,std::vector<int> forbidden={}) const {
        normalize(required);
        normalize(forbidden);
        std::vector<Change> changes;
        for (int i : forbidden) {
            if (std::binary_search(required.begin(),required.end(),i)) return F(0);
            changes.push_back({i,F(0)});
        }
        F answer=evaluate(required,changes);
        for (int i : required) answer=answer*edges_[i].weight;
        return answer;
    }
};

} // namespace eez::fast
