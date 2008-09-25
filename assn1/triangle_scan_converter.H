// Class    	: CMPS515
// Assignment	: 1 - Triangle Scan Conversion
// Name & CLID	: Mark McKelvy (jmm0468)

#ifndef TRIANGLE_SCAN_CONVERTER_H
#define TRIANGLE_SCAN_CONVERTER_H

#include <vector>
#include "vertex.H"

class triangle_scan_converter_t
{
public:
	triangle_scan_converter_t (unsigned width_, unsigned height_);
	void clear_buffer ();
	const unsigned char *get_buffer () const;
	unsigned get_color (const unsigned &x_, const unsigned &y_,
			    const unsigned &rgb_index_);
	unsigned get_width ();
	unsigned get_height ();
	void set_color (
		const unsigned &x_, const unsigned &y_,
		const unsigned &r_,  const unsigned &g_, const unsigned &b_);
	bool add_vertex (unsigned x_, unsigned y_);

private:
	void update_edge_values_and_x (bool is_positive_);
	void anti_alias ();
	void scan_convert ();

	unsigned m_width; 	// width of frame buffer
	unsigned m_height; 	// height of frame buffer
	unsigned char *frame_buffer; 	// simulated frame buffer
	std::vector<vertex_t> vertices; // triangle vertices
	int e[3]; 				// edge function values
	int dx[3], dy[3], dx_3[3], dy_3[3]; 	// edge function increments

	unsigned x_loc, y_loc; 	// current x,y location in the frame buffer
	unsigned r, g, b;	// current r,g,b color values
	float weight, weight_i;	// weight values for anti aliasing

	int i, j, k; 		// temp counters
};

#endif
