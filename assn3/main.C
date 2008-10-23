// Class    	: CMPS515
// Assignment	: 3
// Name & CLID	: Mark McKelvy (jmm0468)

#include <libgen.h>
#include <iostream>
#include <csignal>
#include <vector>
#include <GL/glut.h>
#include "stick_figure.H"
#include "light.H"
#include "camera.H"
#include "config.H"
#include "texture_loader.H"

using namespace std;

// ---------------------------------------------------------------------------
char const *progname;
stick_figure_t *figure;
light_t *light;
camera_t *camera;
config_t *config;
texture_loader_t *loader;
// ---------------------------------------------------------------------------





// ---------------------------------------------------------------------------
void init ();
void draw_axes (float length, unsigned thickness);
void draw_light_source ();
void draw_ground ();
void draw_figure ();
void add_menu ();
void select_main (int x);
void select_part (int x);
void select_translation (int x);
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
	glClearColor (1.0, 0.9, 0.8, 0.0);
	glEnable (GL_DEPTH_TEST);
	glEnable (GL_LIGHT0);
	glShadeModel (GL_SMOOTH);

	light = new light_t ();
	camera = new camera_t ();
	figure = new stick_figure_t ();
	figure->init ();
	loader = new texture_loader_t ();
	GLuint tex;
	if (loader->load_image ("grass.ppm", tex))
		config->add_texture (tex);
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

void draw_light_source ()
{
	// draw light source
	glPushMatrix ();
	glTranslatef (light->get_position ()[0],
		      light->get_position ()[1],
		      light->get_position ()[2]);
	glColor3fv (light->get_light_config ()->get_light_color (LIGHT_SPECULAR));
	glutSolidSphere (light->get_radius (), 50, 50);
	glPopMatrix ();
}

void draw_ground ()
{
	glEnable (GL_LIGHTING);
	glMaterialf (GL_FRONT, GL_SHININESS, 1.0);
	glMaterialfv (GL_FRONT, GL_AMBIENT,
		      config->get_light_config ()->get_light_color (LIGHT_AMBIENT));
	glMaterialfv (GL_FRONT, GL_DIFFUSE,
		      config->get_light_config ()->get_light_color (LIGHT_DIFFUSE));
	glMaterialfv (GL_FRONT, GL_SPECULAR,
		      config->get_light_config ()->get_light_color (LIGHT_SPECULAR));
	glEnable (GL_TEXTURE_2D);
	glBindTexture (GL_TEXTURE_2D, config->get_texture (0));
	glBegin (GL_QUADS);
	glNormal3f (0.0, 1.0, 0.0);
	glTexCoord2f (0.0, 0.0);
	glVertex3f (-100, -0.1, -100);
	glTexCoord2f (0.0, 1.0);
	glVertex3f (-100, -0.1, 100);
	glTexCoord2f (1.0, 1.0);
	glVertex3f (100, -0.1, 100);
	glTexCoord2f (1.0, 0.0);
	glVertex3f (100, -0.1, -100);
	glEnd ();
	glDisable (GL_TEXTURE_2D);
	glDisable (GL_LIGHTING);
}

void draw_figure ()
{
	const float *rot = figure->get_angle_axis_rotation ();
	glRotatef (rot[0], rot[1], rot[2], rot[3]);
	glTranslatef (figure->get_position ()[0],
		      figure->get_position ()[1],
		      figure->get_position ()[2]);
	figure->draw ();
}

