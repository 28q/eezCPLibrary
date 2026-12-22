#include "../fast/string/OfflineDistinctSubstringRanges.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <random>
#include <string>
#include <tuple>
#include <utility>
#include <vector>
using I=__int128_t;
using S=eez::fast::OfflineDistinctSubstringRanges;
using Ans=S::Result;
using Q=std::pair<int,int>;
class SAM{
    struct State{std::array<int,26> to{};int len=0,par=-1;};
    std::vector<State> s;
    int last=0;
public:
    explicit SAM(int n){s.reserve(2*n+1);s.emplace_back();}
    void clear(){s.resize(1);s[0]=State{};last=0;}
    int extend(int x){
       const int a=s.size();s.emplace_back();s[a].len=s[last].len+1;
       int p=last;
       while(p>=0&&!s[p].to[x]){s[p].to[x]=a;p=s[p].par;}
       if(p<0)s[a].par=0;
       else{
           const int b=s[p].to[x];
           if(s[p].len+1==s[b].len)s[a].par=b;
           else{
              int c=s.size();s.push_back(s[b]);s[c].len=s[p].len+1;
              while(p>=0&&s[p].to[x]==b){s[p].to[x]=c;p=s[p].par;}
              s[a].par=s[b].par=c;
           }
       }
       last=a;return a;
    }
    int size()const{return s.size();}
    int len(int i)const{return s[i].len;}
    int par(int i)const{return s[i].par;}
};
std::vector<Ans> grouped(std::string s,std::vector<Q> q,int K,int U){
  const int n=s.size();
  std::vector<int> mx(n+1),mn(n+1);std::iota(mn.begin(),mn.end(),0);
  long long left=0,right=0;
  for(auto [l,r]:q){mx[l]=std::max(mx[l],r-l);mn[r]=std::min(mn[r],l);}
  for(int i=0;i<=n;++i){left+=mx[i];right+=i-mn[i];}
  if(right<left){std::reverse(s.begin(),s.end());for(auto& [l,r]:q){const int h=l;l=n-r;r=n-h;}}
  std::vector<std::tuple<int,int,int>> ord;
  for(int i=0;i<int(q.size());++i){const auto [l,r]=q[i];if(l<r)ord.emplace_back(l,r,i);}
  std::sort(ord.begin(),ord.end());
  SAM sam(n);std::vector<Ans> out(q.size());
  int prev=-1,end=0;Ans score;
  for(auto [l,r,i]:ord){
    if(l!=prev){sam.clear();prev=l;end=l;score={};}
    while(end<r){
      const int a=sam.extend(s[end++]-'a');
      const int w=std::max(K,sam.len(sam.par(a))+1),z=std::min(U,sam.len(a));
      if(w<=z){score.count+=z-w+1;score.total_length+=(I(w)+z)*(z-w+1)/2;}
    }
    out[i]=score;
  }
  return out;
}
static void stress(){
  std::mt19937_64 rng(21987604);
  constexpr int n=200000,qn=200000;
  for(int periodic=0;periodic<2;++periodic){
    std::string a(n,'a');for(int i=0;i<n;++i)a[i]=char('a'+(periodic?i%3:rng()%26));
    std::vector<S::Query> qs(qn);
    for(auto& z:qs){z.l=rng()%(n-2000);z.r=z.l+2000+rng()%(n-z.l-1999);}
    auto t=std::chrono::steady_clock::now();
    auto ans=S::solve(a,qs);
    auto c=std::chrono::steady_clock::now();
    for(int i=0;i<qn;++i){
        I w=qs[i].r-qs[i].l;
        if(ans[i].count<1 || ans[i].count>w*(w+1)/2 || ans[i].total_length<ans[i].count ||
           ans[i].total_length>w*(w+1)*(w+2)/6)std::abort();
        if(periodic){
            // Three values for every length <=w-2, then 2 and 1 respectively.
            Ans expected{static_cast<std::int64_t>(3*(w-2)+3),
                         3*(w-2)*(w-1)/2+2*(w-1)+w};
            if(ans[i]!=expected)std::abort();
        }else if(i%9137==0){
            if(ans[i]!=grouped(a,{{qs[i].l,qs[i].r}},1,n)[0])std::abort();
        }
    }
    std::cout<<"N=Q=200000 periodic "<<periodic<<" "<<std::chrono::duration<double,std::milli>(c-t).count()
      <<" ms all bounds + "<<(periodic?"all exact closed forms":"22 independent SAM windows")<<std::endl;
  }
}
int main(int argc,char**){
  if(argc>1){stress();return 0;}
  std::mt19937_64 rng(744293);
  for(auto [n,qn,alpha,shape,k,u]:std::vector<std::tuple<int,int,int,int,int,int>>{
      {24000,2800,26,0,1,24000},{24000,2800,4,0,3,1200},
      {24000,2800,26,1,1,24000},{60000,35000,26,2,1,60000},
      {60000,35000,4,3,2,290},{24000,4,26,0,1,24000},
      {24000,2800,1,0,1,24000},{24000,2800,6,0,7,7}
  }){
    std::string s(n,'a');for(auto& c:s)c=char('a'+rng()%alpha);
    std::vector<Q> baseline;
    std::vector<S::Query> qs(qn);
    for(auto& z:qs){
      if(shape==2){z.l=0;z.r=1+rng()%n;}
      else if(shape==3){z.l=rng()%n;z.r=n;}
      else{z.l=rng()%(n/2);z.r=z.l+(shape==0?n/3+rng()%(n/8):1+rng()%12);}
      baseline.emplace_back(z.l,z.r);
    }
    std::vector<double> ms[2];
    for(int r=0;r<5;++r){
      std::vector<Ans> a[2];
      for(int j=0;j<2;++j){
        int i=(r+j)%2;
        auto t=std::chrono::steady_clock::now();
        a[i]=i?S::solve(s,qs,{k,u}):grouped(s,baseline,k,u);
        ms[i].push_back(std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t).count());
      }
      if(a[0]!=a[1])std::abort();
    }
    for(auto& d:ms)std::sort(d.begin(),d.end());
    std::cout<<n<<" / "<<qn<<" sigma="<<alpha<<" shape="<<shape<<" K="<<k<<" U="<<u
       <<" grouped="<<ms[0][2]<<" ms auto="<<ms[1][2]<<" ms"<<std::endl;
  }
}
