#ifndef CONFIG_H
#define CONFIG_H

#include <vector>
#include <GL/glut.h>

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

	void enable_fast_move (float amount_);
	void disable_fast_move ();
	const float &fast_move_amount ();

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
	float m_fast_move;
};

#endif
