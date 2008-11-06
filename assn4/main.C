// Class    	: CMPS515
// Assignment	: 4
// Name & CLID	: Mark McKelvy (jmm0468)

// Some functions complain if you don't include this
#define GMTL_NO_METAPROG

#include "utils.H"
#include "frame_buffer.H"
#include "object_collector.H"
#include "config.H"
#include <GL/glut.h>
#include <libgen.h>
#include <csignal>
#include <fstream>
#include <iostream>
#include <cassert>

using namespace std;


// ---------------------------------------------------------------------------
// trace for all pixels
void ray_tracer ();
// trace for a single ray
void ray_trace (unsigned colors[3], gmtl::Rayf &eye_ray, bool mirror_flag);
// read in file, start ray tracing
void init ();
// read in information from text file, rehash of old ray tracer code
void read_file (string filename);
void display_callback (); // write frame buffer results
void keyboard_callback (unsigned char key, int x, int y); // quit app
void signal_handler (int signal); // catch signal
void print_usage ();
// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------
char const *progname;
config_t *cfg;
frame_buffer_t *frame_buffer;
object_collector_t objects; 	// all objects will be stored here
gmtl::Point3f light_position; 	// where is the light?
// ---------------------------------------------------------------------------


// main ray tracing routine, polished up version of old ray tracing code
void ray_tracer (){
	const float l = cfg->get_perspective_value (LEFT_PER);
	const float r = cfg->get_perspective_value (RIGHT_PER);
	const float b = cfg->get_perspective_value (BOTTOM_PER);
	const float t = cfg->get_perspective_value (TOP_PER);
	const float n = cfg->get_perspective_value (NEAR_PER);
	const float r_minus_l_over_width = (r-l) / cfg->get_window_width (); 	// precompute
	const float t_minus_b_over_height = (t-b) / cfg->get_window_height (); 	// precompute
	gmtl::Rayf eye_ray;	// eye ray usually doesn't change too much
	unsigned colors[3];	// colors for a particular pixel
	float color_sum[3];	// used for supersampling
	float jitter_inc, half_jitter_inc, quarter_jitter_inc; // for jittering when supersampling
	float tmp_x, tmp_y, ref_x, ref_y; // for jittering when supersampling

	// transform eye ray to camera position
	cfg->p_eye = cfg->get_camera_position ();
	eye_ray.setOrigin (cfg->p_eye);

	// if supersampling, calculate some jitter values
	if (cfg->m_enable_supersampling)
	{
		jitter_inc =
			1.0 / (float)cfg->m_num_supersampling_rays;
		half_jitter_inc = jitter_inc / 2.0;
		quarter_jitter_inc = jitter_inc / 4.0;
	}

	// each row
	for (float y = 0; y < (float)cfg->get_window_height (); y++)
	{
		// each pixel in the row
		for (float x = 0; x < (float)cfg->get_window_width (); x++)
		{
			if (cfg->m_enable_supersampling)
			{
				// need to start here, for example, if using a 2x2 grid,
				// start at 0.25 because jitter_inc is 0.5
				ref_x = x + half_jitter_inc;
				ref_y = y + half_jitter_inc;

				// color sum for supersampling is initially zero..
				for (unsigned i = 0; i <= 2; i++)
					color_sum[i] = 0;

				// iterate through subpixel rows
				for (unsigned jy = 0; jy < cfg->m_num_supersampling_rays; jy++)
				{
					// jitter the y coord to help get rid of aliasing artifacts
					// of the "right" frequency.
					tmp_y = ref_y +
						jy*jitter_inc +
						(rand ()*half_jitter_inc)/RAND_MAX -
						quarter_jitter_inc;
					// and subpixel ...pixels?
					for (unsigned jx = 0; jx < cfg->m_num_supersampling_rays; jx++)
					{
						// jitter the y coord to help get rid of aliasing artifacts
						// of the "right" frequency.
						tmp_x = ref_x +
							jx*jitter_inc +
							(rand ()*half_jitter_inc)/RAND_MAX -
							quarter_jitter_inc;

						// Set the new "eye" vector direction
						cfg->p_pixel.set (
							l + (tmp_x*r_minus_l_over_width),
							b + (tmp_y*t_minus_b_over_height),
							-n);
						// transform
						cfg->p_pixel = cfg->get_camera_rotation_matrix () *
							cfg->p_pixel;
						eye_ray.setDir (cfg->p_pixel);

						// ray trace for this ray, false because
						// this isn't a recursive mirror call
						ray_trace (colors, eye_ray, false);

						// update the supersampling sum
						for (unsigned i = 0; i <= 2; i++)
							color_sum[i] += colors[i];
					}
				}

				// now divide the sum by the supersampling amount
				// aka...average the results for the pixel
				for (unsigned i = 0; i <= 2; i++)
					colors[i] = utils_t::clamp (
						color_sum[i] /
						(cfg->m_num_supersampling_rays*
						 cfg->m_num_supersampling_rays));
			}
			else
			{
				// no supersampling here..
				tmp_x = x;
				tmp_y = y;

				// Set the new "eye" vector direction
				cfg->p_pixel.set (
					l + (tmp_x*r_minus_l_over_width),
					b + (tmp_y*t_minus_b_over_height),
					-n);
				// transform
				cfg->p_pixel = cfg->get_camera_rotation_matrix () * cfg->p_pixel;
				eye_ray.setDir (cfg->p_pixel);

				// ray trace for this ray, false because
				// this isn't a recursive mirror call
				ray_trace (colors, eye_ray, false);
			}
			// finally, supersampling or not, we need to color the pixel
			// in the frame buffer
			frame_buffer->set_color (
				(unsigned)x, (unsigned)y,
				colors[0], colors[1], colors[2]);
		}
	}
}

