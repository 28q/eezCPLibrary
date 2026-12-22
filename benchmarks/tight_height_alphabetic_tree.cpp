#include "../fast/dp/TightHeightAlphabeticTree.hpp"
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <random>
#include <unordered_map>
using namespace std;
using S=eez::fast::TightHeightAlphabeticTree;
using I=S::I64;
using W=S::Wide;
using Table=vector<vector<S::Cost>>;
constexpr W inf=W(1)<<120;
// Independent interval-tree DP; prune oversized subtrees and compute full
// capacity subtrees from depth-h prefix sums, rather than recursing into them.
static W intervals(const Table&c,int h){
 const int n=c.size();
 if(n==0)return 0;
 vector<vector<W>>pref(h+1,vector<W>(n+1));
 vector<vector<int>>undef(h+1,vector<int>(n+1));
 for(int d=0;d<=h;d++)for(int i=0;i<n;i++){
   pref[d][i+1]=pref[d][i]+c[i][d].value_or(0);
   undef[d][i+1]=undef[d][i]+!c[i][d];
 }
 unordered_map<uint64_t,W> memo;
 auto rec=[&](auto&&self,int l,int r,int d)->W{
  int cap=1<<(h-d);
  if(r-l>cap)return inf;
  if(r-l==1)return c[l][d]?W(*c[l][d]):inf;
  if(r-l==cap)return undef[h][r]!=undef[h][l]?inf:pref[h][r]-pref[h][l];
  uint64_t key=(uint64_t(l)*(n+1)+r)*(h+1)+d;
  auto found=memo.find(key);if(found!=memo.end())return found->second;
  W best=inf;for(int k=max(l+1,r-cap/2);k<=min(r-1,l+cap/2);k++){
   W a=self(self,l,k,d+1);if(a==inf)continue;
   W b=self(self,k,r,d+1);if(b!=inf)best=min(best,a+b);
  }
  return memo.emplace(key,best).first->second;
 };
 return rec(rec,0,n,0);
}
int main(){
    mt19937_64 gen(8521010);
    for(auto [h,slack]:vector<pair<int,int>>{
          {10,24},{11,144},{13,9},{10,0},{14,16344},{15,32668}
    }){
        int n=(1<<h)-slack;
        Table c(n,vector<S::Cost>(h+1));
        for(auto& row:c)for(auto& v:row)v=I(gen()%2001)-1000;
        auto f=[&](int i,int d){return c[i][d];};
        vector<double> ms[3];W goal=intervals(c,h);
        for(int p=0;p<5;++p)for(int t=0;t<3;++t){
            int mode=(p+t)%3;
            auto start=chrono::steady_clock::now();
            W value=inf;
            if(mode==0)value=intervals(c,h);
            else if(auto r=S::solve(n,h,f,{mode==2}))value=r->cost;
            ms[mode].push_back(chrono::duration<double,milli>(chrono::steady_clock::now()-start).count());
            if(value!=goal)abort();
        }
        for(auto& v:ms)sort(v.begin(),v.end());
        cout<<"N="<<n<<" H="<<h<<" D="<<slack<<" interval_dp="<<ms[0][2]
            <<" ms score="<<ms[1][2]<<" ms score+witness="<<ms[2][2]<<" ms"<<endl;
    }
}
