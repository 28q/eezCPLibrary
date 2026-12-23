#include "../daily/string/ParallelBinaryTraffic.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <queue>
#include <sstream>
#include <random>
#include <string>
#include <vector>
using eez::daily::ParallelBinaryTraffic;
using S=std::size_t;
std::string bits(int x,int n){
    std::string s(S(n),'0');
    for(int i=0;i<n;++i)if(x>>i&1)s[S(i)]='1';
    return s;
}
std::uint64_t replay(std::string p,const std::string& q,const ParallelBinaryTraffic& plan){
    std::vector<S> touched(p.size(),plan.rounds());S nr=0;std::uint64_t total=0;
    plan.for_each_swap([&](S t,S i){
        assert(t==nr || (nr && t==nr-1));assert(i+1<p.size());
        assert(touched[i]!=t && touched[i+1]!=t && p[i]=='1' && p[i+1]=='0');
        touched[i]=touched[i+1]=t;nr=t+1;++total;std::swap(p[i],p[i+1]);
    });
    assert(total==plan.unit_swaps() && nr==plan.rounds() && p==q);
    return total;
}
// Actual CF1333D samples, accepted outputs are nonunique. Construct the rows in
// contest format and feed an independent checker that checks each original board snapshot.
std::string format_challenge(const std::string& board,S ticks) {
    std::string p=board;
    for(auto& c:p) c=c=='R'?'1':'0';
    auto q=p;std::sort(q.begin(),q.end());
    auto h=ParallelBinaryTraffic::solve(p,q);
    if(!h || !h->can_finish_in(ticks))return "-1";
    std::vector<std::vector<S>> rows(ticks);std::ostringstream out;
    bool ok=h->for_each_swap_in(ticks,[&](std::uint64_t t,S i){rows[S(t)].push_back(i+1);});assert(ok);
    for(const auto& row:rows){out<<row.size();for(auto i:row)out<<' '<<i;out<<'\n';}
    return out.str();
}
void judge_challenge(std::string board,S ticks,bool expected) {
    auto output=format_challenge(board,ticks);
    if(!expected){assert(output=="-1");return;}
    std::istringstream input(output);
    for(S t=0;t<ticks;t++){
        S count=0;assert(input>>count && count>0 && count<=board.size()/2);
        std::vector<bool> used(board.size(),false);auto next=board;
        for(S j=0;j<count;j++){
            S id=0;assert(input>>id && 1<=id && id<board.size());
            assert(!used[id-1]&&!used[id]&&board[id-1]=='R'&&board[id]=='L');
            used[id-1]=used[id]=true;next[id-1]='L';next[id]='R';
        }
        board.swap(next);
    }
    std::string extra;assert(!(input>>extra));assert(std::is_sorted(board.begin(),board.end()));
}
int main(){
    std::uint64_t pairs=0,plans=0,swaps=0,exact_plans=0,budget_checks=0;
    for(int n=0;n<=9;++n){
        int count=1<<n;
        std::vector<std::vector<int>> adj(S(count),std::vector<int>{});std::vector<std::string> words;
        for(int s=0;s<count;s++){
            words.push_back(bits(s,n));
            int available=s & ~(s>>1) & ((1<<std::max(n-1,0))-1);
            for(int mask=available;mask;mask=(mask-1)&available)
                adj[S(s)].push_back(s^mask^(mask<<1)); // choose any subset, one whole round
        }
        for(int p=0;p<count;p++){
            std::vector<int>d(S(count),-1);d[S(p)]=0;std::queue<int> todo;todo.push(p);
            while(!todo.empty()){
                int s=todo.front();todo.pop();
                for(int z:adj[S(s)])if(d[S(z)]<0){d[S(z)]=1+d[S(s)];todo.push(z);}
            }
            // Every nonempty simultaneous step strictly increases the binary code: a DAG.
            // Enumerate ALL attained path lengths, not just BFS minimum or an inferred range.
            std::vector<std::uint64_t> lengths(S(count),0);lengths[S(p)]=1;
            for(int v=p;v<count;v++)for(int dest:adj[S(v)])lengths[S(dest)]|=lengths[S(v)]<<1;
            for(int q=0;q<count;q++){
                auto h=ParallelBinaryTraffic::solve(words[S(p)],words[S(q)]);++pairs;
                assert(bool(h)==(d[S(q)]>=0));if(!h)continue;
                assert(h->rounds()==S(d[S(q)]));swaps+=replay(words[S(p)],words[S(q)],*h);++plans;
                for(S ticks=0;ticks<=S(n*n/4+1);ticks++){
                    ++budget_checks;const bool ok=((lengths[S(q)]>>ticks)&1)!=0;
                    assert(h->can_finish_in(ticks)==ok);
                    auto a=words[S(p)];std::vector<S> touched(S(n),ticks);S seen=0,ops=0;
                    bool emitted=h->for_each_swap_in(ticks,[&](std::uint64_t t,S i){
                        assert(t<ticks && (t==seen || (seen && t==seen-1)));
                        assert(touched[i]!=t && touched[i+1]!=t && a[i]=='1' && a[i+1]=='0');
                        touched[i]=touched[i+1]=S(t);seen=S(t)+1;++ops;std::swap(a[i],a[i+1]);
                    });
                    assert(emitted==ok);if(ok){++exact_plans;assert(a==words[S(q)] && seen==ticks && ops==h->unit_swaps());}
                    else assert(ops==0);
                }
            }
        }
    }
    {
        // https://codeforces.com/problemset/problem/1333/D , all three official examples.
        judge_challenge("RL",1,true);judge_challenge("LR",1,false);judge_challenge("RLRL",2,true);
        assert(!ParallelBinaryTraffic::solve("0x10","0010"));
        assert(!ParallelBinaryTraffic::solve("0","00"));
        assert(!ParallelBinaryTraffic::solve("01","10"));
        assert(ParallelBinaryTraffic::solve("1010","0101")->rounds()==1);
        assert(ParallelBinaryTraffic::solve("1100","0011")->rounds()==3);
    }
    // Independent time-step dynamics with board rescans; stop a token at its goal.
    std::mt19937_64 rng(483917);
    for(int trial=0;trial<1500;++trial){
        int n=1+int(rng()%110);std::string p(S(n),'0');
        for(auto& c:p)if(rng()%2)c='1';
        std::string q=p;
        for(int step=0;step<3*n;++step)for(int i=n-2;i>=0;--i)
            if(rng()%4==0 && q[S(i)]=='1'&&q[S(i+1)]=='0')std::swap(q[S(i)],q[S(i+1)]);
        auto h=ParallelBinaryTraffic::solve(p,q);assert(h);auto goals=q;
        std::vector<S> target;for(S i=0;i<q.size();++i)if(q[i]=='1')target.push_back(i);
        S t=0;
        while(p!=goals){
            auto next=p;S k=0;
            for(S i=0;i<p.size();++i)if(p[i]=='1'){
                if(i<target[k] && p[i+1]=='0')std::swap(next[i],next[i+1]);
                ++k;
            }
            assert(p!=next);p.swap(next);++t;
        }
        assert(h->rounds()==t);
    }
    {
        constexpr S m=100000;std::string p(m,'1'),z(m,'0');auto h=ParallelBinaryTraffic::solve(p+z,z+p);
        assert(h && h->rounds()==2*m-1 && h->unit_swaps()==std::uint64_t(m)*m);
        assert(h->can_finish_in(10000000000ULL) && !h->can_finish_in(10000000001ULL));
        assert(!h->can_finish_in(std::numeric_limits<std::uint64_t>::max()));
        // Every round contains only one swap despite 200k positions. Callback iteration
        // must visit the active frontier, not scan the complete array in each round.
        auto tail=ParallelBinaryTraffic::solve("1"+z+p,z+"1"+p);
        assert(tail && tail->rounds()==m);replay("1"+z+p,z+"1"+p,*tail);
    }
    std::cout<<pairs<<" subset-of-disjoint-swaps BFS pairs, "<<plans<<" shortest replays ("
             <<swaps<<" unit swaps), "<<budget_checks<<" exact round budget cases, "<<exact_plans
             <<" reconstructed nonempty schedules; 3 CF1333D sample inputs, 1500 timestep oracles, 200k stress\n";
}