// nice little worker bee function
// handles everything for a ray, except of course, supersampling
void ray_trace (unsigned colors[3], gmtl::Rayf &eye_ray, bool mirror_flag)
{
	const float zero = 0.0003; // tolerance
	bool object_intersection = false; // test for object intersections
	bool used_reflection = false; // was mirror reflection used?
	float intersection_distance = 1000; // for keeping track of closest hit
	unsigned index = 0; // index of object that was hit
	int num_hits; // number of hits received
	float t0, t1; // returned from the intersection routines
	unsigned S;   // enable/disable shadow term, used for "regular" tracing
	gmtl::Point3f intersection_point; // point of intersection with object
	unsigned tmp_colors[3]; // temporary colors for mirror reflection

	// zero these out, just in case...
	tmp_colors[0] = tmp_colors[1] = tmp_colors[2] = 0;
	colors[0] = colors[1] = colors[2] = 0;

	// Test to see if any objects are intersected by this ray,
	// rehash of old code..
	for (unsigned k = 0; k < objects.size (); k++)
		if (objects.intersect (k, eye_ray, t0, t1, num_hits) &&
		    utils_t::update_intersection_variables (
			    t0, t1, intersection_distance,
			    zero, index, k))
			object_intersection = true;

	// If no objects were intersected, continue to next iteration
	if (!object_intersection)
		return;

	// Determine intersection point on object
	intersection_point = eye_ray.mOrigin + eye_ray.mDir * intersection_distance;

	// This is from my old code, kept it in for reference..
	// L is light reflection vector, normalized
	// V is vector from intersection to eye, normalized
	// N is the surface normal vector, normalized
	// Rf is the ideal reflection vector, normalized
	// the illumination equation is:
	// I = Oamb + S( Odiff*(max(0, NL)) + Ospec*(max(0, RV))^n)
	// where I is intensity, O is object, S is shadow term
	gmtl::Vec3f L = light_position - intersection_point;
	gmtl::Vec3f V = eye_ray.mOrigin - intersection_point;
	gmtl::Vec3f N = objects.get_normal (index, intersection_point);
	gmtl::normalize(L);
	gmtl::normalize(N);
	gmtl::normalize(V);
	gmtl::Vec3f Rf = 2*N*(gmtl::dot(N, L)) - L;

	// If mirror reflections are turned on AND
	// this is not already a recursive call AND
	// the object in question is reflective THEN
	// by all means, go at it again!
	if (cfg->m_enable_mirror_reflections &&
	    !mirror_flag &&
	    objects[index].is_reflective ())
	{
		used_reflection = true;

		// calculate new ray (the mirror ray)
		// from intersection point and reflection vector
		gmtl::Rayf mirror_ray (intersection_point, Rf);

		// get some temporary colors to sum with other
		// colors we get. "true" because it will be a
		// recursive call
		ray_trace (tmp_colors, mirror_ray, true);
	}

	// "regular" ray tracing, this is from my old ray tracing code
	if (!cfg->m_enable_ambient_occlusion)
	{
		intersection_distance = 1000;
		// set up a shadow ray
 		gmtl::Rayf shadow (intersection_point, light_position);
// 		gmtl::Rayf shadow (intersection_point, L);

		// see if the ray to the light point is blocked by any
		// other objects, if so, then consider the point to be
		// in shadow
		for (unsigned k = 0; k < objects.size (); k++)
			if (objects.intersect (k, shadow, t0, t1, num_hits) &&
			    utils_t::update_intersection_variables (
				    t0, t1, intersection_distance, zero) &&
			    intersection_distance <= 1.0)
				break;

		// set the shadow term
		// 0 is for shaded (in shadow)
		// 1 is for not shaded (in view of light)
		if (intersection_distance <= 1.0 &&
		    intersection_distance > zero)
			S = 0;
		else
			S = 1;
		utils_t::standard_shading (colors, objects[index], S, L, N, V, Rf);
	}
	else // not "regular" ray tracing, instead, ambient occlusion technique
	{
		// keep a weight of 1 and subtract from it incrementally
		// if a ray is blocked
		float weight = 1;
		float weight_inc = 1.0 / cfg->m_num_ambient_occlusion_rays;

		// for each ambient occlusion ray, generate a random vector
		// (from a uniform sphere distribution) and dot it with the
		// normal to the surface of the object. If the dot product is
		// less than 0, then just negate the vector. Also negate the dot
		// product value, as it is used in adjusting how much gets
		// knocked off the weighted value. The weighted increment (in
		// this case decrement) value is adjusted using a logistic
		// sigmoid function which gives higher y values to those x (dot
		// product) values closer to 1, and decreases the contribution
		// from those that are closer to zero.
		for (unsigned count = 0;
		     count < cfg->m_num_ambient_occlusion_rays; count++)
		{
			gmtl::Vec3f sky_vec = utils_t::random_vec ();
			float dot = gmtl::dot (N, sky_vec);
			if (dot < 0.0)
			{
				sky_vec = -sky_vec;
				dot = -dot;
			}

			intersection_distance = 1000;
			gmtl::Rayf sky_ray (intersection_point, 100*sky_vec);
			// check all objects for intersection, if one is found
			// break out the loop and generate a new ray
			for (unsigned k = 0; k < objects.size (); k++)
			{
				if (objects.intersect (k, sky_ray, t0, t1, num_hits))
					utils_t::update_intersection_variables (
						t0, t1, intersection_distance, zero);
				if (intersection_distance <= 1.0)
				{
					weight -= weight_inc * (1 / (1 + exp (-10*dot + 5)));
					break;
				}
			}
		}
		// shades a point based on ambient light term of object
		// plus weighted diffuse term (from occlusion tests)
		utils_t::ambient_occlusion_shading (colors, objects[index], weight);
	}
	// if procedural texturing AND
	// (using using ambient occlusion OR
	//  not using ambient occlusion and not in shadow)
	// have some fun with the colors
	if (cfg->m_enable_procedural_textures &&
	    ((!cfg->m_enable_ambient_occlusion && S == 1) ||
	     (cfg->m_enable_ambient_occlusion)))
		utils_t::procedural_texturing (colors, intersection_point);

	// If reflection was used and this isn't a recursive call we need to sum
	// up the rest of the colors from the reflection ray
	if (!mirror_flag && used_reflection)
		for (unsigned i = 0; i <= 2; i++)
			colors[i] = utils_t::clamp (colors[i] + tmp_colors[i]);
}

