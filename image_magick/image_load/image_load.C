// Author: Mark McKelvy
// Adapted from CMPS515 frame buffer assignment and Chris Mire's traffic
// watching program.  Loads a jpg image and fills in simulated frame buffer
// accordingly.  Usage: prog_name <image.jpg>

#include <iostream>
#include <csignal>
#include <GL/glut.h>
#include <magick/MagickCore.h>

using namespace std;

// ---------------------------------------------------------------------------
unsigned WIDTH;
unsigned HEIGHT;
char const *progname;
static unsigned char *framebuffer;
// ---------------------------------------------------------------------------





// ---------------------------------------------------------------------------
void clear_buffer ();
void load_image_data (Image *, ExceptionInfo *);
unsigned get_color (const unsigned &, const unsigned &, const unsigned &);
void color (const unsigned &, const unsigned &, const unsigned &,
	    const unsigned &, const unsigned &);
void mouse_button_callback (int button, int state, int x, int y);
void mouse_motion_callback (int x, int y);
void keyboard_callback (unsigned char key, int x, int y);
void display_callback ();
void signal_handler (int signal);
void print_usage ();
// ---------------------------------------------------------------------------






// Clear the simulated frame buffer by setting all pixels to black
void clear_buffer ()
{
	for (unsigned k = 0; k < HEIGHT*WIDTH*3; k++)
		framebuffer[k] = 0;
}


void load_image_data (Image *image, ExceptionInfo *exception)
{
	printf ("Image size %lux%lu\n",
		image->columns, image->rows);
	MagickPixelPacket pixel;
	for (unsigned y = 0; (y < HEIGHT && y < image->rows); y++)
	{
		for (unsigned x = 0; (x < WIDTH && x < image->columns); x++)
		{
			pixel = AcquireOneMagickPixel (image, x, y, exception);
			unsigned loc = HEIGHT-y;
			color (x, loc,
			       (unsigned)((pixel.red / 65535)*255),
			       (unsigned)((pixel.green / 65535)*255),
			       (unsigned)((pixel.blue / 65535)*255));
		}
	}
}


// Get the frame buffer color (r || g || b) at a certain x,y coordinate
unsigned get_color (const unsigned &x_, const unsigned &y_, const unsigned &i_)
{
	if (y_ < HEIGHT && x_ < WIDTH && i_ <= 2)
		return framebuffer[y_*WIDTH*3 + x_*3 + i_];//frame_buffer[y_][x_][i_];
	else return 0;
}


// Set the frame buffer color (r, g, and b) at x,y coordinate
void color (const unsigned &x_, const unsigned &y_,
	    const unsigned &r_,  const unsigned &g_,  const unsigned &b_)
{
	if (y_ < HEIGHT && x_ < WIDTH)
	{
 		framebuffer[y_*WIDTH*3 + x_*3 + 0] = r_;
 		framebuffer[y_*WIDTH*3 + x_*3 + 1] = g_;
 		framebuffer[y_*WIDTH*3 + x_*3 + 2] = b_;
	}
}


// Get mouse click coordinates
void mouse_button_callback (int button, int state, int x, int y)
{
	if (button == GLUT_LEFT_BUTTON &&
	    state == GLUT_DOWN)
	{
		y = HEIGHT-y;
		color (x-2,y,255,0,0);
		color (x-1,y,255,0,0);
		color (x+1,y,255,0,0);
		color (x+2,y,255,0,0);
		color (x,y-2,255,0,0);
		color (x,y-1,255,0,0);
		color (x,y+1,255,0,0);
		color (x,y+2,255,0,0);
		glutPostRedisplay ();
	}
}

void mouse_motion_callback (int x, int y)
{
	y = HEIGHT-y;
	color (x,y,255,0,0);
	color (x-2,y,255,0,0);
	color (x-1,y,255,0,0);
	color (x+1,y,255,0,0);
	color (x+2,y,255,0,0);
	color (x,y-2,255,0,0);
	color (x,y-1,255,0,0);
	color (x,y+1,255,0,0);
	color (x,y+2,255,0,0);
	glutPostRedisplay ();
}

// Get keyboard commands
void keyboard_callback (unsigned char key, int x, int y)
{
	switch (key)
	{
	case 'q': // exit
		printf ("%d %d\n", x, y);
		exit (0);
		break;
	case 'c': // clear screen
		clear_buffer ();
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
	glDrawPixels (WIDTH, HEIGHT, GL_RGB, GL_UNSIGNED_BYTE, framebuffer);
	glFlush (); // cause a redisplay
}

void signal_handler (int signal)
{
	printf ("%s: received signal %d. Exiting.\n",
		progname, signal);
	exit (0);
}

void print_usage () // print usage information to the terminal for user.
{
	cout << "Usage for " << progname << "\n"
	     << "\t[-h #]\t\t Window height [" << HEIGHT << "].\n"
	     << "\t[-i #]\t\t Image to load (required).\n"
	     <<	"\t[-w #]\t\t Window width [" << WIDTH << "].\n"
	     << "\n\n";

	exit (0);
}

int main (int argc, char **args)
{
	ExceptionInfo *exception;
	Image *image;
	ImageInfo *image_info;
	int opt;
	bool usage_error = false;
	char *image_file = NULL;

	progname = basename (args[0]);
	HEIGHT = WIDTH = 300;

	signal (SIGINT, signal_handler);
	signal (SIGINT, signal_handler);

	while ((opt = getopt (argc, args, "h:i:w:?")) != -1 && !usage_error)
	{
		switch (opt)
		{
		case 'h':
			if (sscanf (optarg, "%u", &HEIGHT) != 1)
				usage_error = true;
			break;
		case 'i':
			image_file = optarg;
			break;
		case 'w':
			if (sscanf (optarg, "%u", &WIDTH) != 1)
				usage_error = true;
			break;
		case '?':
			usage_error = true;
			break;
		}
	}
	if (usage_error)
		print_usage ();
	if (!image_file)
	{
		fprintf (stderr, "Error: image file missing!\n");
		print_usage ();
	}

	framebuffer = new unsigned char[HEIGHT*WIDTH*3];

	// --------------------------------------------------
	MagickCoreGenesis (*args, MagickTrue);
	exception = AcquireExceptionInfo ();
	image_info = CloneImageInfo ((ImageInfo *) NULL);
	strcpy (image_info->filename, image_file);
	// --------------------------------------------------


	// --------------------------------------------------
	glutInit (&argc, args);
	glutInitDisplayMode (GLUT_SINGLE | GLUT_RGB);
	glutInitWindowSize (WIDTH, HEIGHT);
	glutCreateWindow ("ImageMagick-Simple Image Loader");
	// register callbacks
	glutDisplayFunc (display_callback);
	glutMouseFunc (mouse_button_callback);
	glutMotionFunc (mouse_motion_callback);
	glutKeyboardFunc (keyboard_callback);
	// --------------------------------------------------

	// initialization
	clear_buffer ();
	image = ReadImage (image_info, exception);
	load_image_data (image, exception);
	DestroyImage (image);
	image_info = DestroyImageInfo (image_info);
	exception = DestroyExceptionInfo (exception);

	// begin main loop
	glutMainLoop ();
	MagickCoreTerminus ();

	return 0;
}

