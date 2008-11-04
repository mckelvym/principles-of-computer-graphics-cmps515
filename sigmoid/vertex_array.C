#include <iostream>
#include <cstdlib>
#include "vertex_array.H"
#define d2r M_PI/180.0

#include <GL/glut.h>
#include <gmtl/Vec.h>
#include <gmtl/VecOps.h>

vertex_array_t::vertex_array_t ()
{
 	srand (time (0));
}


void vertex_array_t::init ()
{
	if (m_vertices.size () != 0)
		return;
	gmtl::Vec3f N (0, 1, 0);
	gmtl::Vec3f R;

	float size = 1;
	float num_points = 10;
	glLineWidth (3);
	unsigned i = 0;
	float x = 0, old_x = 0;
	float y = 0, old_y = 0;
	float z = 0, old_z = 0;
	while (i <= num_points)
	{
// 		float u = ((float) rand () / RAND_MAX);
// 		float v = ((float) rand () / RAND_MAX);
// 		float theta = 2 * M_PI * u;
// 		float phi = acos (2 * v - 1);
// 		float x = cos (theta)*sin (phi);
// 		float y = sin (theta)*sin (phi);
// 		float z = cos (phi);
// 		m_vertices.push_back (size*x);
// 		m_vertices.push_back (size*y);
// 		m_vertices.push_back (size*z);
		float x = i*.1;
		float y = 1 / (1+exp (-10*x + 5));
		float z = 0;
		m_vertices.push_back (old_x);
		m_vertices.push_back (old_y);
		m_vertices.push_back (old_z);
		m_vertices.push_back (x);
		m_vertices.push_back (y);
		m_vertices.push_back (z);
		old_x = x;
		old_y = y;
		old_z = z;
		i++;
	}
	old_x = old_y = old_z = 0.0;
	old_x = old_y = 1.0;
	old_z = 0.0;
	m_vertices.push_back (old_x);
	m_vertices.push_back (old_y);
	m_vertices.push_back (old_z);
	m_vertices.push_back (x);
	m_vertices.push_back (y);
	m_vertices.push_back (z);

}

unsigned vertex_array_t::get_vertex_count ()
{
	return (unsigned) (m_vertices.size () / 3.0);
}

const float *vertex_array_t::get_first_vertex () const
{
	return &m_vertices[0];
}

const float *vertex_array_t::get_first_color () const
{
	return &m_colors[0];
}

