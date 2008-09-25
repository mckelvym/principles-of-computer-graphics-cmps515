// Class    	: CMPS515
// Assignment	: 1 - Triangle Scan Conversion
// Name & CLID	: Mark McKelvy (jmm0468)

#include <libgen.h>
#include <cstdlib>
#include <iostream>
#include <csignal>
#include <GL/glut.h>
#include "triangle_scan_converter.H"

using namespace std;

// ---------------------------------------------------------------------------
char const *progname;
unsigned width;
unsigned height;
triangle_scan_converter_t *tsc;
// ---------------------------------------------------------------------------





// ---------------------------------------------------------------------------
void mouse_button_callback (int button, int state, int x, int y);
void keyboard_callback (unsigned char key, int x, int y);
void display_callback ();
void signal_handler (int signal);
void print_usage ();
// ---------------------------------------------------------------------------





// Get mouse click coordinates
void mouse_button_callback (int button, int state, int x, int y)
{
	if (button == GLUT_LEFT_BUTTON &&
	    state == GLUT_DOWN)
	{
		if (tsc->add_vertex (x, y)) // returns true if scan converted
			glutPostRedisplay ();
	}
}


// Get keyboard commands
void keyboard_callback (unsigned char key, int x, int y)
{
	switch (key)
	{
	case 'q': // exit
		exit (0);
		break;
	case 'c': // clear screen
		tsc->clear_buffer ();
		break;
	case 'r': // 3 random mouse clicks
		for (unsigned i = 1; i <= 3; i++)
			mouse_button_callback (GLUT_LEFT_BUTTON, GLUT_DOWN,
					       (unsigned)(rand ()%width),
					       (unsigned)(rand ()%height));
		break;
	}
	glutPostRedisplay ();
}


// Update display
void display_callback ()
{
	// Set the raster position to the lower-left corner to avoid a problem
	// (with glDrawPixels) when the window is resized to smaller dimensions.
	glRasterPos2i (-1,-1);

	// Write the information stored in "frame_buffer"
	glDrawPixels (tsc->get_width (), tsc->get_height (),
		      GL_RGB, GL_UNSIGNED_BYTE,
		      tsc->get_buffer ());
	glFlush (); // cause a redisplay
}


// Catch signals and exit
void signal_handler (int signal)
{
	printf ("%s: received signal %d, Exiting.\n",
		progname, signal);
	exit (0);
}


// Print usage information to the terminal for user.
void print_usage ()
{
	cout << "\nUsage: " << progname << " <options>\n"
	     << "\t[-h #]\t\t Window height [" << height << "].\n"
	     <<	"\t[-w #]\t\t Window width [" << width << "].\n"
	     << "\n\n";
	exit (0);
}


int main (int argc, char **args)
{
	int opt;
	bool usage_error = false;

	progname = basename (args[0]);
	signal (SIGINT, signal_handler);
	signal (SIGKILL, signal_handler);
	width = height = 500;
	srand (time (0));

	glutInit (&argc, args);
	while ((opt = getopt (argc, args, "h:w:?")) != -1 && !usage_error)
	{
		switch (opt)
		{
		case 'h':
			if (sscanf (optarg, "%u", &height) != 1)
				usage_error = true;
			break;
		case 'w':
			if (sscanf (optarg, "%u", &width) != 1)
				usage_error = true;
			break;
		case '?':
			usage_error = true;
			break;
		}
	}
	if (usage_error)
		print_usage ();
	if (height == 0 || width == 0)
	{
		fprintf (stderr, "Error: width and height must be > 0.\n");
		print_usage ();
	}

	// setup window
	glutInitDisplayMode (GLUT_SINGLE | GLUT_RGB);
	glutInitWindowSize (width, height);
	glutCreateWindow ("Triangle Scan Conversion");
	// register callbacks
	glutDisplayFunc (display_callback);
	glutMouseFunc (mouse_button_callback);
	glutKeyboardFunc (keyboard_callback);

	// initialization
	tsc = new triangle_scan_converter_t (width, height);

	// begin main loop
	glutMainLoop ();

	return 0;
}

