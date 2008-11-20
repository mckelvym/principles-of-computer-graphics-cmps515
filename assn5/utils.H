// Class    	: CMPS515
// Assignment	: 5
// Name & CLID	: Mark McKelvy (jmm0468)

#ifndef UTILS_H
#define UTILS_H

#include "object.H"
#include <vector>
#include <gmtl/Vec.h>
#include <gmtl/VecOps.h>
#include <gmtl/Matrix.h>
#include <gmtl/MatrixOps.h>

using namespace std;
using namespace gmtl;

class utils_t
{
public:
	// s <- delta * s', basically, for an object
	static void update_object (object_t *o,
				   const vector<object_t *> &other_objs,
				   const double &time_delta,
				   const point_t &force,
				   const point_t &wind,
				   const double &object_restitution,
				   const double &board_restitution,
				   const double &board_x_size_by_2,
				   const double &board_y_size_by_2);
	// for converting world gravity to board forces
	static void update_gravity (point_t &local_g, const Vec3f &global_g,
				    const Matrix44f &rotation);
	// combine the radii of a cylinder with a sphere, in most cases
	static double size_sum (object_t *o1, object_t *o2);
	// distance from one center to another
	static double distance (object_t *o1, object_t *o2);
	// get the collision normal to a circle
	static Vec3f collision_normal (object_t *o1, object_t *o2);
	// velocity normal to the circle
	static Vec3f normal_velocity (object_t *o, Vec3f &collision_normal);
	// velocity tangent to the circle
	static Vec3f tangential_velocity (object_t *o, Vec3f &normal_velocity);
};

#endif
