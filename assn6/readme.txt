Class    	: CMPS515
Assignment	: 6
Name & CLID	: Mark McKelvy (jmm0468)
--
Has anyone helped you with this assignment: No
If yes, identify them and describe the level of help: N/A


Have you incorporated anything from outside sources (web sites, books,
etc?): Nothing other than spline.cpp

If yes, identify the source and describe the level of similarity: N/A

(NOTE: There will be a point reduction if you don't do your own
work. But, if described accurately above, there will be no further
disciplinary action. See "Academic Integrity" in the course syllabus.)
--
Compiler:					g++ (GCC) 4.3.2
Operating System: 				Linux 2.6.27-8-generic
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

$ ./assn6 -?

Usage: assn6 <options>
        [-d #x#]         Window dimensions (WxH) [500x500].
        [-D #]           Surface detail (uses inverse of this value) [100].
        [-p file]        Points input file [points.txt].

Default values for the options are shown within the [] characters.

It is fine to run with the default values: '$ ./assn6'

--------------------------------------------------------------------------------
Input while running the program:

- Key input:
--- 'q' to quit application.
--- 'i'/'k' to move sphere along t (or alternatively, '8'/'2')
--- 'j'/'l' to move sphere along s (or alternatively, '4'/'6')
--- 't' Toggle/cycle through display of grid / surface. The cycle is
    shown below, with the default being the first in the list.
----- Grid on, triangles on.
----- Grid off, triangles off.
----- Grid on, triangles off.
----- Grid off, triangles on.
--- 'w'/'s' Move camera forward.
--- 'a'/'d' Move camera backward.
--- Arrow Left/Right to control azimuth of camera.
--- Arrow Up/Down to control elevation of camera.
--- Page Up/Down to control z-distance of camera.

- Mouse input:
--- Mouse movement controls the camera as well as the arrow keys. The
    controls are such that x mouse translation corresponds to y
    camera rotation, and y mouse translation corresponds to x camera
    rotation.  

--------------------------------------------------------------------------------
Other notes:
- 16 points are required and are taken from an input file, a sample is
  provided.
