#include "template.hpp"

void yamada::solve()
{
	vl A{1,1,4,5,1,4};
	A|CHUNK(x,y){return x%2==y%2;}|EACH(a){out=a|rtov;};
	/* A|RLE|EACH(a){out=a|rtov;}; */
}
