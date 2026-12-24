# Principles of Computer Graphics (CMPS 515) Class Projects

## About

Class projects and files for Principles of Computer Graphics (CMPS 515) in the Fall of 2008.

Mostly my own work. Some files come from the class or from other sources. See [Credits and omitted files](#credits-and-omitted-files).

## Context

CMPS 515 was a computer graphics course at the University of Louisiana at Lafayette. It was taught together with CMPS 415.

The programs are in C++. They use OpenGL and GLUT (freeglut). From assignment 2, they also use the GMTL math library. Each program builds with `make` on Linux (Ubuntu or Fedora in 2008). The code was not compiled again for this repository.

Each assignment folder has a `readme.txt`. It gives the compiler, the operating system, the command line options and the controls. In assignments 1 to 5, `grade.jpg` is the grading sheet. It lists the requirements of the assignment.

| Folder | Content |
|---|---|
| [assn1](assn1) | Assignment 1: Triangle scan conversion |
| [assn2](assn2) | Assignment 2: Viewing and modeling transforms |
| [assn3](assn3) | Assignment 3: Hierarchical model, lighting and textures |
| [assn4](assn4) | Assignment 4: Ray tracing |
| [assn5](assn5) | Assignment 5: Motion and collisions |
| [assn6](assn6) | Assignment 6: Splines |
| [test](test) | Test program for assignment 3 |
| [random_uniform_sphere_points](random_uniform_sphere_points), [sigmoid](sigmoid) | Tests for the ambient occlusion in assignment 4: random uniform points on a sphere, and a graph of the logistic sigmoid function |
| [spline_viewer](spline_viewer), [spline_viewer_minor_picking](spline_viewer_minor_picking) | Spline curve viewer for assignment 6. The second version adds picking with the OpenGL selection mode. |
| [picksquares](picksquares) | SGI OpenGL picking example |
| [shadow_mapping](shadow_mapping), [shadow_mapping2](shadow_mapping2) | Shadow mapping tests |
| [game_of_life](game_of_life) | Game of Life from my high school project, changed to show the game in a window |
| [image_magick](image_magick) | Image loading with ImageMagick (Magick++) |
| [examples](examples) | Examples from the class |

## Assignment 1: Triangle scan conversion

The program draws filled triangles into a frame buffer in software. Then it shows the frame buffer with `glDrawPixels`.

- Click three points with the left mouse button to draw a triangle.
- Push `r` to draw a triangle from three random points, `c` to clear the window, and `q` to quit.
- The options `-w` and `-h` set the window width and height.

The scan converter uses edge functions. It updates the edge function values incrementally along each row. For anti-aliasing, it examines sub-pixel positions near the edges. Then it mixes the triangle color with the color that is already in the frame buffer.

Known limitations, from the grading sheet: the supersampling has errors, it does not examine all the pixels near an edge, and a triangle with three equal vertices causes an error.

## Assignment 2: Viewing and modeling transforms

The program reads a camera pose file ([input1.txt](assn2/input1.txt)) and a cylinder pose file ([input2.txt](assn2/input2.txt)). Then it draws the cylinder from the camera position. [assignment_2.png](assn2/assignment_2.png) shows the result.

- The program calculates the viewing transform and loads it with `glLoadMatrix`. It does not use `glRotate`, `glTranslate` or `gluLookAt`.
- The modeling transforms are translation, fixed axis rotation, angle axis rotation and quaternion rotation.
- The cylinder is drawn with a vertex array and quad strips.
- Push `f` or use the right-click menu to load the pose files again. Run `./assn2 -?` to see the options.

Known limitation, from the grading sheet: the fixed axis rotation has an error.

## Assignment 3: Hierarchical model, lighting and textures

The program draws a stick figure with antennas. The figure is a hierarchy of parts. Each part turns about its own axes. The screenshots are [sample1.png](assn3/sample1.png), [sample2.png](assn3/sample2.png) and [sample3.png](assn3/sample3.png).

- Use the right-click menu, or push `t`, to select the camera, the full figure or one part. Push `x`, `y` or `z` (or `X`, `Y`, `Z`) to turn the selected part.
- The arrow keys and Page Up/Down move the camera (azimuth, elevation and distance).
- The number keys and `+`/`-` move the light or the figure.
- The lighting has ambient, diffuse and specular terms. The program draws the light as an object.
- The textures come from PPM files ([grass.ppm](assn3/grass.ppm), [img1.ppm](assn3/img1.ppm), [img2.ppm](assn3/img2.ppm)).
- The projection uses `glFrustum`.

## Assignment 4: Ray tracing

The program is a ray tracer. It reads a scene file ([sample.txt](assn4/sample.txt)). The file gives the window size, the viewing volume, the camera, the light, and a list of spheres and cubes with their material values. [readme.txt](assn4/readme.txt) describes the file format.

| Option | Function |
|---|---|
| `-p` | Procedural textures |
| `-m` | Mirror reflections, for objects of type `SPHERE_R` or `CUBE_R` |
| `-s`, `-S #` | Jittered supersampling, with a grid of # by # rays for each pixel |
| `-a`, `-A #` | Ambient occlusion, with # random rays |
| `-i file` | Use a different scene file |

The program uses code from my earlier ray tracer, in [old_ray_tracer](assn4/old_ray_tracer). That ray tracer was assignment 4 in [Computer Graphics (CMPS 415)](https://github.com/mckelvym/computer-graphics-cmps415). The method for random points on a sphere comes from Wolfram MathWorld. The link is in [utils.C](assn4/utils.C).

Known limitations, from the grading sheet: the mirror reflection and the weights for ambient occlusion have errors.

## Assignment 5: Motion and collisions

The program simulates a ball that moves on a board. The board has cylinder obstacles. The ball moves because of gravity, and it bounces off the obstacles.

- Drag with the mouse to tilt the board. Push `t` to use the mouse for the camera.
- Push `1` to `9` to set the bounce coefficient from 0.1 to 0.9, and `0` to set it to 1.0.
- Push `+` or `-` to change the time step.
- The option `-g` sets the gravity vector. The default is (0, 0, -9.81).
- An arrow at the center of the board shows the force of gravity on the ball.

Known limitations, from the grading sheet: the order of the state update and the viscosity have errors.

## Assignment 6: Splines

The program reads 16 control points ([points.txt](assn6/points.txt)). It makes a spline surface from them and draws the surface as triangles and as a grid. It calculates the tangents along s and t, and the surface normals from these tangents. A sphere moves on the surface.

- Push `i`/`k` to move the sphere along t, and `j`/`l` to move it along s.
- Push `t` to show or hide the grid and the triangles.
- The mouse, the arrow keys and Page Up/Down move the camera.
- The option `-D` sets the surface detail. The option `-p` sets the points file.

[images.pdf](assn6/images.pdf) shows the steps of the work, from one curve to the surface, and the view at start.

This repository does not include the course spline routine (see below). Thus the program does not link.

## Credits and omitted files

- `examples/gmtl_demo.C` and `examples/gmtl_demo/`: GMTL tutorial by Chris Best, the class TA (the copy in `gmtl_demo/` was edited by Nicholas Lipari).
- `examples/shadow_computations.C`: from the *OpenGL SuperBible*.
- `image_magick/magick_example.C`: by Christopher Mire. `documentation.tgz` is a 2008 copy of the ImageMagick web documentation. `Magick++_tutorial.pdf` is a third-party tutorial.
- `picksquares/`: SGI OpenGL sample code, with its copyright notice.
- `shadow_mapping/` and `shadow_mapping2/`: based on a tutorial from paulsprojects.net.
- The course spline routine is not included, because its notice limits it to the class. `assn6/spline.C` and the `utils.C` files in `assn6/`, `spline_viewer/` and `spline_viewer_minor_picking/` keep only its header, so these programs do not link. Some class examples from the instructor are also not included, for the same reason.
