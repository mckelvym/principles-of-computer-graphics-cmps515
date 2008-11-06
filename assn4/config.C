// Class    	: CMPS515
// Assignment	: 4
// Name & CLID	: Mark McKelvy (jmm0468)

#include <cassert>
#include "config.H"

config_t::config_t ()
{
	m_window_width = m_window_height = 500;
	m_window_dimension_ratio =
		(float) m_window_width / (float) m_window_height;
	m_perspective_param.push_back (-0.05); // left
	m_perspective_param.push_back (0.05); // right
	m_perspective_param.push_back (-0.05); // bottom
	m_perspective_param.push_back (0.05); // top
	m_perspective_param.push_back (0.1); // near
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
	m_perspective_param[elem_] = val_;
}

const float &config_t::get_perspective_value (perspective_elem_t elem_)
{
	assert (elem_ <= NEAR_PER);
	return m_perspective_param[elem_];
}

void config_t::set_camera_compose_matrix (gmtl::Matrix44f cam)
{
	// go ahead and generate other matrices that may be needed
	// this is usually done only once during startup
	m_camera_compose_matrix = cam;
	m_inverse_camera_compose_matrix = cam;
	m_inverse_camera_compose_matrix.mState = 3;
	m_inverse_camera_compose_matrix =
		gmtl::invert (m_inverse_camera_compose_matrix);
	for (unsigned i = 0; i <= 2; i++)
	{
		m_camera_position[i] =
			m_camera_compose_matrix[i][3];
		for (unsigned j = 0; j <= 2; j++)
			m_camera_rotation_matrix[i][j] =
				m_camera_compose_matrix[i][j];
	}
}

const gmtl::Matrix44f &config_t::get_camera_compose_matrix () const
{
	return m_camera_compose_matrix;
}

const gmtl::Matrix44f &config_t::get_inverse_camera_compose_matrix () const
{
	return m_inverse_camera_compose_matrix;
}

const gmtl::Matrix44f &config_t::get_camera_rotation_matrix () const
{
	return m_camera_rotation_matrix;
}

const gmtl::Point3f &config_t::get_camera_position () const
{
	return m_camera_position;
}
