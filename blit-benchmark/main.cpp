#include <benchmark/benchmark.h>

#include <algorithm>

#include <cassert>

#include "../draw2d/image.hpp"
#include "../draw2d/draw-ex.hpp"
#include "../draw2d/surface-ex.hpp"

namespace
{
	void default_blit_earth_( benchmark::State& aState )
	{
		auto const width = std::uint32_t(aState.range(0));
		auto const height = std::uint32_t(aState.range(1));

		SurfaceEx surface( width, height );
		surface.clear();

		auto source = load_image( "assets/earth.png" );
		assert( source );

		for( auto _ : aState )
		{
			// Make sure as much as possible of the image is visible. The
			// sample image here is 1k*1k. Blitting to center = (500,500) makes
			// sure that as much as possible of the image ends up in the target
			// surface.
			blit_masked( surface, *source, {500.f, 500.f} );
			//blit_ex_solid( surface, *source, {500.f, 500.f} );
			//blit_ex_memcpy( surface, *source, {500.f, 500.f} );

			// ClobberMemory() ensures that the compiler won't optimize away
			// our blit operation. (Unlikely, but technically poossible.)
			benchmark::ClobberMemory(); 
		}

		// The following enables the benchmarking library to print information
		// about the memory bandwidth. The total number of bytes processed is
		// *approximatively* two times the total number of bytes in the blit,
		// accounding for both reading and writing. ("Approximatively" since
		// not all pixels are written.)
		auto const maxBlitX = std::min( width, source->get_width() );
		auto const maxBlitY = std::min( height, source->get_height() );

		aState.SetBytesProcessed( 2*maxBlitX*maxBlitY*4 * aState.iterations() );
	}

	void size_blit_earth_( benchmark::State& aState )
	{
		
		auto const width = 1920;
		auto const height = 1080;
		SurfaceEx surface( width, height );
		surface.clear();
		
		auto source = load_image( "assets/earth.png" );
		switch (aState.range(0))
		{
			case 1:
				source = load_image( "assets/earth_small.png" );
				break;
			case 2:
				source = load_image( "assets/earth_medium.png" );
				break;
			case 3:
				source = load_image( "assets/earth.png" );
				break;
			default:
				assert( false && "Unexpected argument" );
		}
		assert( source );

		for( auto _ : aState )
		{
			// Make sure as much as possible of the image is visible. The
			// sample image here is 1k*1k. Blitting to center = (500,500) makes
			// sure that as much as possible of the image ends up in the target
			// surface.
			blit_masked( surface, *source, {500.f, 500.f} );
			//blit_ex_solid( surface, *source, {500.f, 500.f} );
			//blit_ex_memcpy( surface, *source, {500.f, 500.f} );

			// ClobberMemory() ensures that the compiler won't optimize away
			// our blit operation. (Unlikely, but technically poossible.)
			benchmark::ClobberMemory(); 
		}

		// The following enables the benchmarking library to print information
		// about the memory bandwidth. The total number of bytes processed is
		// *approximatively* two times the total number of bytes in the blit,
		// accounding for both reading and writing. ("Approximatively" since
		// not all pixels are written.)
		auto const maxBlitX = std::min(static_cast<SurfaceEx::Index>(width),
                               source->get_width());
		auto const maxBlitY = std::min(static_cast<SurfaceEx::Index>(height),
                               source->get_height());

		aState.SetBytesProcessed( 2*maxBlitX*maxBlitY*4 * aState.iterations() );
	}

	void source_blit_earth_( benchmark::State& aState )
	{
		auto const width = std::uint32_t(1920);
		auto const height = std::uint32_t(1080);

		SurfaceEx surface( width, height );
		surface.clear();

		auto source = load_image( "assets/earth.png" );
		assert( source );

		for( auto _ : aState )
		{
			float x = aState.range(0);
			float y = aState.range(1);
			// Make sure as much as possible of the image is visible. The
			// sample image here is 1k*1k. Blitting to center = (500,500) makes
			// sure that as much as possible of the image ends up in the target
			// surface.
			//blit_masked( surface, *source, {x, y} );
			//blit_ex_solid( surface, *source, {x, y} );
			blit_ex_memcpy( surface, *source, {x, y} );

			// ClobberMemory() ensures that the compiler won't optimize away
			// our blit operation. (Unlikely, but technically poossible.)
			benchmark::ClobberMemory(); 
		}

		// The following enables the benchmarking library to print information
		// about the memory bandwidth. The total number of bytes processed is
		// *approximatively* two times the total number of bytes in the blit,
		// accounding for both reading and writing. ("Approximatively" since
		// not all pixels are written.)
		auto const maxBlitX = std::min( width, source->get_width() );
		auto const maxBlitY = std::min( height, source->get_height() );

		aState.SetBytesProcessed( 2*maxBlitX*maxBlitY*4 * aState.iterations() );
	}
}

BENCHMARK( default_blit_earth_ )
	->Args( { 440, 280 } )
	->Args( { 1920, 1080 } )
	->Args( { 7680, 4320 } )
;

BENCHMARK( size_blit_earth_ )
	->Arg( 1 )
	->Arg( 2 )
	->Arg( 3 )
;

BENCHMARK (source_blit_earth_)
	->Args( { 1300, 700 } ) // partially on screen
	->Args( { 960, 540 } ) // full screen
	->Args( { 0, 0 } ) // half screen
;

//BENCHMARK( my_other_blit_ )
//	->Args( { 1920, 1080 } )
//	->Args( { 7680, 4320 } )
//;

BENCHMARK_MAIN();
