// Class    	: CMPS515
// Assignment	: 3
// Name & CLID	: Mark McKelvy (jmm0468)

#include <cassert>
#include "cylinder.H"
#define d2r M_PI/180.0


cylinder_t::cylinder_t (float radius_, float height_)
{
	m_radius = m_height = 1.0;
	if (radius_ > 0.0)
		m_radius = radius_;
	if (height_ > 0.0)
		m_height = height_;
	theta_increment = 0.5;
}

void cylinder_t::init ()
{
	if (m_body_vertices.size () != 0)
		return;
	float x = m_radius, x_norm;
	float y = 0.0, y_norm;
	float theta = 0.0, theta_ratio;
	float length;
	unsigned i;

	if (!m_orientation_angle_axis)
		m_orientation_angle_axis = new float[4];
	if (!m_light_color)
		m_light_color = new light_config_t ();
	m_light_color->set_light_color (LIGHT_AMBIENT, 0.0, 0.0, 0.05, 1.0);
	m_light_color->set_light_color (LIGHT_DIFFUSE, 0.0, 0.0, 0.6, 1.0);
	m_light_color->set_light_color (LIGHT_SPECULAR, 1.0, 1.0, 1.0, 1.0);

	for (i = 0; i <= 2; i++)
	{
		m_rotation_limits[i] = 60.0;
		m_rotation_totals[i] = 0.0;
		m_top_vertices.push_back (0.0);
		m_bottom_vertices.push_back (0.0);
		m_top_normals.push_back (0.0);
		m_bottom_normals.push_back (0.0);
	}
	m_top_vertices[1] = m_height;
	m_top_normals[1] = 1.0;
	m_bottom_normals[1] = -1.0;

	while (theta <= 360.0)
	{
		theta_ratio = theta / 360.0;
		x = m_radius*cos (theta*d2r);
		y = m_radius*sin (theta*d2r);
		x_norm = x;
		y_norm = y;

// 		x_norm = (x_norm + x) / 2.0;
// 		y_norm = (y_norm + y) / 2.0;
		length = std::sqrt (x_norm*x_norm + y_norm*y_norm);
		x_norm = x_norm / length;
		y_norm = y_norm / length;

		m_body_vertices.push_back (x);
		m_body_vertices.push_back (0.0);
		m_body_vertices.push_back (y);
		m_body_vertices.push_back (x);
		m_body_vertices.push_back (m_height);
		m_body_vertices.push_back (y);
		m_body_normals.push_back (x_norm);
		m_body_normals.push_back (0.0);
		m_body_normals.push_back (y_norm);
		m_body_normals.push_back (x_norm);
		m_body_normals.push_back (0.0);
		m_body_normals.push_back (y_norm);
		m_body_texture_vertices.push_back (theta_ratio);
		m_body_texture_vertices.push_back (0.0);
		m_body_texture_vertices.push_back (theta_ratio);
		m_body_texture_vertices.push_back (1.0);

		m_top_vertices.push_back (x);
		m_top_vertices.push_back (m_height);
		m_top_vertices.push_back (y);
		m_top_normals.push_back (0.0);
		m_top_normals.push_back (1.0);
		m_top_normals.push_back (0.0);

		m_bottom_vertices.push_back (x);
		m_bottom_vertices.push_back (0.0);
		m_bottom_vertices.push_back (y);
		m_bottom_normals.push_back (0.0);
		m_bottom_normals.push_back (-1.0);
		m_bottom_normals.push_back (0.0);

		theta += theta_increment;
	}
}

const float &cylinder_t::get_radius () const
{
	return m_radius;
}

const float &cylinder_t::get_height () const
{
	return m_height;
}

unsigned cylinder_t::get_body_vertex_count () const
{
	return (unsigned) (m_body_vertices.size () / 3.0);
}

unsigned cylinder_t::get_top_vertex_count () const
{
	return (unsigned) (m_top_vertices.size () / 3.0);
}

unsigned cylinder_t::get_bottom_vertex_count () const
{
	return (unsigned) (m_bottom_vertices.size () / 3.0);
}

const float *cylinder_t::get_first_body_vertex () const
{
	return &m_body_vertices[0];
}

const float *cylinder_t::get_first_top_vertex () const
{
	return &m_top_vertices[0];
}

const float *cylinder_t::get_first_bottom_vertex () const
{
	return &m_bottom_vertices[0];
}

const float *cylinder_t::get_first_body_normal () const
{
	return &m_body_normals[0];
}

const float *cylinder_t::get_first_top_normal () const
{
	return &m_top_normals[0];
}

const float *cylinder_t::get_first_bottom_normal () const
{
	return &m_bottom_normals[0];
}

const float *cylinder_t::get_first_body_texture_vertex () const
{
	return &m_body_texture_vertices[0];
}

light_config_t *cylinder_t::get_light_config ()
{
	assert (m_light_color != NULL);
	return m_light_color;
}

light_config_t *cylinder_t::get_light_config () const
{
	assert (m_light_color != NULL);
	return m_light_color;
}

void cylinder_t::set_rotation_limit (float angle_deg_, axis_t axis_)
{
	m_rotation_limits[axis_] = angle_deg_;
}


void cylinder_t::add_rotation (float angle_deg_, axis_t axis_)
{
	if (std::fabs (m_rotation_totals[axis_] + angle_deg_) >
	    m_rotation_limits[axis_])
		return;
	else
		m_rotation_totals[axis_] += angle_deg_;

	gmtl::Quatf quat;
	float theta = angle_deg_*M_PI / 180.0;
	float cos = std::cos (theta / 2);
	float sin = std::sin (theta / 2);

	quat[axis_] = sin;
	quat[3] = cos;

	m_orientation *= quat;
}

const float *cylinder_t::get_angle_axis_rotation ()
{
	float t;
	if (std::fabs (m_orientation[3]) <= 1.0)
	{
		t = std::sqrt (1 - m_orientation[3] * m_orientation[3]);
		m_orientation_angle_axis[0] = (2 * std::acos (m_orientation[3]))*(180.0 / M_PI);
		m_orientation_angle_axis[1] = m_orientation[0] / t;
		m_orientation_angle_axis[2] = m_orientation[1] / t;
		m_orientation_angle_axis[3] = m_orientation[2] / t;
	}
	else
		for (unsigned i = 0; i <= 3; i++)
			m_orientation_angle_axis[i] = 0.0;
	return m_orientation_angle_axis;
}

