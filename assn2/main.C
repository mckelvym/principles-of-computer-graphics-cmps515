// Class    	: CMPS515
// Assignment	: 2
// Name & CLID	: Mark McKelvy (jmm0468)

#include <iostream>
#include <csignal>
#include <vector>
#include <GL/glut.h>
#include "cylinder.H"
#include "pose.H"

using namespace std;

// ---------------------------------------------------------------------------
char const *progname;
unsigned width;
unsigned height;
const char *camera_input_file = NULL;
const char *cylinder_input_file = NULL;
bool verbose;
float cylinder_radius;
float cylinder_height;
cylinder_t *cylinder;
pose_t *pose;
bool display;
// ---------------------------------------------------------------------------





// ---------------------------------------------------------------------------
void init ();
void draw_axes (float length, unsigned thickness);
void add_menu ();
void select_main (int x);
void display_callback ();
void mouse_button_callback (int button, int state, int x, int y);
void mouse_motion_callback (int x, int y);
void keyboard_callback (unsigned char key, int x, int y);
void controlkey_callback (int key, int x, int y);
void reshape_callback (int width, int height);
void signal_handler (int signal);
void print_usage ();
// ---------------------------------------------------------------------------





void init ()
{
	glClearColor (1.0, 1.0, 1.0, 0.0);
	glEnable (GL_DEPTH_TEST);
	glEnable (GL_LIGHT0);
	glShadeModel (GL_SMOOTH);

	cylinder = new cylinder_t (cylinder_radius, cylinder_height);
	cylinder->init ();

	pose = new pose_t (verbose);

	add_menu ();
}


void draw_axes (float length, unsigned thickness)
{
	if (length <= 0.01)
		length = 1.0;
	if (thickness == 0)
		thickness = 1;

	// draw x,y,z in r,g,b
	glPushMatrix ();
	glLineWidth (thickness);
	glBegin (GL_LINES);
	glColor3f (1,0,0);
	glVertex3f (0,0,0);
	glVertex3f (length,0,0);
	glColor3f (0,1,0);
	glVertex3f (0,0,0);
	glVertex3f (0,length,0);
	glColor3f (0,0,1);
	glVertex3f (0,0,0);
	glVertex3f (0,0,length);
	glEnd ();

	// draw character for corresponding axis
	glColor3f (1,0,0);
	glRasterPos3f (length + 0.5, 0, 0);
	glutBitmapCharacter (GLUT_BITMAP_9_BY_15, 'X');

	glColor3f (0,1,0);
	glRasterPos3f (0, length + 0.5, 0);
	glutBitmapCharacter (GLUT_BITMAP_9_BY_15, 'Y');

	glColor3f (0,0,1);
	glRasterPos3f (0, 0, length + 0.5);
	glutBitmapCharacter (GLUT_BITMAP_9_BY_15, 'Z');
	glPopMatrix ();
}


void add_menu ()
{
// 	std::vector<int> sub_menu;
// 	std::vector<string> sub_menu_titles;

// 	sub_menu.push_back (glutCreateMenu (select_pose));
// 	sub_menu_titles.push_back ("Pose");
// 	glutAddMenuEntry ("Euler Angles", 0);
// 	glutAddMenuEntry ("Homogeneous Matrix", 1);
// 	glutAddMenuEntry ("Quaternions", 2);

	glutCreateMenu (select_main);
	glutAddMenuEntry ("Load files", 0);
// 	for (unsigned i = 0; i < sub_menu.size (); i++)
// 		glutAddSubMenu (sub_menu_titles[i].c_str (), sub_menu[i]);
	glutAttachMenu (GLUT_RIGHT_BUTTON);

}


void select_main (int x)
{
	if (x == 0)
	{
		display = !display;
		glutPostRedisplay ();
	}
}


