// Class    	: CMPS515
// Assignment	: 5
// Name & CLID	: Mark McKelvy (jmm0468)

#include "cylinder.H"

cylinder_t::cylinder_t ():object_t ()
{
	init ();
}

cylinder_t::cylinder_t (double radius):object_t (radius)
{
	init ();
}

cylinder_t::cylinder_t (double radius, point_t *position):object_t (radius, *position)
{
	init ();
}

cylinder_t::cylinder_t (const cylinder_t &c):object_t (c)
{
}

void cylinder_t::init ()
{
	m_type = CYLINDER;
	m_light_color->set_light_color (LIGHT_AMBIENT, 0.0, 0.0, 0.05, 1.0);
	m_light_color->set_light_color (LIGHT_DIFFUSE, 0.6, 0.0, 0.0, 1.0);
 	m_light_color->set_light_color (LIGHT_SPECULAR, 0.0, 0.0, 0.0, 1.0);
}
