#include "../../daily/algorithm/BatchDumpSiding.hpp"
#include "../../daily/algorithm/BridgeTorchCrossing.hpp"
#include "../../daily/algorithm/CircularBeltDispatch.hpp"
#include "../../daily/algorithm/DoubleStackRailYard.hpp"
#include "../../daily/algorithm/LoadedDequeDispatch.hpp"
#include "../../daily/algorithm/OrderedPortDelivery.hpp"
#include "../../daily/algorithm/ParallelFifoYard.hpp"
#include "../../daily/algorithm/StreamingDequeDispatch.hpp"
#include "../../daily/algorithm/TimedFerryConvoys.hpp"
#include "../../daily/algorithm/TwoLaneFerryLoading.hpp"
#include <iostream>
#include <queue>
#include <set>
#include <numeric>
#include <random>
#include <cstdlib>
using namespace std;using namespace eez::daily;
using V=vector<int>;using U=uint64_t;long long checks=0;
void ck(bool x){++checks;if(!x)abort();}
V bits(int n,int mask){V a(n);for(int i=0;i<n;++i)a[i]=mask>>i&1;return a;}
void yards(int n){V p(n);iota(p.begin(),p.end(),0);
    set<V> stacks,deques;
    auto two=[&](auto&& self,int i,V a,V b,V out)->void{
        if(int(out.size())==n){stacks.insert(out);return;}
        if(i<n){a.push_back(i);self(self,i+1,a,b,out);a.pop_back();b.push_back(i);self(self,i+1,a,b,out);b.pop_back();}
        if(!a.empty()){int x=a.back();out.push_back(x);a.pop_back();self(self,i,a,b,out);a.push_back(x);out.pop_back();}
        if(!b.empty()){int x=b.back();out.push_back(x);b.pop_back();self(self,i,a,b,out);}
    };two(two,0,{},{},{});
    auto dq=[&](auto&& self,int i,deque<int> line,V out)->void{
        if(int(out.size())==n){deques.insert(out);return;}
        if(i<n){line.push_back(i);self(self,i+1,line,out);line.pop_back();}
        if(!line.empty()){int x=line.front();line.pop_front();out.push_back(x);self(self,i,line,out);out.pop_back();line.push_front(x);
            x=line.back();line.pop_back();out.push_back(x);self(self,i,line,out);}
    };dq(dq,0,{},{});
    V q=p;do{
        auto a=double_stack_rail_yard(p,q);ck(bool(a)==bool(stacks.count(q)));if(a){V out,s[2];int next=0;for(auto x:*a){
            if(x.push){ck(x.source==next++);s[x.stack].push_back(x.source);}else{ck(!s[x.stack].empty()&&s[x.stack].back()==x.source);out.push_back(x.source);s[x.stack].pop_back();}
        }ck(out==q);}
        auto b=streaming_deque_dispatch(p,q);ck(bool(b)==bool(deques.count(q)));if(b){deque<int> line;V out;int next=0;for(char c:*b){
            if(c=='P')line.push_back(next++);else if(c=='L'){out.push_back(line.front());line.pop_front();}else{out.push_back(line.back());line.pop_back();}
        }ck(out==q);}
        auto f=parallel_fifo_yard(p,q);int minimum=n;V ranks(n),tail;for(int j=0;j<n;++j)ranks[q[j]]=j;
        auto assign=[&](auto&& self,int i)->void{if(i==n){minimum=min(minimum,int(tail.size()));return;}
            for(int s=0;s<int(tail.size());++s)if(tail[s]<ranks[i]){int orig=tail[s];tail[s]=ranks[i];self(self,i+1);tail[s]=orig;}
            if(int(tail.size())<minimum){tail.push_back(ranks[i]);self(self,i+1);tail.pop_back();}
        };assign(assign,0);ck(f&&f->lanes==minimum);vector<deque<int>> lanes(minimum);
        for(int j=0;j<n;++j)lanes[f->lane[j]].push_back(j);
        for(int u:q){auto& l=lanes[f->lane[u]];ck(l.front()==u);l.pop_front();}
        auto belt=circular_belt_dispatch(p,q);deque<int> beltq(p.begin(),p.end());U cost=0;
        for(int j=0;j<n;++j){int at=int(find(beltq.begin(),beltq.end(),q[j])-beltq.begin()),m=int(beltq.size());cost+=min(at,m-at);
            for(int k=0;k<abs(belt->turns[j]);++k)if(belt->turns[j]>0){beltq.push_back(beltq.front());beltq.pop_front();}
                else{beltq.push_front(beltq.back());beltq.pop_back();}
            ck(beltq.front()==q[j]);beltq.pop_front();
        }ck(belt->rotations==cost);
    }while(next_permutation(q.begin(),q.end()));
}
void duplicate_yards(int n){
    for(int m=0;m<(1<<n);++m){auto p=bits(n,m);map<V,int>dumps;set<V>ends;
        for(int cuts=0;cuts<(1<<max(0,n-1));++cuts){V out;int l=0,tr=0;for(int i=0;i<n;++i)if(i+1==n||(cuts>>i&1)){++tr;for(int j=i;j>=l;--j)out.push_back(p[j]);l=i+1;}
            auto [it,newone]=dumps.emplace(out,tr);if(!newone)it->second=min(it->second,tr);}
        for(int cr=0;cr<(1<<n);++cr){int l=0,r=n;V out;for(int j=0;j<n;++j)out.push_back(cr>>j&1?p[l++]:p[--r]);ends.insert(out);}
        for(int k=0;k<(1<<n);++k){auto q=bits(n,k);auto a=batch_dump_siding(p,q);ck(bool(a)==bool(dumps.count(q)));
            if(a){ck(int(a->size())==dumps[q]);V sim=p;int first=0;for(auto e:*a){reverse(sim.begin()+first,sim.begin()+e);first=e;}ck(sim==q);}
            auto b=loaded_deque_dispatch(p,q);ck(bool(b)==bool(ends.count(q)));if(b){V out;int l=0,r=n;for(char c:*b)out.push_back(c=='L'?p[l++]:p[--r]);ck(out==q);}
        }
    }
}
void bridge(mt19937&r){for(int sample=0;sample<300;++sample){int n=r()%9;vector<uint32_t>a(n);for(auto&x:a)x=r()%18;
    auto sol=bridge_torch_crossing(a);if(!n){ck(sol.time==0&&sol.crossings.empty());continue;}
    int levels=1<<n;V dist(2*levels,1000000);using S=pair<int,int>;priority_queue<S,vector<S>,greater<S>>pq;dist[0]=0;pq.push({0,0});
    while(!pq.empty()){auto [t,s]=pq.top();pq.pop();if(t!=dist[s])continue;int side=s/levels,mask=s%levels;
        for(int u=0;u<n;++u)if((mask>>u&1)==side)for(int v=u;v<n;++v)if((mask>>v&1)==side){
            int next=(1-side)*levels+(mask^((1<<u)|(1<<v)));int cost=t+int(max(a[u],a[v]));
            if(cost<dist[next]){dist[next]=cost;pq.push({cost,next});}
        }}ck(sol.time==U(dist.back()));int mask=0,side=0;U total=0;for(auto [u,v]:sol.crossings){ck((mask>>u&1)==side && (mask>>v&1)==side);
            total+=max(a[u],a[v]);mask^=(1<<u)|(1<<v);side^=1;}ck(total==sol.time && mask==levels-1);
}}
void boxes(mt19937&r){
    for(int rep=0;rep<4500;++rep){int n=r()%10,cap=r()%7,L=r()%17,R=r()%14;U W=r()%15,t=r()%6;
        vector<U>w(n),a(n);V ports(n),cars(n);for(int i=0;i<n;++i){w[i]=r()%8;a[i]=(i?a[i-1]:0)+r()%8;ports[i]=int(r()%4);cars[i]=1+int(r()%6);}
        int cost=100000;pair<U,int> best{1000000,100};for(int cuts=0;cuts<(1<<max(0,n-1));++cuts){
            int s=0,legs=0,tr=0;U tm=0;bool okp=true,okf=true;
            for(int i=0;i<n;++i)if(i+1==n||(cuts>>i&1)){++tr;int sz=i-s+1;
                okp&=sz<=cap && accumulate(w.begin()+s,w.begin()+i+1,U(0))<=W;okf&=sz<=cap;
                legs+=2;for(int j=s+1;j<=i;++j)legs+=ports[j]!=ports[j-1];tm=max(a[i],(tr==1?0:tm+t))+t;s=i+1;}
            if(okp)cost=min(cost,legs);
            if(okf)best=min(best,make_pair(tm,tr));
        }
        auto del=ordered_port_delivery(ports,w,cap,W);ck(bool(del)==(cost<100000));if(del){
            ck(del->legs==cost);int l=0,sum=0;for(int e:del->ends){ck(e>l && e-l<=cap && accumulate(w.begin()+l,w.begin()+e,U(0))<=W);
                sum+=2;for(int i=l+1;i<e;++i)sum+=ports[i]!=ports[i-1];l=e;}ck(l==n&&sum==cost);
        }
        auto fe=timed_ferry_convoys(a,cap,t);ck(bool(fe)==(best.first<1000000));
        if(fe){ck(fe->finish==best.first&&int(fe->trips.size())==best.second);int l=0;U ready=0;for(auto tr:fe->trips){ck(tr.end-l<=cap && tr.end>l && tr.depart>=max(ready,a[tr.end-1]));ready=tr.depart+2*t;l=tr.end;}ck(l==n);}
        int maxn=0;for(int m=0;m<(1<<n);++m){int l=0,rr=0,j=0;for(;j<n;++j){if(m>>j&1)l+=cars[j];else rr+=cars[j];if(l>L || rr>R)break;}maxn=max(maxn,j);}
        auto plan=two_lane_ferry_loading(cars,L,R);ck(int(plan.size())==maxn);int ls=0,rs=0;for(int j=0;j<maxn;++j)(plan[j]=='L'?ls:rs)+=cars[j];ck(ls<=L&&rs<=R);
    }
}
int main(){mt19937 rng(20261225);for(int n=0;n<=7;++n)yards(n);
    for(int n=0;n<=7;++n)duplicate_yards(n);
    bridge(rng);boxes(rng);
    vector<uint64_t>w{UINT64_MAX,0,UINT64_MAX};ck(ordered_port_delivery(V{0,0,1},w,2,UINT64_MAX)->legs==4);
    ck(timed_ferry_convoys(vector<U>{UINT64_MAX},1,0)->finish==UINT64_MAX);bool ov=false;
    try{(void)timed_ferry_convoys(vector<U>{UINT64_MAX},1,1);}catch(const overflow_error&){ov=true;}ck(ov);
    cout<<"sequence yards and transport: "<<checks<<" checks\n";
}
