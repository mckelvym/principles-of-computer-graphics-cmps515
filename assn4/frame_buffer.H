// Class    	: CMPS515
// Assignment	: 4
// Name & CLID	: Mark McKelvy (jmm0468)

#ifndef FRAME_BUFFER_H
#define FRAME_BUFFER_H

enum color_index_t {RED, GREEN, BLUE};

class frame_buffer_t
{
public:
	frame_buffer_t (unsigned width_, unsigned height_);
	void clear_buffer ();
	const unsigned &get_width () const;
	const unsigned &get_height () const;
	const unsigned char *get_buffer () const;
	unsigned get_color (const unsigned &x_, const unsigned &y_,
			    color_index_t index_) const;
	void set_color (
		const unsigned &x_, const unsigned &y_,
		const unsigned &r_,  const unsigned &g_, const unsigned &b_);
	void set_color (
		const unsigned &x_, const unsigned &y_,
		const unsigned &val_,  color_index_t index_);

private:
	unsigned m_width; 	// width of frame buffer
	unsigned m_height; 	// height of frame buffer
	unsigned char *frame_buffer; 	// simulated frame buffer
};

#endif
