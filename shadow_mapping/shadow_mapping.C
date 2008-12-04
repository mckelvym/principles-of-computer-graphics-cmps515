//http://www.paulsprojects.net/tutorials/smt/smt.html

#define GMTL_NO_METAPROG
#define W_WIDTH  800
#define W_HEIGHT 800

#include <string>
#include <cmath>
#include <GL/glut.h>
#include <gmtl/Matrix.h>
#include <gmtl/MatrixOps.h>

using namespace std;

GLuint tex = 0;
GLuint depth_texture = 0;
gmtl::Matrix44f scale_and_bias;
gmtl::Matrix44f cproj;
gmtl::Matrix44f lproj; // the light projection matrix
gmtl::Matrix44f cview;
gmtl::Matrix44f lview; // the light view matrix
gmtl::Matrix44f cview_inv; // camera view inverse matrix
gmtl::Matrix44f coords;
gmtl::Matrix44f texture_matrix;
float plane_s[4];
float plane_t[4];
float plane_r[4];
float plane_q[4];
float light_pos[3];
float camera_pos[3];
float scene_bounding_radius = 100.0;

float color_specular[] = { 0.0, 0.0, 0.0, 1.0 };
float color_ambient[]  = { 0.2, 0.2, 0.2, 1.0 };
float color_low_ambient[] = { 0.01, 0.01, 0.01, 1.0 };
float color_diffuse[]  = { 0.7, 0.7, 0.7, 1.0 };
float color_low_diffuse[] = { 0.25, 0.25, 0.25, 1.0 };
float color_none[] = { 0.0, 0.0, 0.0, 1.0 };

void print_matrix (gmtl::Matrix44f m, string info);
void reshape(int w, int h);
void handleKeys(unsigned char key, int x, int y);
void draw_box (double size);
void draw_plane (double size);
void draw ();
void init ();
GLuint empty_texture (GLint type);
void render_from_light ();
void display(void);
void display_texture (GLuint tex, GLenum format, double size);

void print_matrix (gmtl::Matrix44f m, string info)
{
	printf ("%s:\n", info.c_str ());
	for(int i = 0; i < 4; i++)
	{
		for(int j = 0; j < 4; j++)
		{
			if(j==0) printf ("[\t");
			printf ("%f\t", m[j][i]);
		}
		printf ("]\n");
	}
}

void reshape(int w, int h)
{
	glViewport(0, 0, (GLsizei) w, (GLsizei) h);
}

void handleKeys(unsigned char key, int x, int y){
	switch(key){
	case 'q':
		exit (0);
		break;
        case 'a':
		camera_pos[0] -= 1.0;
		break;
        case 's':
		camera_pos[0] += 1.0;
		break;
        case 'd':
		camera_pos[1] -= 1.0;
		break;
        case 'f':
		camera_pos[1] += 1.0;
		break;
        case 'g':
		camera_pos[2] -= 1.0;
		break;
        case 'h':
		camera_pos[2] += 1.0;
		break;
        case 'z':
		light_pos[0] += 0.5;
		break;
        case 'x':
		light_pos[0] -= 0.5;
		break;
        case 'c':
		light_pos[1] += 0.5;
		break;
        case 'v':
		light_pos[1] -= 0.5;
		break;
        case 'b':
		light_pos[2] += 0.5;
		break;
        case 'n':
		light_pos[2] -= 0.5;
		break;
	}
	glutPostRedisplay();
}

