# Graphics Coursework 1 Report

## 1.1 Setting Pixels

To implement the `Surface::set_pixel_srgb`, we rely on `Surface::get_linear_index` to map a 2-Dimenstional pixel coordinate to a 1-Dimensional position in the `mSurface` array. The surface stores pixels in row-major order with (0,0) as the bottom left, the linear index is therefore computed as:
`return aX + aY * mWidth;`
Here, `aX` and `aY` are the coordinates and `mWidth` is the maximum width of the surface.

Because each pixel consists of 4 byte values: Red, Green, Blaue and a padding value, the position index is offset to linear pixel index by 4 to set the correct byte for `mSurface`.

In `set_pixel_srgb` we can set the bytes with this logic:

```
    mSurface[index] = aColor.r;
    mSurface[index + 1] = aColor.g;
    mSurface[index + 2] = aColor.b;
    mSurface[index + 3] = 0;
```

<br>

![alt text](image.png)
(Figure 1, Demonstrating the result of setting the pixels successfuly)

<br>

---

## 1.2 Clipping Lines

To implement line clipping I used the Cohen-Sutherland algorithm, as it is one of the most frequently used and easy ton understand (Anon-a, n.d.).
The method divides the space into nine possible sections that a point could fall into, relative to the surface, being demonstrated below:

![alt text](image-3.png)
(Figure 2, showing the region codes of the Cohen Sutherland algorithm)

To implement this I created 4 variables corresponding to bitwise values for each direction:

```
const int INSIDE = 0; // 0000
const int LEFT = 1; // 0001
const int RIGHT = 2; // 0010
const int BOTTOM = 4; // 0100
const int TOP = 8; // 1000
```

Which can then determine which of the 9 regions the points can be placed in by performing the following operations:

```
int code = 0;
if (point.x < rect.xmin)
    code |= LEFT;
else if (point.x >= rect.xmin + rect.width)
    code |= RIGHT;
if (point.y < rect.ymin)
    code |= BOTTOM;
else if (point.y >= rect.ymin + rect.height)
    code |= TOP;
return code;
```

This way if you perform a bitwise AND and the result is not 0 then the points do not cross the surface.
If the points do not both lie inside the surface then the intersection between the surface and the line between the points need to be found.
Using Cohen Sutherland this can be found by using the formula for the slope:

\( m = \frac{y_1 - y_0}{x_1 - x_0} \)

To find the new values depending on which region code the coordinates are in by rerranging the formulas:

\( x = x_0 + \frac{y - y_0}{m}, \)
\( y = y_0 + {m} \* (x - x_0) \)

To update the positions of either one or both points outside the surface.

## 1.3 Drawing lines

After researching line drawing algorithms, I chose to use Bresenham's algorithm over DDA for it's simplicity and for it's wide use in computer graphics as my implementation method. (Anon-b, n.d.)
Bresenham's algorithm draws a line that selects all the intermediate integer coordinates between two points.
The focus is to increment along the x axis, calculating the y integer with the least 'error', which is the distance from the line, that matches the coordinate.
Bresenham's also uses some maths to avoid floating point arithmetic.
The slope is defined as
\( m = \frac{Δx}{Δy}​ \)

And as we move along the x axis we choose to move up the y axis when the error permits:

error \( +=Δy​ \)

and

error \( > \frac{Δx}{2}​ \)

so to avoid floating point we check

2 \* error \( > Δx​ \)

This is to ensure integer arithmetic and the slope has crossed 0.5 so the y value has to be incremented (Anon 2017a).

There are two assumptions for the algorithm that:

1. x1 < x2 and y1 < y2
2. The slope of the line is between 0 and 1.

Therefore the algorithm has to be modified to accomodate for these changes by implementing the algorithm by altering the parameters.

To make the code permissable for any two given points we need to be able to handle cases where

1. The direction of the line isn't always left to right.

   Breshenham's steps in the positive direction for the x until the larger point is reached. So instead we can step in the direction towards the end point instead, either positive or negative:

   `int step_x = (x0 < x1) ? 1 : -1; `

   and step through the loop with:

   `for (int x = x0;; x += step_x) { `

   and end it with:

   `if (x == x1) break; `

2. The gradient has to be between 0 and 1 for the code to work.

   As the code works for:
   \(y = mx + c\) where \( 0 < m < 1 \)

   when \( m > 1 \) we can say

   \( x = my + c \) wher \( 0 < m < 1 \)

   so Bresenham's will work stepping through y.

