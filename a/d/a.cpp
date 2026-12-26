#include "../../template/template.hpp"

void yamada::solve()
{
	IN(N,M,S=STR,pos,K);
	pos=(pos-1)%M;
	vl vis(M,-1);
	vl memo;
	ll T=-1;
	rep(t,infLL){
		if(vis[pos]>=0){
			assert(vis[pos]==0);
			T=t;
			break;
		}
		vis[pos]=t;
		memo.eb(pos);
		pos=(pos+N)%M;
	}
	vl A=memo|MAP(j)->ll{return S[j]=='o';}|rtov;
	auto B=mkrui(A);
	if(B[T]==0)DIE(-1);
	auto check=[&](ll Y)->bool{ // Y年(0ind)以下にK回以上
		++Y;
		i128 k=0;
		k+=(i128)B[T]*(Y/T);
		k+=B[Y%T];
		return k>=K;
	};
	out=bisect<ll>(-1,check)+1;
}
