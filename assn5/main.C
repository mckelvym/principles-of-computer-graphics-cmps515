// Class    	: CMPS515
// Assignment	: 5
// Name & CLID	: Mark McKelvy (jmm0468)

#include <libgen.h>
#include <cstdlib>
#include <cstdio>
#include <iostream>
#include <csignal>
#include <cstring>
#include <vector>
#include <GL/glut.h>
#include "camera.H"
#include "config.H"
#include "board.H"
#include "sphere.H"
#include "cylinder.H"
#include "utils.H"
#include <gmtl/Point.h>
#include <gmtl/Matrix.h>
#include <gmtl/MatrixOps.h>
#include <gmtl/Generate.h>

using namespace std;
using namespace gmtl;

// ---------------------------------------------------------------------------
#define M_2PI 2 * M_PI
#define TICK_INTERVAL CLOCKS_PER_SEC*0.0001
char const *progname;
long long ticks = 0;
camera_t *camera;
config_t *config;
board_t *board;
sphere_t *sphere;
vector<object_t *> cylinders;
vector<GLuint> dl; // display lists
GLUquadric *quad; // for cylinders
// ---------------------------------------------------------------------------





// ---------------------------------------------------------------------------
void init ();
void init_display_lists ();
void draw_axes (float length, unsigned thickness);
void draw_rotation_info ();
void draw_gravity_direction ();
void display_callback ();
void mouse_button_callback (int button, int state, int x, int y);
void mouse_motion_callback (int x, int y);
void keyboard_callback (unsigned char key, int x, int y);
void controlkey_callback (int key, int x, int y);
void reshape_callback (int width, int height);
void idle_callback ();
void signal_handler (int signal);
void print_usage ();
// ---------------------------------------------------------------------------





void init ()
{
	glClearColor (0.2, 0.2, 0.2, 0.0);
	glEnable (GL_DEPTH_TEST);
	glEnable (GL_LIGHT0);
	glShadeModel (GL_SMOOTH);
	glLightfv (GL_LIGHT0, GL_POSITION, config->m_light_position);

	camera = new camera_t ();
	board = new board_t ();
	sphere = new sphere_t (0.1, new point_t (0.0, 4.9));

	// cylinder obstacles on board
	cylinder_t *cyl;
	cyl = new cylinder_t (1.2, (new point_t (-2.2, 0.1)));
	cyl->get_light_config ()->set_light_color (LIGHT_DIFFUSE, 0.6, 0.0, 0.4, 1.0);
	cyl->get_restitution_coeff () = 0.9;
	cylinders.push_back (cyl);

	cyl = new cylinder_t (0.7, (new point_t (3.8, 3.0)));
	cyl->get_light_config ()->set_light_color (LIGHT_DIFFUSE, 0.2, 0.0, 0.7, 1.0);
	cyl->get_restitution_coeff () = 0.2;
	cylinders.push_back (cyl);

	cyl = new cylinder_t (0.5, (new point_t (1.9, -2.1)));
	cyl->get_light_config ()->set_light_color (LIGHT_DIFFUSE, 0.1, 0.6, 0.2, 1.0);
	cyl->get_restitution_coeff () = 0.6;
	cylinders.push_back (cyl);

	cyl = new cylinder_t (0.6, (new point_t (0.4, 1.0)));
	cyl->get_light_config ()->set_light_color (LIGHT_DIFFUSE, 0.1, 0.6, 0.8, 1.0);
	cylinders.push_back (cyl);

	cyl = new cylinder_t (0.5, (new point_t (-4.0, 4.0)));
	cyl->get_light_config ()->set_light_color (LIGHT_DIFFUSE, 0.1, 0.6, 0.6, 1.0);
	cylinders.push_back (cyl);

	cyl = new cylinder_t (0.6, (new point_t (-3.8, -3.8)));
	cyl->get_light_config ()->set_light_color (LIGHT_DIFFUSE, 0.7, 0.6, 0.2, 1.0);
	cylinders.push_back (cyl);

	cyl = new cylinder_t (0.3, (new point_t (4.3, 0.8)));
	cyl->get_light_config ()->set_light_color (LIGHT_DIFFUSE, 0.7, 0.1, 0.2, 1.0);
	cylinders.push_back (cyl);

	cyl = new cylinder_t (0.3, (new point_t (-0.9, -2.8)));
	cyl->get_light_config ()->set_light_color (LIGHT_DIFFUSE, 0.1, 0.4, 0.9, 1.0);
	cylinders.push_back (cyl);

	cyl = new cylinder_t (0.2, (new point_t (0.1, 3.3)));
	cyl->get_light_config ()->set_light_color (LIGHT_DIFFUSE, 0.8, 0.8, 0.9, 1.0);
	cylinders.push_back (cyl);

	cyl = new cylinder_t (0.2, (new point_t (-1.9, -3.4)));
	cyl->get_light_config ()->set_light_color (LIGHT_DIFFUSE, 0.0, 0.9, 0.9, 1.0);
	cylinders.push_back (cyl);

	cyl = new cylinder_t (0.3, (new point_t (0.75, -3.4)));
	cyl->get_light_config ()->set_light_color (LIGHT_DIFFUSE, 0.3, 0.9, 0.6, 1.0);
	cylinders.push_back (cyl);

	cyl = new cylinder_t (0.3, (new point_t (-4.4, 0.4)));
	cyl->get_light_config ()->set_light_color (LIGHT_DIFFUSE, 0.6, 0.9, 0.2, 1.0);
	cylinders.push_back (cyl);

	quad =  gluNewQuadric (); // for drawing cylinders
	init_display_lists ();
}

