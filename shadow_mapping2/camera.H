// Class    	: CMPS515
// Assignment	: 6
// Name & CLID	: Mark McKelvy (jmm0468)

#ifndef CAMERA_H
#define CAMERA_H

class camera_t
{
public:
	camera_t ();
	void update_x_rotation_by (float val_);
	void update_y_rotation_by (float val_);
	void update_z_position_by (float val_);
	void update_x_reference_by (float val_);
	void update_y_reference_by (float val_);
	void update_z_reference_by (float val_);
	void update_move_forward_by (float val_); // based on "lookat"
	void update_move_backward_by (float val_); // based on "lookat"
	void update_move_left_by (float val_); // based on "lookat"
	void update_move_right_by (float val_); // based on "lookat"
	float get_x_rotation ();
	float get_y_rotation ();
	float get_z_position ();
	float get_x_reference (); // similar to a lookat point
	float get_y_reference (); // similar to a lookat point
	float get_z_reference (); // similar to a lookat point
private:
	float clamp (float val);
	float m_rotation_x;
	float m_rotation_y;
	float m_position_z;
	float m_reference_x;
	float m_reference_y;
	float m_reference_z;
};

#endif
