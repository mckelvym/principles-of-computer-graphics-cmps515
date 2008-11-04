#include <libgen.h>
#include <cstdlib>
#include <cstdio>
#include <iostream>
#include <csignal>
#include <vector>
#include <GL/glut.h>
#include "camera.H"
#include "config.H"
#include "vertex_array.H"

using namespace std;

// ---------------------------------------------------------------------------
char const *progname;
camera_t *camera;
config_t *config;
vertex_array_t *va;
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

	camera = new camera_t ();
	add_menu ();

	va = new vertex_array_t ();
	va->init ();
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
	std::vector<int> sub_menu;
	std::vector<string> sub_menu_titles;

// 	sub_menu.push_back (glutCreateMenu (select_part));
// 	sub_menu_titles.push_back ("Selected Item");
// 	glutAddMenuEntry ("Camera", 0);

	glutCreateMenu (select_main);
	for (unsigned i = 0; i < sub_menu.size (); i++)
		glutAddSubMenu (sub_menu_titles[i].c_str (), sub_menu[i]);
	glutAttachMenu (GLUT_RIGHT_BUTTON);
}

void select_main (int x)
{
// 	glutPostRedisplay ();
}

void display_callback ()
{
	glClear (GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glFrustum (config->get_perspective_value (LEFT_PER),
		   config->get_perspective_value (RIGHT_PER),
		   config->get_perspective_value (BOTTOM_PER),
		   config->get_perspective_value (TOP_PER),
		   config->get_perspective_value (NEAR_PER),
		   config->get_perspective_value (FAR_PER));
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity ();
	glTranslatef (0.0, 0.0, -camera->get_z_position ());
	glRotatef (-camera->get_x_rotation (), 1, 0, 0);
	glRotatef (-camera->get_y_rotation (), 0, 1, 0);
// 	glTranslatef (-figure->get_position ()[0], // used to focus on figure
// 		      -figure->get_position ()[1],
// 		      -figure->get_position ()[2]);
// 	const float *rot = figure->get_angle_axis_rotation ();
// 	glRotatef (rot[0], -rot[1], -rot[2], -rot[3]); // used to focus on figure
	draw_axes (10, 1);


	glColor3f (0, 0, 0);
	glEnableClientState (GL_VERTEX_ARRAY);
	glVertexPointer (3, GL_FLOAT, 0, va->get_first_vertex ());
	glDrawArrays (GL_LINES, 0, va->get_vertex_count ());
	glDisableClientState (GL_VERTEX_ARRAY);

	glutSwapBuffers ();
}

void mouse_button_callback (int button, int state, int x, int y)
{
	if (button == GLUT_LEFT_BUTTON &&
	    state == GLUT_DOWN)
	{
		config->set_mouse_ref (x, y);
		glutPostRedisplay ();
	}
}

void mouse_motion_callback (int x, int y)
{
	camera->update_y_rotation_by (
		-(x - config->get_mouse_x_ref ()));
	camera->update_x_rotation_by (
		-(y - config->get_mouse_y_ref ()));
	config->set_mouse_ref (x, y);
 	glutPostRedisplay ();
}

void keyboard_callback (unsigned char key, int x, int y)
{
	switch (key)
	{
	case 'q':
		exit (0);
		break;
	}
	glutPostRedisplay ();
}

void controlkey_callback (int key, int x, int y)
{
	if (glutGetModifiers () == GLUT_ACTIVE_CTRL)
		config->enable_fast_move (5.0);
	else
		config->disable_fast_move ();

	switch (key)
	{
	case GLUT_KEY_UP:
		camera->update_x_rotation_by (-1.0 * config->fast_move_amount ());
		break;
	case GLUT_KEY_DOWN:
		camera->update_x_rotation_by (1.0 * config->fast_move_amount ());
		break;
	case GLUT_KEY_LEFT:
		camera->update_y_rotation_by (-1.0 * config->fast_move_amount ());
		break;
	case GLUT_KEY_RIGHT:
		camera->update_y_rotation_by (1.0 * config->fast_move_amount ());
		break;
	case GLUT_KEY_PAGE_UP:
		camera->update_z_position_by (-1.0 * config->fast_move_amount ());
		break;
	case GLUT_KEY_PAGE_DOWN:
		camera->update_z_position_by (1.0 * config->fast_move_amount ());
		break;
	}
	glutPostRedisplay ();
}

void reshape_callback (int w, int h)
{
	glViewport (0, 0, w, h);
	config->set_window_dimensions (w, h);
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
	     << "\t[-d #x#]\t Window dimensions (WxH) [" << config->get_window_height () << "x"
	        << config->get_window_width () << "].\n"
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
	config = new config_t ();

	glutInit (&argc, args);

	while ((opt = getopt (argc, args, "d:?")) != -1 && !usage_error)
	{
		unsigned width, height;
		float val;
		switch (opt)
		{
		case 'd':
			if (sscanf (optarg, "%ux%u", &width, &height) != 2)
				usage_error = true;
			usage_error = (!config->set_window_dimensions (width, height) || usage_error);
			break;
		case '?':
			usage_error = true;
			break;
		}
	}
	if (usage_error)
		print_usage ();

	// setup window
	glutInitDisplayMode (GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
	glutInitWindowSize (
		config->get_window_width (),
		config->get_window_height ());

	glutCreateWindow ("Graph of logistic sigmoid function");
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

