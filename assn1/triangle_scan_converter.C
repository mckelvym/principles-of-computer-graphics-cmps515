// Class    	: CMPS515
// Assignment	: 1 - Triangle Scan Conversion
// Name & CLID	: Mark McKelvy (jmm0468)

#include <cstdlib>
#include <iostream>
#include <algorithm>
#include "triangle_scan_converter.H"


triangle_scan_converter_t::triangle_scan_converter_t (unsigned width_, unsigned height_)
{
	m_width = width_;
	m_height = height_;
	frame_buffer = new unsigned char[m_width * m_height * 3];
	clear_buffer ();
}


// Clear the simulated frame buffer by setting all pixels to black
void triangle_scan_converter_t::clear_buffer ()
{
	for (i = 0; i < (m_width * m_height * 3); i++)
		frame_buffer[i] = 0;
}


// Get the frame buffer for drawing.
const unsigned char *triangle_scan_converter_t::get_buffer () const
{
	return frame_buffer;
}


// Get the width dimension of the frame buffer
unsigned triangle_scan_converter_t::get_width ()
{
	return m_width;
}


// Get the height dimension of the frame buffer
unsigned triangle_scan_converter_t::get_height ()
{
	return m_height;
}


// Get the frame buffer color (r || g || b) at a certain x,y coordinate
unsigned triangle_scan_converter_t::get_color (
	const unsigned &x_, const unsigned &y_, const unsigned &rgb_index_)
{
        if (y_ < m_height && x_ < m_width && rgb_index_ <= 2)
		return frame_buffer[y_*m_width*3 + x_*3 + rgb_index_];
}


