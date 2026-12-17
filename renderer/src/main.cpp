#include<cstdio>
#include "FrameBuffer.h"
int main()
{
	int const W = 512;
	int const H = 512;
	FrameBuffer fb(W,H);
	for(int x = 0; x < W; x++)
		for (int y = 0; y < H; y++)
		{
			const uint8_t r = static_cast<char>(x*255/(W-1));
			const uint8_t g = static_cast<char>(y*255/(H-1));
			fb.set(x, y, Color{ r,g,60 });
		}
	if (!fb.save_bmp("out.bmp"))
	{
		std::fprintf(stderr,"Could not save the out.bmp file\n");
		return 1;
	}
	std::printf("wrote out.bmp (%dx%d)\n", W, H);

	return 0;
}