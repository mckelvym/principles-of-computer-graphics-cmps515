// Class    	: CMPS515
// Assignment	: 1 - Triangle Scan Conversion
// Name & CLID	: Mark McKelvy (jmm0468)

#ifndef VERTEX_H
#define VERTEX_H

class vertex_t
{
public:
	vertex_t ();
	vertex_t (unsigned x_, unsigned y_);
	void set (unsigned x_, unsigned y_);
	unsigned x ();
	unsigned y ();
	bool operator<(const vertex_t &v_) const;
	bool operator==(const vertex_t &v_) const;
private:
	unsigned m_x;
	unsigned m_y;
};

#endif
