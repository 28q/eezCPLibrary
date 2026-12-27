// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationTwoTrackProcesses.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationTwoTrackProcesses.hpp
#pragma once
#include "PermutationArrangementCounting.hpp"
#include <functional>
#include <map>
#include <queue>
namespace eez::daily::arrangement {
struct IdenticalPermutationColoring {int length{};std::vector<int> color;}; // 0 not used; 1 first; 2 second
inline IdenticalPermutationColoring longest_initial_label_double_permutation(const std::vector<int>& a){
    int n=detail::size(a.size());std::vector<int> cnt(n/2+2),st(cnt.size()),en(cnt.size());
    for(int i=0;i<n;++i){int x=a[i];if(x<=0)throw std::invalid_argument("labels must be positive");
        if(x>=int(cnt.size()))continue;
        if(!cnt[x]++)st[x]=i;else en[x]=i;
    }
    IdenticalPermutationColoring ans;ans.color.resize(n);std::map<int,int> ends;
    for(int x=1;x<int(cnt.size());++x) {
        if(cnt[x]!=2)break;
        auto it=ends.lower_bound(st[x]);
        if(it!=ends.end()&&en[x]>it->second)break;
        if(it!=ends.begin()&&en[x]<std::prev(it)->second)break;
        ends.emplace(st[x],en[x]);ans.color[st[x]]=1;ans.color[en[x]]=2;ans.length=x;
    }
    return ans;
}
inline std::vector<int> lucky_misere_left_smaller_positions(const std::vector<int>& p) {
    detail::permutation(p);int n=int(p.size()),mn=n,bad=n;std::vector<int> ans;
    for(int i=0;i<n;++i){if(mn<p[i]&&bad>p[i]){ans.push_back(i);bad=p[i];}mn=std::min(mn,p[i]);}
    return ans;
}

// Choose a label i and fix that same label at position i in both arrays.
inline std::vector<int> minimum_synchronous_two_permutation_fixes(const std::vector<int>& a,const std::vector<int>& b) {
    detail::permutation(a);detail::permutation(b);
    int n=int(a.size());if(b.size()!=a.size())throw std::invalid_argument("permutation size mismatch");
    auto cycles=[&](const auto& p){std::vector<int> g(n,-1);int c=0;
        for(int i=0;i<n;++i)if(g[i]==-1){for(int j=i;g[j]==-1;j=p[j])g[j]=c;++c;}
        return std::pair(g,c);
    };
    auto [l,L]=cycles(a);auto [r,R]=cycles(b);
    std::vector<std::vector<std::pair<int,int>>> edges(L);
    for(int i=0;i<n;++i)edges[l[i]].push_back({r[i],i});
    std::vector<int> lm(L,-1),rm(R,-1),label(L,-1),dist(L),cur(L);
    for(;;){
        std::queue<int> q;std::fill(dist.begin(),dist.end(),-1);
        for(int u=0;u<L;++u)if(lm[u]==-1){dist[u]=0;q.push(u);}
        int sink=L+1;
        while(!q.empty()){int u=q.front();q.pop();if(dist[u]+1>sink)continue;
            for(auto [v,i]:edges[u]){(void)i;int w=rm[v];
                if(w==-1)sink=dist[u]+1;
                else if(dist[w]==-1&&dist[u]+1<sink){dist[w]=dist[u]+1;q.push(w);}
            }
        }
        if(sink==L+1)break;
        std::fill(cur.begin(),cur.end(),0);
        // Iterative alternating-path DFS avoids recursion depth.
        for(int start=0;start<L;++start)if(lm[start]==-1&&dist[start]==0) {
            std::vector<int> path{start},right,id;
            bool found=false;
            while(!path.empty()&&!found){int u=path.back();bool down=false;
                while(cur[u]<int(edges[u].size())){
                    auto [v,i]=edges[u][cur[u]++];int w=rm[v];
                    if(w==-1&&dist[u]+1==sink){
                        right.push_back(v);id.push_back(i);
                        for(int s=0;s<int(path.size());++s){lm[path[s]]=right[s];rm[right[s]]=path[s];label[path[s]]=id[s];}
                        found=true;break;
                    }
                    if(w!=-1&&dist[w]==dist[u]+1&&dist[w]<sink){right.push_back(v);id.push_back(i);path.push_back(w);down=true;break;}
                }
                if(!found&&!down){dist[u]=-1;path.pop_back();if(!right.empty()){right.pop_back();id.pop_back();}}
            }
        }
    }
    std::vector<char> skip(n);for(int i:label)if(i>=0)skip[i]=1;
    std::vector<int> out;for(int i=0;i<n;++i)if(!skip[i])out.push_back(i);return out;
}
// At step i, swap two labels in [i,i+s], allowing no-op. target -1 means unspecified.
inline std::uint32_t count_expiring_label_swap_targets(const std::vector<int>& a,
        const std::vector<int>& target,int s,std::uint32_t mod=998244353) {
    using namespace counting_detail;require_mod(mod);detail::permutation(a);int n=int(a.size());
    if(target.size()!=a.size()||s<0)throw std::invalid_argument("target/strength");
    s=std::min(s,n);std::vector<char> used(n),source(n);
    for(int i=0;i<n;++i){int x=target[i];if(x==-1){source[a[i]]=1;continue;}
        if(x<0||x>=n||used[x]||a[i]>x+s)return 0;
        used[x]=1;
    }
    int ptr=0,open=0;M ways=1%mod;
    for(int x=0;x<n;++x)if(!used[x]){
        while(ptr<n&&ptr<=x+s)open+=source[ptr++];
        if(open==0)return 0;
        ways=mul(ways,open--,mod);
    }
    return ways;
}
inline std::vector<int> lex_max_mountain_relabel(int n,int k) {
    if(k<1||n<k||n-k>=k)throw std::invalid_argument("mountain length");
    detail::size(k);std::vector<int> p(k);std::iota(p.begin(),p.end(),0);
    std::reverse(p.begin()+2*k-n-1,p.end());return p;
}
// Move individual items to the right end until each color forms one block.
inline int min_single_tail_moves_to_color_blocks(const std::vector<int>& a) {
    int n=detail::size(a.size());std::map<int,int> id;std::vector<int> first,last,freq,groups(n);
    for(int i=0;i<n;++i){auto [it,newid]=id.try_emplace(a[i],int(id.size()));int c=it->second;groups[i]=c;
        if(newid){first.push_back(i);last.push_back(i);freq.push_back(0);}
        last[c]=i;++freq[c];
    }
    std::vector<int> dp(n+1),remaining=freq;int keep=0;
    for(int i=0;i<n;++i){int c=groups[i];keep=std::max(keep,dp[i]+remaining[c]);--remaining[c];dp[i+1]=dp[i];
        if(i==last[c])dp[i+1]=std::max(dp[i+1],dp[first[c]]+freq[c]);}
    return n-std::max(keep,dp[n]);
}
inline std::vector<char> permutation_value_multiple_jump_wins(const std::vector<int>& p) {
    detail::permutation(p);int n=int(p.size());std::vector<int> pos(n);std::vector<char> win(n);
    for(int i=0;i<n;++i)pos[p[i]]=i;
    for(int x=n-1;x>=0;--x){int i=pos[x],d=x+1;
        for(int j=i-d;j>=0;j-=d)if(p[j]>x&&!win[j]){win[i]=1;break;}
        for(int j=i+d;j<n&&!win[i];j+=d)if(p[j]>x&&!win[j])win[i]=1;
    }
    return win;
}
struct StayOrCycleReward {std::int64_t score{};int advance_steps{};};
inline StayOrCycleReward maximum_stay_or_cycle_reward(const std::vector<int>& p,const std::vector<int>& reward,int start,std::uint64_t k){
    detail::permutation(p);int n=int(p.size());
    if(reward.size()!=p.size()||start<0||start>=n||k>1000000000)throw std::invalid_argument("cycle reward inputs");
    if(!k)return {};
    StayOrCycleReward ans{std::numeric_limits<std::int64_t>::min(),0};std::int64_t sum=0;int v=start;
    for(int j=0;j<n&&std::uint64_t(j)<k;++j){
        auto value=sum+std::int64_t(k-j)*reward[v];if(value>ans.score)ans={value,j};sum+=reward[v];v=p[v];if(v==start)break;
    }
    return ans;
}
inline bool first_decrement_and_swap_wins(const std::vector<int>& a) {
    if(a.size()<2||*std::min_element(a.begin(),a.end())<0)throw std::invalid_argument("decrement-swap game input");
    return a[0]>*std::min_element(a.begin()+1,a.end());
}
}
