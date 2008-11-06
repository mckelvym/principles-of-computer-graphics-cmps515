// Class    	: CMPS515
// Assignment	: 4
// Name & CLID	: Mark McKelvy (jmm0468)

#include <cassert>
#include "object.H"

object_t::object_t ()
{
	init_color ();
	m_reflective = false;
	m_center.set (0, 0, 0);
	m_size = 1;
	m_id = 0;
}

object_t::object_t (const float &x_pos_,
		    const float &y_pos_,
		    const float &z_pos_)
{
	init_color ();
	m_reflective = false;
	m_size = 1;
	m_center.set (x_pos_, y_pos_, z_pos_);
}

object_t::object_t (const float &x_pos_,
		    const float &y_pos_,
		    const float &z_pos_,
		    const float &size_)
{
	init_color ();
	m_reflective = false;
	assert (size_ >= 0.0);
	m_size = size_;
	m_center.set (x_pos_, y_pos_, z_pos_);
}

void object_t::init_color ()
{
	m_light_color = new light_config_t ();
	m_light_color->set_light_color (LIGHT_AMBIENT, 0, 0, 13, 255);
	m_light_color->set_light_color (LIGHT_DIFFUSE, 0, 0, 153, 255);
	m_light_color->set_light_color (LIGHT_SPECULAR, 255, 255, 255, 255);
}

light_config_t *object_t::get_light_config ()
{
	assert (m_light_color != NULL);
	return m_light_color;
}

light_config_t *object_t::get_light_config () const
{
	assert (m_light_color != NULL);
	return m_light_color;
}

void object_t::set_id (const unsigned &id)
{
	m_id = id;
}

const unsigned &object_t::get_id () const
{
	return m_id;
}


const gmtl::Point3f &object_t::get_center () const
{
	return m_center;
}

const float &object_t::get_size () const
{
	return m_size;
}

void object_t::set_reflective (bool is_reflective)
{
	m_reflective = is_reflective;
}

const bool &object_t::is_reflective () const
{
	return m_reflective;
}

