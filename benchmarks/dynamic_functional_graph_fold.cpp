#include "../fast/graph/DynamicFunctionalGraphFold.hpp"
#include "../daily/graph/FunctionalGraphFold.hpp"
#include "../tests/dynamic_functional_graph_reference.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <optional>
#include <random>
#include <tuple>
#include <string_view>
#include <utility>
#include <vector>

using U=std::uint64_t;
using F=std::array<unsigned char,5>;
constexpr F id{0,1,2,3,4};
struct Compose {
    F operator()(F a,F b) const {
        F c{};
        for(unsigned i=0;i<c.size();++i)c[i]=b[a[i]];
        return c;
    }
};
const Compose op{};
struct Answer {
    int endpoint;
    F fold;
    bool operator==(const Answer&) const = default;
};
F power(F a,U k){
    F o=id;
    while(k){
       if(k&1)o=op(o,a);
       k>>=1;
       if(k)a=op(a,a);
    }
    return o;
}
using Dynamic=eez::fast::DynamicFunctionalGraphFold<F,Compose>;
class Direct {
    const std::vector<int>& to;
    const std::vector<F>& w;
    std::vector<int> stamp,pos,path;
    int timer=0;
    F sub(int l,int r)const{
      F o=id;for(int i=l;i<r;++i)o=op(o,w[path[i]]);return o;
    }
public:
    Direct(const std::vector<int>& to0,const std::vector<F>& w0):to(to0),w(w0),stamp(to.size()),pos(to.size()){}
    Answer fold(int v,U k){
      ++timer;path.clear();
      while(k>path.size()&&stamp[v]!=timer){
         stamp[v]=timer;pos[v]=path.size();
         path.push_back(v);v=to[v];
      }
      const int n=path.size();if(k==path.size())return {v,sub(0,n)};
      const int d=pos[v],C=n-d,rem=(k-d)%C;const U laps=(k-d)/C;
      return {path[d+rem],op(op(sub(0,d),power(sub(d,n),laps)),sub(d,d+rem))};
    }
};
struct Event{int type,x,y;U k;F w;};
F random_map(std::mt19937_64& r){
    F w=id;
    if(r()%2)std::shuffle(w.begin(),w.end(),r);
    else for(auto& x:w)x=r()%w.size();
    return w;
}
std::vector<Answer> run(std::vector<int> to,std::vector<F>w,const std::vector<Event>& ev,int mode){
   std::vector<Answer> out;out.reserve(ev.size());
   if(mode==1){
      Dynamic d(to,w,id,op);
      for(const auto& e:ev){
          if(e.type==0){auto a=d.fold_and_jump(e.x,e.k);out.push_back({a.endpoint,a.aggregate});}
          else if(e.type==1)d.set_next(e.x,e.y);
          else d.set_label(e.x,e.w);
      }
   }else if(mode==0){
      Direct d(to,w);
      for(const auto& e:ev){
          if(e.type==0)out.push_back(d.fold(e.x,e.k));
          else if(e.type==1)to[e.x]=e.y;
          else w[e.x]=e.w;
      }
   }else{
      std::optional<eez::daily::FunctionalGraphFold<F, Compose>> d;
      bool dirty=true;
      for(const auto& e:ev){
          if(e.type==0){
             if(dirty){d.emplace(to,w,id,op);dirty=false;}
             out.push_back({d->jump(e.x,e.k),d->fold(e.x,e.k)});
          }else if(e.type==1){dirty|=to[e.x]!=e.y;to[e.x]=e.y;}
          else{dirty|=w[e.x]!=e.w;w[e.x]=e.w;}
      }
   }
   return out;
}
template<class Topology>
std::vector<std::array<int,3>> topology_run(const std::vector<int>& next,const std::vector<Event>& e){
   Topology g(next);
   std::vector<std::array<int,3>> out;
   for(const auto x:e){
      if(x.type==1)g.set_next(x.x,x.y);
      else if(x.type==0)out.push_back({0,g.jump(x.x,x.k),0});
      else if(x.type==2){auto v=g.orbit(x.x);out.push_back({v.entry,v.tail_length,v.cycle_length});}
      else out.push_back({1,g.next(x.x),0});
   }
   return out;
}

