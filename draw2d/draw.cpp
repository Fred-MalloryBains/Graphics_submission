#include "draw.hpp"

#include <algorithm>

#include <cmath>

#include "surface.hpp"

#include <iostream>

// const int INSIDE = 0; // 0000
const int LEFT = 1; // 0001
const int RIGHT = 2; // 0010
const int BOTTOM = 4; // 0100
const int TOP = 8; // 1000

// Use the Cohen-Sutherland algorithm for line clipping
// return the region code for a point (inside, left, right, bottom, top)
// LEFT = 1, RIGHT = 2, BOTTOM = 4, TOP = 8, INSIDE = 0
int region_code (Rect2F const& rect, Vec2f const& point) {
	int code = 0;
	if (point.x < rect.xmin)       
		code |= LEFT;
	else if (point.x >= rect.xmin + rect.width )  
		code |= RIGHT;
	if (point.y < rect.ymin)       
		code |= BOTTOM;
	else if (point.y >= rect.ymin + rect.height)
		code |= TOP;
	return code;
}

bool clip_line( Rect2F const& aTargetArea, Vec2f& aBegin, Vec2f& aEnd )
{
	// Note: If the line is clipped, update aBegin and aEnd correspondingly.
	// They are non-const references (&), meaning we can modify the values
	// passed in through them.
	//
	// Return true to indicate that the line should be drawn and false that
	// it should be discarded.
	//
	double y_min = aTargetArea.ymin;
	double x_min = aTargetArea.xmin;
	double x_max = aTargetArea.xmin + aTargetArea.width - 1;
	double y_max = aTargetArea.ymin + aTargetArea.height - 1;
	//get the region codes for the two endpoints
	int code_begin = region_code(aTargetArea, aBegin);
	int code_end = region_code(aTargetArea, aEnd);

	while (true) {
		if (!(code_begin | code_end))
			return true; //both points are inside the rectangle
		else if (code_begin & code_end)
			return false; //both points are outside the rectangle in the same region
		else
		{
			
			// Some segment of line lies within the
            // rectangle
            int code_out;
            double x, y;

            // At least one endpoint is outside the
            // rectangle, pick it.
            if (code_begin != 0)
                code_out = code_begin;
            else
                code_out = code_end;

            // Find intersection point;
            // using formulas y = y1 + slope * (x - x1),
            // x = x1 + (1 / slope) * (y - y1)
            if (code_out & TOP) {
                // point is above the clip rectangle
                x = aBegin.x + (aEnd.x - aBegin.x) * (y_max - aBegin.y) / (aEnd.y - aBegin.y);
                y = y_max;
            }
            else if (code_out & BOTTOM) {
                // point is below the rectangle
                x = aBegin.x + (aEnd.x - aBegin.x) * (y_min - aBegin.y) / (aEnd.y - aBegin.y);
                y = y_min;
            }
            else if (code_out & RIGHT) {
                // point is to the right of rectangle
                y = aBegin.y + (aEnd.y - aBegin.y) * (x_max - aBegin.x) / (aEnd.x - aBegin.x);
                x = x_max;
            }
            else if (code_out & LEFT) {
                // point is to the left of rectangle
                y = aBegin.y + (aEnd.y - aBegin.y) * (x_min - aBegin.x) / (aEnd.x - aBegin.x);
                x = x_min;
            }

            // Now intersection point x, y is found
            // We replace point outside rectangle
            // by intersection point
            if (code_out == code_begin) {
                aBegin.x = x;
                aBegin.y = y;
                code_begin = region_code(aTargetArea, aBegin);
            }
            else {
                aEnd.x = x;
                aEnd.y = y;
                code_end = region_code(aTargetArea, aEnd);
            }
		}
	}
}

//breshanham's line algorithm adapted for all directions
void draw_clip_line_solid( Surface& aSurface, Vec2f aBegin, Vec2f aEnd, ColorU8_sRGB aColor )
{

	//TODO: your implementation goes here
	//TODO: your implementation goes here
	//TODO: your implementation goes here

	//TODO: remove the following when you start your implementation
	(void) aSurface; // Avoid warnings about unused arguments until the function
	(void) aBegin;   // is properly implemented.
	(void) aEnd;
	(void) aColor;
	
	int x0 = std::round(aBegin.x);
	int y0 = std::round(aBegin.y);
	int x1 = std::round(aEnd.x);	
	int y1 = std::round(aEnd.y);

	//special case: single point
	if (x0 == x1 && y0 == y1) {
		if (x0 >= 0 && x0 < static_cast<int>(aSurface.get_width()) && 
		    y0 >= 0 && y0 < static_cast<int>(aSurface.get_height())) {
			aSurface.set_pixel_srgb(x0, y0, aColor);
		}
		return;
	}

	int gradient_x = abs((x1 - x0));
	int gradient_y = abs((y1 - y0));

	int step_x = (x0 < x1) ? 1 : -1;  // step direction for x
    int step_y = (y0 < y1) ? 1 : -1;  // step direction for y

	bool abs_gradient = gradient_x > gradient_y;
	int error = 0;

	if (abs_gradient) { //the line is more horizontal than vertical
		int y = y0;
		for (int x = x0;; x += step_x) {
			if (x < aSurface.get_width() && y < aSurface.get_height() && x >= 0 && y >= 0){
				aSurface.set_pixel_srgb(x, y, aColor);
			}
			if (x == x1) break;
			error += gradient_y;
			if (2 * error > gradient_x) {
				y += step_y;
				error -= gradient_x;
			}
		}
	}
	else { 
		int x = x0;
		for (int y = y0;; y += step_y) {
			if (x < aSurface.get_width() && y < aSurface.get_height() && x >= 0 && y >= 0){
				aSurface.set_pixel_srgb(x, y, aColor);
			}
			if (y == y1) break;
			error += gradient_x;
			if (2 * error > gradient_y) {
				x += step_x;
				error -= gradient_y;
			}
		}
	}
}