void init ()
{
	read_file (cfg->input_file);
	frame_buffer = new frame_buffer_t (cfg->get_window_width (),
					   cfg->get_window_height ());
	printf ("Now computing, this /could/ take forever...\n");
	ray_tracer ();
	printf ("Done!\n");
}

void read_file (string filename)
{
	assert (filename.length () != 0);

	ifstream fin;
	string input;
	unsigned width, height;
	float val;
	gmtl::Point3f camera_position, camera_looking_at;
	gmtl::Vec3f camera_up;

	fin.open (filename.c_str (), ios::in);
	printf ("Checking input file...\n");
	assert (fin.good ());

	// Read in dimensions
	fin >> width >> height; fin.ignore (256, '\n');
	cfg->set_window_dimensions (width, height);

	// Read in perspective view params
	for (unsigned i = LEFT_PER; i <= NEAR_PER; i++)
	{
		fin >> val;
		cfg->set_perspective_value ((perspective_elem_t) i, val);
	}
	fin.ignore (256, '\n');

	// Read in lookat params
	for (unsigned i = 0; i <= 2; i++)
		fin >> camera_position[i];
	for (unsigned i = 0; i <= 2; i++)
		fin >> camera_looking_at[i];
	for (unsigned i = 0; i <= 2; i++)
		fin >> camera_up[i];
	fin.ignore (256, '\n');

	// Read in light params
	for (unsigned i = 0; i <= 2; i++)
		fin >> light_position[i];
	fin.ignore (256, '\n');
	cfg->set_camera_compose_matrix (
		utils_t::compose_camera_matrix (
			camera_position, camera_looking_at, camera_up));
//    	light_position = cfg->get_inverse_camera_compose_matrix () * light_position;

	// Read in objects
	while (fin >> input)
	{
		if (input[0] == '#')
		{// Comment
			fin.ignore (256, '\n');
		}
		else if (input.compare ("SPHERE") == 0 ||
			 input.compare ("SPHERE_R") == 0 ||
			 input.compare ("CUBE") == 0 ||
			 input.compare ("CUBE_R") == 0)
		{
			// can someone spell r-e-h-a-s-h?
			float x, y, z, size;
			unsigned amb_r, amb_g, amb_b;
			unsigned diff_r, diff_g, diff_b;
			unsigned spec_r, spec_g, spec_b;
			float spec_exp;
			fin >> x >> y >> z >> size;
			fin >> amb_r >> amb_g >> amb_b;
			fin >> diff_r >> diff_g >> diff_b;
			fin >> spec_r >> spec_g >> spec_b;
			fin >> spec_exp;

			gmtl::Point3f center (x,y,z);
//  			center = cfg->get_inverse_camera_compose_matrix () * center;

			// push back new objects into the collector
			object_type_t type;
			object_t obj (center[0], center[1], center[2], size);
			obj.get_light_config ()->set_light_color (LIGHT_AMBIENT, amb_r, amb_g, amb_b, 255);
			obj.get_light_config ()->set_light_color (LIGHT_DIFFUSE, diff_r, diff_g, diff_b, 255);
			obj.get_light_config ()->set_light_color (LIGHT_SPECULAR, spec_r, spec_g, spec_b, 255);
			obj.get_light_config ()->set_specular_exponent (spec_exp);
			if (input.compare ("SPHERE") == 0)
				type = SPHERE_OBJ;
			else if (input.compare ("SPHERE_R") == 0)
			{
				type = SPHERE_OBJ;
				obj.set_reflective (true);
			}
			else if (input.compare ("CUBE") == 0)
				type = CUBE_OBJ;
			else // type is CUBE_R
			{
				type = CUBE_OBJ;
				obj.set_reflective (true);
			}

			objects.push_back (obj, type);
		}
		else
		{
			printf ("Error: input not recognized '%s'\n",
				input.c_str ());
			fin.ignore (256, '\n');
		}
	}
	fin.close ();
}

