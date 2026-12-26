#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StackedReturnTicketPostcodeTour.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/StackedReturnTicketPostcodeTour.hpp.html
#include "detail/TransportTree.hpp"
#include <numeric>
#include <optional>
#include <string>
#include <utility>

namespace eez::daily {
struct PostcodeFlightTour{std::vector<int> order,from;};
inline std::optional<PostcodeFlightTour> stacked_return_ticket_postcode_tour(const std::vector<std::string>& code,const std::vector<std::pair<int,int>>& roads){
    using namespace transport_detail;int n=size(code.size());std::vector<std::vector<int>> g(n);for(auto[a,b]:roads){check(a>=0 && a<n && b>=0 && b<n);g[a].push_back(b);g[b].push_back(a);}
    if(n==0)return PostcodeFlightTour{};
    std::vector<int> order(n);std::iota(order.begin(),order.end(),0);std::sort(order.begin(),order.end(),[&](int a,int b){return code[a]<code[b];});
    for(int i=0;i<n;++i)check(!code[i].empty() && code[i].size()==code[0].size() && (i==0 || code[order[i]]!=code[order[i-1]]));
    int start=order[0];std::vector<int> stack{start},used(n),depth(n,-1);used[start]=1;depth[start]=0;PostcodeFlightTour ans{{start},{-1}};
    for(int cnt=1;cnt<n;++cnt){bool found=false;
        for(int v:order)if(!used[v]){int last=-1;for(int x:g[v])last=std::max(last,depth[x]);if(last<0)continue;
            std::vector<int> seen(n),q;for(int i=0;i<=last;++i){seen[stack[i]]=1;q.push_back(stack[i]);}
            for(std::size_t i=0;i<q.size();++i)for(int u:g[q[i]])if(!used[u] && !seen[u]){seen[u]=1;q.push_back(u);}
            if(q.size()!=static_cast<std::size_t>(n-cnt+last+1))continue;
            while(static_cast<int>(stack.size())>last+1){depth[stack.back()]=-1;stack.pop_back();}
            ans.from.push_back(stack.back());ans.order.push_back(v);used[v]=1;depth[v]=static_cast<int>(stack.size());stack.push_back(v);found=true;break;
        }
        if(!found)return std::nullopt;
    }
    return ans;
}
} // namespace eez::daily