void draw_line_solid( Surface& aSurface, Vec2f aBegin, Vec2f aEnd, ColorU8_sRGB aColor )
{
	if( clip_line( aSurface.clip_area(), aBegin, aEnd ) )

		draw_clip_line_solid( aSurface, aBegin, aEnd, aColor );
}
void draw_line_solid( Surface& aSurface, Rect2F const& aClipArea, Vec2f aBegin, Vec2f aEnd, ColorU8_sRGB aColor )
{
	if( clip_line( aClipArea, aBegin, aEnd ) )
		draw_clip_line_solid( aSurface, aBegin, aEnd, aColor );
}


// ceng2.ktu.edu.tr/~cakir/files/grafikler/Texture_Mapping.pdf
void draw_triangle_interp( Surface& aSurface, Vec2f aP0, Vec2f aP1, Vec2f aP2, ColorF aC0, ColorF aC1, ColorF aC2 )
{
	
	
	//calculate scale factor for traingle to be used in barycentric coordinates
	float denom = (aP1.y - aP2.y) * (aP0.x - aP2.x) + (aP2.x - aP1.x) * (aP0.y - aP2.y);
	if (denom == 0) {
		// Degenerate triangle, just draw the wireframe
		draw_triangle_wireframe(aSurface, aP0, aP1, aP2, ColorU8_sRGB{ 0, 0, 0 });
		// passes triangle-test.
		
		return;
	}

	//calculate barycentric coordinates
	// make better by calculating the bounding box of the triangle and only iterating over that
	int min_x = std::round(std::min({ aP0.x, aP1.x, aP2.x }));
	int max_x = std::round(std::max({ aP0.x, aP1.x, aP2.x }));
	int min_y = std::round(std::min({ aP0.y, aP1.y, aP2.y }));
	int max_y = std::round(std::max({ aP0.y, aP1.y, aP2.y }));

	for (int y = std::max(min_y, 0); y < std::min(max_y, int(aSurface.get_height())); y++) {
		for (int x = std::max(min_x, 0); x < std::min(max_x, int(aSurface.get_width())); x++) {

			//calculate barycentric coordinates
			float lambda0 = ((aP1.y - aP2.y) * (x - aP2.x) + (aP2.x - aP1.x) * (y - aP2.y)) / denom;
			float lambda1 = ((aP2.y - aP0.y) * (x - aP2.x) + (aP0.x - aP2.x) * (y - aP2.y)) / denom;
			float lambda2 = 1.0f - lambda0 - lambda1;

			//check if the point is inside the triangle
			if (lambda0 >= 0 && lambda1 >= 0 && lambda2 >= 0) {
				//interpolate colour
				ColorF color;
				color.r = lambda0 * aC0.r + lambda1 * aC1.r + lambda2 * aC2.r;
				color.g = lambda0 * aC0.g + lambda1 * aC1.g + lambda2 * aC2.g;
				color.b = lambda0 * aC0.b + lambda1 * aC1.b + lambda2 * aC2.b;

				
				//convert to ColorU8_sRGB
				ColorU8_sRGB color_u8;
				color_u8.r = linear_to_srgb(color.r);
				color_u8.g = linear_to_srgb(color.g);
				color_u8.b = linear_to_srgb(color.b);

				aSurface.set_pixel_srgb(x, y, color_u8);
			}
		}
	}
	
}

// You are not required to implement the following, but they can be useful for
// debugging.
void draw_triangle_wireframe( Surface& aSurface, Vec2f aP0, Vec2f aP1, Vec2f aP2, ColorU8_sRGB aColor )
{
	//TODO: your implementation goes here
	//TODO: your implementation goes here
	//TODO: your implementation goes here
	draw_line_solid(aSurface, aP0, aP1, aColor);
	draw_line_solid(aSurface, aP1, aP2, aColor);
	draw_line_solid(aSurface, aP2, aP0, aColor);
	//TODO: remove the following when you start your implementation
	(void)aSurface; // Avoid warnings about unused arguments until the function
	(void)aP0;   // is properly implemented.
	(void)aP1;
	(void)aP2;
	(void)aColor;
}

void draw_triangle_solid( Surface& aSurface, Vec2f aP0, Vec2f aP1, Vec2f aP2, ColorU8_sRGB aColor )
{
	//TODO: your implementation goes here
	//TODO: your implementation goes here
	//TODO: your implementation goes here

	//TODO: remove the following when you start your implementation
	(void)aSurface; // Avoid warnings about unused arguments until the function
	(void)aP0;   // is properly implemented.
	(void)aP1;
	(void)aP2;
	(void)aColor;
}

void draw_rectangle_solid( Surface& aSurface, Vec2f aMinCorner, Vec2f aMaxCorner, ColorU8_sRGB aColor )
{
	//TODO: your implementation goes here
	//TODO: your implementation goes here
	//TODO: your implementation goes here

	//TODO: remove the following when you start your implementation
	(void)aSurface; // Avoid warnings about unused arguments until the function
	(void)aMinCorner;   // is properly implemented.
	(void)aMaxCorner;
	(void)aColor;
}

void draw_rectangle_outline( Surface& aSurface, Vec2f aMinCorner, Vec2f aMaxCorner, ColorU8_sRGB aColor )
{
	//TODO: your implementation goes here
	//TODO: your implementation goes here
	//TODO: your implementation goes here

	//TODO: remove the following when you start your implementation
	(void)aSurface; // Avoid warnings about unused arguments
	(void)aMinCorner;
	(void)aMaxCorner;
	(void)aColor;
}
