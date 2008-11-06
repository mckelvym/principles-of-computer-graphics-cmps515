// Class    	: CMPS515
// Assignment	: 4
// Name & CLID	: Mark McKelvy (jmm0468)

#include <cassert>
#include "object_collector.H"

object_collector_t::object_collector_t ()
{
	m_id_count = 0;
}

const unsigned &object_collector_t::size () const
{
	return m_id_count;
}

// access an element in the array
object_t &object_collector_t::operator[](const unsigned i)
{
	if (i < m_sphere_array.size ())
		return m_sphere_array[i];
	else
		return m_cube_array[i-m_sphere_array.size ()];
}

// add a new sphere, id not necessarily the same as index number
unsigned object_collector_t::push_back (sphere_t &obj)
{
	obj.set_id (++m_id_count);
	m_sphere_array.push_back (obj);
	return m_id_count;
}

// add a new cube, id not necessarily the same as index number
unsigned object_collector_t::push_back (cube_t &obj)
{
	obj.set_id (++m_id_count);
	m_cube_array.push_back (obj);
	return m_id_count;
}

// add a new object and generate the required type, 
// id not necessarily the same as index number
unsigned object_collector_t::push_back (object_t &obj, object_type_t type)
{
	if (type == SPHERE_OBJ)
	{
		sphere_t sphere (obj);
		return push_back (sphere);
	}
	else if (type == CUBE_OBJ)
	{
		cube_t cube (obj);
		return push_back (cube);
	}
	return 0;
}

// call the right intersection routine
bool object_collector_t::intersect (const unsigned &obj_index, const Rayf &intersect_ray,
				    float &hit1, float &hit2, int &num_hits)
{
	if (obj_index < m_sphere_array.size ())
		return m_sphere_array[obj_index].intersect (
			intersect_ray, hit1, hit2, num_hits);
	else
		return m_cube_array[obj_index - m_sphere_array.size ()].intersect (
			intersect_ray, hit1, hit2, num_hits);
}

// call the right normal generation routine
const Vec3f object_collector_t::get_normal (const unsigned &obj_index,
					    const gmtl::Point3f &intersection_point)
{
	if (obj_index < m_sphere_array.size ())
		return m_sphere_array[obj_index].get_normal (intersection_point);
	else
		return m_cube_array[obj_index - m_sphere_array.size ()].get_normal (
			intersection_point);
}