![alt text](image-1.png)
(Figure 3, showing the draw line function rendering the spaceship).

## 1.4 2.D Rotations

To implement the multiplication functions for 2x2 matricies and matrix-vector multiplications we use the formulas:

\( (AB)_{ij} = \sum_{k=1}^{n} A*{ik}B*{kj}\)
For matrices

\((A\hat{x})_{i} = \sum_{j=1}^{n} A\_{ij}x_j \)
For vectors
(Diamond, H. n.d)

Implementing these in c++ using the struct given in `vmlib/mat22.hpp` we can create a resulting struct the same type as the right hand side operator and set the results according to the formula.

For the rotation, we use the rotation matrix transformation given by
![alt text](image-5.png)
(Figure 4, rotation matrix (Diamond, H. n.d))

Implementing this in c++, he have:

```
inline
Mat22f make_rotation_2d( float aAngle ) noexcept
{
	float c = std::cos(aAngle);
	float s = std::sin(aAngle);
	return Mat22f{
		c, -s,
		s,  c
	};
}
```

<br>

![alt text](image-2.png)
(Figure 5, a rotated ship using the matrix multiplication functions).

## 1.5 Drawing Triangles

For the drawing triangles method I decided to sue Barycentric coordinates to determine the interpolation values for the coordinates of the traingle. I chose this method because it also allows you to check if a coordinate lies inside this space, which saves having to calculate what belongs to the triangle, followed by the interpolation (Van Winkle, L. n.d).

Barycentric interpolation works using barycentric coordinates to calculate the weighting of each colour using a system of equations relative to the position in the triangle.

![alt text](image-6.png)
(Figure 6, Showing the weighted scalars to determine a point (Anon-c n.d))

To implement this we setup a system of equations:

\( P*{x} = W*{v1} X*{v1} + W*{v2} X*{v2} + W*{v3} X*{v3} \)
\( P*{y} = W*{v1} Y*{v1} + W*{v2} Y*{v2} + W*{v3} Y*{v3} \)
\( W*{v1} + W*{v2} + W\_{v3} = 1 \)

To find the weights for `v1` `v2` and `v3` we find `w1` `w2` and `w3` using:

\( W*{v1}=\frac{(Y*{v2}-Y*{v3})(P*{x}-X*{v3})+(X*{v3}-X*{v2})(P*{y}-Y*{v3})}{(Y*{v2}-Y*{v3})(X*{v1}-X*{v3})+(X*{v3}-X*{v2})(Y*{v1}-Y*{v3})} \)
\( W*{v2}=\frac{(Y*{v3}-Y*{v1})(P*{x}-X*{v3})+(X*{v1}-X*{v3})(P*{y}-Y*{v3})}{(Y*{v2}-Y*{v3})(X*{v1}-X*{v3})+(X*{v3}-X*{v2})(Y*{v1}-Y*{v3})} \)
\( W*{v3}=1 - W*{v1} - W\_{v2} \)
(Weisstein, E.W. n.d)

So for each value of x and y in the bounding box of the triangle we can compute the values of `W_{v1}` `W_{v2}` and `W_{v3}` using a for loop.
After this we know if the point lies within the triangle as one of the weights will be negative and we can continue to the next point.

```
if (lambda0 >= 0 && lambda1 >= 0 && lambda2 >= 0) {
```

Then we can set the weight of the pixel by using the corresponding weight multiplied by the RGB value from the verticie.

```
ColorF color;
color.r = lambda0 * aC0.r + lambda1 * aC1.r + lambda2 * aC2.r;
color.g = lambda0 * aC0.g + lambda1 * aC1.g + lambda2 * aC2.g;
color.b = lambda0 * aC0.b + lambda1 * aC1.b + lambda2 * aC2.b;
```

One issue with the formula used is that there exists the possibility the edge case where the denominator is 0, which will cause a fault when executing while computing the weigths.
To fix this, first check the denominator and then loop through the coordinates:

```
float denom = (aP1.y - aP2.y) * (aP0.x - aP2.x) + (aP2.x - aP1.x) * (aP0.y - aP2.y);
if (denom == 0) {
    // Degenerate triangle, just draw the wireframe
    draw_triangle_wireframe(aSurface, aP0, aP1, aP2, ColorU8_sRGB{ 0,0,0 });

    return;
}
```

You could go further than this to handle interpolation but drawing a black line is sufficient for the code to run and pass base tests.

## 1.6 Blitting Images



