#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/OfflineSubtreeColorStatistics.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/OfflineSubtreeColorStatistics.hpp.html
#include <algorithm>
#include <cstddef>
#include <functional>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct SubtreeColorQuery { int vertex,threshold; };
struct SubtreeColorStatistics { int at_least_threshold,distinct,max_frequency; };

template<class Key,class Less=std::less<Key>>
std::vector<SubtreeColorStatistics> offline_subtree_color_statistics(
    std::span<const int> parent,const std::vector<Key>& colors,
    std::span<const SubtreeColorQuery> queries,Less less={}) {
    using Size=std::size_t;
    if (parent.size()!=colors.size()) throw std::invalid_argument("subtree color array size");
    if (parent.size()>static_cast<Size>(std::numeric_limits<int>::max()))
        throw std::length_error("subtree color vertices");
    const int n=static_cast<int>(parent.size());
    std::vector<std::vector<int>> child(n);
    std::vector<int> roots,order;
    for (int v=0;v<n;++v) {
        const int p=parent[v];
        if (p< -1 || p>=n) throw std::out_of_range("subtree parent");
        if (p==-1) roots.push_back(v); else child[p].push_back(v);
    }
    std::vector<std::vector<Size>> at(n);
    for (Size i=0;i<queries.size();++i) {
        auto [v,k]=queries[i];
        if (v<0 || v>=n || k<=0) throw std::out_of_range("subtree color query");
        at[v].push_back(i);
    }
    std::vector<Size> in(n),out(n);
    std::vector<int> heavy(n,-1);
    struct Frame { int v; Size i; };
    std::vector<Frame> walk;
    auto push=[&](int v) { in[v]=order.size(); order.push_back(v); walk.push_back({v,0}); };
    for (int r:roots) {
        push(r);
        while (!walk.empty()) {
            auto& [v,i]=walk.back();
            if (i<child[v].size()) { push(child[v][i++]); continue; }
            out[v]=order.size();
            for (int w:child[v])
                if (heavy[v]==-1 || out[w]-in[w]>out[heavy[v]]-in[heavy[v]]) heavy[v]=w;
            walk.pop_back();
        }
    }
    if (order.size()!=parent.size()) throw std::invalid_argument("cyclic subtree parents");
    auto keys=colors;
    std::sort(keys.begin(),keys.end(),less);
    keys.erase(std::unique(keys.begin(),keys.end(),[&](const Key& a,const Key& b){
        return !less(a,b) && !less(b,a);
    }),keys.end());
    std::vector<Size> id(n);
    for (int v=0;v<n;++v)
        id[v]=static_cast<Size>(std::lower_bound(keys.begin(),keys.end(),colors[v],less)-keys.begin());
    std::vector<int> frequency(keys.size()),at_least(static_cast<Size>(n)+1);
    int max_frequency=0;
    auto update=[&](int v,bool add) {
        int& f=frequency[id[v]];
        if (add) { ++at_least[++f]; max_frequency=std::max(max_frequency,f); }
        else {
            --at_least[f--];
            if (max_frequency && !at_least[max_frequency]) --max_frequency;
        }
    };
    std::vector<SubtreeColorStatistics> result(queries.size());
    struct Visit { int v; Size next; bool keep,heavy_done; };
    std::vector<Visit> stack;
    for (int r:roots) {
        stack.push_back({r,0,false,false});
        while (!stack.empty()) {
            auto& f=stack.back();
            const int v=f.v,h=heavy[v];
            while (f.next<child[v].size() && child[v][f.next]==h) ++f.next;
            if (f.next<child[v].size()) {
                const int w=child[v][f.next++];
                stack.push_back({w,0,false,false});
                continue;
            }
            if (!f.heavy_done && h!=-1) {
                f.heavy_done=true; stack.push_back({h,0,true,false}); continue;
            }
            for (int w:child[v]) if (w!=h)
                for (Size i=in[w];i<out[w];++i) update(order[i],true);
            update(v,true);
            for (Size i:at[v]) {
                const int k=queries[i].threshold;
                result[i]={k<=n ? at_least[k] : 0,at_least[1],max_frequency};
            }
            if (!f.keep) for (Size i=in[v];i<out[v];++i) update(order[i],false);
            stack.pop_back();
        }
    }
    return result;
}
}  // namespace eez::daily
