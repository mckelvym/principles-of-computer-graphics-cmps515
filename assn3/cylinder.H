// Class    	: CMPS515
// Assignment	: 3
// Name & CLID	: Mark McKelvy (jmm0468)

#ifndef CYLINDER_H
#define CYLINDER_H

#include <vector>
#include <cmath>
#include <gmtl/Quat.h>
#include <gmtl/QuatOps.h>
#include "light_config.H"

enum axis_t {X_AXIS, Y_AXIS, Z_AXIS};

class cylinder_t
{
public:
	cylinder_t (float radius_, float height_);
	void init ();
	const float &get_radius () const;
	const float &get_height () const;
	unsigned get_body_vertex_count () const;
	unsigned get_top_vertex_count () const;
	unsigned get_bottom_vertex_count () const;
	const float *get_first_body_vertex () const;
	const float *get_first_top_vertex () const;
	const float *get_first_bottom_vertex () const;
	const float *get_first_body_normal () const;
	const float *get_first_top_normal () const;
	const float *get_first_bottom_normal () const;
	const float *get_first_body_texture_vertex () const;
	light_config_t *get_light_config ();
	light_config_t *get_light_config () const;
	void set_rotation_limit (float angle_deg_, axis_t axis_);
	void add_rotation (float angle_deg_, axis_t axis_);
	const float *get_angle_axis_rotation ();
private:
	float m_radius;
	float m_height;
	float theta_increment;
	std::vector<float> m_body_vertices;
	std::vector<float> m_body_normals;
	std::vector<float> m_top_vertices;
	std::vector<float> m_top_normals;
	std::vector<float> m_bottom_vertices;
	std::vector<float> m_bottom_normals;
	std::vector<float> m_body_texture_vertices;
	light_config_t *m_light_color;
	gmtl::Quatf m_orientation;
	float *m_orientation_angle_axis;
	float m_rotation_limits[3];
	float m_rotation_totals[3];
};

#endif
