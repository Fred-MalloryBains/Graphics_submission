#include "draw-ex.hpp"

#include <algorithm>

#include <cstring> // for std::memcpy()

#include "draw.hpp"
#include "image.hpp"
#include "surface-ex.hpp"

void draw_ex_line_solid(SurfaceEx& surf, Vec2f aBegin, Vec2f aEnd, ColorU8_sRGB color)
{
	if( !clip_line( surf.clip_area(), aBegin, aEnd ) ) return;

    float dx = aEnd.x - aBegin.x;
    float dy = aEnd.y - aBegin.y;

    float adx = std::abs(dx);
    float ady = std::abs(dy);

    int steps = (int)std::max(adx, ady);
    if (steps == 0) {
        surf.set_pixel_srgb((int)std::round(aBegin.x),
                            (int)std::round(aBegin.y),
                            color);
        return;
    }

    float x_inc = dx / steps;
    float y_inc = dy / steps;

    float x = aBegin.x;
    float y = aBegin.y;

    for (int i = 0; i <= steps; i++) {
        int px = (int)std::round(x);
        int py = (int)std::round(y);
        if (px >= 0 && py >= 0 &&
            px < static_cast<int>(surf.get_width()) && py < static_cast<int>(surf.get_height())) {
            surf.set_pixel_srgb(px, py, color);
        }
        x += x_inc;
        y += y_inc;
    }
}

void blit_ex_solid( SurfaceEx& aSurface, ImageRGBA const& aImage, Vec2f aPosition )
{
	
	int startx = std::max(static_cast<int>(aPosition.x), 0);
	int starty = std::max(static_cast<int>(aPosition.y), 0);
	int endx = std::min(static_cast<int>(aPosition.x) + static_cast<int>(aImage.get_width()), 
	                    static_cast<int>(aSurface.get_width()));
	int endy = std::min(static_cast<int>(aPosition.y) + static_cast<int>(aImage.get_height()), 
	                    static_cast<int>(aSurface.get_height()));

	// Iterate over the surface coordinates
	for (int y = starty; y < endy; y++) {
		for (int x = startx; x < endx; x++) {
			// Calculate corresponding image coordinates
			int img_x = x - static_cast<int>(aPosition.x);
			int img_y = y - static_cast<int>(aPosition.y);

			// Get the pixel from the image
			ColorU8_sRGB_Alpha pixel = aImage.get_pixel(img_x, img_y);
			
			ColorU8_sRGB color;
			color.r = pixel.r;
			color.g = pixel.g;
			color.b = pixel.b;
			aSurface.set_pixel_srgb(x, y, color);
			
		}
	}
}

void blit_ex_memcpy(SurfaceEx& aSurface, ImageRGBA const& aImage, Vec2f aPosition)
{
    std::uint8_t*       surface_ptr = aSurface.get_surface_ptr();
    std::uint8_t const* image_ptr   = aImage.get_image_ptr();

    int startx = std::max((int)aPosition.x, 0);
    int starty = std::max((int)aPosition.y, 0);
    int endx   = std::min((int)aPosition.x + (int)aImage.get_width(),
                          (int)aSurface.get_width());
    int endy   = std::min((int)aPosition.y + (int)aImage.get_height(),
                          (int)aSurface.get_height());
    const int BPP = 4;   // RGBA

    for (int y = starty; y < endy; ++y) // loop through each row
    {
        int img_y = y - (int)aPosition.y; // corresponding image y coordinate
        int img_x = startx - (int)aPosition.x; // corresponding image x coordinate

        std::uint8_t* dst = surface_ptr + (y * aSurface.get_width() + startx) * BPP; // calculate offset 
        std::uint8_t const* src = image_ptr   + (img_y * aImage.get_width()  + img_x) * BPP; // calculate offset

        std::memcpy(dst, src, (endx - startx) * BPP); // copy a row of pixels
    }
}


void draw_ex_diagonal( SurfaceEx& aSurface, Vec2f aBegin, float aSteps, ColorU8_sRGB aColor )
{
	std::size_t const steps = std::size_t(aSteps);
	std::size_t const stride = 4*aSurface.get_width();

	std::uint8_t* sptr = aSurface.get_surface_ptr();
	sptr += std::size_t(aBegin.y) * stride + 4*std::size_t(aBegin.x);

	for( std::size_t i = 0; i < steps; ++i )
	{
		sptr[0] = aColor.r;
		sptr[1] = aColor.g;
		sptr[2] = aColor.b;
		sptr[3] = 0;
		sptr += stride + 4;
	}
}
