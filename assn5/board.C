// Class    	: CMPS515
// Assignment	: 5
// Name & CLID	: Mark McKelvy (jmm0468)

#include <cassert>
#include "board.H"

board_t::board_t ()
{
	m_x_size = 10;
	m_y_size = 10;
	init ();
}

board_t::board_t (double size)
{
	assert (size > 0.0);
	m_x_size = size;
	m_y_size = size;
	init ();
}

board_t::board_t (double size_x, double size_y)
{
	assert (size_x > 0.0 && size_y > 0.0);
	m_x_size = size_x;
	m_y_size = size_y;
	init ();
}

void board_t::init ()
{
	m_light_color = new light_config_t ();
	m_light_color->set_light_color (LIGHT_AMBIENT, 0.05, 0.05, 0.05, 1.0);
	m_light_color->set_light_color (LIGHT_DIFFUSE, 0.6, 0.6, 0.6, 1.0);
// 	m_light_color->set_light_color (LIGHT_SPECULAR, 1.0, 1.0, 1.0, 1.0);

	m_restitution_coeff = 0.4;
	m_x_size_by_2 = m_x_size / 2.0;
	m_y_size_by_2 = m_y_size / 2.0;

	m_rotation.mState = Matrix44f::ORTHOGONAL;
	m_rotation_amt[0] = 0.0;
	m_rotation_amt[1] = 0.0;
	m_gravity = new point_t ();
}

light_config_t *board_t::get_light_config ()
{
	assert (m_light_color != NULL);
	return m_light_color;
}

double &board_t::get_restitution_coeff ()
{
	return m_restitution_coeff;
}

const double &board_t::x_size () const
{
	return m_x_size;
}

const double &board_t::y_size () const
{
	return m_y_size;
}

const double &board_t::x_size_by_2 () const
{
	return m_x_size_by_2;
}

const double &board_t::y_size_by_2 () const
{
	return m_y_size_by_2;
}

const float *board_t::get_rotation_amount () const
{
	
	return &m_rotation_amt[0];
}

const Matrix44f &board_t::get_rotation () const
{
	return m_rotation;
}

bool board_t::update_rotation (rotation_type_t type, float amount)
{
	amount *= ROT_SCALE;
	if (abs (m_rotation_amt[type]+amount) <= ROT_MAX)
	{
		m_rotation_amt[type] += amount;
		update_rotation_matrix ();
		return true;
	}
	else return false;
}

void board_t::update_rotation_matrix ()
{
	Matrix44f new_rot;
	for (int i = 1; i >= 0; i--)
	{
		EulerAngleXYZf euler_rotation;
		euler_rotation[i] = (m_rotation_amt[i]*M_PI / 180.0);
		new_rot *= make<Matrix44f>(euler_rotation);
	}
	m_rotation = new_rot;
}

point_t &board_t::get_gravity ()
{
	return *m_gravity;
}
