Class    	: CMPS515
Assignment	: 4
Name & CLID	: Mark McKelvy (jmm0468)
--
Has anyone helped you with this assignment: No
If yes, identify them and describe the level of help: N/A


Have you incorporated anything from outside sources (web sites, books,
etc?): Yes

If yes, identify the source and describe the level of similarity:

Incorporated my old ray tracing code (also attached in a
subfolder). Used wolfram (have link in code) for generating uniform
points on a sphere.

(NOTE: There will be a point reduction if you don't do your own
work. But, if described accurately above, there will be no further
disciplinary action. See "Academic Integrity" in the course syllabus.)
--
Compiler:					g++ (GCC) 4.1.2
Operating System: 				Linux 2.6.26.6-49.fc8
GLUT version (if used): 			freeglut 2.4.0-6
GMTL version (if used):				0.5.4
List any other nonstandard libraries used: N/A
(NOTE: Your submission must work on a supported configuration.)
--
If compiling requires anything beyond typing "make" or selecting
"build", detail it below:

If the program supports any interaction, options, or parameters, give
details below:

--------------------------------------------------------------------------------
Options and parameters in the terminal:

$ ./assn4 -?

Usage: assn4 <options>
        [-a]             Enable ambient occlusion.
        [-A #]           Number of rays to use for ambient occlusion [20].
        [-i file]        Input file [sample.txt].
	[-m]		 Enable mirror reflections.
        [-p]             Enable procedural texturing.
        [-s]             Enable supersampling.
        [-S #]           Square root of # rays to use for supersampling [3].

Default values for the options are shown within the [] characters.

Examples:

"$ ./assn4 -a" - enable ambient occlusion with the default number of
rays.

"$ ./assn4 -a -A 50" - enable ambient occlusion with 50 randomly
distributed rays.

"$ ./assn4 -i input.txt" - use a different input file other than the
default.

"$ ./assn4 -m" - enable mirror reflections for objects with _R
appended to the type (see the input file description below)

"$ ./assn4 -p" - enable procedural texturing.

"$ ./assn4 -s" - enable supersampling with the default number of rays.

"$ ./assn4 -s -S 2" - enable supersampling with a grid size 2x2 for
each pixel.

Of course, these can be mixed and matched:
"$ ./assn4 -s -S 2 -m -p -a -i awesome.txt"

--------------------------------------------------------------------------------
Input file is of the following format, further described below:

w h
l r b t n
eye_(x,y,z) ctr_(x,y,z) up_(x,y,z)
light_(x,y,z)
<OBJECT> pos_(x,y,z) size amb_(r,g,b) diff_(r,g,b) spec_(r,g,b) spec_exp
...
<OBJECT> pos_(x,y,z) size amb_(r,g,b) diff_(r,g,b) spec_(r,g,b) spec_exp


> w, h - these are the width and height in pixel of the app
> l,r,b,t,n - related to the perspective view of the camera
> eye_*, ctr_*, up_* - related to camera position, where it is
looking, and what the up direction is. There should be 9
space-separated numbers on this line.
> light_* - related to the position of the light source. There should
be 3 space-separated numbers on this line.
> Each <OBJECT> has 3 values for position, 1 value for relative size,
3 values for ambient light term, 3 values for diffuse light term, 3
values for specular light term, and 1 value for specular exponent.

There are 2 types of objects, 4 specifications:
 - SPHERE & SPHERE_R: a spherical object. The _R version means the
sphere can be reflective.
 - CUBE & CUBE_R: a cube object. The _R version means the cube has the
ability to be reflective.

A sample file is attached.