void init_display_lists ()
{
	GLuint dl_id;

	// board
	double size = sphere->get_size ();
	dl_id = glGenLists (1);
	glNewList (dl_id, GL_COMPILE);
	glBegin (GL_QUADS);
	//board plane
	glNormal3f (0, 0, 1);
	glVertex3f (-board->x_size_by_2 (), -board->y_size_by_2 (), 0.0);
	glVertex3f (board->x_size_by_2 (), -board->y_size_by_2 (), 0.0);
	glVertex3f (board->x_size_by_2 (), board->y_size_by_2 (), 0.0);
	glVertex3f (-board->x_size_by_2 (), board->y_size_by_2 (), 0.0);

	//board sides
	glNormal3f (0, 1, 0);
	glVertex3f (-board->x_size_by_2 (), -board->y_size_by_2 (), 0.0);
	glVertex3f (board->x_size_by_2 (), -board->y_size_by_2 (), 0.0);
	glVertex3f (board->x_size_by_2 (), -board->y_size_by_2 (), size);
	glVertex3f (-board->x_size_by_2 (), -board->y_size_by_2 (), size);

	glNormal3f (-1, 0, 0);
	glVertex3f (board->x_size_by_2 (), -board->y_size_by_2 (), 0.0);
	glVertex3f (board->x_size_by_2 (), board->y_size_by_2 (), 0.0);
	glVertex3f (board->x_size_by_2 (), board->y_size_by_2 (), size);
	glVertex3f (board->x_size_by_2 (), -board->y_size_by_2 (), size);

	glNormal3f (0, -1, 0);
	glVertex3f (board->x_size_by_2 (), board->y_size_by_2 (), 0.0);
	glVertex3f (-board->x_size_by_2 (), board->y_size_by_2 (), 0.0);
	glVertex3f (-board->x_size_by_2 (), board->y_size_by_2 (), size);
	glVertex3f (board->x_size_by_2 (), board->y_size_by_2 (), size);

	glNormal3f (1, 0, 0);
	glVertex3f (-board->x_size_by_2 (), board->y_size_by_2 (), 0.0);
	glVertex3f (-board->x_size_by_2 (), -board->y_size_by_2 (), 0.0);
	glVertex3f (-board->x_size_by_2 (), -board->y_size_by_2 (), size);
	glVertex3f (-board->x_size_by_2 (), board->y_size_by_2 (), size);

	glEnd ();
	glEndList ();
	dl.push_back (dl_id);

	// ball
	dl_id = glGenLists (1);
	glNewList (dl_id, GL_COMPILE);
	glutSolidSphere (sphere->get_size (), 50, 50);
	glEndList ();
	dl.push_back (dl_id);

	// cylinder-cones
	for (unsigned i = 0; i < cylinders.size (); i++)
	{
		glPushMatrix ();
		dl_id = glGenLists (1);
		glNewList (dl_id, GL_COMPILE);
		gluCylinder (quad, cylinders[i]->get_size (),
			     cylinders[i]->get_size (), sphere->get_size (), 40, 40);
		glTranslatef (0, 0, sphere->get_size ());
		glutSolidCone (cylinders[i]->get_size (), sphere->get_size (), 40, 40);
		glEndList ();
		cylinders[i]->dl_id (dl_id);
		glPopMatrix ();
	}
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
	glPopMatrix ();
}

void draw_rotation_info ()
{
	char str[10];
	float initial_x = -5.0;
	float initial_y = 4.0;
	glColor3f (1, 1, 1);
	snprintf (str, sizeof (str), "%.3f",
		  board->get_gravity ().x ());
	for (unsigned i = 0; i < (int) (strlen (str)); i++)
	{
		glRasterPos3f (initial_x+0.5*(float)i, initial_y, 1.0);
		glutBitmapCharacter (GLUT_BITMAP_9_BY_15, str[i]);
	}
	snprintf (str, sizeof (str), "%.3f",
		  board->get_gravity ().y ());
	for (unsigned i = 0; i < (int) (strlen (str)); i++)
	{
		glRasterPos3f (initial_x+0.5*(float)i, initial_y-1.0, 1.0);
		glutBitmapCharacter (GLUT_BITMAP_9_BY_15, str[i]);
	}
}