void draw_box (double size){
	glColor3f (0.0, 0.0, 1.0);

	glPushMatrix ();
	glBegin(GL_QUADS);

	glNormal3f(0.0, -1.0, 0.0);
	glVertex3f(0.0, 0.0, 0.0);
	glVertex3f(size, 0.0, 0.0);
	glVertex3f(size, 0.0, size);
	glVertex3f(0.0, 0.0, size);

	glNormal3f(0.0, 1.0, 0.0);
	glVertex3f(0.0, size, size);
	glVertex3f(size, size, size);
	glVertex3f(size, size, 0.0);
	glVertex3f(0.0, size, 0.0);

	glNormal3f(-1.0, 0.0, 0.0);
	glVertex3f(0.0, 0.0, 0.0);
	glVertex3f(0.0, 0.0, size);
	glVertex3f(0.0, size, size);
	glVertex3f(0.0, size, 0.0);

	glNormal3f(size, 0.0, 0.0);
	glVertex3f(size, 0.0, 0.0);
	glVertex3f(size, size, 0.0);
	glVertex3f(size, size, size);
	glVertex3f(size, 0.0, size);

	glNormal3f( 0.0,  0.0, -1.0);
	glVertex3f(0.0, 0.0, 0.0);
	glVertex3f(size, 0.0, 0.0);
	glVertex3f(size, size, 0.0);
	glVertex3f(0.0, size, 0.0);

	glNormal3f( 0.0,  0.0, 1.0);
	glVertex3f(size, 0.0, size);
	glVertex3f(0.0, 0.0, size);
	glVertex3f(0.0, size, size);
	glVertex3f(size, size, size);

	glEnd();
	glPopMatrix ();
}

void draw_plane (double size){
	glColor3f(0.0,1.0,0.0);
	glPushMatrix ();
	glBegin(GL_QUADS);
	glNormal3f(0.0, 1.0, 0.0);
	glVertex3f(-size, 0.0, -size); glTexCoord2f (-1.0, -1.0);
	glVertex3f(-size, 0.0, size); glTexCoord2f (-1.0, 1.0);
	glVertex3f(size, 0.0, size); glTexCoord2f (1.0, 1.0);
	glVertex3f(size, 0.0, -size); glTexCoord2f (1.0, -1.0);
	glEnd();
	glPopMatrix ();
}

void draw ()
{
	glEnable (GL_LIGHTING);
	glEnable (GL_COLOR_MATERIAL);
	glPushMatrix ();
	glPushMatrix ();
	glTranslatef (0.0, 2.0, 0.0);
	draw_box (1.0);
	glPopMatrix ();
	glPushMatrix ();
	glTranslatef (light_pos[0], light_pos[1], light_pos[2]);
	draw_box (0.5);
	glPopMatrix ();
	draw_plane (5.0);
	glPopMatrix ();
	glDisable (GL_COLOR_MATERIAL);
	glDisable (GL_LIGHTING);
}

void init ()
{
	light_pos[0] = 0.0;
	light_pos[1] = 5.0;
	light_pos[2] = 0.0;
// 	light_pos[0] = 10.0;
// 	light_pos[1] = 10.0;
// 	light_pos[2] = 10.0;
	camera_pos[0] = 10.0;
	camera_pos[1] = 10.0;
	camera_pos[2] = 10.0;

	for (int i = 0; i < 3; i++)
	{
		scale_and_bias[i][i] = 0.5;
		scale_and_bias[3][i] = 0.5;
	}
	scale_and_bias[3][3] = 1.0;

	glEnable (GL_LIGHT0);
	glClearColor (0.9,0.9,1.0,0);

	// --------------------------------------------------

	glMatrixMode (GL_MODELVIEW);
	glLoadIdentity ();
	glShadeModel (GL_SMOOTH);
	glClearColor (0,0,0,0);
	glColor4f (1,1,1,1);
	glHint (GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);

	glClearDepth (1.0f);
	glDepthFunc (GL_LEQUAL);
	glEnable (GL_DEPTH_TEST);
	glEnable (GL_CULL_FACE);
	glEnable (GL_NORMALIZE);
	glGenTextures (1, &depth_texture);
	glBindTexture (GL_TEXTURE_2D, depth_texture);
	glTexImage2D (GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT,
		       W_WIDTH, W_HEIGHT, 0, GL_DEPTH_COMPONENT,
		       GL_UNSIGNED_BYTE, NULL);
	glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
	glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);

	glColorMaterial (GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
	glEnable (GL_COLOR_MATERIAL);
	//White specular material color, shininess 16
	float white[3] = {1.0, 1.0, 1.0};
	glMaterialfv (GL_FRONT, GL_SPECULAR, white);
	glMaterialf (GL_FRONT, GL_SHININESS, 16.0f);

	//Calculate & save matrices
	glPushMatrix ();
	glLoadIdentity ();
	gluPerspective (45.0f, (float)W_WIDTH/W_HEIGHT, 1.0f, 100.0f);
	glGetFloatv (GL_MODELVIEW_MATRIX, cproj.mData);
	glLoadIdentity ();
	gluLookAt (camera_pos[0], camera_pos[1], camera_pos[2],
		   0.0, 0.0, 0.0,
		   0.0, 1.0, 0.0);
	glGetFloatv (GL_MODELVIEW_MATRIX, cview.mData);
	glLoadIdentity ();
	gluPerspective (45.0f, 1.0f, 2.0f, 8.0f);
	glGetFloatv (GL_MODELVIEW_MATRIX, lproj.mData);
	glLoadIdentity ();
	gluLookAt (light_pos[0], light_pos[1], light_pos[2],
		   0.0, 0.0, 0.0,
		   0.0, 1.0, 0.0);
 	glGetFloatv (GL_MODELVIEW_MATRIX, lview.mData);
	glPopMatrix ();



// 	depth_texture = empty_texture (GL_INTENSITY);
// 	glBindTexture (GL_TEXTURE_2D, depth_texture);
// 	glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
// 	glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
// 	glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
// 	glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
// 	glTexParameteri (GL_TEXTURE_2D, GL_DEPTH_TEXTURE_MODE, GL_INTENSITY);

// 	tex = empty_texture (GL_INTENSITY);

// 	render_from_light ();
}

