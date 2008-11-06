// Class    	: CMPS515
// Assignment	: 4
// Name & CLID	: Mark McKelvy (jmm0468)

#ifndef OBJECT_H
#define OBJECT_H

#include <gmtl/Point.h>
#include <gmtl/Intersection.h>
#include <gmtl/Ray.h>
#include "light_config.H"

using namespace std;
using namespace gmtl;

// Generic object type for collecting object 
// properties into a single unit.
class object_t
{
public:
	object_t ();
	object_t (const float &x_pos_,
		  const float &y_pos_,
		  const float &z_pos_);
	object_t (const float &x_pos_,
		  const float &y_pos_,
		  const float &z_pos_,
		  const float &size_);

	light_config_t *get_light_config ();
	light_config_t *get_light_config () const;

	// Id isn't really used..I thought about it, but
	// never added any checking for it.
	void set_id (const unsigned &id);
	const unsigned &get_id () const;

	const gmtl::Point3f &get_center () const; // center of this object
	const float &get_size () const; // relative size of this object
	void set_reflective (bool is_reflective); // is this a mirror-type object?
	const bool &is_reflective () const;	  // is this a mirror-type object?

	// Generalized intersection routing for an object.
	// Each child should override this for their specific intersection needs.
	bool intersect (Rayf intersect_ray, float &hit1, float &hit2, int &num_hits) {return false;};
protected:
	void init_color (); // initialize default colors

	unsigned m_id;
	light_config_t *m_light_color;
	gmtl::Point3f m_center;
	float m_size;
	bool m_reflective;
};

#endif