void add_menu ()
{
	std::vector<int> sub_menu;
	std::vector<string> sub_menu_titles;

	sub_menu.push_back (glutCreateMenu (select_part));
	sub_menu_titles.push_back ("Selected Item");
	glutAddMenuEntry ("Camera", 0);
	glutAddMenuEntry ("Entire Figure", 15);
	glutAddMenuEntry ("Head", 2);
	glutAddMenuEntry ("Right antenna", 3);
	glutAddMenuEntry ("Left antenna", 4);
	glutAddMenuEntry ("Torso", 1);
	glutAddMenuEntry ("Upper Right Leg", 11);
	glutAddMenuEntry ("Lower Right Leg", 12);
	glutAddMenuEntry ("Upper Left Leg", 13);
	glutAddMenuEntry ("Lower Left Leg", 15);
	glutAddMenuEntry ("Upper Right Arm", 5);
	glutAddMenuEntry ("Lower Right Arm", 6);
	glutAddMenuEntry ("Right Hand", 7);
	glutAddMenuEntry ("Upper Left Arm", 8);
	glutAddMenuEntry ("Lower Left Arm", 9);
	glutAddMenuEntry ("Left Hand", 10);

	sub_menu.push_back (glutCreateMenu (select_translation));
	sub_menu_titles.push_back ("Translation Mode");
	glutAddMenuEntry ("Light", 0);
	glutAddMenuEntry ("Figure", 1);

	glutCreateMenu (select_main);
// 	glutAddMenuEntry ("Load files", 0);
	for (unsigned i = 0; i < sub_menu.size (); i++)
		glutAddSubMenu (sub_menu_titles[i].c_str (), sub_menu[i]);
	glutAttachMenu (GLUT_RIGHT_BUTTON);
}

void select_main (int x)
{
// 	glutPostRedisplay ();
}

void select_part (int x)
{
	if (x == 0)
		config->set_camera_linked_to_mouse (true);
	else
	{
		config->set_camera_linked_to_mouse (false);
		figure->set_selection_index (x-1);
	}
	glutPostRedisplay ();
}

void select_translation (int x)
{
	if (x == 0)
		config->set_light_translation_mode (true);
	else
		config->set_light_translation_mode (false);
	glutPostRedisplay ();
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
	glLightfv (GL_LIGHT0, GL_POSITION, light->get_position ());
	glTranslatef (0.0, 0.0, -camera->get_z_position ());
	glRotatef (-camera->get_x_rotation (), 1, 0, 0);
	glRotatef (-camera->get_y_rotation (), 0, 1, 0);
	glTranslatef (-figure->get_position ()[0], // used to focus on figure
		      -figure->get_position ()[1],
		      -figure->get_position ()[2]);
	const float *rot = figure->get_angle_axis_rotation ();
	glRotatef (rot[0], -rot[1], -rot[2], -rot[3]); // used to focus on figure
	draw_axes (10, 3);
	draw_light_source ();
	draw_ground ();
	draw_figure ();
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
	if (config->is_camera_linked_to_mouse ())
	{
		camera->update_y_rotation_by (
			-(x - config->get_mouse_x_ref ()));
		camera->update_x_rotation_by (
			-(y - config->get_mouse_y_ref ()));
	}
	else
	{
		figure->add_rotation_to_selection (
			-(y - config->get_mouse_y_ref ()), X_AXIS);
		figure->add_rotation_to_selection (
			-(x - config->get_mouse_x_ref ()), Z_AXIS);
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
	case '2':
		if (config->is_light_translation_mode ())
			light->update_z_position (1.0);
		else
			figure->update_z_position (1.0);
		break;
	case '4':
		if (config->is_light_translation_mode ())
			light->update_x_position (-1.0);
		else
			figure->update_x_position (-1.0);
		break;
	case '6':
		if (config->is_light_translation_mode ())
			light->update_x_position (1.0);
		else
			figure->update_x_position (1.0);
		break;
	case '8':
		if (config->is_light_translation_mode ())
			light->update_z_position (-1.0);
		else
			figure->update_z_position (-1.0);
		break;
	case '-':
		if (config->is_light_translation_mode ())
			light->update_y_position (-1.0);
		else
			figure->update_y_position (-1.0);
		break;
	case '+':
		if (config->is_light_translation_mode ())
			light->update_y_position (1.0);
		else
			figure->update_y_position (1.0);
		break;
	case 'x':
		figure->add_rotation_to_selection (10.0, X_AXIS);
		break;
	case 'X':
		figure->add_rotation_to_selection (-10.0, X_AXIS);
		break;
	case 'y':
		figure->add_rotation_to_selection (10.0, Y_AXIS);
		break;
	case 'Y':
		figure->add_rotation_to_selection (-10.0, Y_AXIS);
		break;
	case 'z':
		figure->add_rotation_to_selection (10.0, Z_AXIS);
		break;
	case 'Z':
		figure->add_rotation_to_selection (-10.0, Z_AXIS);
		break;
	case 't':
		figure->toggle_selection ();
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

	glutCreateWindow ("Assignment 3");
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

