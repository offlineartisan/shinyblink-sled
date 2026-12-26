// Color conversion, mostly.
//
// Copyright (c) 2019, Adrian "vifino" Pistol <vifino@tty.sh>
// 
// Permission to use, copy, modify, and/or distribute this software for any
// purpose with or without fee is hereby granted, provided that the above
// copyright notice and this permission notice appear in all copies.
// 
// THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES
// WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF
// MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR
// ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
// WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN
// ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF
// OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.

#include "types.h"

static const byte hsv_region_factor[256][2] = {
	{0,255}, {0,249}, {0,243}, {0,237}, {0,231}, {0,225}, {0,219}, {0,213},
	{0,207}, {0,201}, {0,195}, {0,189}, {0,183}, {0,177}, {0,171}, {0,165},
	{0,159}, {0,153}, {0,147}, {0,141}, {0,135}, {0,129}, {0,123}, {0,117},
	{0,111}, {0,105}, {0, 99}, {0, 93}, {0, 87}, {0, 81}, {0, 75}, {0, 69},
	{0, 63}, {0, 57}, {0, 51}, {0, 45}, {0, 39}, {0, 33}, {0, 27}, {0, 21},
	{0, 15}, {0,  9}, {0,  3}, {1,  0}, {1,  6}, {1, 12}, {1, 18}, {1, 24},
	{1, 30}, {1, 36}, {1, 42}, {1, 48}, {1, 54}, {1, 60}, {1, 66}, {1, 72},
	{1, 78}, {1, 84}, {1, 90}, {1, 96}, {1,102}, {1,108}, {1,114}, {1,120},
	{1,126}, {1,132}, {1,138}, {1,144}, {1,150}, {1,156}, {1,162}, {1,168},
	{1,174}, {1,180}, {1,186}, {1,192}, {1,198}, {1,204}, {1,210}, {1,216},
	{1,222}, {1,228}, {1,234}, {1,240}, {1,246}, {1,252}, {2,255}, {2,249},
	{2,243}, {2,237}, {2,231}, {2,225}, {2,219}, {2,213}, {2,207}, {2,201},
	{2,195}, {2,189}, {2,183}, {2,177}, {2,171}, {2,165}, {2,159}, {2,153},
	{2,147}, {2,141}, {2,135}, {2,129}, {2,123}, {2,117}, {2,111}, {2,105},
	{2, 99}, {2, 93}, {2, 87}, {2, 81}, {2, 75}, {2, 69}, {2, 63}, {2, 57},
	{2, 51}, {2, 45}, {2, 39}, {2, 33}, {2, 27}, {2, 21}, {2, 15}, {2,  9},
	{2,  3}, {3,  0}, {3,  6}, {3, 12}, {3, 18}, {3, 24}, {3, 30}, {3, 36},
	{3, 42}, {3, 48}, {3, 54}, {3, 60}, {3, 66}, {3, 72}, {3, 78}, {3, 84},
	{3, 90}, {3, 96}, {3,102}, {3,108}, {3,114}, {3,120}, {3,126}, {3,132},
	{3,138}, {3,144}, {3,150}, {3,156}, {3,162}, {3,168}, {3,174}, {3,180},
	{3,186}, {3,192}, {3,198}, {3,204}, {3,210}, {3,216}, {3,222}, {3,228},
	{3,234}, {3,240}, {3,246}, {3,252}, {4,255}, {4,249}, {4,243}, {4,237},
	{4,231}, {4,225}, {4,219}, {4,213}, {4,207}, {4,201}, {4,195}, {4,189},
	{4,183}, {4,177}, {4,171}, {4,165}, {4,159}, {4,153}, {4,147}, {4,141},
	{4,135}, {4,129}, {4,123}, {4,117}, {4,111}, {4,105}, {4, 99}, {4, 93},
	{4, 87}, {4, 81}, {4, 75}, {4, 69}, {4, 63}, {4, 57}, {4, 51}, {4, 45},
	{4, 39}, {4, 33}, {4, 27}, {4, 21}, {4, 15}, {4,  9}, {4,  3}, {5,  0},
	{5,  6}, {5, 12}, {5, 18}, {5, 24}, {5, 30}, {5, 36}, {5, 42}, {5, 48},
	{5, 54}, {5, 60}, {5, 66}, {5, 72}, {5, 78}, {5, 84}, {5, 90}, {5, 96},
	{5,102}, {5,108}, {5,114}, {5,120}, {5,126}, {5,132}, {5,138}, {5,144},
	{5,150}, {5,156}, {5,162}, {5,168}, {5,174}, {5,180}, {5,186}, {5,192},
	{5,198}, {5,204}, {5,210}, {5,216}, {5,222}, {5,228}, {5,234}, {5,240}
};

static const byte hsv_channel_idx[6][3] = {
	{0, 1, 2},
	{1, 0, 2},
	{2, 0, 1},
	{2, 1, 0},
	{1, 2, 0},
	{0, 2, 1},
};

RGB HSV2RGB(HSV hsv)
{
	byte region, factor, p, m;
	byte ch[3];

	if (hsv.s == 0)
	{
		return RGB(hsv.v, hsv.v, hsv.v);
	}

	region = hsv_region_factor[hsv.h][0];
	factor = hsv_region_factor[hsv.h][1];

	p = (hsv.v * (255 - hsv.s)) >> 8;
	m = (hsv.v * (255 - ((hsv.s * factor) >> 8))) >> 8;

	ch[0] = hsv.v;
	ch[1] = m;
	ch[2] = p;

	return RGB(
		ch[hsv_channel_idx[region][0]],
		ch[hsv_channel_idx[region][1]],
		ch[hsv_channel_idx[region][2]]
	);
}

HSV RGB2HSV(RGB rgb)
{
	HSV hsv;
	byte rgbMin, rgbMax;

	rgbMin = rgb.red < rgb.green ? (rgb.red < rgb.blue ? rgb.red : rgb.blue) : (rgb.green < rgb.blue ? rgb.green : rgb.blue);
	rgbMax = rgb.red > rgb.green ? (rgb.red > rgb.blue ? rgb.red : rgb.blue) : (rgb.green > rgb.blue ? rgb.green : rgb.blue);

	hsv.v = rgbMax;
	if (hsv.v == 0)
	{
		hsv.h = 0;
		hsv.s = 0;
		return hsv;
	}

	hsv.s = 255 * (int32_t) (rgbMax - rgbMin) / hsv.v;
	if (hsv.s == 0)
	{
		hsv.h = 0;
		return hsv;
	}

	if (rgbMax == rgb.red)
		hsv.h = 0 + 43 * (rgb.green - rgb.blue) / (rgbMax - rgbMin);
	else if (rgbMax == rgb.green)
		hsv.h = 85 + 43 * (rgb.blue - rgb.red) / (rgbMax - rgbMin);
	else
		hsv.h = 171 + 43 * (rgb.red - rgb.green) / (rgbMax - rgbMin);

	return hsv;
}

RGB RGBlerp(byte v, RGB rgbA, RGB rgbB) {
	RGB rgb;
	rgb.red = (byte) rgbA.red + ((((uint) rgbB.red - rgbA.red) * v) / 255);
	rgb.green = (byte) rgbA.green + ((((uint) rgbB.green - rgbA.green) * v) / 255);
	rgb.blue = (byte) rgbA.blue + ((((uint) rgbB.blue - rgbA.blue) * v) / 255);
	rgb.alpha = (byte) rgbA.alpha + ((((uint) rgbB.alpha - rgbA.alpha) * v) / 255);
	return rgb;
}