// draws a line proportional to the force on the ball, and in same direction
// (based on world gravity)
void draw_gravity_direction ()
{
	if (board->get_gravity ().x () < 0.001 &&
	    board->get_gravity ().x () > -0.001 &&
	    board->get_gravity ().y () < 0.001 &&
	    board->get_gravity ().y () > -0.001)
		return;

	glColor3f (0, 0, 0);
	float mag = 10*sqrt (board->get_gravity ().x ()*board->get_gravity ().x () +
			    board->get_gravity ().y ()*board->get_gravity ().y ());
	float angle = atan (board->get_gravity ().y () / board->get_gravity ().x ()) * 180.0 / M_PI;
	if (board->get_gravity ().x () < 0 &&
		 board->get_gravity ().y () > 0)
		angle += 180.0;
	if (board->get_gravity ().x () < 0 &&
		 board->get_gravity ().y () <= 0)
		angle += 180.0;
	glRotatef (angle, 0, 0, 1);
	glBegin (GL_LINES);
	glVertex3f (0.0, 0.0, 0.0);
	glVertex3f (mag, 0.0, 0.0);
	glVertex3f (mag, 0.0, 0.0);
	glVertex3f (0.8*mag, 0.1*mag, 0.0);
	glVertex3f (mag, 0.0, 0.0);
	glVertex3f (0.8*mag, -0.1*mag, 0.0);
	glEnd ();
}

void display_callback ()
{
	glClear (GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glLightfv (GL_LIGHT0, GL_POSITION, config->m_light_position);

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

// 	if (config->m_draw_rotation_info)
// 		draw_rotation_info ();
	if (config->m_draw_axes)
		draw_axes (10, 1);

	glPushMatrix ();
	glTranslatef (0.0, 0.0, 0.1);
	glMultMatrixf (board->get_rotation ().mData);
	if (config->m_draw_rotation_info)
	{
		glPushMatrix ();
		glTranslatef (0.0, 0.0, 0.1);
		draw_gravity_direction ();
		glPopMatrix ();
	}
	glEnable (GL_LIGHTING);
	glMaterialfv (GL_FRONT, GL_AMBIENT,
		      board->get_light_config ()->get_light_color (LIGHT_AMBIENT));
	glMaterialfv (GL_FRONT, GL_DIFFUSE,
		      board->get_light_config ()->get_light_color (LIGHT_DIFFUSE));
	glMaterialfv (GL_FRONT, GL_SPECULAR,
		      board->get_light_config ()->get_light_color (LIGHT_SPECULAR));
	glCallList (dl[0]);
	// drawing cylinders to collide with
	for (unsigned i = 0; i < cylinders.size (); i++)
	{
		glMaterialfv (GL_FRONT, GL_AMBIENT,
			      cylinders[i]->get_light_config ()->get_light_color (LIGHT_AMBIENT));
		glMaterialfv (GL_FRONT, GL_DIFFUSE,
			      cylinders[i]->get_light_config ()->get_light_color (LIGHT_DIFFUSE));
		glPushMatrix ();
		glTranslatef (cylinders[i]->get_position ()->x (),
			      cylinders[i]->get_position ()->y (),
			      0.0);
		glCallList (cylinders[i]->dl_id ());
		glPopMatrix ();
	}
	glDisable (GL_LIGHTING);
	glTranslatef (sphere->get_position ()->x (),
		      sphere->get_position ()->y (),
		      sphere->get_size ());
	// draw ball
	glMaterialfv (GL_FRONT, GL_AMBIENT,
		      sphere->get_light_config ()->get_light_color (LIGHT_AMBIENT));
	glMaterialfv (GL_FRONT, GL_DIFFUSE,
		      sphere->get_light_config ()->get_light_color (LIGHT_DIFFUSE));
	glMaterialfv (GL_FRONT, GL_SPECULAR,
		      sphere->get_light_config ()->get_light_color (LIGHT_SPECULAR));
	glEnable (GL_LIGHTING);
	glCallList (dl[1]);
	glDisable (GL_LIGHTING);
	glEnd ();
	glPopMatrix ();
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
	if (config->m_mouse_rotates_board)
	{
		board->update_rotation (YROT,
					(x - config->get_mouse_x_ref ()));
		board->update_rotation (XROT,
					(y - config->get_mouse_y_ref ()));
		utils_t::update_gravity (board->get_gravity (), config->m_gravity,
					 board->get_rotation ());
	}
	else
	{
		camera->update_y_rotation_by (
			-(x - config->get_mouse_x_ref ()));
		camera->update_x_rotation_by (
			-(y - config->get_mouse_y_ref ()));
	}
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
	case '+':
		if (config->m_time_delta < 1.0)
			config->m_time_delta += 0.1;
		printf ("Time delta = %.1f\n", config->m_time_delta);
		break;
	case '-':
		if (config->m_time_delta > 0.1)
			config->m_time_delta -= 0.1;
		printf ("Time delta = %.1f\n", config->m_time_delta);
		break;
	case '1':
		config->m_bounce_coefficient = 0.1;
		printf ("Object bounce coefficient = %.1f\n",
			config->m_bounce_coefficient);
		break;
	case '2':
		config->m_bounce_coefficient = 0.2;
		printf ("Object bounce coefficient = %.1f\n",
			config->m_bounce_coefficient);
		break;
	case '3':
		config->m_bounce_coefficient = 0.3;
		printf ("Object bounce coefficient = %.1f\n",
			config->m_bounce_coefficient);
		break;
	case '4':
		config->m_bounce_coefficient = 0.4;
		printf ("Object bounce coefficient = %.1f\n",
			config->m_bounce_coefficient);
		break;
	case '5':
		config->m_bounce_coefficient = 0.5;
		printf ("Object bounce coefficient = %.1f\n",
			config->m_bounce_coefficient);
		break;
	case '6':
		config->m_bounce_coefficient = 0.6;
		printf ("Object bounce coefficient = %.1f\n",
			config->m_bounce_coefficient);
		break;
	case '7':
		config->m_bounce_coefficient = 0.7;
		printf ("Object bounce coefficient = %.1f\n",
			config->m_bounce_coefficient);
		break;
	case '8':
		config->m_bounce_coefficient = 0.8;
		printf ("Object bounce coefficient = %.1f\n",
			config->m_bounce_coefficient);
		break;
	case '9':
		config->m_bounce_coefficient = 0.9;
		printf ("Object bounce coefficient = %.1f\n",
			config->m_bounce_coefficient);
		break;
	case '0':
		config->m_bounce_coefficient = 1.0;
		printf ("Object bounce coefficient = %.1f\n",
			config->m_bounce_coefficient);
		break;
	case 'w':
		board->update_rotation (XROT, -1);
		break;
	case 's':
		board->update_rotation (XROT, 1);
		break;
	case 'a':
		board->update_rotation (YROT, -1);
		break;
	case 'd':
		board->update_rotation (YROT, 1);
		break;
	case 'p':
		config->m_sim_paused = !config->m_sim_paused;
		break;
	case 't':
		config->m_mouse_rotates_board = !config->m_mouse_rotates_board;
		if (config->m_mouse_rotates_board)
			printf ("Mouse mode: mouse motion rotates board.\n");
		else
			printf ("Mouse mode: mouse motion rotates camera.\n");
		break;
	}
	utils_t::update_gravity (board->get_gravity (), config->m_gravity,
				 board->get_rotation ());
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
	config->set_window_dimensions (w, h);
}