void topology_bench(std::mt19937_64& rng) {
   using Old=eez::dynamic_functional_reference::DynamicFunctionalGraph;
   using New=eez::daily::DynamicFunctionalGraph;
   std::cout<<"original/shared unweighted object sizes "<<sizeof(Old)<<" "<<sizeof(New)<<" bytes"<<std::endl;
   constexpr int n=55000,q=75000;
   for(int shape=0;shape<2;++shape){
       std::vector<int> a(n);for(int i=0;i<n;++i)a[i]=shape?int(rng()%n):(i+1)%n;
       std::vector<Event> e;
       for(int i=0;i<q;++i){
           int x=int(rng()%n);
           e.push_back({i%4,shape||i%4!=1?x:n-1,shape?int(rng()%n):int(rng()%23),rng(),id});
       }
       std::vector<double> ms[2];
       std::vector<double> ratios;
       for(int i=0;i<13;++i){
           std::vector<std::array<int,3>> out[2];
           for(int j=0;j<2;++j){
               int p=(i+j)%2;auto st=std::chrono::steady_clock::now();
               out[p]=p?topology_run<New>(a,e):topology_run<Old>(a,e);
               ms[p].push_back(std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-st).count());
           }
           if(out[0]!=out[1])std::abort();
           ratios.push_back(ms[1].back()/ms[0].back());
       }
       for(auto& d:ms)std::sort(d.begin(),d.end());
       std::sort(ratios.begin(),ratios.end());
       std::cout<<"unweighted "<<n<<" / "<<q<<" shape="<<shape<<" old/shared median "
                <<ms[0][6]<<" / "<<ms[1][6]<<" ms, median paired ratio "<<ratios[6]<<std::endl;
   }
}
int main(int argc,char** argv){
   std::mt19937_64 r(221216);
   if(argc>1&&std::string_view(argv[1])=="topology"){
       topology_bench(r);
       return 0;
   }
   std::size_t checked=0;
   for(int it=0;it<3600;++it){
       const int n=1+r()%28;
       std::vector<int>a(n);std::vector<F>w(n);
       for(auto& x:a)x=r()%n;
       for(auto& x:w)x=random_map(r);
       std::vector<Event> e(1+r()%120);
       for(auto& x:e){x={int(r()%3),int(r()%n),int(r()%n),r()%3==0?r():r()%150,random_map(r)};}
       if(it<200)e.insert(e.end(),{{0,0,0,0,id},{0,0,0,~U(0),id},{1,0,0,0,id},{2,0,0,0,{3,1,4,0,2}},{0,0,0,~U(0),id}});
       auto gold=run(a,w,e,0);
       if(run(a,w,e,1)!=gold||run(a,w,e,2)!=gold)std::abort();
       checked+=gold.size();
   }
   std::cout<<"3600 mutable graph sequences, "<<checked<<" exact finite-function + endpoint results match direct and static rebuild"<<std::endl;
   if(argc>1)return 0;
   topology_bench(r);
   for(auto [n,q,shape]:std::vector<std::tuple<int,int,int>>{
       {11000,2400,0},{24000,3300,0},{24000,3300,1},{80000,42000,2},{24000,15000,3}
   }){
       std::vector<int>a(n);
       for(int i=0;i<n;++i)a[i]=shape==1?i:shape==2?int(r()%n):(i+1)%n;
       std::vector<F>w(n);for(auto& x:w)x=random_map(r);
       std::vector<Event> e;
       for(int i=0;i<q;++i){
           int x=r()%n;
           if(shape!=2&&i%3==1)e.push_back({1,shape==1?x:n-1,shape==1?(x^1):int(r()%20),0,id});
           if(shape!=2&&i%3==2)e.push_back({2,x,0,0,random_map(r)});
           e.push_back({0,int(r()%n),0,shape==1||shape==3?r()%4:r(),id});
       }
       std::vector<double> ms[3];
       for(int iter=0;iter<3;++iter){
           std::vector<Answer> got[3];
           for(int j=0;j<3;++j){
               const int mode=(iter+j)%3;const auto st=std::chrono::steady_clock::now();
               got[mode]=run(a,w,e,mode);
               ms[mode].push_back(std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-st).count());
           }
           if(got[0]!=got[1]||got[0]!=got[2])std::abort();
       }
       for(auto& x:ms)std::sort(x.begin(),x.end());
       std::cout<<n<<" / "<<q<<" shape="<<shape<<" direct/LCT/static rebuild medians "<<ms[0][1]<<" "<<ms[1][1]<<" "<<ms[2][1]<<std::endl;
   }
}
