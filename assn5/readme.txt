Class    	: CMPS515
Assignment	: 5
Name & CLID	: Mark McKelvy (jmm0468)
--
Has anyone helped you with this assignment: No
If yes, identify them and describe the level of help: N/A


Have you incorporated anything from outside sources (web sites, books,
etc?): No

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

Usage: assn5 <options>
       [-d #x#]	 Window dimensions (WxH) [500x500].
       [-g (#,#,#)]	 World gravity [(0.000000,0.000000,-9.810000)].

Default values for the options are shown within the [] characters.

Examples:

$ ./assn5 -g "(0.0,0,0,-2.0)" - Change the world gravity vector to be
-2.0 in the z direction instead of the default -9.81 in the z
direction.

--------------------------------------------------------------------------------
Input while running the program:

- Key input:
--- 'q' to quit application.
--- '1' to change the bounce coefficient to 0.1
--- '2' to change the bounce coefficient to 0.2
--- ... up through '9' for 0.9, and '0' for 1.0
--- '+' Increases the time delta up to a value of 1.0
--- '-' Decreases the time delta down to a value of 0.0
--- 'w'/'s' Tilt board pos/neg on one degree of freedom (mouse input
    is better though)
--- 'a'/'w' Tilt board pos/neg on another degree of freedom (mouse input
    is better though)
--- 't' Toggle mouse input type (tilt board, camera)

- Mouse input:
--- The default movement is to tilt the board. Click and drag left or
    right to tilt the board left or right, same with up and down.
--- If mouse movement is toggled ('t') to be for the camera, then
    mouse movement and/or arrow keys can be used as if the y-axis were
    "up".

Note: an arrow is drawn in the center of the board proportional to the
force being applied on the ball by gravity in 2 dimensions.
