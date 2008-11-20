// Class    	: CMPS515
// Assignment	: 5
// Name & CLID	: Mark McKelvy (jmm0468)

#ifndef POINT_H
#define POINT_H

class point_t
{
public:
	point_t ();
	point_t (const point_t &p);
	point_t (point_t* const &p);
	point_t (double x, double y);

	const double &x () const;
	const double &y () const;
	void x (double x);
	void y (double y);

private:
	double m_x;
	double m_y;
};

#endif
