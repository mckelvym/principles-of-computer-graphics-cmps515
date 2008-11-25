// Mark McKelvy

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
#include "point.H"

using namespace std;
using namespace cajun;

// ---------------------------------------------------------------------------
char const *progname;
camera_t *camera;
config_t *cfg;
vertex_array_t *va;
// ---------------------------------------------------------------------------





// ---------------------------------------------------------------------------
void init ();
void draw_axes (float length, unsigned thickness);
void display_callback ();
void mouse_button_callback (int button, int state, int x, int y);
void mouse_motion_callback (int x, int y);
void keyboard_callback (unsigned char key, int x, int y);
void controlkey_callback (int key, int x, int y);
void reshape_callback (int width, int height);
void signal_handler (int signal);
void print_usage ();
// ---------------------------------------------------------------------------
bool move = false;
// GLenum mode = GL_RENDER;

void init ()
{
	glClearColor (1.0, 1.0, 1.0, 0.0);
	glEnable (GL_DEPTH_TEST);
	glShadeModel (GL_SMOOTH);

	camera = new camera_t ();

	va = new vertex_array_t (cfg->detail);
	va->init (cfg->m_input_file);
}

void draw_axes (float length, unsigned thickness)
{
	if (length <= 0.01)
		length = 1.0;
	if (thickness == 0)
		thickness = 1;

	double tick_size = 0.1;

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

	for (float i = 0.0; i <= length; i+=0.2)
	{
		if (i == 0)
			glColor3f (0,0,0);
		glBegin (GL_LINES);
		if (i != 0)
			glColor3f (1,0,0);
		glVertex3f (i,-tick_size,0);
		glVertex3f (i,tick_size,0);
		glVertex3f (i,0,-tick_size);
		glVertex3f (i,0,tick_size);

		if (i != 0)
			glColor3f (0,1,0);
		glVertex3f (-tick_size,i,0);
		glVertex3f (tick_size,i,0);
		glVertex3f (0,i,-tick_size);
		glVertex3f (0,i,tick_size);

		if (i != 0)
			glColor3f (0,0,1);
		glVertex3f (0,-tick_size,i);
		glVertex3f (0,tick_size,i);
		glVertex3f (-tick_size,0,i);
		glVertex3f (tick_size,0,i);
		glEnd ();
	}
	glPopMatrix ();
}

