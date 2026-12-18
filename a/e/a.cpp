#include "../../template/template.hpp"
#include "../../modint/arbitrary-modint.hpp"

void yamada::solve()
{
	IN(N,T);
	using mint=ArbitraryModInt;
	mint::set_mod(T*2);
	rep(N){
		IN(A,B,C,D);
		ll E=C+D;
		mint l0=-A-C;
		mint r0=A-C+1;
		mint l1=T-B-E;
		mint r1=T+B-E+1;
		if(A==T)r0-=1;
		if(B==T)r1-=1;
		/* if(A==0&&B==0){ */
		/* 	out=l0==l1?l0.get():-1; */
		/* 	continue; */
		/* } */
		auto check=[&](mint l,mint k,mint r)->bool{
			ll L=l.get();
			ll K=k.get();
			ll R=r.get();
			if(L>=R)return K<R||L<=K;
			return L<=K&&K<R;
		};
		/* if(A==0||B==0){ */
		/* 	if(B==0){swap(l0,l1);swap(r0,r1);} */
		/* 	out=check(l1,l0,r1)?l0.get():-1; */
		/* 	continue; */
		/* } */
		err(l0,r0,l1,r1);
		ll ans=infLL;
		if(check(l0,0,r0)&&check(l1,0,r1))amin(ans,0);
		if(check(l0,l1,r0))amin(ans,l1.get());
		if(check(l1,l0,r1))amin(ans,l0.get());
		out=ans==infLL?-1:ans;
	}
}
