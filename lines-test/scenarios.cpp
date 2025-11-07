#include <catch2/catch_amalgamated.hpp>
#include <algorithm>

#include "helpers.hpp"

#include "../draw2d/surface.hpp"
#include "../draw2d/draw.hpp"

// TODO: create assertions
TEST_CASE("Scenario 1, one inside, one outside", "[scenarios]")
{

    Surface surface(128, 150);
    surface.clear();

    SECTION("case 1")
    {
        surface.clear();
        // Test code for scenario 1
        // one pixel in surface
        draw_line_solid(surface,
                        {127.f, -1.f},
                        {127.f, 0.f},
                        {255, 255, 255});

        REQUIRE(max_col_pixel_count(surface) == 1);
        REQUIRE(max_row_pixel_count(surface) == 1);
    }

    SECTION("case 2")
    {
        surface.clear();
        // Test code for scenario 2
        // vertical line, half in surface
        draw_line_solid(surface,
                        {64.f, 64.f},
                        {64.f, 200.f},
                        {255, 255, 255});

        REQUIRE(max_col_pixel_count(surface) == 86);
        REQUIRE(max_row_pixel_count(surface) == 1);
    }

    SECTION("case 3")
    {
        surface.clear();
        // Test code for scenario 3
        // perfect diagonal,all in surface bar 1
        draw_line_solid(surface,
                        {0.f, 0.f},
                        {128.f, 128.f},
                        {255, 255, 255});

        assert(max_col_pixel_count(surface) <= 1);
        assert(max_row_pixel_count(surface) <= 1);
    }
    SECTION("case 4")
    {
        surface.clear();
        // Test code for scenario 4
        // steep line, half in surface
        draw_line_solid(surface,
                        {100.f, 0.f},
                        {120.f, 500.f},
                        {255, 255, 255});
    }
    REQUIRE(max_row_pixel_count(surface) == 1);
    REQUIRE(edge_frame(surface));
}

TEST_CASE("Scenario 2, two outside", "[scenarios]")
{
    Surface surface(128, 150);
    surface.clear();

    SECTION("case 1")
    {
        surface.clear();
        // Test code for scenario 1
        // horizontal line above surface
        draw_line_solid(surface,
                        {-10.f, -5.f},
                        {150.f, -5.f},
                        {255, 255, 255});

        REQUIRE(empty_surface(surface));
        REQUIRE(max_row_pixel_count(surface) == 0);
        REQUIRE(max_col_pixel_count(surface) == 0);
    }

    SECTION("case 2")
    {
        surface.clear();
        // Test code for scenario 2
        // diagonal from top-left to bottom-right, outside surface
        draw_line_solid(surface,
                        {-10.f, -10.f},
                        {150.f, 150.f},
                        {255, 255, 255});
        REQUIRE(!empty_surface(surface));
        REQUIRE(edge_frame(surface));
        REQUIRE(max_row_pixel_count(surface) >= 1);
        REQUIRE(max_col_pixel_count(surface) >= 0);
    }

    SECTION("case 3")
    {
        surface.clear();
        // Test code for scenario 3
        // steep diagonal across surface
        draw_line_solid(surface,
                        {60.f, -50.f},
                        {70.f, 200.f},
                        {255, 255, 255});
        REQUIRE(edge_frame(surface));
        REQUIRE(max_row_pixel_count(surface) == 1);
        REQUIRE(max_col_pixel_count(surface) > 1);
    }
    

    SECTION("case 4")
    {
        surface.clear();
        // Test code for scenario 4
        // small line crossing surface
        draw_line_solid(surface,
                        {1.f, -1.f},
                        {-1.f, 3.f},
                        {255, 255, 255});
        REQUIRE(!empty_surface(surface));
        REQUIRE(edge_frame(surface));
    }
}

