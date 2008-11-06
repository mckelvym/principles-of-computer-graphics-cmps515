// Class    	: CMPS515
// Assignment	: 4
// Name & CLID	: Mark McKelvy (jmm0468)

#include <cassert>
#include "sphere.H"

sphere_t::sphere_t ()
{
	init_color ();
	m_reflective = false;
	m_size = 1;
	m_center.set (0, 0, 0);
	m_sphere = new gmtl::Spheref (m_center, m_size);
}

sphere_t::sphere_t (const float &x_pos_,
		    const float &y_pos_,
		    const float &z_pos_)
{
	init_color ();
	m_reflective = false;
	m_size = 1;
	m_center.set (x_pos_, y_pos_, z_pos_);
	m_sphere = new gmtl::Spheref (m_center, m_size);
}

sphere_t::sphere_t (const float &x_pos_,
		    const float &y_pos_,
		    const float &z_pos_,
		    const float &size_)
{
	init_color ();
	m_reflective = false;
	assert (size_ >= 0.0);
	m_size = size_;
	m_center.set (x_pos_, y_pos_, z_pos_);
	m_sphere = new gmtl::Spheref (m_center, m_size);
}

sphere_t::sphere_t (const object_t &obj)
{
	m_reflective = obj.is_reflective ();
	m_light_color = new light_config_t (*obj.get_light_config ());
	m_size = obj.get_size ();
	m_center = obj.get_center ();
	m_sphere = new gmtl::Spheref (m_center, m_size);
}

bool sphere_t::intersect (const Rayf &intersect_ray, float &hit1, float &hit2, int &num_hits)
{
	return gmtl::intersect(*m_sphere, intersect_ray, num_hits, hit1, hit2) &&
		num_hits > 0;
}

const gmtl::Vec3f sphere_t::get_normal (const gmtl::Point3f &intersection_point)
{
	return (intersection_point - m_center) / m_size;
}

const gmtl::Spheref *sphere_t::get_sphere () const
{
	return m_sphere;
}
