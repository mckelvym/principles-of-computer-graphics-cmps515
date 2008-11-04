#include <iostream>
#include <cstdlib>
#include "vertex_array.H"
#define d2r M_PI/180.0

vertex_array_t::vertex_array_t ()
{
 	srand (time (0));
}


void vertex_array_t::init ()
{
	if (m_vertices.size () != 0)
		return;
	float size = 1;
	float num_points = 10000;

	unsigned i = 0;
	while (i < num_points)
	{
		// http://mathworld.wolfram.com/SpherePointPicking.html
		// http://mathworld.wolfram.com/SphericalCoordinates.html
		float u = ((float) rand () / RAND_MAX);
		float v = ((float) rand () / RAND_MAX);
		float theta = 2 * M_PI * u;
		float phi = acos (2 * v - 1);
		float x = cos (theta)*sin (phi);
		float y = sin (theta)*sin (phi);
		float z = cos (phi);
		m_vertices.push_back (size*x);
		m_vertices.push_back (size*y);
		m_vertices.push_back (size*z);

		i++;
	}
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

