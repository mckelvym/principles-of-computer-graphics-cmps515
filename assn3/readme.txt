Class    	: CMPS515
Assignment	: 2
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
Compiler:					g++ (GCC) 4.2.4
Operating System: 				Linux 2.6.24-21-generic
GLUT version (if used): 			freeglut 2.4.0-6
GMTL version (if used):				0.5.4
List any other nonstandard libraries used:
(NOTE: Your submission must work on a supported configuration.)
--
If compiling requires anything beyond typing "make" or selecting
"build", detail it below:

If the program supports any interaction, options, or parameters, give
details below:

--------------------------------------------------------------------------------
Options and parameters in the terminal:
$ ./assn3 -?

Usage: assn3 <options>
       [-d #x#]	 Window dimensions (WxH) [500x500].

Default values for the options are shown within the [] characters.

--------------------------------------------------------------------------------
Input while running the program:

There is a right click menu associated with the program. The options
available from the menu are listed below:
Selected Item  --> Camera
	       	   Entire Figure
	       	   Head
	       	   Right antenna
	       	   Left antenna
	       	   Torso
	       	   Upper Right Leg
	       	   Lower Right Leg
	       	   Upper Left Leg
	       	   Lower Left Leg
	       	   Upper Right Arm
	       	   Lower Right Arm
	       	   Right Hand
	       	   Upper Left Arm
	       	   Lower Left Arm
	       	   Left Hand
Translation Mode --> Light
	    	     Figure
- Key input:
--- 'q' to quit application.
--- Arrow Left/Right to control azimuth of camera.
--- Arrow Up/Down to control elevation of camera.
--- Page Up/Down to control z-distance of camera.
--- 'x'/'X' control pos/neg x rotation of current selection.
--- 'y'/'Y' control pos/neg y rotation of current selection.
--- 'z'/'Z' control pos/neg z rotation of current selection.
--- 't' to toggle current selection. The selection will cycle through
    each element showing its local axis. The last element in the cycle
    is the entire figure and is moved wrt to the world. Alternatively
    use the right click menu to change selection.
--- '4'/'6' controls x position of either light or figure, depending
    on translation mode (which is changed from the right click
    menu). Default is the light.
--- '-'/'+' controls y position of either light or figure, depending
    on translation mode (which is changed from the right click
    menu). Default is the light.
--- '2'/'8' controls z position of either light or figure, depending
    on translation mode (which is changed from the right click
    menu). Default is the light.

Also, depending on current selected item from the right click menu,
left click mouse drag input is enabled for either the selected
item/figure or the camera. 

The default is the camera where x mouse translation corresponds to y
camera rotation, and y mouse translation corresponds to x camera
rotation.  
If a part of the figure is selected, x mouse translation corresponds
to z selected item rotation, and y mouse translation corresponds to x
selected item rotation.

When the entire figure is selected, the axes are thicker and the
origin is the center of the figure's torso.
