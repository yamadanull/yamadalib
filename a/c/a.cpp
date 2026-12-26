#include "../../template/template.hpp"

void yamada::solve()
{
	IN(N,K,BIND(A,B)=~PR(LL,LL)[N]);
	Sort(Zip(A,B));
	auto C=range(N)|MAP(i){return A[i]*B[i];}|rtov;
	auto Brui=mkrui(B);
	auto Crui=mkrui(C);

	auto check=[&](ll c)->bool{
		ll k=c*c;
		ll i=ub(Brui,c)-1;
		k+=Crui[i];
		if(i<N){
			k+=A[i]*(c-Brui[i]);
		}
		return k<=K;
	};
	out=bisect<ll>(min<ll>(Brui[N],Isqrt(K))+1,0,check);
}
