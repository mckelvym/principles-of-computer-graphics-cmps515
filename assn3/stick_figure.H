// Class    	: CMPS515
// Assignment	: 3
// Name & CLID	: Mark McKelvy (jmm0468)

#ifndef STICK_FIGURE_H
#define STICK_FIGURE_H

#include <vector>
#include <GL/glut.h>
#include <gmtl/Quat.h>
#include <gmtl/QuatOps.h>
#include "texture_loader.H"
#include "cylinder.H"
#include "light_config.H"

enum part_t {HEAD, TORSO, URLEG, LRLEG, ULLEG, LLLEG,
	     URARM, LRARM, ULARM, LLARM, RHAND, LHAND,
	     RANT, LANT};

class stick_figure_t
{
public:
	stick_figure_t ();
	void init ();
	void draw ();
	light_config_t *get_light_config ();
	void set_position (float x_, float y_, float z_);
	void update_x_position (float val_);
	void update_y_position (float val_);
	void update_z_position (float val_);
	const float *get_position ();
	void add_rotation_to_selection (float angle_deg_, axis_t axis_);
	const float *get_angle_axis_rotation ();
	void toggle_selection ();
	void set_selection_index (unsigned index_);
private:
	void draw_cylinder (const cylinder_t *cylinder_, const GLuint &tex_);
	void draw_axes (float length, unsigned thickness);
	void add_rotation_to_self (float angle_deg_, axis_t axis_);

	texture_loader_t *loader;
	light_config_t *m_light_color;
	float *m_position;
	std::vector<cylinder_t *> m_body;
	unsigned m_selection;
	unsigned m_count;
	GLuint m_tex[2];
	gmtl::Quatf m_orientation;
	float *m_orientation_angle_axis;

	bool init_done;
	float m_hand_radius;
	float m_hand_height;
	float m_leg_radius;
	float m_leg_height;
	float m_arm_radius;
	float m_arm_height;
	float m_torso_radius;
	float m_torso_height;
	float m_head_radius;
	float m_head_height;
	float m_antenna_radius;
	float m_antenna_height;
};

#endif
