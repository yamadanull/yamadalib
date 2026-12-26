#include "../../template/template.hpp"

const int X=6;
void yamada::solve()
{
	IN(S=STR,K,W);
	using arr=array<i128,X>;
	map<pl,tuple<ll,arr,ll>> memo;
	map<ll,tuple<ll,arr,ll>> neno;
	auto[siz,cnt,dir]=[&](this auto F,ll K,ll W)->tuple<ll,arr,ll>{
		if(neno.count(K)){
			auto[siz,cnt,dir]=neno[K];
			if(siz<=W)return neno[K];
		}
		if(memo.count(mkp(K,W)))return memo[mkp(K,W)];
		ll w=0,d=0;
		arr ans{};
		if(W==0);
		else if(K==0)w=1,ans[0]=1;
		else{
			bool fn=1;
			each(i,c,S|Enumerate){
				ll wadd=0;
				arr bns{};
				ll dir=0;
				if(c=='L'){
					wadd=1;
					dir=1;
				}
				else if(c=='R'){
					wadd=1;
					dir=-1;
				}
				else{
					tie(wadd,bns,dir)=F(K-1,W-w);
					rotate(bns.begin(),bns.begin()+(X-d)%X,bns.end());
				}
				each(a,b,Zip(ans,bns))a+=b;
				d=modulo<ll>(d+dir,X);
				w+=wadd;
				if(w==W){
					fn=0;
					break;
				}
			}
			if(fn){
				return neno[K]={w,ans,d};
			}
		}
		return memo[mkp(K,W)]={w,ans,d};
	}(K,W);
	err(cnt);

	ll R=cnt[1]+cnt[2]-cnt[4]-cnt[5];
	ll C=cnt[0]*2-cnt[3]*2+cnt[1]-cnt[2]-cnt[4]+cnt[5];
	err(R,C);
	ll ans=abs(R);
	if(abs(C)>abs(R)){
		ll rem=abs(C)-abs(R);
		ll cnt03=min<i128>(cnt[C>0?0:3],rem/2);
		err(cnt03,rem);
		rem-=cnt03*2;
		ans+=cnt03+rem;
	}
	out=ans;
}
