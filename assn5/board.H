// Class    	: CMPS515
// Assignment	: 5
// Name & CLID	: Mark McKelvy (jmm0468)

#ifndef BOARD_H
#define BOARD_H

#include <gmtl/Generate.h>
#include <gmtl/EulerAngle.h>
#include "point.H"
#include "light_config.H"

using namespace gmtl;

enum rotation_type_t {XROT, YROT};

class board_t
{
public:
	board_t ();
	board_t (double size);
	board_t (double size_x, double size_y);

	light_config_t *get_light_config ();
	double &get_restitution_coeff ();
	const double &x_size () const;
	const double &y_size () const;
	const double &x_size_by_2 () const;
	const double &y_size_by_2 () const;
	const float *get_rotation_amount () const;
	const Matrix44f &get_rotation () const;

	// Update the rotation of the board
	bool update_rotation (rotation_type_t type, float amount);
	// Get 2d forces
	point_t &get_gravity ();

private:
	void init ();
	void update_rotation_matrix ();

	light_config_t *m_light_color;
	double m_restitution_coeff;
	double m_x_size;
	double m_y_size;
	double m_x_size_by_2;
	double m_y_size_by_2;
	Matrix44f m_rotation;
	float m_rotation_amt[2];

	point_t *m_gravity;
	static const float ROT_MAX = 1.0; // Maximum rotation of an axis of freedom
	static const float ROT_SCALE = 0.01; // Increment value of rotation
};

#endif
