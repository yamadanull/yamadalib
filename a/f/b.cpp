#include "../../template/multitest-template.hpp"

constexpr int DIV=300;
void yamada::solve()
{
	IN(N,Q);
	vvl A,B;
	vl Blaz;
	rep(l,0,N,DIV){
		ll r=min(l,l+DIV);
		A.eb(r-l);
		B.eb(r-l);
		Blaz.eb(0);
	}
	each(a,A|Join)in(a);
	ll ans=A|Join|Sum;
	rep(Q){
		IN(op,l,r); --l;
		ll L=l/DIV;
		l%=DIV;
		ll R=r/DIV;
		r%=DIV;
		if(op==1){
			if(L==R){
				rep(j,l,r)++B[L][j];
			}
			else{
				rep(i,L+1,R)++Blaz[i];
			}
		}
		else{
			if(L==R){
				if(Blaz[L]){
					--Blaz[L];
					rep(i,len(B[L]))if(!inLR(l,i,r))B[L][i]++;
				}
				else{
					rep(i,l,r){
						if(!B[L][i]){
							ans-=ceil(A[L][i],2);
							A[L][i]/=2;
						}
						else{
							--B[L][i];
						}
					}
				}
			}
			else{