GLuint empty_texture (GLint type)
{
	GLuint tex;
	unsigned int *data;
	data = (unsigned int*)new GLuint[((W_WIDTH * W_HEIGHT)* 4 * sizeof(unsigned int))];
	glGenTextures (1, &tex);
	glBindTexture (GL_TEXTURE_2D, tex);
	glTexImage2D (GL_TEXTURE_2D, 0, 4, W_WIDTH, W_HEIGHT, 0,
		      type, GL_UNSIGNED_BYTE, data);
	glTexParameteri (GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
	glTexParameteri (GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
	delete [] data;

	return tex;
}

void render_from_light ()
{
	glEnable (GL_DEPTH_TEST);
	glClear (GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glShadeModel (GL_FLAT);
	glDisable (GL_LIGHTING);
	glDisable (GL_COLOR_MATERIAL);
	glDisable (GL_NORMALIZE);
	glColorMask (false, false, false, false);

	static float light_to_scene_dist = sqrt (light_pos[0] * light_pos[0] +
						 light_pos[1] * light_pos[1] +
						 light_pos[2] * light_pos[2]);
	static float near_plane = light_to_scene_dist - scene_bounding_radius;
	static float fov = gmtl::Math::deg2Rad (2.0 *
						atan (scene_bounding_radius /
						      light_to_scene_dist));
	glMatrixMode (GL_PROJECTION);	glLoadIdentity ();
 	gluPerspective (60.0, 1.0, 1.0, scene_bounding_radius);
//	gluPerspective (fov, 1.0, near_plane, near_plane + (2.0*scene_bounding_radius));
	glGetFloatv (GL_PROJECTION_MATRIX, lproj.mData); // save the projection view matrix

	glMatrixMode (GL_MODELVIEW);
	glLoadIdentity ();
	gluLookAt (light_pos[0], light_pos[1], light_pos[2],
		   0.0, 0.0, 0.0,
		   0.0, 1.0, 0.0);
	glGetFloatv (GL_MODELVIEW_MATRIX, lview.mData); // save the modelview matrix from light

	glPushMatrix ();
	draw_box (1.0);
	glPopMatrix ();

	glBindTexture (GL_TEXTURE_2D, depth_texture);
	glCopyTexSubImage2D (GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, 0, 0, W_WIDTH, W_HEIGHT, 0);
}

void display_texture (GLuint tex, GLenum format, double size)
{
	glEnable (GL_TEXTURE_2D);
	glBindTexture (GL_TEXTURE_2D, tex);
	glCopyTexImage2D (GL_TEXTURE_2D, 0, format, 0, 0, W_WIDTH, W_HEIGHT, 1);

	glPushMatrix ();
	glNormal3f(0.0, 1.0, 0.0);
	glColor3f(1,1,1);
	glBegin(GL_QUADS);
 	glTexCoord2f(1.0, 1.0);
	glVertex3f(-size, 0.0, size);
 	glTexCoord2f(1.0, 0.0);
	glVertex3f(-size, 0.0, -size);
 	glTexCoord2f(0.0, 0.0);
	glVertex3f(size, 0.0, -size);
 	glTexCoord2f(0.0, 1.0);
	glVertex3f(size, 0.0, size);
	glEnd();
	glDisable (GL_TEXTURE_2D);

	glColor3f (0.0, 0.0, 0.0);
	glBegin (GL_LINE_STRIP);
	glVertex3f(-size, 0.0, size);
	glVertex3f(-size, 0.0, -size);
	glVertex3f(size, 0.0, -size);
	glVertex3f(size, 0.0, size);
	glVertex3f(-size, 0.0, size);
	glEnd ();

	glPopMatrix ();
}

void display ()
{
	glClear (GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glMatrixMode (GL_PROJECTION);
	glLoadMatrixf (lproj.mData);
	glMatrixMode (GL_MODELVIEW);
	glLoadMatrixf (lview.mData);
	glViewport (0,0,W_WIDTH,W_HEIGHT);
	glCullFace (GL_FRONT);
	glShadeModel (GL_FLAT);
	glColorMask (0,0,0,0);
	draw ();
	glBindTexture (GL_TEXTURE_2D, depth_texture);
	glCopyTexSubImage2D (GL_TEXTURE_2D, 0,0,0,0,0,W_WIDTH, W_HEIGHT);
	glCullFace (GL_BACK);
	glShadeModel (GL_SMOOTH);
	glColorMask (1,1,1,1);
	glClear (GL_DEPTH_BUFFER_BIT);
	glMatrixMode (GL_PROJECTION);
	glLoadMatrixf (cproj.mData);
	glMatrixMode (GL_MODELVIEW);
	glLoadMatrixf (cview.mData);
	glViewport (0,0,W_WIDTH,W_HEIGHT);
	float white[3] = {1.0, 1.0, 1.0};
	float low[3] = {0.2, 0.2, 0.2};
	float black[3] = {0.0, 0.0, 0.0};
	glLightfv (GL_LIGHT0, GL_POSITION, light_pos);
	glLightfv (GL_LIGHT0, GL_AMBIENT, low);
	glLightfv (GL_LIGHT0, GL_DIFFUSE, low);
	glLightfv (GL_LIGHT0, GL_SPECULAR, black);
	glEnable (GL_LIGHT0);
	glEnable (GL_LIGHTING);
	draw ();
	glLightfv (GL_LIGHT0, GL_DIFFUSE, white);
	glLightfv (GL_LIGHT0, GL_SPECULAR, white);
	texture_matrix = scale_and_bias*lproj*lview;

	plane_s[0] = texture_matrix[0][0]; plane_s[1] = texture_matrix[1][0]; plane_s[2] = texture_matrix[2][0]; plane_s[3] = texture_matrix[3][0];
	plane_t[0] = texture_matrix[0][1]; plane_t[1] = texture_matrix[1][1]; plane_t[2] = texture_matrix[2][1]; plane_t[3] = texture_matrix[3][1];
	plane_r[0] = texture_matrix[0][2]; plane_r[1] = texture_matrix[1][2]; plane_r[2] = texture_matrix[2][2]; plane_r[3] = texture_matrix[3][2];
	plane_q[0] = texture_matrix[0][3]; plane_q[1] = texture_matrix[1][3]; plane_q[2] = texture_matrix[2][3]; plane_q[3] = texture_matrix[3][3];

	//Set up texture coordinate generation.
	glTexGeni (GL_S, GL_TEXTURE_GEN_MODE, GL_EYE_LINEAR);
	glTexGenfv (GL_S, GL_EYE_PLANE, plane_s);
	glEnable (GL_TEXTURE_GEN_S);
	glTexGeni (GL_T, GL_TEXTURE_GEN_MODE, GL_EYE_LINEAR);
	glTexGenfv (GL_T, GL_EYE_PLANE, plane_t);
	glEnable (GL_TEXTURE_GEN_T);
	glTexGeni (GL_R, GL_TEXTURE_GEN_MODE, GL_EYE_LINEAR);
	glTexGenfv (GL_R, GL_EYE_PLANE, plane_r);
	glEnable (GL_TEXTURE_GEN_R);
	glTexGeni (GL_Q, GL_TEXTURE_GEN_MODE, GL_EYE_LINEAR);
	glTexGenfv (GL_Q, GL_EYE_PLANE, plane_q);
	glEnable (GL_TEXTURE_GEN_Q);

	//Bind & enable shadow map texture
	glBindTexture (GL_TEXTURE_2D, depth_texture);
	glEnable (GL_TEXTURE_2D);
	//Enable shadow comparison
	glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_COMPARE_MODE_ARB, GL_COMPARE_R_TO_TEXTURE);
	//Shadow comparison should be true (ie not in shadow) if r<=texture
	glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_COMPARE_FUNC_ARB, GL_LEQUAL);
	//Shadow comparison should generate an INTENSITY result
	glTexParameteri (GL_TEXTURE_2D, GL_DEPTH_TEXTURE_MODE_ARB, GL_INTENSITY);
	//Set alpha test to discard false comparisons
	glAlphaFunc (GL_GEQUAL, 0.99f);
	glEnable (GL_ALPHA_TEST);

	draw ();

	//Disable textures and texgen
	glDisable (GL_TEXTURE_2D);
	glDisable (GL_TEXTURE_GEN_S);
	glDisable (GL_TEXTURE_GEN_T);
	glDisable (GL_TEXTURE_GEN_R);
	glDisable (GL_TEXTURE_GEN_Q);

	//Restore other states
	glDisable (GL_LIGHTING);
	glDisable (GL_ALPHA_TEST);

	glMatrixMode (GL_PROJECTION);
	glPushMatrix ();
	glLoadIdentity ();
	gluOrtho2D (-1.0f, 1.0f, -1.0f, 1.0f);

	glMatrixMode (GL_MODELVIEW);
	glPushMatrix ();
	glLoadIdentity ();

	//reset matrices
	glMatrixMode (GL_PROJECTION);
	glPopMatrix ();
	glMatrixMode (GL_MODELVIEW);
	glPopMatrix ();

	glFinish ();
	glutSwapBuffers ();
	glutPostRedisplay ();

	return;

// --------------------------------------------------------------------------------
	glLightfv (GL_LIGHT0, GL_POSITION, light_pos);

	render_from_light ();
	glColorMask (true, true, true, true);

 	glClear (GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glShadeModel (GL_SMOOTH);
	glDepthFunc (GL_LEQUAL);

	glMatrixMode (GL_PROJECTION);	glLoadIdentity ();
 	gluPerspective (60.0, 1.0, 1.0, scene_bounding_radius);
	glGetFloatv (GL_PROJECTION_MATRIX, cproj.mData);

	glMatrixMode (GL_MODELVIEW);	glLoadIdentity ();
	gluLookAt (camera_pos[0], camera_pos[1], camera_pos[2],
		   0.0, 0.0, 0.0,
		   0.0, 1.0, 0.0);

	glGetFloatv (GL_MODELVIEW_MATRIX, cview.mData);
	gmtl::invertFull_GJ (cview_inv, cview);

	coords = scale_and_bias * lproj * lview * cview_inv;
	plane_s[0] = coords[0][0]; plane_s[1] = coords[1][0]; plane_s[2] = coords[2][0]; plane_s[3] = coords[3][0];
	plane_t[0] = coords[0][1]; plane_t[1] = coords[1][1]; plane_t[2] = coords[2][1]; plane_t[3] = coords[3][1];
	plane_r[0] = coords[0][2]; plane_r[1] = coords[1][2]; plane_r[2] = coords[2][2]; plane_r[3] = coords[3][2];
	plane_q[0] = coords[0][3]; plane_q[1] = coords[1][3]; plane_q[2] = coords[2][3]; plane_q[3] = coords[3][3];

// 	print_matrix (scale_and_bias, "scale_and_bias");
// 	print_matrix (lproj, "lproj");
// 	print_matrix (cproj, "cproj");
// 	print_matrix (lview, "lview");
// 	print_matrix (cview, "cview");
// 	print_matrix (cview_inv, "cview_inv");
// 	print_matrix (coords, "coords");

	glAlphaFunc (GL_GREATER, 0.9);
	glEnable (GL_ALPHA_TEST);
	glEnable (GL_DEPTH_TEST);
	glEnable (GL_TEXTURE_2D);
	glBindTexture (GL_TEXTURE_2D, depth_texture);
	glTexEnvi (GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
	glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_R_TO_TEXTURE);
	glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_COMPARE_FUNC, GL_LEQUAL);
	glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri (GL_TEXTURE_2D, GL_DEPTH_TEXTURE_MODE, GL_INTENSITY);
	glTexParameterf (GL_TEXTURE_2D, GL_TEXTURE_COMPARE_FAIL_VALUE_ARB, 0.5);

	glEnable (GL_TEXTURE_GEN_S);
	glEnable (GL_TEXTURE_GEN_T);
	glEnable (GL_TEXTURE_GEN_R);
	glEnable (GL_TEXTURE_GEN_Q);

	glTexGenfv (GL_S, GL_EYE_PLANE, plane_s);
	glTexGenfv (GL_T, GL_EYE_PLANE, plane_t);
	glTexGenfv (GL_R, GL_EYE_PLANE, plane_r);
	glTexGenfv (GL_Q, GL_EYE_PLANE, plane_q);
	glTexGeni (GL_S, GL_TEXTURE_GEN_MODE, GL_EYE_LINEAR);
	glTexGeni (GL_T, GL_TEXTURE_GEN_MODE, GL_EYE_LINEAR);
	glTexGeni (GL_R, GL_TEXTURE_GEN_MODE, GL_EYE_LINEAR);
	glTexGeni (GL_Q, GL_TEXTURE_GEN_MODE, GL_EYE_LINEAR);

	glLightfv (GL_LIGHT0, GL_AMBIENT, color_low_ambient);
	glLightfv (GL_LIGHT0, GL_DIFFUSE, color_low_diffuse);
	glLightfv (GL_LIGHT0, GL_SPECULAR, color_none);
	draw ();

	glMatrixMode (GL_MODELVIEW);
	glLightfv (GL_LIGHT0, GL_AMBIENT, color_ambient);
	glLightfv (GL_LIGHT0, GL_DIFFUSE, color_diffuse);
	glLightfv (GL_LIGHT0, GL_SPECULAR, color_none);
	draw ();

	glDisable (GL_ALPHA_TEST);
	glDisable (GL_TEXTURE_2D);
	glDisable (GL_TEXTURE_GEN_S);
	glDisable (GL_TEXTURE_GEN_T);
	glDisable (GL_TEXTURE_GEN_R);
	glDisable (GL_TEXTURE_GEN_Q);

	// Display textures
	double rect_size = 3.0;
	glPushMatrix ();
	glRotatef (90, 0, 1, 0);
	glTranslatef (0.0, rect_size, -15.0);
	glRotatef (270, 1, 0, 0);
	glRotatef (180, 0, 0, 1);
	display_texture (tex, GL_RGBA, rect_size);
	glPopMatrix ();

	glPushMatrix ();
	glRotatef (60, 0, 1, 0);
	glTranslatef (0.0, rect_size, -15.0);
	glRotatef (270, 1, 0, 0);
	glRotatef (180, 0, 0, 1);
	display_texture (tex, GL_DEPTH_COMPONENT, rect_size);
	glPopMatrix ();

	glPushMatrix ();
	glRotatef (30, 0, 1, 0);
	glTranslatef (0.0, rect_size, -15.0);
	glRotatef (270, 1, 0, 0);
	glRotatef (180, 0, 0, 1);
	display_texture (tex, GL_LUMINANCE, rect_size);
	glPopMatrix ();

	glPushMatrix ();
	glRotatef (0, 0, 1, 0);
	glTranslatef (0.0, rect_size, -15.0);
	glRotatef (270, 1, 0, 0);
	glRotatef (180, 0, 0, 1);
	display_texture (tex, GL_INTENSITY, rect_size);
	glPopMatrix ();

	glutSwapBuffers ();
}

int main(int argc, char **argv)
{
	glutInit (&argc, argv);
	glutInitDisplayMode (GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
	glutInitWindowSize (W_WIDTH, W_HEIGHT);
	glutCreateWindow("No shadows :(");

	glutDisplayFunc (display);
	glutReshapeFunc (reshape);
	glutKeyboardFunc (handleKeys);
	init();
	glutMainLoop();

	return 0;
}