TEST_CASE("Line reversal invariance — core distinct cases", "[line][reverse]")
{
    Surface surfaceA(128, 128);
    Surface surfaceB(128, 128);

    // 1) Fully inside, horizontal
    SECTION("1) Fully inside horizontal")
    {
        surfaceA.clear();
        surfaceB.clear();

        draw_line_solid(surfaceA,
                        {10.f, 64.f},
                        {118.f, 64.f},
                        {255, 255, 255});

        draw_line_solid(surfaceB,
                        {118.f, 64.f},
                        {10.f, 64.f},
                        {255, 255, 255});
        REQUIRE(surfaces_equal(surfaceA, surfaceB));
        REQUIRE(!empty_surface(surfaceA));
        REQUIRE(!edge_frame(surfaceA));
        REQUIRE(!empty_surface(surfaceB));
        REQUIRE(!edge_frame(surfaceB));
    }

    // 2) Fully inside, vertical
    SECTION("2) Fully inside vertical")
    {
        surfaceA.clear();
        surfaceB.clear();

        draw_line_solid(surfaceA,
                        {64.f, 10.f},
                        {64.f, 118.f},
                        {255, 255, 255});

        draw_line_solid(surfaceB,
                        {64.f, 118.f},
                        {64.f, 10.f},
                        {255, 255, 255});
        REQUIRE(surfaces_equal(surfaceA, surfaceB));
        REQUIRE(!empty_surface(surfaceA));
        REQUIRE(!edge_frame(surfaceA));
        REQUIRE(!empty_surface(surfaceB));
        REQUIRE(!edge_frame(surfaceB));
    }
    

    // 3) Touching an edge
    SECTION("3) Edge-touching")
    {
        surfaceA.clear();
        surfaceB.clear();

        draw_line_solid(surfaceA,
                        {0.f, 10.f},
                        {127.f, 10.f},
                        {255, 255, 255});

        draw_line_solid(surfaceB,
                        {127.f, 10.f},
                        {0.f, 10.f},
                        {255, 255, 255});
        REQUIRE(surfaces_equal(surfaceA, surfaceB));
        REQUIRE(!empty_surface(surfaceA));
        REQUIRE(edge_frame(surfaceA));
        REQUIRE(!empty_surface(surfaceB));
        REQUIRE(edge_frame(surfaceB));
    }

    // 4) Degenerate line (same point)
    SECTION("4) Zero-length / same point")
    {
        surfaceA.clear();
        surfaceB.clear();

        draw_line_solid(surfaceA,
                        {50.f, 50.f},
                        {50.f, 50.f},
                        {255, 255, 255});

        draw_line_solid(surfaceB,
                        {50.f, 50.f},
                        {50.f, 50.f},
                        {255, 255, 255});
        REQUIRE(surfaces_equal(surfaceA, surfaceB));
        REQUIRE(!empty_surface(surfaceA));
        REQUIRE(!edge_frame(surfaceA));
        REQUIRE(!empty_surface(surfaceB));
        REQUIRE(!edge_frame(surfaceB));
        REQUIRE(max_row_pixel_count(surfaceA) == 1);
        REQUIRE(max_col_pixel_count(surfaceB) == 1);
    }
    
}

TEST_CASE("Section 4, no gaps", "[scenarios]")
{
    Surface surface(128, 128);

    SECTION("case 1")
    {
        // Test code for scenario 1
        // horizontal line across surface
        surface.clear();
        draw_line_solid(surface,
                        {0.f, 64.f},
                        {50.f, 64.f},
                        {255, 255, 255});
        draw_line_solid(surface,
                        {50.f, 65.f},
                        {127.f, 65.f},
                        {255, 255, 255});
        REQUIRE (count_pixel_neighbours(surface)[0] == 0);
        REQUIRE (count_pixel_neighbours(surface)[1] == 2);
    }

    SECTION("case 2")
    {
        // Test code for scenario 2
        // diagonal line across surface
        surface.clear();
        draw_line_solid(surface,
                        {0.f, 0.f},
                        {64.f, 64.f},
                        {255, 255, 255});
        draw_line_solid(surface,
                        {64.f, 65.f},
                        {127.f, 128.f},
                        {255, 255, 255});
        REQUIRE (count_pixel_neighbours(surface)[0] == 0);
        REQUIRE (count_pixel_neighbours(surface)[1] == 2);
    }

    SECTION("case 3")
    {
        // Test code for scenario 3
        // clipped line across surface
        surface.clear();
        draw_line_solid(surface,
                        {-10.f, 60.f},
                        {64.f, 130.f},
                        {255, 255, 255});
        draw_line_solid(surface,
                        {64.f, 130.f},
                        {128.f, 128.f},
                        {255, 255, 255});
        REQUIRE (count_pixel_neighbours(surface)[0] == 0);
        REQUIRE (count_pixel_neighbours(surface)[1] == 2);
    }
    SECTION("case 4")
    {
        surface.clear();
        // Test code for scenario 4
        // steep clipped line across surface
        draw_line_solid(surface,
                        {60.f, -20.f},
                        {70.f, 70.f},
                        {255, 255, 255});
        draw_line_solid(surface,
                        {70.f, 70.f},
                        {140.f, 150.f},
                        {255, 255, 255});
        REQUIRE (count_pixel_neighbours(surface)[0] == 0);
        REQUIRE (count_pixel_neighbours(surface)[1] == 2);
        REQUIRE(edge_frame(surface));
    }
}
