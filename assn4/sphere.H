// Class    	: CMPS515
// Assignment	: 4
// Name & CLID	: Mark McKelvy (jmm0468)

#ifndef SPHERE_H
#define SPHERE_H

#include <gmtl/Sphere.h>
#include "object.H"

using namespace std;

class sphere_t: public object_t
{
public:
	sphere_t ();
	sphere_t (const float &x_pos_,
		  const float &y_pos_,
		  const float &z_pos_);
	sphere_t (const float &x_pos_,
		  const float &y_pos_,
		  const float &z_pos_,
		  const float &size_);
	sphere_t (const object_t &obj);

	// Sphere-specific intersection routine
	bool intersect (const Rayf &intersect_ray, float &hit1, float &hit2, int &num_hits);

	// Return a normal to the sphere at some point on the sphere
	const gmtl::Vec3f get_normal (const gmtl::Point3f &intersection_point);

	// Not really used since you can get the center and size (radius)
	// from the parent implementation
	const gmtl::Spheref *get_sphere () const;

protected:
	gmtl::Spheref *m_sphere;
};

#endif
