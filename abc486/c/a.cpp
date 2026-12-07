#include "../../template/template.hpp"

void yamada::solve()
{
	IN(N,K,S=STR);
	ll ans=0;
	rep(k,K){
		auto T=S|Drop(k)|Stride(K)|rtos;
		ll n=len(T);
		for(ll l=0,r=0;l<n;l=r){
			while(r<n&&T[l]==T[r])++r;
			if(T[l]=='o')++ans;
		}
	}
	out(ans);
}
