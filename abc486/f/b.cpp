#include "../../template/template.hpp"
#include "../../segment-tree/lazy-segment-tree-utility.hpp"

void yamada::solve()
{
	IN(N,M,AB=PR(LL,LL));
	each(a,b,AB)a=1e9-a;
	Sort(AB);
	vl L(N);
	vl cmp;
	{
		vp stk;
		rep(i,N){
			auto[a,b]=AB[i];
			ll r=a+1;
			ll l=r-b;
			while(!stk.empty() && stk.back().se>l){
				l-=stk.back().se-stk.back().fi;
				stk.pop_back();
			}
			L[i]=l;
			cmp.eb(l);
			cmp.eb(r);
		}
		cmp=mkuni(cmp);
	}
	ll K=len(cmp)-1;
	vl init(K);
	vl init2(K);
	rep(ci,K){
		ll l=cmp[ci];
		ll r=cmp[ci+1];
		init[ci]=(r-l)*(l+r-1)/2;
		init2[ci]=r-l;
	}
	auto count_man=[&](ll D)->ll{
		updatesum_lazyseg<ll> seg(init);
		updatesum_lazyseg<ll> cnt(init2);
		ll ans=0;
		rep(i,N){
			auto[a,b]=AB[i];
			ll l=max(L[i],a-D);
			ll cl=lb(cmp,l);
			ll cr=lb(cmp,a);
			ans+=seg(cl,cr)+a*cnt(cl,cr);
			if(ans>infLL)return infLL;
			seg.apply(cl,cr,0);
			cnt.apply(cl,cr,0);
			ll l2=cmp[cl];

			ll x=a-l2;
			ll y=a-l;
			ans+=(y-x)*(x+y-1)/2;
		}
		return ans;
	};
	ll D=bsearch<ll>(0,infLL,[&](ll D)->bool{ return count_man(D)<=K; });
	ll rem=K-count(D);
