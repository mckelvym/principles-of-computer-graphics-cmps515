// Class    	: CMPS515
// Assignment	: 4
// Name & CLID	: Mark McKelvy (jmm0468)

#ifndef OBJECT_COLLECTOR_H
#define OBJECT_COLLECTOR_H

#include <vector>
#include <gmtl/Point.h>
#include <gmtl/Vec.h>
#include <gmtl/Ray.h>
#include "sphere.H"
#include "cube.H"

using namespace std;
using namespace gmtl;

enum object_type_t {SPHERE_OBJ, CUBE_OBJ};

// This is useful in order for the ray tracing code to not care
// about the different types of objects there are. Use this class
// like an array and let it worry about the object types.
class object_collector_t
{
public:
	object_collector_t ();
	const unsigned &size () const; // size of array
	object_t &operator[](const unsigned i); // access an element in the array
	unsigned push_back (sphere_t &obj);	// add a new sphere
	unsigned push_back (cube_t &obj);	// add a new cube
	// take an object and create a sphere or cube from existing object properties
	unsigned push_back (object_t &obj, object_type_t type);

	// call a specific object's intersection routine (like sphere, or cube)
	// index is the same as the index used in operator[]
	bool intersect (const unsigned &obj_index, const Rayf &intersect_ray,
			float &hit1, float &hit2, int &num_hits);
	// call a specific object's normal generator routing (like sphere, or cube)
	// index is the same as the index used in operator[]
	const Vec3f get_normal (const unsigned &obj_index,
				const gmtl::Point3f &intersection_point);

protected:
	unsigned m_id_count;
	vector<sphere_t> m_sphere_array;
	vector<cube_t> m_cube_array;
};

#endif
