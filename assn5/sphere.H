// Class    	: CMPS515
// Assignment	: 5
// Name & CLID	: Mark McKelvy (jmm0468)

#ifndef SPHERE_H
#define SPHERE_H

#include "object.H"

class sphere_t : public object_t
{
public:
	sphere_t ();
	sphere_t (double radius);
	sphere_t (double radius, point_t *position);
	sphere_t (const sphere_t &s);

protected:
	void init ();

};

#endif
