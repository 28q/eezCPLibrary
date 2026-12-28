#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DifferentInitialWordTransferRoute.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DifferentInitialWordTransferRoute.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <queue>
#include <tuple>
#include <functional>
#include <string>

namespace eez::daily {
struct DifferentInitialWordTransferRoute {
    struct Word{int u,v;std::string text;};
    static std::optional<std::uint64_t> minimum(int n,const std::vector<Word>& words,int s,int t) {
        using namespace transport_detail;check(n>0&&s>=0&&s<n&&t>=0&&t<n);struct Link{int to,tag,length;};std::vector<std::vector<Link>>g(n);
        for(const auto& w:words){check(0<=w.u&&w.u<n&&0<=w.v&&w.v<n&&!w.text.empty());for(char c:w.text)check(c>='a'&&c<='z');
            int a=w.text.front()-'a',l=size(w.text.size());g[w.u].push_back({w.v,a,l});g[w.v].push_back({w.u,a,l});}
        using S=std::tuple<U,int,int>;std::priority_queue<S,std::vector<S>,std::greater<S>>q;q.emplace(0,s,26);std::vector<int>first(n,-1);std::vector<bool>done(n);
        while(!q.empty()){auto [d,v,tag]=q.top();q.pop();if(done[v]||first[v]==tag)continue;if(v==t)return d;
            bool initial=first[v]<0;if(initial)first[v]=tag;else done[v]=true;
            for(auto arc:g[v])if(initial?arc.tag!=tag:arc.tag==first[v])q.emplace(d+unsigned(arc.length),arc.to,arc.tag);}
        return std::nullopt;
    }
};
} // namespace eez::daily