void display_callback ()
{
	if (!display)
	{
		glutSwapBuffers ();
		return;
	}

	glClear (GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective (60.0, (float)width / (float)height, 0.1, 50.0);

	glMatrixMode(GL_MODELVIEW);
	pose->read_file (camera_input_file);
	glLoadMatrixf (pose->get_m ());
	draw_axes (5.0, 3); // world

	pose->read_file (cylinder_input_file);
	glLoadMatrixf (pose->get_m ());
	draw_axes (cylinder_radius + 0.5, 1); // local
	// draw cylinder using vertex and color arrays
	glEnableClientState (GL_VERTEX_ARRAY);
	glEnableClientState (GL_COLOR_ARRAY);
	glVertexPointer (3, GL_FLOAT, 0, cylinder->get_first_vertex ());
	glColorPointer (3, GL_FLOAT, 0, cylinder->get_first_color ());
	glDrawArrays (GL_QUAD_STRIP, 0, cylinder->get_vertex_count ());
	glDisableClientState (GL_VERTEX_ARRAY);
	glDisableClientState (GL_COLOR_ARRAY);

	glutSwapBuffers ();
}


void mouse_button_callback (int button, int state, int x, int y)
{
	if (button == GLUT_LEFT_BUTTON &&
	    state == GLUT_DOWN)
	{
		//glutPostRedisplay ();
	}
}


void mouse_motion_callback (int x, int y)
{
// 	glutPostRedisplay ();
}


void keyboard_callback (unsigned char key, int x, int y)
{
	switch (key)
	{
	case 'q': // exit
		exit (0);
		break;
	case 'f':
		display = !display;
		glutPostRedisplay ();
		break;
	}
}


void controlkey_callback (int key, int x, int y)
{
	switch (key)
	{
	case GLUT_KEY_UP:
		break;
	case GLUT_KEY_DOWN:
		break;
	case GLUT_KEY_LEFT:
		break;
	case GLUT_KEY_RIGHT:
		break;
	case GLUT_KEY_PAGE_UP:
		break;
	case GLUT_KEY_PAGE_DOWN:
		break;
	}
// 	glutPostRedisplay ();
}


void reshape_callback (int w, int h)
{
	width = w;
	height = h;
	glViewport (0, 0, width, height);
}


void signal_handler (int signal)
{
	printf ("%s: received signal %d, Exiting.\n",
		progname, signal);
	exit (0);
}


void print_usage ()
{
	cout << "\nUsage: " << progname << " <options>\n"
	     << "\t[-c file]\t Camera pose input file [" << camera_input_file << "].\n"
	     << "\t[-C file]\t Cylinder pose input file [" << cylinder_input_file << "].\n"
	     << "\t[-h #]\t\t Window height [" << height << "].\n"
	     << "\t[-H #]\t\t Cylinder height [" << cylinder_height << "].\n"
	     << "\t[-R #]\t\t Cylinder radius [" << cylinder_radius << "].\n"
	     << "\t[-v]\t\t Turn on verbosity.\n"
	     <<	"\t[-w #]\t\t Window width [" << width << "].\n"
	     << "\n\n";
	exit (0);
}


int main (int argc, char **args)
{
	int opt;
	bool usage_error = false;

	// Set default values
	progname = basename (args[0]);
	signal (SIGINT, signal_handler);
	signal (SIGKILL, signal_handler);
	width = height = 500;
	cylinder_radius = cylinder_height = 1.0;
	verbose = false;
	camera_input_file = "input1.txt";
	cylinder_input_file = "input2.txt";
	display = false;

	glutInit (&argc, args);

	while ((opt = getopt (argc, args, "c:C:h:H:R:vw:?")) != -1 && !usage_error)
	{
		switch (opt)
		{
		case 'c':
			camera_input_file = optarg;
			break;
		case 'C':
			cylinder_input_file = optarg;
			break;
		case 'h':
			if (sscanf (optarg, "%u", &height) != 1)
				usage_error = true;
			break;
		case 'H':
			if (sscanf (optarg, "%f", &cylinder_height) != 1)
				usage_error = true;
			break;
		case 'R':
			if (sscanf (optarg, "%f", &cylinder_radius) != 1)
				usage_error = true;
			break;
		case 'v':
			verbose = true;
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
	glutInitDisplayMode (GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
	glutInitWindowSize (width, height);
	glutCreateWindow ("Assignment 2");

	// register callbacks
	glutDisplayFunc (display_callback);
	glutMouseFunc (mouse_button_callback);
	glutMotionFunc (mouse_motion_callback);
	glutKeyboardFunc (keyboard_callback);
	glutSpecialFunc (controlkey_callback);
	glutReshapeFunc (reshape_callback);

	init ();

	glutMainLoop ();

	return 0;
}

