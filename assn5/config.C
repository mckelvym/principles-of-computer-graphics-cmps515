// Class    	: CMPS515
// Assignment	: 5
// Name & CLID	: Mark McKelvy (jmm0468)

#include <cassert>
#include <cmath>
#include "config.H"

#define D2R (M_PI / 180.0)

config_t::config_t ()
{
	m_window_width = m_window_height = 500;
	m_window_dimension_ratio =
		(float) m_window_width / (float) m_window_height;
	m_perspective_left = m_perspective_bottom = -0.05;
	m_perspective_right = m_perspective_top = 0.05;
	m_perspective_near = 0.1;
	m_perspective_far = 500.0;
	m_x_mouse_ref = m_y_mouse_ref = 0;

	m_sim_paused = false;
	m_draw_axes = false;
	m_draw_rotation_info = true;
	m_time_delta = 0.3;
	m_gravity[2] = -9.81;
	m_wind.y (-0.001);
	m_mouse_rotates_board = true;
	m_bounce_coefficient = 0.8;
	m_light_position[0] = 0.0;
	m_light_position[1] = 0.0;
	m_light_position[2] = 30.0;
	m_light_position[3] = 1.0;
	m_light_radius = 12.0;
	m_light_angle_inc = 0.5 * D2R;
	m_light_angle = 0;
}

bool config_t::set_window_dimensions (unsigned width_, unsigned height_)
{
	if (width_ == 0 || height_ == 0)
		return false;
	m_window_width = width_;
	m_window_height = height_;
	m_window_dimension_ratio =
		(float) m_window_width / (float) m_window_height;
	return true;
}

const unsigned &config_t::get_window_width ()
{
	return m_window_width;
}

const unsigned &config_t::get_window_height ()
{
	return m_window_height;
}

const float &config_t::get_window_dimension_ratio ()
{
	return m_window_dimension_ratio;
}

void config_t::set_perspective_value (perspective_elem_t elem_, float val_)
{
	switch (elem_)
	{
	case LEFT_PER:
		m_perspective_left = val_;
		break;
	case RIGHT_PER:
		m_perspective_right = val_;
		break;
	case BOTTOM_PER:
		m_perspective_bottom = val_;
		break;
	case TOP_PER:
		m_perspective_top = val_;
		break;
	case NEAR_PER:
		m_perspective_near = val_;
		break;
	case FAR_PER:
		m_perspective_far = val_;
		break;
	}
}

const float &config_t::get_perspective_value (perspective_elem_t elem_)
{
	switch (elem_)
	{
	case LEFT_PER:
		return m_perspective_left;
	case RIGHT_PER:
		return m_perspective_right;
	case BOTTOM_PER:
		return m_perspective_bottom;
	case TOP_PER:
		return m_perspective_top;
	case NEAR_PER:
		return m_perspective_near;
	case FAR_PER:
		return m_perspective_far;
	}
	assert (elem_ > FAR_PER);
}

void config_t::set_mouse_ref (int x_loc_, int y_loc_)
{
	m_x_mouse_ref = x_loc_;
	m_y_mouse_ref = y_loc_;
}

const int &config_t::get_mouse_x_ref ()
{
	return m_x_mouse_ref;
}

const int &config_t::get_mouse_y_ref ()
{
	return m_y_mouse_ref;
}
