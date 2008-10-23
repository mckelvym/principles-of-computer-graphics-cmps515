// Class    	: CMPS515
// Assignment	: 3
// Name & CLID	: Mark McKelvy (jmm0468)

#include <cassert>
#include <iostream>
#include "stick_figure.H"

stick_figure_t::stick_figure_t ()
{
	loader = new texture_loader_t ();
	m_light_color = new light_config_t ();
	m_position = new float[4];
	m_orientation_angle_axis = new float[4];
	m_position[0] = 4.0;
	m_position[1] = 0.0;
	m_position[2] = 4.0;
	m_position[3] = 1.0;
	m_hand_radius = 0.25;
	m_hand_height = 0.3;
	m_leg_radius = 0.2;
	m_leg_height = 1.0;
	m_arm_radius = 0.2;
	m_arm_height = 0.7;
	m_torso_radius = 0.3;
	m_torso_height = 1.3;
	m_head_radius = 0.4;
	m_head_height = 0.6;
	m_antenna_radius = 0.05;
	m_antenna_height = 0.4;
	m_selection = 0;
	init_done = false;
}

void stick_figure_t::init ()
{
	init_done = true;
	//     ' '
	//      0
	// -_ _ | _ _-
	//     / \
	//    |   |
	//
	m_body.push_back (new cylinder_t (m_head_radius, m_head_height));
	m_body.push_back (new cylinder_t (m_torso_radius, m_torso_height));
	m_body.push_back (new cylinder_t (m_leg_radius, m_leg_height));
	m_body.push_back (new cylinder_t (m_leg_radius, m_leg_height));
	m_body.push_back (new cylinder_t (m_leg_radius, m_leg_height));
	m_body.push_back (new cylinder_t (m_leg_radius, m_leg_height));
	m_body.push_back (new cylinder_t (m_arm_radius, m_arm_height));
	m_body.push_back (new cylinder_t (m_arm_radius, m_arm_height));
	m_body.push_back (new cylinder_t (m_arm_radius, m_arm_height));
	m_body.push_back (new cylinder_t (m_arm_radius, m_arm_height));
	m_body.push_back (new cylinder_t (m_hand_radius, m_hand_height));
	m_body.push_back (new cylinder_t (m_hand_radius, m_hand_height));
	m_body.push_back (new cylinder_t (m_antenna_radius, m_antenna_height));
	m_body.push_back (new cylinder_t (m_antenna_radius, m_antenna_height));

	for (unsigned i = 0; i < m_body.size (); i++)
	{
		m_body[i]->init ();
		m_body[i]->get_light_config ()->set_light_color (
			LIGHT_AMBIENT, 0.1, 0.1, 0.1, 1.0);
		m_body[i]->get_light_config ()->set_light_color (
			LIGHT_DIFFUSE, 0.6, 0.6, 0.6, 1.0);
		m_body[i]->get_light_config ()->set_light_color (
			LIGHT_SPECULAR, 1.0, 1.0, 0.0, 1.0);
	}
	m_body[0]->get_light_config ()->set_light_color (
		LIGHT_DIFFUSE, 0.7, 0.5, 0.5, 1.0);
	//m_body[0]->set_rotation_limit

	printf ("Loading textures..");
	fflush (stdout);
	assert (loader->load_image ("img1.ppm", m_tex[0]));
	assert (loader->load_image ("img2.ppm", m_tex[1]));
	printf ("done\n");
}

