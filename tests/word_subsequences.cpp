#include "../fast/string/WordSubsequences.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <optional>
#include <random>
#include <set>
#include <stdexcept>
#include <vector>
using namespace std;
using eez::fast::WordSubsequences;
struct S{
 struct T{array<unsigned,4>a;T()=delete;explicit T(array<unsigned,4>r):a(r){}};
 unsigned p;T zero()const{return T({0,0,0,0});}T one()const{return T({1,0,0,1});}
 T add(const T&x,const T&y)const{auto z=zero();for(int j=0;j<4;++j)z.a[j]=(x.a[j]+y.a[j])%p;return z;}
 T mul(const T&x,const T&y)const{auto z=zero();for(int i=0;i<2;++i)for(int j=0;j<2;++j)for(int k=0;k<2;++k)z.a[2*i+j]=(z.a[2*i+j]+x.a[2*i+k]*y.a[2*k+j])%p;return z;}
};
using W=WordSubsequences<S>;using T=S::T;
void test(mt19937& g,int n,int Q){
 static const vector<int> A{INT32_MIN,-4,3,INT32_MAX};
 S op{g()%2u?2u:6u};auto val=[&]{auto r=op.zero();for(auto& x:r.a)x=g()%op.p;return r;};
 vector<optional<T>> final(Q);vector<vector<W::Step>> step(Q);
 for(int j=0;j<Q;++j){if(g()%4)final[j]=val();for(size_t i=0;i<A.size();++i)step[j].push_back({int(g()%(Q+1))-1,val()});}
 vector<int> s(n);for(auto& c:s)c=A[g()%A.size()];
 auto next=[&](int q,int x){return step[q][lower_bound(A.begin(),A.end(),x)-A.begin()];};
 W d(s,final,next,1000000,op);
 for(int pos=0;pos<=n;++pos){
  set<vector<int>> words;
  for(int bits=1;bits<(1<<(n-pos));++bits){vector<int> v;for(int i=pos;i<n;++i)if(bits>>(i-pos)&1)v.push_back(s[i]);words.insert(v);}
  for(int start=0;start<Q;++start){
   vector<pair<vector<int>,T>> acc;T tot=op.zero();
   for(const auto& v:words){
    int q=start;T w=op.one();
    for(int c:v){auto a=next(q,c);q=a.to;if(q<0)break;w=op.mul(w,a.weight);}
    if(q>=0&&final[q]){w=op.mul(w,*final[q]);tot=op.add(tot,w);acc.push_back({v,w});}
   }
   auto r=d.all(pos,start);assert(r.count==acc.size()&&r.total.a==tot.a);
   for(size_t k=0;k<acc.size();++k){
    auto v=d.kth(pos,start,k);assert(v&&v->size()==acc[k].first.size());
    int i=pos;
    for(size_t j=0;j<v->size();++j){while(s[i]!=acc[k].first[j])++i;assert((*v)[j]==i);++i;}
   }
   assert(!d.kth(pos,start,acc.size())&&!d.kth(pos,start,UINT64_MAX));
   vector<vector<int>> pats{{},{INT32_MIN+1},{0},{INT32_MAX},{INT32_MIN}};
   for(int j=0;j<12;++j){vector<int> v;for(int k=g()%4;k--;)v.push_back(A[g()%A.size()]);pats.push_back(v);}
   if(!acc.empty())pats.push_back(acc[g()%acc.size()].first);
   for(const auto& v:pats){
    size_t less=0,c=0;T w=op.zero();
    for(const auto& [a,b]:acc){less+=a<v;if(a.size()>=v.size()&&equal(v.begin(),v.end(),a.begin())){++c;w=op.add(w,b);}}
    auto z=d.prefix(pos,start,v);assert(z.count==c&&z.total.a==w.a&&d.less(pos,start,v)==less);
   }
  }
 }
}
int main(){
 mt19937 g(5158436);for(int j=0;j<1100;++j)test(g,g()%12,g()%4+1);
 S op{6};std::vector<optional<T>> f{op.one()};
 auto next=[&](int,int){return W::Step{0,op.one()};};
 auto fail=[]<class E>(auto fn){try{fn();assert(false);}catch(const E&){}};
 for(int n:{63,64,65,130}){
  vector<int> t(n);for(int i=0;i<n;++i)t[i]=i-12;
  W w(t,f,next,16000000,op);
  const auto cap=static_cast<__uint128_t>(1)<<64;
  __uint128_t nways=n>=65?cap:(static_cast<__uint128_t>(1)<<n)-1;
  assert(w.all(0,0).count==nways&&w.less(0,0,{999})==nways);
  assert(w.kth(0,0,0)==optional<vector<int>>{{0}});
  assert(bool(w.kth(0,0,UINT64_MAX))==(n>=65));
  auto pref=w.prefix(0,0,{t[0]});
  assert(pref.count==(n>=65?cap:static_cast<__uint128_t>(1)<<(n-1)));
 }
 {
  W w({},f,next,20,op);
  assert(!w.kth(0,0,0)&&w.all(0,0).count==0);
  fail.operator()<out_of_range>([&]{w.all(1,0);});
  fail.operator()<out_of_range>([&]{w.prefix(0,1,{});});
 }
 fail.operator()<invalid_argument>([&]{W w({}, {},next,20,op);});
 fail.operator()<length_error>([&]{W w({1,2,3},f,next,0,op);});
 fail.operator()<out_of_range>([&]{W w({1},f,[&](int,int){return W::Step{1,op.one()};},20,op);});
 cout<<"passed\n";
}
