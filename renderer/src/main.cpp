#include<cstdio>
#include "FrameBuffer.h"
int main()
{
	FrameBuffer fb(512, 512);
	fb.set(511, 4, Color{ 1,2,3 });
	fb.set(-1, 5, Color{ 9,9,9 });

	Color a = fb.get(511, 4);

	std::printf("(511,4): %d, %d, %d", a.r, a.g, a.b);

	return 0;
}