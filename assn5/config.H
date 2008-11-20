// Class    	: CMPS515
// Assignment	: 5
// Name & CLID	: Mark McKelvy (jmm0468)

#ifndef CONFIG_H
#define CONFIG_H

#include <vector>
#include <GL/glut.h>
#include <gmtl/Vec.h>
#include "point.H"

using namespace gmtl;

enum perspective_elem_t {LEFT_PER, RIGHT_PER, BOTTOM_PER, TOP_PER, NEAR_PER, FAR_PER};

class config_t
{
public:
	config_t ();

	bool set_window_dimensions (unsigned width_, unsigned height_);
	const unsigned &get_window_width ();
	const unsigned &get_window_height ();
	const float &get_window_dimension_ratio ();

	void set_perspective_value (perspective_elem_t elem_, float val_);
	const float &get_perspective_value (perspective_elem_t elem_);

	void set_mouse_ref (int x_loc_, int y_loc_);
	const int &get_mouse_x_ref ();
	const int &get_mouse_y_ref ();

	bool m_sim_paused; // is simulation 'paused'...better to set timestep to 0
	bool m_draw_axes;  // draw coordinate axes
	bool m_draw_rotation_info; // print rotation values to screen

	// light position, it moves in a circle
	float m_light_position[4];
	float m_light_angle;
	float m_light_angle_inc;
	float m_light_radius;

	bool m_mouse_rotates_board; // toggle camera, or tilt board
	float m_time_delta;	    // time step
	Vec3f m_gravity;	    // world gravity
	point_t m_wind;		    // wind, or drag vector
	float m_bounce_coefficient; // global bounce

private:
	unsigned m_window_width, m_window_height;
	float m_window_dimension_ratio;

	float m_perspective_left,
		m_perspective_right,
		m_perspective_bottom,
		m_perspective_top,
		m_perspective_near,
		m_perspective_far;

	int m_x_mouse_ref, m_y_mouse_ref;
};

#endif
