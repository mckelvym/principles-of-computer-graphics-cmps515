// Class    	: CMPS515
// Assignment	: 6
// Name & CLID	: Mark McKelvy (jmm0468)

#include "camera.H"
#include <cmath>

using namespace std;

camera_t::camera_t ()
{
	m_rotation_x = -3.0;
	m_rotation_y = -15.0;
	m_position_z = 5.0;
	m_reference_x = 0.0;
	m_reference_y = 0.0;
	m_reference_z = 0.0;
}

void camera_t::update_x_rotation_by (float val_)
{
	m_rotation_x = clamp (m_rotation_x + val_);
}

void camera_t::update_y_rotation_by (float val_)
{
	m_rotation_y = clamp (m_rotation_y + val_);
}

void camera_t::update_z_position_by (float val_)
{
	m_position_z += val_;
}

void camera_t::update_x_reference_by (float val_)
{
	m_reference_x += val_;
}

void camera_t::update_y_reference_by (float val_)
{
	m_reference_y += val_;
}

void camera_t::update_z_reference_by (float val_)
{
	m_reference_z += val_;
}

void camera_t::update_move_forward_by (float val_)
{
	float z = cos (m_rotation_y * M_PI / 180.0);
	float x = sin (m_rotation_y * M_PI / 180.0);
	float length = sqrt (x*x + z*z);
	x /= length;
	z /= length;

	m_reference_x += x * val_;
	m_reference_z += z * val_;
}

void camera_t::update_move_backward_by (float val_)
{
	float z = cos (m_rotation_y * M_PI / 180.0);
	float x = sin (m_rotation_y * M_PI / 180.0);
	float length = sqrt (x*x + z*z);
	x /= length;
	z /= length;

	m_reference_x -= x * val_;
	m_reference_z -= z * val_;
}

void camera_t::update_move_left_by (float val_)
{
	float z = cos ((m_rotation_y+90) * M_PI / 180.0);
	float x = sin ((m_rotation_y+90) * M_PI / 180.0);
	float length = sqrt (x*x + z*z);
	x /= length;
	z /= length;

	m_reference_x += x * val_;
	m_reference_z += z * val_;
}

void camera_t::update_move_right_by (float val_)
{
	float z = cos ((m_rotation_y-90) * M_PI / 180.0);
	float x = sin ((m_rotation_y-90) * M_PI / 180.0);
	float length = sqrt (x*x + z*z);
	x /= length;
	z /= length;

	m_reference_x += x * val_;
	m_reference_z += z * val_;
}

float camera_t::get_x_rotation ()
{
	return m_rotation_x;
}

float camera_t::get_y_rotation ()
{
	return m_rotation_y;
}

float camera_t::get_z_position ()
{
	return m_position_z;
}

float camera_t::get_x_reference ()
{
	return m_reference_x;
}

float camera_t::get_y_reference ()
{
	return m_reference_y;
}

float camera_t::get_z_reference ()
{
	return m_reference_z;
}

// Assumes -540 <= val <= 540
float camera_t::clamp (float val)
{
	if (val > 180.0)
		return -(360.0 - val);
	if (val < -180.0)
		return (360.0 + val);
	return val;
}
