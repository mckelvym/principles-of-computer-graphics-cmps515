// Class    	: CMPS515
// Assignment	: 4
// Name & CLID	: Mark McKelvy (jmm0468)

#include <iostream>
#include "frame_buffer.H"


frame_buffer_t::frame_buffer_t (unsigned width_, unsigned height_)
{
	m_width = width_;
	m_height = height_;
	frame_buffer = new unsigned char[m_width * m_height * 3];
	clear_buffer ();
}


// Clear the simulated frame buffer by setting all pixels to black
void frame_buffer_t::clear_buffer ()
{
	for (unsigned i = 0; i < (m_width * m_height * 3); i++)
		frame_buffer[i] = 0;
}

// Get the width dimension of the frame buffer
const unsigned &frame_buffer_t::get_width () const
{
	return m_width;
}


// Get the height dimension of the frame buffer
const unsigned &frame_buffer_t::get_height () const
{
	return m_height;
}

// Get the frame buffer for drawing.
const unsigned char *frame_buffer_t::get_buffer () const
{
	return frame_buffer;
}

// Get the frame buffer color (r || g || b) at a certain x,y coordinate
unsigned frame_buffer_t::get_color (
	const unsigned &x_, const unsigned &y_, color_index_t index_) const
{
        if (y_ < m_height && x_ < m_width)
		return frame_buffer[y_*m_width*3 + x_*3 + index_];
}


// Set the frame buffer color (r, g, and b) at x,y coordinate
void frame_buffer_t::set_color (
	const unsigned &x_, const unsigned &y_,
	const unsigned &r_,  const unsigned &g_,  const unsigned &b_)
{
	if (y_ < m_height && x_ < m_width &&
	    r_ <= 255 && g_ <= 255 && b_ <= 255)
	{
		frame_buffer[y_*m_width*3 + x_*3 + 0] = r_;
		frame_buffer[y_*m_width*3 + x_*3 + 1] = g_;
		frame_buffer[y_*m_width*3 + x_*3 + 2] = b_;
	}
}

void frame_buffer_t::set_color (
	const unsigned &x_, const unsigned &y_,
	const unsigned &val_,  color_index_t index_)
{
	if (y_ < m_height && x_ < m_width &&
	    val_ <= 255)
	{
		frame_buffer[y_*m_width*3 + x_*3 + index_] = val_;
	}
}
