#include "../../template/multitest-template.hpp"
#include "../../segment-tree/lazy-segment-tree-utility.hpp"
#include "../../data-structure-2d/wavelet-matrix.hpp"

void yamada::solve()
{
	IN(N,A=LL*N);
	{
		auto B=mkuni(A);
		each(a,A)a=lb(B,a);
	}
	vl Rs(N); // 初めて重複が現れる添字
	{
		ll r=0;
		max_segtree<ll> cnt(vl(N,0));
		rep(l,N){
			while(r<N && cnt()<=1){
				cnt.set(A[r],cnt[A[r]]+1);
				r++;
			}
			Rs[l]=cnt()>=2?r-1:r;
			cnt.set(A[l],cnt[A[l]]-1);
		}
	}
	err(Rs);
	WaveletMatrix<ll> wm(A);
	out=Iota(0LL,N-1)|SUM(l)->ll{
		ll r=Rs[l+1];
		return wm.range_freq(l+1,min(r+1,N),A[l],A[l]+1);
	};
}
