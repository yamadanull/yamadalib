#include "../../template/template.hpp"
#include "../../geometry/integer-geometry.hpp"

void yamada::solve()
{
	IN(N,K,A=LL*N,C=LL*N,D=LL*N);
	auto B=mkrui(A);
	auto E=mkrui(C);
	auto F=[&]->vl{
		auto ans=Iota(0,N)|MAP(i){return C[i]*B[i];}|rtov;
		return mkrui(ans);
	}();
	vl dp(N+1,infLL);
	dp[0]=0;
	out=Iota(0,K+1)|MIN(_)->ll{
		vl G(N+1,infLL);
		vl H(N+1,infLL);
		rep(i,N+1){
			if(i<N)H[i]=E[i]*B[i]-F[i]-E[i]+dp[i];
			if(i>0)G[i]=E[i]+F[i]+D[i-1];
		}
		Points ps(N+1);
		rep(i,N+1)ps[i]={B[i],H[i]};
		ps=LowerHull(ps);
		err(ps);
		ll M=len(ps);
		vl ep(N+1,infLL);
		rep(r,1,N+1){
			ll pR=bisect<ll>(-1,M-1,[&](ll pi){return ps[pi].x>=B[r];});
			assert(pR);
			auto check=[&](ll pi)->bool{
				auto p0=ps[pi];
				auto p1=ps[pi+1];
				/* return (p1.y-p0.y)/(p1.x-p0.x)>E[r]; */
				return (p1.y-p0.y)>(p1.x-p0.x)*E[r];
			};
			ll pi=bisect<ll>(-1,pR-1,check);
			ep[r]=G[r]-ps[pi].x*E[r]+ps[pi].y;
		}
		dp=ep;
		err(dp);
		return ep[N]-D.back();
	};
}
