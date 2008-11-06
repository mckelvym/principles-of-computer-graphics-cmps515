// Class    	: CMPS515
// Assignment	: 4
// Name & CLID	: Mark McKelvy (jmm0468)

#include "utils.H"
#include <gmtl/VecOps.h>
#include <gmtl/MatrixOps.h>
#include <cassert>

#define TWOPI 2*M_PI

// Pretty much just recycled my old ray tracer code here.
Matrix44f utils_t::compose_camera_matrix (
	Point3f position, Point3f looking_at, Vec3f up)
{
	Matrix44f matrix;
	Vec3f camera_x, camera_y, camera_z;

	assert (position != looking_at);
	camera_z = position - looking_at;
	normalize (camera_z);

	// camera_x = cross(up, camera_z);
	cross (camera_x, up, camera_z);
	normalize (camera_x);

	// camera_y = cross(camera_z, camera_x);
	cross (camera_y, camera_z, camera_x);

	for (unsigned i = 0; i < 3; i++)
	{
		matrix[i][0] = camera_x[i];
		matrix[i][1] = camera_y[i];
		matrix[i][2] = camera_z[i];
		matrix[i][3] = position[i];
	}
	return matrix;
}

// Nothing intereresting happening here..
// just updating intersection-related variables.
bool utils_t::update_intersection_variables (
	const float &t0, const float &t1,
	float &intersection_distance, const float &zero_tolerance,
	unsigned &index, const unsigned &curr_index)
{
	if (t0 < t1 && t0 >= zero_tolerance && t0 < intersection_distance)
	{
		intersection_distance = t0;
		index = curr_index;
		return true;
	}
	else if (t1 < t0 && t1 >= zero_tolerance && t1 < intersection_distance)
	{
		intersection_distance = t1;
		index = curr_index;
		return true;
	}
	return false;
}

// Nothing intereresting happening here..
// just updating intersection-related variables.
bool utils_t::update_intersection_variables (
	const float &t0, const float &t1,
	float &intersection_distance, const float &zero_tolerance)
{
	if (t0 < t1 && t0 >= zero_tolerance && t0 < intersection_distance)
	{
		intersection_distance = t0;
		return true;
	}
	else if (t1 < t0 && t1 >= zero_tolerance && t1 < intersection_distance)
	{
		intersection_distance = t1;
		return true;
	}
	return false;
}

// Just a cleaned up version of my old ray tracing code,
// using the Whitted lighting equation
void utils_t::standard_shading (
	unsigned colors[3], const object_t &obj, const unsigned &shade_term,
	const Vec3f &light, const Vec3f &normal, const Vec3f &view,
	const Vec3f &reflection)
{
	for (unsigned i = 0 ; i <= 2; i++)
	{
		if (shade_term == 0)
			colors[i] = utils_t::clamp (obj.get_light_config ()->get_light_color (LIGHT_AMBIENT)[i]);
		else
			colors[i] = utils_t::clamp (
				obj.get_light_config ()->get_light_color (LIGHT_AMBIENT)[i] +
				(obj.get_light_config ()->get_light_color (LIGHT_DIFFUSE)[i] *
				 max (0.0f, gmtl::dot (normal, light))) +
				(obj.get_light_config ()->get_light_color (LIGHT_SPECULAR)[i] *
				 pow (max (0.0f, gmtl::dot (reflection, view)),
				      obj.get_light_config ()->get_specular_exponent ())));
	}
}

// Ambient occlusion technique of shading.
// Seems to result in a soft, almost non-3d look.
// Not sure if this is right?
void utils_t::ambient_occlusion_shading (
	unsigned colors[3], const object_t &obj, const float &weight)
{
	for (unsigned i = 0 ; i <= 2; i++)
	{
		colors[i] =
			utils_t::clamp (
				obj.get_light_config ()->get_light_color (LIGHT_AMBIENT)[i] +
				weight * obj.get_light_config ()->get_light_color (LIGHT_DIFFUSE)[i]);
	}
}

// Just some random functions I threw together
// to vary the color returned for a point.
// Added the +20 because the scene always seemed
// too dark.
void utils_t::procedural_texturing (
	unsigned colors[3], const Point3f &intersection_pt)
{
	colors[0] = utils_t::clamp (
		cos (intersection_pt[0]*intersection_pt[0])*cos (colors[0])*colors[0] + 20);
	colors[1] = utils_t::clamp (
		cos (intersection_pt[1]*intersection_pt[1])*cos (colors[1])*colors[1] + 20);
	colors[2] = utils_t::clamp (
		cos (intersection_pt[2]*intersection_pt[2])*cos (colors[1])*colors[2] + 20);
}

// Generate a normalized uniform spherical vector.
// Check out the following pages for more information:
// http://mathworld.wolfram.com/SpherePointPicking.html
// http://mathworld.wolfram.com/SphericalCoordinates.html
gmtl::Vec3f utils_t::random_vec ()
{
	float u = ((float) rand () / RAND_MAX);
	float v = ((float) rand () / RAND_MAX);
	float theta = TWOPI * u;
	float phi = acos (2*v - 1);
	float x = cos (theta) * sin (phi);
	float y = sin (theta) * sin (phi);
	float z = cos (phi);
	gmtl::Vec3f vec (x, y, z);
	return vec;
}

// Blah
unsigned utils_t::clamp (double val)
{
	if (val > 255)
		return 255;
	if (val < 0.0)
		return 0;
	return (unsigned) val;

}

