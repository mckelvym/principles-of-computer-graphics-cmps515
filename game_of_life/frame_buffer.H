#ifndef FRAME_BUFFER_H
#define FRAME_BUFFER_H

#include <vector>

class frame_buffer_t
{
public:
	frame_buffer_t (unsigned width_, unsigned height_);
	void clear_buffer ();
	const unsigned char *get_buffer () const;
	unsigned get_color (const unsigned &x_, const unsigned &y_,
			    const unsigned &rgb_index_);
	unsigned get_width ();
	unsigned get_height ();
	void set_color (
		const unsigned &x_, const unsigned &y_,
		const unsigned &r_,  const unsigned &g_, const unsigned &b_);

private:
	unsigned m_width; 	// width of frame buffer
	unsigned m_height; 	// height of frame buffer
	unsigned char *frame_buffer; 	// simulated frame buffer

	int i; // tmp counter
};

#endif
