// Class    	: CMPS515
// Assignment	: 5
// Name & CLID	: Mark McKelvy (jmm0468)

#ifndef OBJECT_H
#define OBJECT_H

#include "point.H"
#include "light_config.H"

enum object_type_t {GENERIC, SPHERE, CYLINDER};

class object_t
{
public:
	object_t ();
	object_t (double size);
	object_t (double size, point_t position);
	object_t (double size, point_t position, point_t velocity);
	object_t (double size, point_t position, point_t velocity,
		  point_t acceleration);
	object_t (const object_t &o);

	const object_type_t &get_type () const;
	const unsigned &dl_id () const; // display list id
	void dl_id (unsigned id);	// display list id
	light_config_t *get_light_config ();
	double &get_restitution_coeff ();
	// relative size, for cylinders and spheres, this is radius
	double &get_size ();
	point_t *get_position ();
	point_t *get_velocity ();
	point_t *get_acceleration ();
	bool in_object () const;	// currently not used
	void toggle_in_object_flag ();	// currently not used

protected:
	void init ();

	object_type_t m_type;
	unsigned m_dl_id;
	light_config_t *m_light_color;
	double m_restitution_coeff;
	double m_size;
	point_t *m_position;
	point_t *m_velocity;
	point_t *m_acceleration;
	bool m_inside_object;
};

#endif
