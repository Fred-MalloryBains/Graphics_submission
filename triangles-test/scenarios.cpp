#include <catch2/catch_amalgamated.hpp>
#include <algorithm>

#include "helpers.hpp"

#include "../draw2d/surface.hpp"
#include "../draw2d/draw.hpp"

TEST_CASE("Scenario 1, all on one axis (line)", "[scenarios]") {
    Surface surface(128, 128);
    SECTION("Horizontal line across surface") {
        draw_triangle_interp(
            surface,
            { 10.f, 64.f },
            { 50.f, 64.f },
            { 90.f, 64.f },
            { 255, 0, 0 },
            { 0, 255, 0 },
            { 0, 0, 255 }
        );

        
    }
}