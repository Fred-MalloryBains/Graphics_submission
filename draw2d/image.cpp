#include "image.hpp"

#include <memory>
#include <algorithm>

#include <cstdio>
#include <cstring>
#include <cassert>
#include <cmath>
#include <iostream>

#include <stb_image.h>

#include "surface.hpp"

#include "../support/error.hpp"

namespace
{
	struct STBImageRGBA_ : public ImageRGBA
	{
		STBImageRGBA_( Index, Index, std::uint8_t* );
		virtual ~STBImageRGBA_();
	};
}

ImageRGBA::ImageRGBA()
	: mWidth( 0 )
	, mHeight( 0 )
	, mData( nullptr )
{}

ImageRGBA::~ImageRGBA() = default;


std::unique_ptr<ImageRGBA> load_image( char const* aPath )
{
	assert( aPath );

	stbi_set_flip_vertically_on_load( true );

	int w, h, channels;
	stbi_uc* ptr = stbi_load( aPath, &w, &h, &channels, 4 );
	if( !ptr )
		throw Error( "Unable to load image \"{}\"", aPath );

	return std::make_unique<STBImageRGBA_>(
		ImageRGBA::Index(w),
		ImageRGBA::Index(h),
		ptr
	);
}

void blit_masked( Surface& aSurface, ImageRGBA const& aImage, Vec2f aPosition )
{
	// Calculate the bounds for the blit operation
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
			
			// Only draw if alpha is greater than 128 (considered opaque)
			if (pixel.a > 128) {
				ColorU8_sRGB color;
				color.r = pixel.r;
				color.g = pixel.g;
				color.b = pixel.b;
				aSurface.set_pixel_srgb(x, y, color);
			}
		}
	}
}

namespace
{
	STBImageRGBA_::STBImageRGBA_( Index aWidth, Index aHeight, std::uint8_t* aPtr )
	{
		mWidth = aWidth;
		mHeight = aHeight;
		mData = aPtr;
	}

	STBImageRGBA_::~STBImageRGBA_()
	{
		if( mData )
			stbi_image_free( mData );
	}
}