void stick_figure_t::draw ()
{
	// setup ambient, diffuse, specular
	glMaterialf (GL_FRONT, GL_SHININESS, 10.0);

	m_count = 0;
	glTranslatef (0.0,
		      m_body[LLLEG]->get_height () +
		      m_body[ULLEG]->get_height ()*.86,
		      0.0);
	if (m_selection == m_body.size ())
	{
		glPushMatrix ();
		glTranslatef (0.0, m_body[TORSO]->get_height ()*0.5, 0.0);
		draw_axes (3.0, 4);
		glPopMatrix ();
	}
	glPushMatrix ();
	draw_cylinder (m_body[TORSO], m_tex[1]); // torso
	glPushMatrix ();
	glTranslatef (0.0, m_body[TORSO]->get_height (), 0.0);
	draw_cylinder (m_body[HEAD], m_tex[0]); // head
	glTranslatef (0.0, m_body[HEAD]->get_height (), 0.0);
	glPushMatrix ();
	glPushMatrix ();
	glTranslatef (m_body[HEAD]->get_radius ()*0.8, 0.0, 0.0);
	glRotatef (-30.0, 0, 0, 1);
	draw_cylinder (m_body[RANT], m_tex[1]); // right antenna
	glPopMatrix ();
	glTranslatef (-m_body[HEAD]->get_radius ()*0.8, 0.0, 0.0);
	glRotatef (180.0, 0, 1, 0);
	glRotatef (-30.0, 0, 0, 1);
	draw_cylinder (m_body[LANT], m_tex[1]); // left antenna
	glPopMatrix ();
	glPopMatrix ();
	glPushMatrix (); // right arm
	 glTranslatef (m_body[TORSO]->get_radius (),
		       m_body[TORSO]->get_height ()*0.8, 0.0);
	 glRotatef (-90.0, 0, 0, 1);
	 draw_cylinder (m_body[URARM], m_tex[0]); // right upper arm
	 glTranslatef (0.0, m_body[URARM]->get_height (), 0.0);
	 glRotatef (-20.0, 0, 0, 1);
	 draw_cylinder (m_body[LRARM], m_tex[0]); // right lower arm
	 glTranslatef (0.0, m_body[LRARM]->get_height (), 0.0);
	 draw_cylinder (m_body[RHAND], m_tex[1]); // right hand
	glPopMatrix ();
	glPushMatrix (); // left arm
	 glRotatef (180.0, 0, 1, 0);
	 glTranslatef (m_body[TORSO]->get_radius (),
		       m_body[TORSO]->get_height ()*0.8, 0.0);
	 glRotatef (-90.0, 0, 0, 1);
	 draw_cylinder (m_body[ULARM], m_tex[0]); // left upper arm
	 glTranslatef (0.0, m_body[ULARM]->get_height (), 0.0);
	 glRotatef (-20.0, 0, 0, 1);
	 draw_cylinder (m_body[LLARM], m_tex[0]); // left lower arm
	 glTranslatef (0.0, m_body[LLARM]->get_height (), 0.0);
	 draw_cylinder (m_body[LHAND], m_tex[1]); // left hand
	glPopMatrix ();
	glPopMatrix ();
	glPushMatrix ();
	 glRotatef (180.0, 1, 0, 0); // invert for legs
	 glPushMatrix (); // right leg
	  glTranslatef (m_body[TORSO]->get_radius (), 0.0, 0.0);
	  glRotatef (-30.0, 0, 0, 1);
	  draw_cylinder (m_body[URLEG], m_tex[1]); // right upper leg
	  glTranslatef (0.0, m_body[URLEG]->get_height (), 0.0);
	  glRotatef (30.0, 0, 0, 1);
	  draw_cylinder (m_body[LRLEG], m_tex[1]); // right lower leg
	 glPopMatrix ();
	 glPushMatrix (); // left leg
	  glRotatef (180.0, 0, 1, 0);
	  glTranslatef (m_body[TORSO]->get_radius (), 0.0, 0.0);
	  glRotatef (-30.0, 0, 0, 1);
	  draw_cylinder (m_body[ULLEG], m_tex[1]); // right upper leg
	  glTranslatef (0.0, m_body[ULLEG]->get_height (), 0.0);
	  glRotatef (30.0, 0, 0, 1);
	  draw_cylinder (m_body[LLLEG], m_tex[1]); // right lower leg
	 glPopMatrix ();
	glPopMatrix ();
}

