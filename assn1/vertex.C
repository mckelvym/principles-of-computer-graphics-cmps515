// Class    	: CMPS515
// Assignment	: 1 - Triangle Scan Conversion
// Name & CLID	: Mark McKelvy (jmm0468)

#include "vertex.H"

vertex_t::vertex_t ()
{
	m_x = 0;
	m_y = 0;
}

vertex_t::vertex_t (unsigned x_, unsigned y_)
{
	m_x = x_;
	m_y = y_;
}

void vertex_t::set (unsigned x_, unsigned y_)
{
	m_x = x_;
	m_y = y_;
}

unsigned vertex_t::x ()
{
	return m_x;
}

unsigned vertex_t::y ()
{
	return m_y;
}

bool vertex_t::operator<(const vertex_t &v_) const
{
	if (m_y < v_.m_y ||
	    m_y == v_.m_y && m_x < v_.m_x)
		return true;
	else return false;
}

bool vertex_t::operator==(const vertex_t &v_) const
{
	return (m_x == v_.m_x && m_y == v_.m_y);
}

