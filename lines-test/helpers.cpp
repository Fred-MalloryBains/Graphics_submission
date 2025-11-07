#include "helpers.hpp"

#include <algorithm>

#include <cassert>

#include "../draw2d/surface.hpp"

#include <iostream>

std::size_t max_row_pixel_count( Surface const& aSurface )
{
	std::size_t res = 0;

	auto const stride = aSurface.get_width() << 2;
	for( std::uint32_t y = 0; y < aSurface.get_height(); ++y )
	{
		std::size_t inRow = 0;
		for( std::uint32_t x = 0; x < aSurface.get_width(); ++x )
		{
			// Surface::get_linear_index() can be implemented in slightly
			// different ways, with slightly different behaviour. Because
			// of this, this code can't rely on it. 
			//
			// In your own tests, where you know how you implemented
			// get_linear_index(), you can of course use it.
			auto const idx = y*stride + (x<<2);
			auto const ptr = aSurface.get_surface_ptr() + idx;

			if( ptr[0] > 0 || ptr[1] > 0 || ptr[2] > 0 )
				++inRow;
		}

		res = std::max( inRow, res );
	}

	return res;
}

std::size_t max_col_pixel_count( Surface const& aSurface )
{
	std::size_t res = 0;

	auto const stride = aSurface.get_width() << 2;
	for( std::uint32_t x = 0; x < aSurface.get_width(); ++x )
	{
		std::size_t inCol = 0;
		for( std::uint32_t y = 0; y < aSurface.get_height(); ++y )
		{
			auto const idx = y*stride + (x<<2);
			auto const ptr = aSurface.get_surface_ptr() + idx;

			if( ptr[0] > 0 || ptr[1] > 0 || ptr[2] > 0 )
				++inCol;
		}

		res = std::max( inCol, res );
	}

	return res;
}


std::array<std::size_t,9> count_pixel_neighbours( Surface const& aSurface )
{
	std::array<std::size_t,9> res;
	res.fill( 0 );

	static constexpr int kNeighbourOffsets[][2] = {
		{ -1, -1 }, {  0,  -1 }, { +1, -1 },
		{ -1,  0 },              { +1,  0 },
		{ -1, +1 }, {  0,  +1 }, { +1, +1 }
	};

	// There are exactly 8 neighbours in a 2D: left-right, top-bottom, and
	// diagonals (4).
	static_assert( sizeof(kNeighbourOffsets)/sizeof(kNeighbourOffsets[0]) == 8 );

	auto const stride = aSurface.get_width() << 2;
	for( std::uint32_t yp = 0; yp < aSurface.get_height(); ++yp )
	{
		for( std::uint32_t xp = 0; xp < aSurface.get_width(); ++xp )
		{
			// Skip empty pixels
			auto const idx = yp*stride + (xp<<2);
			auto const ptr = aSurface.get_surface_ptr() + idx;

			if( 0 == ptr[0] && 0 == ptr[1] && 0 == ptr[2] )
				continue;

			// Count non-empty neighbours
			std::size_t neighbourCount = 0;
			for( auto const neighbour : kNeighbourOffsets )
			{
				auto const x = xp + neighbour[0];
				auto const y = yp + neighbour[1];

				// Outside? Note that this check is enough because uint32_t
				// is guaranteed to wrap on overflow.
				if( x >= aSurface.get_width() || y >= aSurface.get_height() )
					continue;

				auto const jdx = y*stride + (x<<2);
				auto const qtr = aSurface.get_surface_ptr() + jdx;

				if( qtr[0] > 0 || qtr[1] > 0 || qtr[2] > 0 )
					++neighbourCount;
			}

			assert( neighbourCount <= 8 );
			++res[neighbourCount];
		}
	}

	return res;
}

bool surfaces_equal(Surface const& a, Surface const& b)
{
    // Check dimensions first
    if (a.get_width()  != b.get_width())  return false;
    if (a.get_height() != b.get_height()) return false;

    std::size_t totalBytes = 
        static_cast<std::size_t>(a.get_width()) *
        static_cast<std::size_t>(a.get_height()) *
        4; // RGBA8 = 4 bytes per pixel

    auto const* pa = a.get_surface_ptr();
    auto const* pb = b.get_surface_ptr();

	auto count =
        static_cast<std::size_t>(a.get_width()) *
        static_cast<std::size_t>(a.get_height());

    for(std::size_t i = 0; i < count; i++)
    {
        auto idx = i * 4;   

        if (pa[idx+0] != pb[idx+0]) {
			return false;
		}
        if (pa[idx+1] != pb[idx+1]) {
			return false;
		};
        if (pa[idx+2] != pb[idx+2]){
			return false;
		}
    }
    return std::memcmp(pa, pb, totalBytes) == 0;
}

bool empty_surface( Surface const& aSurface )
{
	Surface empty (aSurface.get_width(), aSurface.get_height());
	return surfaces_equal( aSurface, empty );
}


// Returns true if there are any non-black pixels on the edge of the surface
// To check that clipping is working correctly
bool edge_frame (Surface const& aSurface)
{
	auto const width  = aSurface.get_width();
    auto const height = aSurface.get_height();
    

	// Check top and bottom rows
	for (Surface::Index x = 0; x < width; ++x)
    {
        auto top = aSurface.get_surface_ptr() + (x * 4);
        if (top[0] || top[1] || top[2])   // non-black
            return true;

        auto bottom = aSurface.get_surface_ptr() + ((height - 1) * width + x) * 4;
        if (bottom[0] || bottom[1] || bottom[2])
            return true;
    }

    // ---- LEFT + RIGHT columns (skip corners to avoid duplicates) ----
    for (Surface::Index y = 1; y < height - 1; ++y)
    {
        auto left = aSurface.get_surface_ptr() + (y * width * 4);
        if (left[0] || left[1] || left[2])
            return true;

        auto right = aSurface.get_surface_ptr() + (y * width + (width - 1)) * 4;
        if (right[0] || right[1] || right[2])
            return true;
    }
	

	return false;
}