void display_callback ()
{
	// Set the raster position to the lower-left corner to avoid a problem
	// (with glDrawPixels) when the window is resized to smaller dimensions.
	glRasterPos2i(-1,-1);

	// Write the information stored in frame buffer to the color buffer
	glDrawPixels (cfg->get_window_width (),
		      cfg->get_window_height (),
		      GL_RGB, GL_UNSIGNED_BYTE, frame_buffer->get_buffer ());
	glFlush();
}

void keyboard_callback (unsigned char key, int x, int y)
{
	switch (key)
	{
	case 'q':
		exit (0);
		break;
	}
//	glutPostRedisplay ();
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
	     << "\t[-a]\t\t Enable ambient occlusion.\n"
	     << "\t[-A #]\t\t Number of rays to use for ambient occlusion ["
	     << cfg->m_num_ambient_occlusion_rays << "].\n"
	     << "\t[-i file]\t Input file [" << cfg->input_file << "].\n"
	     << "\t[-m]\t\t Enable mirror reflections.\n"
	     << "\t[-p]\t\t Enable procedural texturing.\n"
	     << "\t[-s]\t\t Enable supersampling.\n"
	     << "\t[-S #]\t\t Square root of # rays to use for supersampling ["
	     << cfg->m_num_supersampling_rays << "].\n"
	     << "\n\n";
	exit (0);
}

