// Class    	: CMPS515
// Assignment	: 5
// Name & CLID	: Mark McKelvy (jmm0468)

#include "sphere.H"

sphere_t::sphere_t ():object_t ()
{
	init ();
}

sphere_t::sphere_t (double radius):object_t (radius)
{
	init ();
}

sphere_t::sphere_t (double radius, point_t *position):object_t (radius, *position)
{
	init ();
}

sphere_t::sphere_t (const sphere_t &s):object_t (s)
{
}

void sphere_t::init ()
{
	m_type = SPHERE;
	m_light_color->set_light_color (LIGHT_AMBIENT, 0.0, 0.0, 0.05, 1.0);
	m_light_color->set_light_color (LIGHT_DIFFUSE, 0.0, 0.0, 0.6, 1.0);
 	m_light_color->set_light_color (LIGHT_SPECULAR, 0.0, 0.0, 0.0, 1.0);
}
