#include "../fast/geometry/OrthogonalRectanglePartition.hpp"
#include <chrono>
#include <cstdlib>
#include <iostream>
using S=eez::fast::OrthogonalRectanglePartition;
using P=S::Point;
using std::vector;
vector<P> comb(int n,bool both,bool four){
 const int w=3*n+8;vector<P>p{{0,0}};
 auto bottom=[&](int i,int dept){int a=3*i+4,b=a+1;p.emplace_back(a,0);p.emplace_back(a,dept);p.emplace_back(b,dept);p.emplace_back(b,0);};
 auto right=[&](int i,int dept){int a=3*i+4,b=a+1;p.emplace_back(w,a);p.emplace_back(w-dept,a);p.emplace_back(w-dept,b);p.emplace_back(w,b);};
 auto top=[&](int i,int dept){int a=3*i+4,b=a+1;p.emplace_back(b,w);p.emplace_back(b,w-dept);p.emplace_back(a,w-dept);p.emplace_back(a,w);};
 auto left=[&](int i,int dept){int a=3*i+4,b=a+1;p.emplace_back(0,b);p.emplace_back(dept,b);p.emplace_back(dept,a);p.emplace_back(0,a);};
 if(four)for(int i=0;i<n;i++)bottom(i,1+(i%3));
 p.emplace_back(w,0);
 if(both)for(int i=0;i<n;i++)right(i,2);
 p.emplace_back(w,w);
 if(four)for(int i=n;i-->0;)top(i,1+(i%3));
 p.emplace_back(0,w);
 for(int i=n;i-->0;)left(i,2);
 return p;
}
int main(){
    for(auto [n,mode]:std::vector<std::pair<int,int>>{{50,0},{1000,0},{1500,1},{800,2}}){
        auto p=comb(n,mode>=1,mode>=2);
        auto want=S::solve(p).size();
        std::vector<double> t[3];int routes=mode==0 && n==50?3:2;
        S::Options naive;naive.max_direct_ray_pairs=UINT64_MAX;
        naive.matching.max_explicit_edges=std::numeric_limits<int>::max()-1;
        S::Options force;force.max_direct_ray_pairs=0;force.matching.max_explicit_edges=0;
        for(int r=0;r<5;++r)for(int j=0;j<routes;++j){
            int path=(r+j)%routes;
            auto begin=std::chrono::steady_clock::now();
            auto rect=S::solve(p,path==0?naive:path==1?S::Options{}:force);
            t[path].push_back(std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-begin).count());
            if(rect.size()!=want)std::abort();
        }
        for(auto& a:t)std::sort(a.begin(),a.end());
        std::cout<<"N "<<p.size()<<" mode "<<mode<<" rectangles "<<want
            <<" direct+explicit "<<t[0][2]<<" ms automatic "<<t[1][2]<<" ms";
        if(routes==3)std::cout<<" forced sweep+implicit "<<t[2][2]<<" ms";
        std::cout<<std::endl;
    }
}
