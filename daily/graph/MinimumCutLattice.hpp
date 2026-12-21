#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/MinimumCutLattice.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/MinimumCutLattice.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
class MinimumCutLattice {
public:
    using Wide=__int128_t;
    struct Edge { int u,v; std::uint64_t capacity,flow; };
    enum class Side { always_source, always_sink, free };
    enum class Crossing { never, always, maybe };
    struct Extremes { std::vector<std::uint8_t> minimum,maximum; };
private:
    int s_,t_;
    Wide value_=0;
    std::vector<int> component_;
    std::vector<std::vector<int>> dag_, reverse_;
    std::vector<std::uint8_t> source_,sink_;
    std::vector<std::optional<Crossing>> crossing_;

    void check(int v) const {
        if(v<0 || std::size_t(v)>=component_.size()) throw std::out_of_range("cut vertex");
    }
    static void close(const std::vector<std::vector<int>>& g,std::vector<std::uint8_t>& seen,
                      std::vector<int> todo) {
        while(!todo.empty()) {
            const int u=todo.back();todo.pop_back();
            for(int v:g[u]) if(!seen[v]) {seen[v]=true;todo.push_back(v);}
        }
    }
public:
    MinimumCutLattice(int n,int s,int t,std::span<const Edge> edges):s_(s),t_(t) {
        if(n<2 || s<0 || s>=n || t<0 || t>=n || s==t)
            throw std::invalid_argument("invalid cut terminals");
        if(edges.size()>std::size_t(std::numeric_limits<int>::max()))
            throw std::length_error("too many cut edges");
        component_.assign(n,-1);
        std::vector<std::vector<int>> g(n),rg(n);
        std::vector<Wide> balance(n);
        const auto arc=[&](int u,int v){g[u].push_back(v);rg[v].push_back(u);};
        for(auto e:edges) {
            check(e.u);check(e.v);
            if(e.flow>e.capacity) throw std::invalid_argument("flow exceeds capacity");
            balance[e.u]+=Wide(e.flow);balance[e.v]-=Wide(e.flow);
            if(e.flow<e.capacity) arc(e.u,e.v);
            if(e.flow) arc(e.v,e.u);
        }
        value_=balance[s];
        if(value_<0 || balance[t]!=-value_) throw std::invalid_argument("invalid flow value");
        for(int v=0;v<n;++v)
            if(v!=s && v!=t && balance[v]!=0) throw std::invalid_argument("flow not conserved");

        std::vector<std::uint8_t> seen(n);
        std::vector<int> finish, stack;
        std::vector<std::pair<int,std::size_t>> dfs;
        finish.reserve(n);
        for(int v=0;v<n;++v) if(!seen[v]) {
            seen[v]=true;dfs.emplace_back(v,0);
            while(!dfs.empty()) {
                auto& [u,k]=dfs.back();
                if(k==g[u].size()) {finish.push_back(u);dfs.pop_back();continue;}
                const int w=g[u][k++];
                if(!seen[w]) {seen[w]=true;dfs.emplace_back(w,0);}
            }
        }
        int count=0;
        for(auto i=finish.rbegin();i!=finish.rend();++i) if(component_[*i]<0) {
            component_[*i]=count;stack.push_back(*i);
            while(!stack.empty()) {
                const int u=stack.back();stack.pop_back();
                for(int v:rg[u]) if(component_[v]<0) {
                    component_[v]=count;stack.push_back(v);
                }
            }
            ++count;
        }
        dag_.resize(count);reverse_.resize(count);
        for(int u=0;u<n;++u) for(int v:g[u]) if(component_[u]!=component_[v]) {
            dag_[component_[u]].push_back(component_[v]);
            reverse_[component_[v]].push_back(component_[u]);
        }
        source_.resize(count);sink_.resize(count);
        source_[component_[s]]=true;sink_[component_[t]]=true;
        close(dag_,source_,{component_[s]});
        close(reverse_,sink_,{component_[t]});
        if(source_[component_[t]]) throw std::invalid_argument("flow is not maximum");
        crossing_.reserve(edges.size());
        for(auto e:edges) {
            const int u=component_[e.u],v=component_[e.v];
            if(!e.capacity) crossing_.push_back(std::nullopt);
            else if(e.flow<e.capacity || u==v || sink_[u] || source_[v])
                crossing_.push_back(Crossing::never);
            else if(source_[u] && sink_[v]) crossing_.push_back(Crossing::always);
            else crossing_.push_back(Crossing::maybe);
        }
    }
    Wide value() const {return value_;}
    int component(int v) const {check(v);return component_[v];}
    Side side(int v) const {
        const int c=component(v);
        return source_[c]?Side::always_source:sink_[c]?Side::always_sink:Side::free;
    }
    std::optional<Crossing> crossing(std::size_t edge) const {return crossing_.at(edge);}
    std::optional<Extremes> pinned_extremes(std::span<const int> in={},std::span<const int> out={}) const {
        auto lo=source_, forced_out=sink_;
        const auto expand=[&](auto pins,const auto& g,auto& mark) {
            std::vector<int> todo;
            for(int v:pins) {
                const int c=component(v);
                if(!mark[c]){mark[c]=true;todo.push_back(c);}
            }
            close(g,mark,std::move(todo));
        };
        expand(in,dag_,lo);expand(out,reverse_,forced_out);
        for(std::size_t i=0;i<lo.size();++i) if(lo[i] && forced_out[i]) return std::nullopt;
        Extremes ans;
        ans.minimum.reserve(component_.size());ans.maximum.reserve(component_.size());
        for(int c:component_) {ans.minimum.push_back(lo[c]);ans.maximum.push_back(!forced_out[c]);}
        return ans;
    }
    bool is_minimum_cut(std::span<const std::uint8_t> mask) const {
        if(mask.size()!=component_.size()) throw std::invalid_argument("wrong cut mask size");
        if(!mask[s_] || mask[t_]) return false;
        std::vector<int> state(dag_.size(),-1);
        for(std::size_t v=0;v<mask.size();++v) {
            int& x=state[component_[v]];
            const int y=bool(mask[v]);
            if(x>=0 && x!=y) return false;
            x=y;
        }
        for(std::size_t u=0;u<dag_.size();++u) if(state[u])
            for(int v:dag_[u]) if(!state[v]) return false;
        return true;
    }
};
} // namespace eez::daily