The image blitting uses the helper function `get_pixel` which returns the colour and alpha values, the same way
`set_pixel_srgb` sets them in `surface.inl`, returning a `ColorU8_sRGB_Alpha` struct with the data needed.
To optimise the blitting I decided to iterate only over the image coordinates that are inside the surface, this culling method 
avoids iterating over every pixel which improves efficiency.
To implement this I calculated the minimum and maxixum position of the image and compared that relative position to the absoloute position of the
surface:
<br>

```
int startx = std::max(static_cast<int>(aPosition.x), 0);
int starty = std::max(static_cast<int>(aPosition.y), 0);
int endx = std::min(static_cast<int>(aPosition.x) + static_cast<int>(aImage.get_width()),
                static_cast<int>(aSurface.get_width()));
int endy = std::min(static_cast<int>(aPosition.y) + static_cast<int>(aImage.get_height()),
                static_cast<int>(aSurface.get_height()));
```

<br>
Following this, the function iterates over this bounding box and gets the pixel information, compares it to 127 and sets the pixel.

This method is efficient at saving computational time but can be optimised further through more effcient per-pixel operations.

![alt text](image-7.png)
(Figure 7, Image blitting result)

## 1.7 Testing: Lines

![alt text](image-11.png)
(Figure 8, One point outside surface test case)
<br>
To test clipping with one point inside and one outside I chose to use the max row and column helper functions as well as my own to check that there exists a pixel that crosses the border of the surface. I tried to range my test examples with both angle and size. Another consideration I made was crossing into each section outside, below across and above the surface.

![alt text](image-12.png)
(Figure 9, two points outside surface tests case)
<br>
For this test case I used the edge function to confirm successful clipping as well as a function to check that the surface is indeed empty for the horizontal test case. These were the main focus of the test cases to make sure that clipping was successful and that the empty surface was successfully rendered. To improve the helper function it could return how many pixels are on the edge rather than a boolean for better assertions. The tests could also improve by checking all corners and edges instead of just one.

![alt text](image-13.png)
(Figure 10, testing equivolent points)
<br>
For this test case I chose a variety of sizes and angles to test invariance in the line, to do this I drew the lines on seperate surfaces. To assert they were the same I compared the pointers of the surfaces similar to the empty surface test, which was able to verify the lines drawn were equivolent. You could also add other assertions to help with debugging if a case like this failed for robustness.

![alt text](image-14.png)
(Figure 10, testing gaps between lines)
<br>
For this test the main focus was understanding the logic of the nearest neighbours helper function to test for gaps in the line drawing algorithm. To do this, each line must have at least 1 neighbour, (the two at the end) and all the others should have two. 

## 1.8 Testing: Triangles

In your report: Describe each scenario. Include two figures with your representative cases for the scenarios
(label individual cases if necessary). Describe them briefly and motivate your choice of them. Why are these
are a good selection for your tests? Describe how you have implemented the corresponding tests. No marks
will be awarded for tests that lack an explanation and solid reasoning.

## 1.9 Benchmarking - Specs

These are my specifications:

| Property                    | Value       |
| --------------------------- | ----------- |
| CPU model name              | Apple M4    |
| L1 data cache amount (core) | 192 KB      |
| L2 cache amount (core)      | 16 MB       |
| System RAM amount           | 16 GB       |
| System RAM type & speed     | LPDDR5      |
| Operating system            | macOS       |
| Compiler                    | arm64-apple |

## 1.10 Benhcmkaring - Lines I

In your report: As requested above, list your variables, explanations of them and your hypotheses. Document
your representative lines and explain why these are good picks (and sufficient for your tests). Present the
results from your benchmarks using a graph/plot (do not just dump output of the benchmarking program in
the terminal). Evaluate and analyze your results. Were your hypotheses correct? Discuss the results and try to
explain what you have seen.
Do not forget to include units on axes/reported numbers. Marks are mainly awarded for a solid analysis
and discussion of the results. Poor and/or badly motivated choices of variables will result in zero marks.
Benchmarking incorrect line drawing may result in zero marks, as will nonsensical results

For benchmarking my line algorithm, I decided to choose three variables that can be tested independently to evaluate the line testing algorithm.
<br>

1. Line length

   As my first test case, I aim to evaluate performance based on the length of the line, linerly increasing
   length to evaluate the performance from a controlled start postion `(100,100)`. With this I hypothesise that the algorithm will have a linear correlation between distance and time as the computations will increase but will not increase computing complexity across a controlled surface size `(1920, 1080)`.
   This will highlight how the algorithm scales with increasing steps.

   Below is the results with the line magnitude plotted against the time to complete the operations:

   ![alt text](image-9.png)
    (Figure 11, Line length against time for benchmarking)
    <br>
   From this result we can see the hypothesis is accurate, the direciton of the line has no effect on the time as the slope is the same. We can also see the only time increase is because of the number of steps, showing the algorithm scales linearly by the linear correlation between size and time.

