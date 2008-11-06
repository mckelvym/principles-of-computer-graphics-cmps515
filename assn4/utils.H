// Class    	: CMPS515
// Assignment	: 4
// Name & CLID	: Mark McKelvy (jmm0468)

#ifndef UTILS_H
#define UTILS_H

#include <gmtl/Matrix.h>
#include <gmtl/Vec.h>
#include <gmtl/Point.h>
#include "object.H"

using namespace gmtl;

class utils_t
{
public:
	// gluLookat()-style function.
	// Generate a camera composition matrix.
	// This is pretty much the same version
	// as my old code. 
	static Matrix44f compose_camera_matrix (
		Point3f position, Point3f looking_at, Vec3f up);
	// Simplify handling of intersection updates.
	// Cleaned up version of old code.
	static bool update_intersection_variables (
		const float &t0, const float &t1,
		float &intersection_distance, const float &zero_tolerance,
		unsigned &index, const unsigned &curr_index);
	// Simplify handling of intersection updates.
	// Cleaned up version of old code.
	static bool update_intersection_variables (
		const float &t0, const float &t1,
		float &intersection_distance, const float &zero_tolerance);

	// Different ways to color pixels, sectioned off.

	// Regular ray tracing, cleaned up from old code.
	static void standard_shading (
		unsigned colors[3], const object_t &obj, const unsigned &shade_term,
		const Vec3f &light, const Vec3f &normal, const Vec3f &view,
		const Vec3f &reflection);

	// Ambient occlusion approach which shoots out
	// rays from a uniform sphere point distribution
	// and takes the weight of those that are blocked
	// from the sky vs. those that aren't. Shade
	// accordingly. Used in place of "standard shading"'s
	// shadow term.
	static void ambient_occlusion_shading (
		unsigned colors[3], const object_t &obj, const float &weight);

	// Vary the color returned for a point based on some function.
	// Here, it is a function of intersection point and the
	// original color that is supposed to be there.
	static void procedural_texturing (
		unsigned colors[3], const Point3f &intersection_pt);

	// Generates a normalized uniform spherical point vector.
	static gmtl::Vec3f random_vec ();

	// Blah
	static unsigned clamp (double val);
};

#endif