// Set the frame buffer color (r, g, and b) at x,y coordinate
void triangle_scan_converter_t::set_color (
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


// Add a new vertex for the triangle. Returns true if it performed scan
// conversion after adding this vertex, false otherwise
bool triangle_scan_converter_t::add_vertex (unsigned x_, unsigned y_)
{
	y_ = m_height - y_;
	vertex_t vertex (x_, y_);
	vertices.push_back (vertex);
	if (vertices.size () == 3)
	{
		std::sort (vertices.begin (), vertices.end ());
		scan_convert ();
		vertices.clear ();
		return true;
	}
	else return false;
}


// When drawing horizontally, this function is used to update x and the edge
// function values
void triangle_scan_converter_t::update_edge_values_and_x (bool is_positive_)
{
	if (is_positive_) // moving to the right
	{
		x_loc++;
		for (i = 0; i <= 2; i++)
			e[i] += dy_3[i];
	}
	else // moving to the left
	{
		x_loc--;
		for (i = 0; i <= 2; i++)
			e[i] -= dy_3[i];
	}
}


// Perform anti alias drawing.
// Check all edge functions in neighboring regions in higher res
// to see if they fall inside or outside triangle. Take the average
// of the cells for a percetage to color, but don't forget the value
// that is already in the frame buffer.
void triangle_scan_converter_t::anti_alias ()
{
	weight = 0.0;
	bool inside;

	for (i = -1; i <= 1; i++)
	{
		for (j = -1; j <= 1; j++)
		{
			inside = true;
			for (k = 0; k <= 2; k++)
				if (e[k] + i*dy[k] + j*dx[k] < 0)
					inside = false;
			if (inside)
				weight++;
		}
	}

	weight /= 9.0;
	weight_i = 1.0 - weight;

	// color based on weight and color already in cell.
	set_color (x_loc, y_loc,
	       (unsigned)(r*weight + get_color (x_loc,y_loc,0)*weight_i),
	       (unsigned)(g*weight + get_color (x_loc,y_loc,1)*weight_i),
	       (unsigned)(b*weight + get_color (x_loc,y_loc,2)*weight_i));
}

void triangle_scan_converter_t::scan_convert ()
{
	unsigned tmp_x;
	bool reached_edge; // keep track if we've reached an edge
	bool inside_triangle; // keep track if position is in triangle
	unsigned min_y = vertices[0].y (), max_y = vertices[2].y ();
	bool done;

	// current triangle color
	r = (unsigned)(rand ()%255);
	g = (unsigned)(rand ()%255);
	b = (unsigned)(rand ()%255);

	// initial edge function values
	x_loc = vertices[0].x ();
	y_loc = vertices[0].y ();
	for (i = 0; i <= 2; i++)
	{
		// fine grained deltas
		dx[i] = (vertices[(i+1)%3].x () - vertices[i].x ());
		dy[i] = (vertices[(i+1)%3].y () - vertices[i].y ());
		// increment between pixels
		dx_3[i] = 3*dx[i];
		dy_3[i] = 3*dy[i];
		// edge function values
		e[i] = ((x_loc - vertices[i].x ())*(dy_3[i]) -
			(y_loc - vertices[i].y ())*(dx_3[i]));
	}

	// if the triangle has a counter clockwise winding, reverse edge
	// function values and increments
	if (e[0] <= 0 && e[1] <= 0 && e[2] <= 0)
	{
		for (i = 0; i <= 2; i++)
		{
			dx[i] = -dx[i];
			dy[i] = -dy[i];
			dx_3[i] = -dx_3[i];
			dy_3[i] = -dy_3[i];
			e[i] = -e[i];
		}
	}

	// --------------------------------------------------
	// The code below does the following: Use the lowest vertex as a
	// centerline (x-coord), and check to the right if we are inside the
	// triangle draw until we reach the edge, or if we are not inside the
	// triangle, move toward the triangle (if applicable) and begin drawing
	// Supersampling is done near the edges of the traingle based on
	// checking the edge functions
	// --------------------------------------------------

	// loop from lowest (y) vertex to highest vertex
	for (y_loc = min_y; y_loc <= max_y; y_loc++)
	{
		int tmp_e[3] = {e[0], e[1], e[2]}; // save edge function values
		tmp_x = x_loc; // save centerline
		reached_edge = false;
		done = false;
		// begin searching right of centerline
		while (!done)
		{
			// check if near an edge for supersampling
			if ((abs (e[0])-abs (dy_3[0]) <= 0 ||
			     abs (e[1])-abs (dy_3[1]) <= 0 ||
			     abs (e[2])-abs (dy_3[2]) <= 0) &&
			    ((e[0]+dy_3[0] >= 0 &&
			      e[1]+dy_3[1] >= 0 &&
			      e[2]+dy_3[2] >= 0) ||
			     (e[0]-dy_3[0] >= 0 &&
			      e[1]-dy_3[1] >= 0 &&
			      e[2]-dy_3[2] >= 0)) &&
			    x_loc < m_width)
			{
				// anti-alias for 2 consecutive x values
				for (i = 1; i <= 2; i++)
				{
					anti_alias ();
					update_edge_values_and_x (true);
				}
				if (!reached_edge) // we've reached an edge
					reached_edge = true;
			}
			// regular drawing, just fill in frame buffer
			else if (e[0] >= 0 && e[1] >= 0 && e[2] >= 0)
			{
				set_color (x_loc, y_loc, r, g, b);
				if (!reached_edge) // we've reached an edge
					reached_edge = true;
				update_edge_values_and_x (true);
			}
			// if we haven't reached an edge, we may need to search
			// for one
			else if (!reached_edge)
			{
				// higher than second vertex and beyond third
				// vertex or beyond second and third vertices
				if ((y_loc > vertices[1].y () && x_loc > vertices[2].x ()) ||
				    (x_loc > vertices[1].x () && x_loc > vertices[2].x ()))
					done = true;
				else // otherwise keep searching
					update_edge_values_and_x (true);
			}
			// didn't satisfy any above conditions: falling in or
			// near triangle or needing to search for edge
			else
				done = true;
		}

		// restore edge function values from centerline
		for (i = 0; i <= 2; i++)
			e[i] = tmp_e[i];
		// restore centerline location
		x_loc = tmp_x;
		reached_edge = false;
		done = false;
		// begin search left of centerline
		while (!done)
		{
			if ((abs (e[0])-abs (dy_3[0]) <= 0 ||
			     abs (e[1])-abs (dy_3[1]) <= 0 ||
			     abs (e[2])-abs (dy_3[2]) <= 0) &&
			    ((e[0]+dy_3[0] >= 0 &&
			      e[1]+dy_3[1] >= 0 &&
			      e[2]+dy_3[2] >= 0) ||
			     (e[0]-dy_3[0] >= 0 &&
			      e[1]-dy_3[1] >= 0 &&
			      e[2]-dy_3[2] >= 0)) &&
			    x_loc >= 0)
			{
				for (i = 1; i <= 2; i++)
				{
					anti_alias ();
					update_edge_values_and_x (false);
				}
				if (!reached_edge) // we've reached an edge
					reached_edge = true;
			}
			else if (e[0] >= 0 && e[1] >= 0 && e[2] >= 0)
			{
				set_color (x_loc, y_loc, r, g, b);
				if (!reached_edge) // we've reached an edge
					reached_edge = true;
				update_edge_values_and_x (false);
			}
			else if (!reached_edge)
			{
				// higher than second vertex and less than third
				// vertex or less than second and third vertices
				if ((y_loc > vertices[1].y () && x_loc < vertices[2].x ()) ||
				    (x_loc < vertices[1].x () && x_loc < vertices[2].x ()))
					done = true;
				else
					update_edge_values_and_x (false);
			}
			else
				done = true;
		}

		// update edge function values from saved centerline x coord and
		// for y+1 coord
		for (i = 0; i <= 2; i++)
			e[i] = tmp_e[i] - dx_3[i];
		// restore centerline position
		x_loc = tmp_x;
	}
}
