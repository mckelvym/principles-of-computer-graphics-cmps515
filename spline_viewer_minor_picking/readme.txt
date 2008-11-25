= Options and parameters in the terminal =

Usage: spline_viewer <options>
        [-d #x#]         Window dimensions (WxH) [500x500].
        [-D #]           Detail (uses inverse of this value) [100].
        [-p file]        Points input file [points.txt].

Default values for the options are shown within the [] characters.

It is fine to run with the default values: '$ ./spline_viewer'

= Input while running the program =

== Key input ==
 * 'q' to quit application.
 * Toggle/cycle through display of lines / lines + CPs. The cycle is
    shown below, with the default being the last in the list.
  * Everything off
  * Show just lines
  * Show lines and control points
 * 'w'/'s' Move camera forward.
 * 'a'/'d' Move camera backward.
 * Left/Right to control azimuth of camera.
 * Up/Down to control elevation of camera.
 * Up/Down to control z-distance of camera.

== Mouse input ==

Mouse movement controls the camera as well as the arrow keys. The
controls are such that x mouse translation corresponds to y camera
rotation, and y mouse translation corresponds to x camera rotation.

== File input ==

Each spline is constructed with four 3D points. The input file
therefore must have 12 sets of values (4 3D points) per spline.

The following example is a file with 3 splines:
0 0 0 
0.5 0 0.5
0.8 2 0.8
1 1 1

0 0 0
0.5 0 0
1 0 0
1 1 1

0 0 0
0 1 0.8
0 1 1.2
0 0 2
