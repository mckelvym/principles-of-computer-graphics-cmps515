// Class    	: CMPS515
// Assignment	: 5
// Name & CLID	: Mark McKelvy (jmm0468)

#include "point.H"

point_t::point_t ()
{
	m_x = 0.0;
	m_y = 0.0;
}

point_t::point_t (const point_t &p)
{
	m_x = p.m_x;
	m_y = p.m_y;
}

point_t::point_t (point_t* const &p)
{
	m_x = p->m_x;
	m_y = p->m_y;
}

point_t::point_t (double x, double y)
{
	m_x = x;
	m_y = y;
}

const double &point_t::x () const
{
	return m_x;
}

const double &point_t::y () const
{
	return m_y;
}

void point_t::x (double x)
{
	m_x = x;
}

void point_t::y (double y)
{
	m_y = y;
}

