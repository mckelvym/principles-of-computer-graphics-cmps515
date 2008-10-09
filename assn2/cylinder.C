// Class    	: CMPS515
// Assignment	: 2
// Name & CLID	: Mark McKelvy (jmm0468)

#include "cylinder.H"
#define d2r M_PI/180.0


cylinder_t::cylinder_t (float radius_, float height_)
{
	m_radius = m_height = 1.0;
	if (radius_ > 0.0)
		m_radius = radius_;
	if (height_ > 0.0)
		m_height = height_;
	m_height = height_;
	theta_increment = 0.5;
}


void cylinder_t::init ()
{
	if (m_vertices.size () != 0)
		return;
	float x = m_radius;
	float y = 0.0;
	float theta = 0.0;
	float height = m_height / 2.0;
	unsigned i;
	while (theta <= 360.0)
	{
		x = m_radius*cos (theta*d2r);
		y = m_radius*sin (theta*d2r);

		m_vertices.push_back (x);
		m_vertices.push_back (height);
		m_vertices.push_back (y);

		m_vertices.push_back (x);
		m_vertices.push_back (-height);
		m_vertices.push_back (y);

		if (theta >= 180.0)
		{
			for (i = 0; i < 6; i++)
				m_colors.push_back ((360.0 - theta) / 360.0);
		}
		else
		{
			for (i = 0; i < 6; i++)
				m_colors.push_back ((theta) / 360.0);
		}
		theta += theta_increment;
	}
}

unsigned cylinder_t::get_vertex_count ()
{
	return (unsigned) (m_vertices.size () / 3.0);
}

const float *cylinder_t::get_first_vertex () const
{
	return &m_vertices[0];
}

const float *cylinder_t::get_first_color () const
{
	return &m_colors[0];
}

