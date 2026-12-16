#pragma once
#include<cstdint>
#include<string>
#include<vector>
struct Color
{
	uint8_t r = 0, g = 0, b = 0;
};

class FrameBuffer 
{
public:
	FrameBuffer(int width, int height);
	int width()const { return width_; }
	int height() const { return height_; }
	void set(int x, int y, Color c);
	Color get(int x, int y)const;
	void clear(Color c);

	bool save_bmp(const std::string& path)const;


private:
	int index(int x, int y) const { return y * width_ + x; }
	int width_;
	int height_;
	std::vector<Color> pixels_;
};