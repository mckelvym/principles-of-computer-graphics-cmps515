// Class    	: CMPS515
// Assignment	: 4
// Name & CLID	: Mark McKelvy (jmm0468)

#ifndef CONFIG_H
#define CONFIG_H

#include <vector>
#include <gmtl/Matrix.h>
#include <gmtl/MatrixOps.h>
#include <gmtl/Generate.h>

enum perspective_elem_t {LEFT_PER, RIGHT_PER, BOTTOM_PER, TOP_PER, NEAR_PER};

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

	// Used for multiplying against p_eye and p_pixel
	void set_camera_compose_matrix (gmtl::Matrix44f cam);
	const gmtl::Matrix44f &get_camera_compose_matrix () const;
	const gmtl::Matrix44f &get_inverse_camera_compose_matrix () const;
	const gmtl::Matrix44f &get_camera_rotation_matrix () const;
	const gmtl::Point3f &get_camera_position () const;

	const char *input_file;

	gmtl::Point3f p_eye; // ray origin
	gmtl::Vec3f p_pixel; // ray direction

	// Config values for enabling/disabling certain features
	bool m_enable_ambient_occlusion;
 	unsigned m_num_ambient_occlusion_rays;
	bool m_enable_mirror_reflections;
	bool m_enable_procedural_textures;
	bool m_enable_supersampling;
 	unsigned m_num_supersampling_rays;

private:
	unsigned m_window_width, m_window_height;
	float m_window_dimension_ratio;

	std::vector<float> m_perspective_param;

	gmtl::Matrix44f m_camera_compose_matrix,
		m_inverse_camera_compose_matrix,
		m_camera_rotation_matrix;
	gmtl::Point3f m_camera_position;
};

#endif