2. Slope angle and direction
   I chose this variable to highlight the efficiency in handling different slope lengths as it tests floating point operations and edge cases that test the algorithms implementation and handling. I hypothesise that there will be a discrepancy in results because Bresenham's compares the change in slope to determine whether to stay on the same path or increment. The negative directions should have identical time results to the positve directions. Floating point and high slope values will yield more time as they require more comparisons and opereations compared to simple slopes between 0.5 and 8 roughly.

   ![alt text](image-10.png)

3. Curve Iterations
    For this test I wanted to benchmark performance for rendering more complex shapes by changing the iterations needed to render a curve, approximating it with straight line segments. The more iterations will increase the fidelity and also rendering time. I aim to see if there will be a exponential increase as the algoithm has to handle more shorter and angular lines.
    To implement this I chose to use the equation \( y = 100 + \frac{x^2}{600}\) and call the draw line function between decreasing steps to simulate more itereations. 
    I did this with a high definition controlled surface `1920 x 1080` to measure performance for a high quality render.

    ![alt text](image-8.png)

## 1.11 Benchmarking - Blitting

After implementing the blitting functions `blit_ex_solid` and `blit_ex_solid`, I was able to put understand there differences and consider variables for benchmarking. In the end I focussed on keeping the tests simple and controlled to avoid overcomplicating with too many variables as we are comparing three methods. Because of this I decided to omit alpha levels from the test, although the png in `assets/earth.png` does have transparent elements it would be worth comparing more or less elements and the impact on performance. These were the variables I did select.

1. source position relative to screen. I wanted to see how changing the clipping of a channel affected performance. To keep it simple I did not consider rotated images as this would yield interesting results for the memory copy as it would have to do more iterations for rows. 
To keep the variables controlled I used the default Earth image and a `1920 x 1080` screen size. For the dependent variable I modified the source position to `{0,0}` which would show up half the image, `{960,540}` which guarentees full coverage and `{1300, 700}` for partial image coverage. 
Below are the results:
![alt text](image-16.png)
(Figure 12, Blit source position graph)

From this result we can see the partial rendering was the fastest comfortably, with the time taken scaling up alot for full screen and half screen. We can also see the memory copy function is significantly faster across the board compared to the other two methods. This is because the time complexity is linear compared to quadratic and changing the surface is direct and not through an intermediate function. 
As the half screen was the slowest, it shows the dropoff from where working with less pixels actually hinders as rendering the full screen allows large chunks of sequential memory to be loaded at once, wheras half screen can't do this. Which is counterintuitive because the time does not increase in order of the number of pixels being blitted. 

2. For the next test a key variable in blitting is the size of the image itself. To test this I kept the size of the surface and source coordinates controlled, while scaling the original image from `{1000,1000}`
to `{52,52}` and `{500,500}` in size. This tests how the blitting function scales for larger sizes. I hypothesise that all the algorithms will scale linearly. Below are the results:

![alt text](image-19.png)
(Figure 13, Blit image size graph)
<br>
From this graph you can see a realtively similar performance for each function which is suprising as memory copy has less operations. The reason for this could be explained that the bottleneck is not arithmetic but memory system as the bytes per second recorded for each were at 8.9 Gi/S for each size and function. This shows the memory bandwidth was having an effect on the performance, which explains the similarity in performance across all three functions.
To investigate further we could explore time per pixel to find potential caches that might explain the similar run time, but the most likely reason is the run time of this test is bottlenecked by the bandwidth of the memory. 

## 1.12 Benchmarking - Lines II

For a comparison line algorithm I decided to implement Digital Differential Analyser as it is able to deal with floating points, wheras Bresenham's uses integer implementation. DDA is very simple and widely used in computer graphics so makes a suitable comparison as it has similar properties to Bresenham's algorithm (Anon, 2017b). DDA works by calculating the equation of the line using `y = mx + c` and incrementing x and y to plot the corresponding coordinates. DDA doesn't have a set solution for vertical lines but that can be fixed in the same way we implemented Bresenham's by handling the case in respect to x instead of y (Anon, 2017b). 

After implementation, I decided to test implementation using the benchmark tests for Bresenham's from section 1.10. 