void display_callback ()
{
	GLint mode;
	glGetIntegerv (GL_RENDER_MODE, &mode);

	if (mode != GL_SELECT)
	{
		glClear (GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		glMatrixMode(GL_PROJECTION);
		glLoadIdentity();
	}

	glFrustum (cfg->get_perspective_value (LEFT_PER),
		   cfg->get_perspective_value (RIGHT_PER),
		   cfg->get_perspective_value (BOTTOM_PER),
		   cfg->get_perspective_value (TOP_PER),
		   cfg->get_perspective_value (NEAR_PER),
		   cfg->get_perspective_value (FAR_PER));
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity ();
	glTranslatef (0.0, 0.0, -camera->get_z_position ());
	glRotatef (-camera->get_x_rotation (), 1, 0, 0);
	glRotatef (-camera->get_y_rotation (), 0, 1, 0);
	glTranslatef (camera->get_x_reference (),
		      camera->get_y_reference (),
		      camera->get_z_reference ());
	if (cfg->draw_axes)
		draw_axes (10, 1);

	if (mode == GL_SELECT)
	{
		GLuint names = 1;
		glPushName (names++);
		va->draw ();
		glPopName ();

		return;
	}
	else
	{
		if (move)
			glTranslatef (5.0, 0.0, 0.0);
		va->draw ();
		glutSwapBuffers ();
	}
}

void process_hits (GLuint hits, GLuint buffer[])
{
	GLuint names, *ptr, *ptr_names;
	GLuint min_z, num_names;

	ptr = buffer;
	min_z = 0xffffffff;
	for (unsigned i = 0; i < hits; i++)
	{
		names = *ptr;
		ptr++;
		if (*ptr < min_z)
		{
			num_names = names;
			min_z = *ptr;
			ptr_names = ptr+2;
		}
		ptr += names + 2;
	}
	printf ("Closest hit names:\n");
	ptr = ptr_names;
	for (unsigned i = 0; i < num_names; i++, ptr++)
	{
		if (*ptr == 1)
			move = true;
		printf ("%d ", *ptr);
	}
	printf ("\n");

}

void mouse_button_callback (int button, int state, int x, int y)
{
	if (button == GLUT_LEFT_BUTTON &&
	    state == GLUT_DOWN)
	{
		cfg->left_mouse_down = true;
		cfg->set_mouse_ref (x, y);
		glutPostRedisplay ();
	}
	else if (button == GLUT_LEFT_BUTTON)
		cfg->left_mouse_down = false;
	else if (button == GLUT_RIGHT_BUTTON)
	{
		GLuint buf[512];
		GLint viewport[4];
		GLuint num_hits;

		glGetIntegerv (GL_VIEWPORT, viewport);
		glSelectBuffer (512, buf);
		glRenderMode (GL_SELECT);

		glInitNames ();
		glPushName (0);

		glMatrixMode (GL_PROJECTION);
		glPushMatrix ();
		glLoadIdentity ();
		gluPickMatrix (x, viewport[3] - y, 2.0, 2.0, viewport);

		display_callback ();

		glPopMatrix ();
		num_hits = glRenderMode (GL_RENDER);
		if (num_hits)
			process_hits (num_hits, buf);
		glutPostRedisplay ();
	}
}

void mouse_motion_callback (int x, int y)
{
	if (cfg->left_mouse_down)
	{
		camera->update_y_rotation_by (
			-(x - cfg->get_mouse_x_ref ()));
		camera->update_x_rotation_by (
			-(y - cfg->get_mouse_y_ref ()));
		cfg->set_mouse_ref (x, y);
		glutPostRedisplay ();
	}
}

void keyboard_callback (unsigned char key, int x, int y)
{
	float move_step = 0.5;
	switch (key)
	{
	case 'q':
		exit (0);
		break;
	case 'w':
		camera->update_move_forward_by (move_step);
		break;
	case 's':
		camera->update_move_backward_by (move_step);
		break;
	case 'a':
		camera->update_move_left_by (move_step);
		break;
	case 'd':
		camera->update_move_right_by (move_step);
		break;
	case 't':
		va->display_toggle ();
		break;
	case 'y':
		cfg->draw_axes = !cfg->draw_axes;
		break;
	}
	glutPostRedisplay ();
}

void controlkey_callback (int key, int x, int y)
{
	switch (key)
	{
	case GLUT_KEY_UP:
		camera->update_x_rotation_by (-1.0);
		break;
	case GLUT_KEY_DOWN:
		camera->update_x_rotation_by (1.0);
		break;
	case GLUT_KEY_LEFT:
		camera->update_y_rotation_by (-1.0);
		break;
	case GLUT_KEY_RIGHT:
		camera->update_y_rotation_by (1.0);
		break;
	case GLUT_KEY_PAGE_UP:
		camera->update_z_position_by (-1.0);
		break;
	case GLUT_KEY_PAGE_DOWN:
		camera->update_z_position_by (1.0);
		break;
	}
	glutPostRedisplay ();
}

void reshape_callback (int w, int h)
{
	glViewport (0, 0, w, h);
	cfg->set_window_dimensions (w, h);
}

void signal_handler (int signal)
{
	printf ("%s: received signal %d, Exiting.\n",
		progname, signal);
	exit (0);
}

void print_usage ()
{
	printf ("\nUsage: %s <options>\n", progname);
	printf ("\t[-d #x#]\t Window dimensions (WxH) [%ux%u].\n",
		cfg->get_window_height (), cfg->get_window_width ());
	printf ("\t[-D #]\t\t Detail (uses inverse of this value) [%u].\n",
		cfg->detail);
	printf ("\t[-p file]\t Points input file [%s].\n",
		cfg->m_input_file.c_str ());
	printf ("\n\n");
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
	cfg = new config_t ();

	glutInit (&argc, args);

	while ((opt = getopt (argc, args, "d:D:p:?")) != -1 && !usage_error)
	{
		unsigned width, height;
		float val;
		switch (opt)
		{
		case 'd':
			if (sscanf (optarg, "%ux%u", &width, &height) != 2)
				usage_error = true;
			usage_error = (!cfg->set_window_dimensions (width, height) || usage_error);
			break;
		case 'D':
			if (sscanf (optarg, "%u", &cfg->detail) != 1)
				usage_error = true;
			break;
		case 'p':
			cfg->m_input_file = optarg;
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
		cfg->get_window_width (),
		cfg->get_window_height ());

	glutCreateWindow ("CB Spline Viewer");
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

