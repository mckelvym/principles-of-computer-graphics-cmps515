// Class    	: CMPS515
// Assignment	: 5
// Name & CLID	: Mark McKelvy (jmm0468)

#include <cassert>
#include "object.H"

object_t::object_t ()
{
	m_size = 1.0;
	m_position = new point_t ();
	m_velocity = new point_t ();
	m_acceleration = new point_t ();
	init ();
}

object_t::object_t (double size)
{
	m_size = size;
	m_position = new point_t ();
	m_velocity = new point_t ();
	m_acceleration = new point_t ();
	init ();
}

object_t::object_t (double size, point_t position)
{
	m_size = size;
	m_position = new point_t (position);
	m_velocity = new point_t ();
	m_acceleration = new point_t ();
	init ();
}

object_t::object_t (double size, point_t position, point_t velocity)
{
	m_size = size;
	m_position = new point_t (position);
	m_velocity = new point_t (velocity);
	m_acceleration = new point_t ();
	init ();
}

object_t::object_t (double size, point_t position, point_t velocity,
	  point_t acceleration)
{
	m_size = size;
	m_position = new point_t (position);
	m_velocity = new point_t (velocity);
	m_acceleration = new point_t (acceleration);
	init ();
}

object_t::object_t (const object_t &o)
{
	m_type = o.m_type;
	m_size = o.m_size;
	m_position = new point_t (o.m_position);
	m_velocity = new point_t (o.m_velocity);
	m_acceleration = new point_t (o.m_acceleration);
	m_light_color = new light_config_t (*o.m_light_color);
	m_restitution_coeff = o.m_restitution_coeff;
}

void object_t::init ()
{
	m_type = GENERIC;
	m_light_color = new light_config_t ();
	m_restitution_coeff = 0.9;
	m_light_color->set_light_color (LIGHT_AMBIENT, 0.0, 0.0, 0.05, 1.0);
	m_light_color->set_light_color (LIGHT_DIFFUSE, 0.0, 0.0, 0.6, 1.0);
	m_light_color->set_light_color (LIGHT_SPECULAR, 1.0, 1.0, 1.0, 1.0);
	m_inside_object = false;
}

const object_type_t &object_t::get_type () const
{
	return m_type;
}

const unsigned &object_t::dl_id () const
{
	return m_dl_id;
}

void object_t::dl_id (unsigned id)
{
	m_dl_id = id;
}

light_config_t *object_t::get_light_config ()
{
	assert (m_light_color != NULL);
	return m_light_color;
}

double &object_t::get_restitution_coeff ()
{
	return m_restitution_coeff;
}

double &object_t::get_size ()
{
	return m_size;
}

point_t *object_t::get_position ()
{
	return m_position;
}

point_t *object_t::get_velocity ()
{
	return m_velocity;
}

point_t *object_t::get_acceleration ()
{
	return m_acceleration;
}

bool object_t::in_object () const
{
	return m_inside_object;
}

void object_t::toggle_in_object_flag ()
{
	m_inside_object = !m_inside_object;
}