void idle_callback ()
{
	if (!config->m_sim_paused &&
	    clock () - ticks > TICK_INTERVAL)
	{
		ticks = clock ();
		utils_t::update_object (sphere, cylinders,
					config->m_time_delta, board->get_gravity (),
					config->m_wind,
					config->m_bounce_coefficient,
					board->get_restitution_coeff (),
					board->x_size_by_2 (), board->y_size_by_2 ());
		config->m_light_angle += config->m_light_angle_inc;
		if (config->m_light_angle >= M_2PI)
			config->m_light_angle = 0.0;
		config->m_light_position[0] = config->m_light_radius * cos (config->m_light_angle);
		config->m_light_position[1] = config->m_light_radius * sin (config->m_light_angle);
		glutPostRedisplay ();
	}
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
		config->get_window_height (), config->get_window_width ());
	printf ("\t[-g (#,#,#)]\t World gravity [(%f,%f,%f)].\n",
		config->m_gravity[0], config->m_gravity[1], config->m_gravity[2]);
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
	config = new config_t ();

	glutInit (&argc, args);

	while ((opt = getopt (argc, args, "d:g:?")) != -1 && !usage_error)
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
		case 'g':
			if (sscanf (optarg, "(%f,%f,%f)",
				    &config->m_gravity[0],
				    &config->m_gravity[1],
				    &config->m_gravity[2]) != 3)
				usage_error = true;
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

	glutCreateWindow ("Assignment 5");
	// register callbacks
	glutDisplayFunc (display_callback);
	glutMouseFunc (mouse_button_callback);
	glutMotionFunc (mouse_motion_callback);
	glutKeyboardFunc (keyboard_callback);
	glutSpecialFunc (controlkey_callback);
	glutReshapeFunc (reshape_callback);
	glutIdleFunc (idle_callback);

	init ();
	glutMainLoop ();

	return 0;
}

