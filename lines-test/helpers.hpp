#ifndef HELPERS_HPP_D7CD1385_1BA6_4B6B_9F31_72B9B8A05AA7
#define HELPERS_HPP_D7CD1385_1BA6_4B6B_9F31_72B9B8A05AA7

#include <array>

#include <cstddef>

#include <cstring>

#include "../draw2d/forward.hpp"

std::size_t max_row_pixel_count( Surface const& );
std::size_t max_col_pixel_count( Surface const& );

std::array<std::size_t,9> count_pixel_neighbours( Surface const& );
bool empty_surface( Surface const& );
bool surfaces_equal( Surface const&, Surface const& );
bool edge_frame( Surface const& );

#endif // HELPERS_HPP_D7CD1385_1BA6_4B6B_9F31_72B9B8A05AA7
