// Class    	: CMPS515
// Assignment	: 4
// Name & CLID	: Mark McKelvy (jmm0468)

#ifndef CUBE_H
#define CUBE_H

#include <gmtl/AABox.h>
#include "object.H"

using namespace std;

class cube_t: public object_t
{
public:
	cube_t ();
	cube_t (const float &x_pos_,
		const float &y_pos_,
		const float &z_pos_);
	cube_t (const float &x_pos_,
		const float &y_pos_,
		const float &z_pos_,
		const float &size_);
	cube_t (const object_t &obj);

	// Cube-specific intersection routine
	bool intersect (const Rayf &intersect_ray, float &hit1, float &hit2, int &num_hits);

	// Return a normal to the cube at some point on the cube
	// Rehash of my old ray tracing code to find the normal to a cube given some
	// intersection point
	const gmtl::Vec3f get_normal (const gmtl::Point3f &intersection_point);

	// Not really used since you can get the center and size (side length)
	// from the parent implementation
	const gmtl::AABoxf *get_cube () const;

protected:
	gmtl::Point3f *min_point (); // helpers for the AABox in gmtl
	gmtl::Point3f *max_point (); // helpers for the AABox in gmtl
	gmtl::AABoxf *m_cube;
};

#endif