void stick_figure_t::draw_cylinder (const cylinder_t *cylinder_, const GLuint &tex_)
{
	const float *rot = m_body[m_count]->get_angle_axis_rotation ();
	glRotatef (rot[0], rot[1], rot[2], rot[3]);
	if (m_count == m_selection)
		draw_axes (cylinder_->get_radius () + 1.2, 3);
	m_count++;

	glEnable (GL_LIGHTING);
	glMaterialfv (GL_FRONT, GL_AMBIENT,
		      cylinder_->get_light_config ()->get_light_color (LIGHT_AMBIENT));
	glMaterialfv (GL_FRONT, GL_DIFFUSE,
		      cylinder_->get_light_config ()->get_light_color (LIGHT_DIFFUSE));
	glMaterialfv (GL_FRONT, GL_SPECULAR,
		      cylinder_->get_light_config ()->get_light_color (LIGHT_SPECULAR));

	// enable arrays
	glEnableClientState (GL_VERTEX_ARRAY);
	glEnableClientState (GL_NORMAL_ARRAY);
	glEnableClientState (GL_TEXTURE_COORD_ARRAY);

	// draw body of cylinder
	if (tex_ != 0)
	{
		glEnable (GL_TEXTURE_2D);
		glBindTexture (GL_TEXTURE_2D, tex_);
	}
	glVertexPointer (3, GL_FLOAT, 0, cylinder_->get_first_body_vertex ());
	glNormalPointer (GL_FLOAT, 0, cylinder_->get_first_body_normal ());
	glTexCoordPointer (2, GL_FLOAT, 0, cylinder_->get_first_body_texture_vertex ());
	glDrawArrays (GL_QUAD_STRIP, 0, cylinder_->get_body_vertex_count ());
	if (tex_ != 0)
		glDisable (GL_TEXTURE_2D);

	// draw top of cylinder
	glVertexPointer (3, GL_FLOAT, 0, cylinder_->get_first_top_vertex ());
	glNormalPointer (GL_FLOAT, 0, cylinder_->get_first_top_normal ());
	glDrawArrays (GL_TRIANGLE_FAN, 0, cylinder_->get_top_vertex_count ());

	// draw bottom of cylinder
	glVertexPointer (3, GL_FLOAT, 0, cylinder_->get_first_bottom_vertex ());
	glNormalPointer (GL_FLOAT, 0, cylinder_->get_first_bottom_normal ());
	glDrawArrays (GL_TRIANGLE_FAN, 0, cylinder_->get_bottom_vertex_count ());

	// disable arrays and lighting
	glDisableClientState (GL_VERTEX_ARRAY);
	glDisableClientState (GL_NORMAL_ARRAY);
	glDisableClientState (GL_TEXTURE_COORD_ARRAY);
	glDisable (GL_LIGHTING);
}

void stick_figure_t::draw_axes (float length, unsigned thickness)
{
	if (length <= 0.01)
		length = 1.0;
	if (thickness == 0)
		thickness = 1;

	// draw x,y,z in r,g,b
	glPushMatrix ();
	glLineWidth (thickness);
	glBegin (GL_LINES);
	glColor3f (1,0,0);
	glVertex3f (0,0,0);
	glVertex3f (length,0,0);
	glColor3f (0,1,0);
	glVertex3f (0,0,0);
	glVertex3f (0,length,0);
	glColor3f (0,0,1);
	glVertex3f (0,0,0);
	glVertex3f (0,0,length);
	glEnd ();

	// draw character for corresponding axis
	glColor3f (1,0,0);
	glRasterPos3f (length + 0.5, 0, 0);
	glutBitmapCharacter (GLUT_BITMAP_9_BY_15, 'X');

	glColor3f (0,1,0);
	glRasterPos3f (0, length + 0.5, 0);
	glutBitmapCharacter (GLUT_BITMAP_9_BY_15, 'Y');

	glColor3f (0,0,1);
	glRasterPos3f (0, 0, length + 0.5);
	glutBitmapCharacter (GLUT_BITMAP_9_BY_15, 'Z');
	glPopMatrix ();
}


light_config_t *stick_figure_t::get_light_config ()
{
	assert (m_light_color != NULL);
	return m_light_color;
}

void stick_figure_t::set_position (float x_, float y_, float z_)
{
	assert (init_done);
	m_position[0] = x_;
	m_position[1] = y_;
	m_position[2] = z_;
}

void stick_figure_t::update_x_position (float val_)
{
	assert (init_done);
	m_position[0] += val_;
}

void stick_figure_t::update_y_position (float val_)
{
	assert (init_done);
	m_position[1] += val_;
}

void stick_figure_t::update_z_position (float val_)
{
	assert (init_done);
	m_position[2] += val_;
}

const float *stick_figure_t::get_position ()
{
	assert (init_done);
	return m_position;
}

void stick_figure_t::add_rotation_to_selection (float angle_deg_, axis_t axis_)
{
	assert (init_done);
	if (m_selection == m_body.size ())
		add_rotation_to_self (angle_deg_, axis_);
	else
		m_body[m_selection]->add_rotation (angle_deg_, axis_);
}

void stick_figure_t::add_rotation_to_self (float angle_deg_, axis_t axis_)
{
	gmtl::Quatf quat;
	float theta = angle_deg_*M_PI / 180.0;
	float cos = std::cos (theta / 2);
	float sin = std::sin (theta / 2);

	quat[axis_] = sin;
	quat[3] = cos;
	m_orientation *= quat;
}

const float *stick_figure_t::get_angle_axis_rotation ()
{
	assert (init_done);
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

void stick_figure_t::toggle_selection ()
{
	assert (init_done);
	m_selection = (m_selection+1) % (m_body.size ()+1);
}

void stick_figure_t::set_selection_index (unsigned index_)
{
	assert (init_done);
	m_selection = (index_) % (m_body.size ()+1);
}