int main (int argc, char **args)
{
	int opt;
	bool usage_error = false;

	// Set default values
	progname = basename (args[0]);
	srand (time (0));
	signal (SIGINT, signal_handler);
	signal (SIGKILL, signal_handler);
	cfg = new config_t ();
	cfg->input_file = (new string ("sample.txt"))->c_str ();
	cfg->m_enable_ambient_occlusion = false;
 	cfg->m_num_ambient_occlusion_rays = 20;
	cfg->m_enable_mirror_reflections = false;
	cfg->m_enable_procedural_textures = false;
	cfg->m_enable_supersampling = false;
 	cfg->m_num_supersampling_rays = 3;

	glutInit (&argc, args);
	while ((opt = getopt (argc, args, "aA:i:mpsS:?")) != -1 && !usage_error)
	{
		switch (opt)
		{
		case 'a':
			cfg->m_enable_ambient_occlusion = true;
			break;
		case 'A':
			if (sscanf (optarg, "%u",
				    &cfg->m_num_ambient_occlusion_rays) != 1)
				usage_error = true;
			break;
		case 'i':
			cfg->input_file = optarg;
			break;
		case 'm':
			cfg->m_enable_mirror_reflections = true;
			break;
		case 'p':
			cfg->m_enable_procedural_textures = true;
			break;
		case 's':
			cfg->m_enable_supersampling = true;
			break;
		case 'S':
			if (sscanf (optarg, "%u",
				    &cfg->m_num_supersampling_rays) != 1)
				usage_error = true;
			break;
		case '?':
			usage_error = true;
			break;
		}
	}
	if (usage_error)
		print_usage ();


	init ();
	glutInitDisplayMode (GLUT_SINGLE | GLUT_RGB);
	glutInitWindowSize (
		cfg->get_window_width (),
		cfg->get_window_height ());

	glutCreateWindow ("Assignment 4");
	// register callbacks
	glutDisplayFunc (display_callback);
	glutKeyboardFunc (keyboard_callback);

	glutMainLoop ();

	return 0;
}
