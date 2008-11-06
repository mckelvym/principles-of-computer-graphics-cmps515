// Class    	: CMPS515
// Assignment	: 4
// Name & CLID	: Mark McKelvy (jmm0468)

#include <cassert>
#include "cube.H"

cube_t::cube_t ()
{
	init_color ();
	m_reflective = false;
	m_size = 1;
	m_center.set (0, 0, 0);
	// AABox wants a minimum point on the box and a max point
	m_cube = new gmtl::AABoxf (*min_point (), *max_point ());
}

cube_t::cube_t (const float &x_pos_,
		const float &y_pos_,
		const float &z_pos_)
{
	init_color ();
	m_reflective = false;
	m_size = 1;
	m_center.set (x_pos_, y_pos_, z_pos_);
	m_cube = new gmtl::AABoxf (*min_point (), *max_point ());
}

cube_t::cube_t (const float &x_pos_,
		const float &y_pos_,
		const float &z_pos_,
		const float &size_)
{
	init_color ();
	m_reflective = false;
	assert (size_ >= 0.0);
	m_size = size_;
	m_center.set (x_pos_, y_pos_, z_pos_);
	m_cube = new gmtl::AABoxf (*min_point (), *max_point ());
}

cube_t::cube_t (const object_t &obj)
{
	m_reflective = obj.is_reflective ();
	m_light_color = new light_config_t (*obj.get_light_config ());
	m_size = obj.get_size ();
	m_center = obj.get_center ();
	m_cube = new gmtl::AABoxf (*min_point (), *max_point ());
}

gmtl::Point3f *cube_t::min_point ()
{
	return new gmtl::Point3f (m_center[0] - (m_size / 2.0),
				  m_center[1] - (m_size / 2.0),
				  m_center[2] - (m_size / 2.0));
}

gmtl::Point3f *cube_t::max_point ()
{
	return new gmtl::Point3f (m_center[0] + (m_size / 2.0),
				  m_center[1] + (m_size / 2.0),
				  m_center[2] + (m_size / 2.0));
}

bool cube_t::intersect (const Rayf &intersect_ray, float &hit1, float &hit2, int &num_hits)
{
	num_hits=-1;
	return gmtl::intersectAABoxRay(*m_cube, intersect_ray, hit1, hit2) &&
		hit1 > 0.0001 && hit2 > 0.0001;
}

// Rehash of my old ray tracing code to find the normal to a cube given some
// intersection point
const gmtl::Vec3f cube_t::get_normal (const gmtl::Point3f &intersection_point)
{
	gmtl::Point3f temp = m_center;
	float size_by_2 = m_size / 2.0;

	// depending on the intersection side, set the normal properly
	// some artifacts are still showing up though
	for(int param = 0; param < 3; param++){
		if((intersection_point[param] > (m_center[param] + size_by_2 - 0.001)) &&
		   (intersection_point[param] < (m_center[param] + size_by_2 + 0.001))){
			temp[param] = m_center[param] + size_by_2;
			return temp - m_center;
		}
		else if((intersection_point[param] > (m_center[param] - size_by_2 - 0.001)) &&
			(intersection_point[param] < (m_center[param] - size_by_2 + 0.001))){
			temp[param] = m_center[param] - size_by_2;
			return temp - m_center;
		}
	}
}

const gmtl::AABoxf *cube_t::get_cube () const
{
	return m_cube;
}