1. With the addition of `draw_ex_diagonal` we can compare the performance for Bresenham's and DDA against a benchmark to see how the performance varies and scales with diagonal lines of increasing length. We can expect to see a linear correlation for all the lines as the computational complexity should not be afftected by volume as shown in section 1.10. 

![alt text](image-20.png)
(Figure 14, benchmark line algorithms against distance)

From the graph we can see the expected linear correlation, the diagonal is the best performing algorithm, this is to be expected as it uses a direct memory operation compared to method calls like DDA and Bresenham's. Second behind is Bresenham which also is expected as there are less floating point calculations compared to DDA.
<br>
2. Angles of the slopes, because DDA relies on floating point and rounding operations we should expect the performance to vary significantly with different angles in the positive and negative direction. Becasue Bresenham avoids floating point calculation and division it should be faster than DDA, below are the results:

![alt text](image-18.png)
(Figure 15, with red DDA and blue Bresenham's)

The immediate observation is the similarity in shape, both DDA and Bresenham appear to have similar computational costs for each angle. This is because they both have to compute approximations for floating points so steep angles lead to more calculations. It might seem that DDA is faster than Bresenham's but from the 45 degree angle we can infer the gap in computation is likely due to clipping not being calculated for the `draw_ex_line_solid` method, meaning that DDA is infact slower overall if implemented in the proper framework.

Overall we can see that DDA does has it's advantages, it is a lot simpler to implement and can have benefits for simpler lines but struggles with more complex cases. Overall Bresenham's is a better algorithm as the round function in DDA can cause errors in line approximation and floating point errors (Madhushan, R. 2025).


## 1.13 Own Spaceship

In your report: Include a screenshot of your ship. Briefly explain your design and mention the number of
lines/points you used

![alt text](image-4.png)
(Figure 16, Showing my custom spaceship design)

This is the custom spaceship I designed using 13 unique points that are mirrored on the x axis in a similar
fashion to how the default spaceship was constructed. I modelled my design after the X-Wing from Star-Wars, the cockpit being slightly shorter to add a unqiue twist.

In total there are 26 points and 27 lines part of the spaceship.

---

## References




[9] https://iamramishka.medium.com/bresenhams-line-algorithm-a-quick-and-efficient-way-to-draw-lines-in-raster-graphics-7613abca6ca9 


Anon-b n.d. Bresenham’s Line Generation algorithm. Tutorialspoint.com. [Online]. [Accessed 3 November 2025a]. Available from: https://www.tutorialspoint.com/computer_graphics/bresenhams_line_generation_algorithm.htm.


Anon 2017a. Bresenham’s line generation algorithm. GeeksforGeeks. [Online]. [Accessed 3 November 2025]. Available from: https://www.geeksforgeeks.org/dsa/bresenhams-line-generation-algorithm/.


Anon n.d. Cohen-Sutherland line clipping in computer graphics. Tutorialspoint.com. [Online]. [Accessed 5 November 2025b]. Available from: https://www.tutorialspoint.com/computer_graphics/computer_graphics_cohen_sutherland_line_clipping.htm.


Anon 2017b. DDA Line generation Algorithm in Computer Graphics. GeeksforGeeks. [Online]. [Accessed 5 November 2025]. Available from: https://www.geeksforgeeks.org/computer-graphics/dda-line-generation-algorithm-computer-graphics/.


Anon-c n.d. Scratchapixel.com. [Online]. [Accessed 1 November 2025c]. Available from: https://www.scratchapixel.com/lessons/3d-basic-rendering/ray-tracing-rendering-a-triangle/barycentric-coordinates.html.


Diamond, H. n.d. No title. Wvu.edu. [Online]. [Accessed 31 October 2025]. Available from: https://math.wvu.edu/~hdiamond/Math343Sum19/notes5_21.htm.


Madhushan, R. 2025. Bresenham’s Line Algorithm: A Quick and Efficient Way to Draw Lines in raster graphics. Medium. [Online]. [Accessed 7 November 2025]. Available from: https://iamramishka.medium.com/bresenhams-line-algorithm-a-quick-and-efficient-way-to-draw-lines-in-raster-graphics-7613abca6ca9.


Van Winkle, L. n.d. Interpolating in a triangle. Codeplea.com. [Online]. [Accessed 4 November 2025]. Available from: https://codeplea.com/triangular-interpolation.


Weisstein, E.W. n.d. Rotation matrix. [Accessed 7 November 2025]. Available from: https://mathworld.wolfram.com/RotationMatrix.html.