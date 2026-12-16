#include "FrameBuffer.h"
#include<algorithm>
#include<fstream>

FrameBuffer::FrameBuffer(int width, int height)
	:width_(width),height_(height), pixels_(static_cast<size_t>(width)*height)
{ }

void FrameBuffer::set(int x, int y,Color c)
{
	if (x < 0 || x >= width_ || y < 0 || y >= height_)
		return;
	pixels_[index(x, y)] = c;
}

Color FrameBuffer::get(int x, int y) const
{
	if (x < 0 || x >= width_ || y < 0 || y >= height_)
		return Color{};
	return pixels_[index(x, y)];
}

void FrameBuffer::clear(Color c)
{
	std::fill(pixels_.begin(), pixels_.end(), c);
}

