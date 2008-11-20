// Class    	: CMPS515
// Assignment	: 5
// Name & CLID	: Mark McKelvy (jmm0468)

#ifndef CYLINDER_H
#define CYLINDER_H

#include "object.H"

class cylinder_t : public object_t
{
public:
	cylinder_t ();
	cylinder_t (double radius);
	cylinder_t (double radius, point_t *position);
	cylinder_t (const cylinder_t &c);

protected:
	void init ();
};

#endif
