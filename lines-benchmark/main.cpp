#include <benchmark/benchmark.h>

#include "../draw2d/draw.hpp"
#include "../draw2d/draw-ex.hpp"
#include "../draw2d/surface-ex.hpp"
#include <iostream>

namespace
{
	// This is a placeholder. Replace this with yor own code. Refer to
	// blit-benchmark/main.cpp for a more complete example. 
	void line_length_( benchmark::State& aState )
	{
		auto const line_length = aState.range(0);

		SurfaceEx surface( 1920, 1080 );
		surface.clear();

		for( auto _ : aState )
		{
			// Placeholder that just does something:
			
			draw_ex_diagonal (
				surface,
				{ 100.f, 100.f },
				{ 100.f + line_length },
				{ 255, 255, 255 }
			);

			// ClobberMemory() ensures that the compiler won't optimize away
			// our blit operation. (Unlikely, but technically poossible.)
			benchmark::ClobberMemory(); 
		}
	}

	void slope_( benchmark::State& aState )
	{
		float const slope = static_cast<float>(aState.range(0)) /
                    static_cast<float>(aState.range(1));
		//std::cout << "slope: " << slope << "\n";
		float startx = {100.f};
		float starty = {100.f};
		float endx = {200.f};
		float endy = {starty + slope * (endx)};

		SurfaceEx surface( 1920, 1080 );
		surface.clear();

		for( auto _ : aState )
		{
			// Placeholder that just does something:

			draw_ex_line_solid (
				surface,
				{ startx, endx },
				{ starty, endy },
				{ 255, 255, 255 }
			);

			// ClobberMemory() ensures that the compiler won't optimize away
			// our blit operation. (Unlikely, but technically poossible.)
			benchmark::ClobberMemory(); 
		}
	}
	void curve_iterations(benchmark::State &aState)
	{
		auto const iterations = aState.range(0);

		SurfaceEx surface(1920, 1080);
		surface.clear();

		float start = 100.f;
		float end   = 700.f;
		float dx    = (end - start) / iterations;

		auto curve = [&](float x) {
			return 100.f + (x * x) / 600.f;   // your original curve
		};

		for (auto _ : aState)
		{
			for (int i = 0; i < iterations; ++i)
			{
				float x0 = start + i * dx;
				float y0 = curve(x0);

				float x1 = start + (i + 1) * dx;
				float y1 = curve(x1);

				draw_ex_line_solid(
					surface,
					{ x0, y0 },
					{ x1, y1 },
					{ 255, 255, 255 }
				);
			}

			benchmark::ClobberMemory();
		}
	}
}


BENCHMARK( line_length_ )
	->Arg(  0  )
	->Arg(  200  )
	->Arg(  300  )
	->Arg(  400  )
	->Arg(  500  )
	->Arg(  600  )
	->Arg(  700  )
;

BENCHMARK( slope_ )
	->Args(  {0,1}  )
	->Args(  {1,5}  )
	->Args(  {1,2}  )
	->Args(  {7,10}  )
	->Args(  {1,1}  )
	->Args(  {5,1}  )
	->Args(  {10,1}  )
	->Args(  {-1,5}  )
	->Args(  {-1,2}  )
	->Args(  {-7,10}  )
	->Args(  {-1,1}  )
	->Args(  {-5,1}  )
	->Args(  {-10,1}  )
;

BENCHMARK (curve_iterations)
	->Args( {100} )
	->Args( {500} )
	->Args( {1000} )
	->Args( {5000} )
;

BENCHMARK_MAIN();