#include "FrameBuffer.h"
#include<algorithm>
#include<fstream>

namespace
{
	//writing the bytes in little endian to the file

	void put_u16(std::ofstream& out, uint16_t v)
	{
		out.put(static_cast<char>(v & 0xFF));
		out.put(static_cast<char> (v >> 8 & 0xFF));
	}

	void put_u32(std::ofstream& out, uint32_t v)
	{
		out.put(static_cast<char> (v & 0xFF));
		out.put(static_cast<char>((v >> 8) & 0xFF));
		out.put(static_cast<char>((v >> 16) & 0xFF));
		out.put(static_cast<char>((v >> 24) & 0xFF));
	}
}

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



bool FrameBuffer::save_bmp(const std::string& path)const
{
	const int row_bytes = width_ * 3;
	const int padding = (4 - (row_bytes % 4)) % 4;
	const int padded_row = row_bytes + padding;
	const uint32_t pixel_bytes = static_cast<uint32_t>(padded_row) * static_cast<uint32_t>(height_);

	//opening the file in binary mode
	std::ofstream out(path, std::ios::binary);

	if (!out)			// file does not exist
		return false;

	out.put('B');
	out.put('M');
	put_u32(out, 54 + pixel_bytes);
	put_u16(out, 0);
	put_u16(out, 0);
	put_u32(out, 54);


	put_u32(out, 40);
	put_u32(out, width_);
	put_u32(out, height_);
	put_u16(out, 1);
	put_u16(out, 24);
	put_u32(out, 0);
	put_u32(out, 0);
	put_u32(out, 0);
	put_u32(out, 0);
	put_u32(out, 0);
	put_u32(out, 0);

	for (int y = height_-1; y >= 0; y--)
	{
		for (int x = 0; x < width_; x++)
		{
			const Color c = pixels_[index(x, y)];
			out.put(static_cast<char>(c.b));
			out.put(static_cast<char>(c.g));
			out.put(static_cast<char>(c.r));
		}
		for (int p = 0; p < padding; p++)
			out.put(static_cast<char>(0));
	}

	return out.good();
}



