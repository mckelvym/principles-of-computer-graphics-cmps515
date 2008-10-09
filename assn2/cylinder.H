// Class    	: CMPS515
// Assignment	: 2
// Name & CLID	: Mark McKelvy (jmm0468)

#ifndef CYLINDER_H
#define CYLINDER_H

#include <vector>
#include <cmath>

class cylinder_t
{
public:
	cylinder_t (float radius_, float height_);
	void init ();
	unsigned get_vertex_count ();
	const float *get_first_vertex () const;
	const float *get_first_color () const;

private:
	float m_radius;
	float m_height;
	float theta_increment;
	std::vector<float> m_vertices;
	std::vector<float> m_colors;
};

#endif
