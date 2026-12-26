#include "../daily/algorithm/CrossBlastWalls.hpp"
#include "../daily/algorithm/WatcherShadowRoute.hpp"
#include "../daily/algorithm/RefillMedicineRoute.hpp"
#include "../daily/algorithm/LetterTeleportRoute.hpp"
#include "../daily/algorithm/RowQuotaHarvest.hpp"
#include "../daily/algorithm/MonotoneSignedBoardGame.hpp"
#include "../daily/algorithm/WindowPaintExteriorColors.hpp"
#include "../daily/algorithm/StraightRunRepair.hpp"
#include "../daily/algorithm/FreeWalkSquareWarp.hpp"
#include "../daily/algorithm/LeastMonotoneBoardWord.hpp"
#include <cassert>
#include <cstdlib>
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily::board;
namespace {
int checks=0;
void check(bool b){++checks;if(!b)std::abort();}
template<class F> std::vector<int> neighbors(int n,int h,int w,F allow,int start){
    std::vector<int> d(n,-1),q(1,start);d[start]=0;
    for(std::size_t i=0;i<q.size();++i)for(int u=0;u<n;++u)if(d[u]<0&&allow(q[i]/w,q[i]%w,u/w,u%w,h,w)){
        d[u]=d[q[i]]+1;q.push_back(u);
    }
    return d;
}
void run(){
    std::mt19937 rng(317348);auto ri=[&](int n){return int(rng()%n);};
    for(int it=0;it<2500;++it){
        int h=1+ri(4),w=1+ri(4),n=h*w; std::vector<Cell> visits;
        Bits walls(h,std::string(w,'#'));int count=n;std::vector<std::int64_t> want;
        for(int m=0;m<30;++m){
            int r=ri(h),c=ri(w);visits.push_back({r,c});
            if(walls[r][c]=='#'){walls[r][c]='.';--count;}
            else for(auto [dr,dc]:std::vector<Cell>{{0,1},{0,-1},{1,0},{-1,0}})
                for(int a=r+dr,b=c+dc;a>=0&&a<h&&b>=0&&b<w;a+=dr,b+=dc)if(walls[a][b]=='#'){walls[a][b]='.';--count;break;}
            want.push_back(count);
        }
        check(want==cross_blast_walls(h,w,visits));
        Matrix a(h,std::vector<std::int32_t>(w));Bits word(h,std::string(w,'a')),marks=word,land=word,tel=word;
        for(int i=0;i<h;++i)for(int j=0;j<w;++j){
            a[i][j]=ri(9)-4;word[i][j]=char('a'+ri(4));marks[i][j]="xo."[ri(3)];land[i][j]=ri(4)?'.':'#';tel[i][j]="..#abc"[ri(6)];
        }
        int s=ri(n),t=ri(n);Cell start{s/w,s%w},goal{t/w,t%w};land[s/w][s%w]=land[t/w][t%w]='.';
        if(tel[s/w][s%w]=='#')tel[s/w][s%w]='.';
        if(tel[t/w][t%w]=='#')tel[t/w][t%w]='.';
        auto td=neighbors(n,h,w,[&](int x,int y,int u,int v,int,int){return tel[u][v]!='#'&&(std::abs(x-u)+std::abs(y-v)==1||(tel[x][y]>='a'&&tel[x][y]==tel[u][v]));},s);
        check(letter_teleport_route(tel,start,goal)==td[t]);
        std::vector<std::vector<int>> war(n,std::vector<int>(n,1000));
        for(int i=0;i<n;++i)for(int j=0;j<n;++j){
            int r=std::abs(i/w-j/w),c=std::abs(i%w-j%w);
            if(land[i/w][i%w]=='.'&&land[j/w][j%w]=='.'&&std::max(r,c)<=2)war[i][j]=r+c<=1?0:1;
        }
        for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)war[i][j]=std::min(war[i][j],war[i][k]+war[k][j]);
        check(free_walk_square_warp(land,start,goal)==(war[s][t]==1000?-1:war[s][t]));
        int k=1+ri(5),best=1000;
        for(int r=0;r<h;++r)for(int c=0;c<w;++c)for(int v=0;v<2;++v){
            int cost=0;for(int j=0;j<k;++j){int x=r+j*v,y=c+j*(1-v);
                if(x>=h||y>=w||marks[x][y]=='x'){cost=1000;break;}cost+=marks[x][y]=='.';}
            best=std::min(best,cost);
        }
        auto seg=straight_run_repair(marks,k);check((seg?seg->repairs:1000)==best);
        if(seg){int cost=0;for(int j=0;j<k;++j){int x=seg->begin.r+j*seg->vertical,y=seg->begin.c+j*!seg->vertical;check(x<h&&y<w&&marks[x][y]!='x');cost+=marks[x][y]=='.';}check(cost==best);}
        int kh=1+ri(h),kw=1+ri(w);auto exterior=window_paint_exterior_colors(a,kh,kw);
        for(int r=0;r<=h-kh;++r)for(int c=0;c<=w-kw;++c){
            std::set<int> outside;
            for(int x=0;x<h;++x)for(int y=0;y<w;++y)if(x<r||x>=r+kh||y<c||y>=c+kw)outside.insert(a[x][y]);
            check(static_cast<std::size_t>(exterior[r][c])==outside.size());
        }
        std::vector<int> quota(h);for(int& q:quota)q=ri(5);
        int harvest=0;std::string least;std::vector<Cell> path;
        auto all=[&](auto&& self,int r,int c)->void{
            path.push_back({r,c});
            if(r==h-1&&c==w-1){
                std::string read;std::vector<std::vector<int>> bins(h);
                for(auto [x,y]:path){read+=word[x][y];if(a[x][y]>0)bins[x].push_back(a[x][y]);}
                if(least.empty()||read<least)least=read;
                int sum=0;for(int x=0;x<h;++x){std::sort(bins[x].rbegin(),bins[x].rend());for(int j=0;j<std::min<int>(quota[x],bins[x].size());++j)sum+=bins[x][j];}
                harvest=std::max(harvest,sum);
            }else{
                if(r+1<h)self(self,r+1,c);
                if(c+1<w)self(self,r,c+1);
            }
            path.pop_back();
        };all(all,0,0);check(row_quota_harvest(a,quota)==harvest);check(least_monotone_board_word(word)==least);
        auto game=[&](auto&& self,int r,int c,int score,bool first)->int{
            if(r==h-1&&c==w-1)return score;
            int res=first?-1000:1000;
            for(auto [u,v]:std::vector<Cell>{{r+1,c},{r,c+1}})if(u<h&&v<w){
                int nx=self(self,u,v,score+(first?1:-1)*a[u][v],!first);
                res=first?std::max(res,nx):std::min(res,nx);
            }
            return res;
        };
        check(monotone_signed_board_game(a)==game(game,0,0,0,true));
        std::vector<BoardMedicine> meds;
        for(int j=0;j<4;++j){int x=ri(n);if(land[x/w][x%w]=='.')meds.push_back({{x/w,x%w},ri(7)});}
        using St=std::array<int,3>;std::set<St> seen;std::vector<St> q;
        auto put=[&](int p,int e,int f){St z{p,e,f};if(seen.insert(z).second)q.push_back(z);};
        put(s,0,0);bool possible=false;
        for(std::size_t j=0;j<q.size();++j){
            auto [p,e,f]=q[j];if(p==t){possible=true;break;}
            for(std::size_t i=0;i<meds.size();++i)if(!(f>>i&1)&&meds[i].cell==Cell{p/w,p%w})put(p,meds[i].energy,f|(1<<i));
            if(e)for(int u=0;u<n;++u)if(land[u/w][u%w]=='.'&&std::abs(u/w-p/w)+std::abs(u%w-p%w)==1)put(u,e-1,f);
        }
        check(refill_medicine_route(land,start,goal,meds)==possible);
        if(s!=t){
            Bits z(h,std::string(w,'.'));for(auto& row:z)for(char& ch:row)ch="....#<>^v"[ri(9)];
            z[s/w][s%w]='S';z[t/w][t%w]='G';
            auto safe=[&](int x,int y){
                if(std::string(".SG").find(z[x][y])==std::string::npos)return false;
                for(int i=0;i<h;++i)for(int j=0;j<w;++j){
                    char ch=z[i][j];int dr=(ch=='v')-(ch=='^'),dc=(ch=='>')-(ch=='<');
                    if(!dr&&!dc)continue;
                    for(int u=i+dr,v=j+dc;u>=0&&u<h&&v>=0&&v<w;u+=dr,v+=dc){
                        if(std::string(".SG").find(z[u][v])==std::string::npos)break;
                        if(x==u&&y==v)return false;
                    }
                }
                return true;
            };
            auto d=neighbors(n,h,w,[&](int x,int y,int u,int v,int,int){return std::abs(x-u)+std::abs(y-v)==1&&safe(u,v);},s);
            check(watcher_shadow_route(z)==(safe(s/w,s%w)?d[t]:-1));
        }
    }
    check(cross_blast_walls(2147483647,2147483647,{{0,0},{0,0}}).back()==4611686014132420606LL);
    check(monotone_signed_board_game({{0,INT32_MIN,INT32_MAX}})==std::int64_t(INT32_MIN)-INT32_MAX);
    std::cout<<checks<<" oracle/witness checks passed\n";
}
}
int main(){run();}
