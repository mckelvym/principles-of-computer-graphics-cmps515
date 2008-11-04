#ifndef VA_H
#define VA_H

#include <vector>
#include <cmath>

class vertex_array_t
{
public:
	vertex_array_t ();
	void init ();
	unsigned get_vertex_count ();
	const float *get_first_vertex () const;
	const float *get_first_color () const;

private:
	std::vector<float> m_vertices;
	std::vector<float> m_colors;
};

#endif
