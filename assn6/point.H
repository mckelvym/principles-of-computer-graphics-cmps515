// Class    	: CMPS515
// Assignment	: 6
// Name & CLID	: Mark McKelvy (jmm0468)

#ifndef POINT_H
#define POINT_H

class point_t
{
public:
	point_t ();
	point_t (const point_t &p);
	point_t (point_t* const &p);
	point_t (double x, double y, double z);

	const double &x () const;
	const double &y () const;
	const double &z () const;
	void set (double x, double y, double z);
	void x (double x);
	void y (double y);
	void z (double z);

private:
	double m_x;
	double m_y;
	double m_z;
};

#endif
