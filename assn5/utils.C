// Class    	: CMPS515
// Assignment	: 5
// Name & CLID	: Mark McKelvy (jmm0468)

#include "utils.H"
#include <gmtl/Generate.h>

void utils_t::update_object (object_t *o,
			     const vector<object_t *> &other_objs,
			     const double &time_delta,
			     const point_t &force,
			     const point_t &wind,
			     const double &object_restitution,
			     const double &board_restitution,
			     const double &board_x_size_by_2,
			     const double &board_y_size_by_2)
{
	double s = o->get_size ();
	double new_x_pos = o->get_velocity ()->x ()*time_delta +
		o->get_position ()->x ();
	double new_y_pos = o->get_velocity ()->y ()*time_delta +
		o->get_position ()->y ();
	double new_x_vel = (force.x () + wind.x ())*time_delta +
		o->get_velocity ()->x ();
	double new_y_vel = (force.y () + wind.y ())*time_delta +
		o->get_velocity ()->y ();
	float br;

	if (object_restitution != -1)
		br = object_restitution;
	else
		br = board_restitution;

	if (new_x_pos+s > board_x_size_by_2 &&
	    new_x_vel > 0.0)
	{
		new_x_pos = board_x_size_by_2-s;
		new_x_vel = -new_x_vel * br;
	}
	else if (new_x_pos-s < -board_x_size_by_2 &&
		 new_x_vel < 0.0)
	{
		new_x_pos = -board_x_size_by_2+s;
		new_x_vel = -new_x_vel * br;
	}
	if (new_y_pos+s > board_y_size_by_2 &&
	    new_y_vel > 0.0)
	{
		new_y_pos = board_y_size_by_2-s;
		new_y_vel = -new_y_vel * br;
	}
	else if (new_y_pos-s < -board_y_size_by_2 &&
		 new_y_vel < 0.0)
	{
		new_y_pos = -board_y_size_by_2+s;
		new_y_vel = -new_y_vel * br;
	}

	o->get_velocity ()->x (new_x_vel);
	o->get_velocity ()->y (new_y_vel);
	o->get_position ()->x (new_x_pos);
	o->get_position ()->y (new_y_pos);

	for (unsigned i = 0; i < other_objs.size (); i++)
	{
		if (utils_t::distance (o, other_objs[i]) <=
		    utils_t::size_sum (o, other_objs[i]))
		{
			Vec3f v (o->get_velocity ()->x (), o->get_velocity ()->y (), 0.0);
			Vec3f n = collision_normal (o, other_objs[i]);
			if (dot (v, n) >= 0.0)
				break;
			Vec3f v_n = normal_velocity (o, n);
			Vec3f v_t = tangential_velocity (o, v_n);
			double c;
			if (object_restitution != -1)
				c = object_restitution;
			else
				c = other_objs[i]->get_restitution_coeff ();
			new_x_vel = v_t[0] - c*v_n[0];
			new_y_vel = v_t[1] - c*v_n[1];
			o->get_velocity ()->x (new_x_vel);
			o->get_velocity ()->y (new_y_vel);
			return;
		}
	}
}

void utils_t::update_gravity (point_t &local_g, const Vec3f &global_g,
			      const Matrix44f &rotation)
{
	Matrix44f inv (rotation);
	inv.mState = Matrix44f::ORTHOGONAL;
	invert (inv);
	Vec3f result (inv * global_g);
	local_g.x (result[0]);
	local_g.y (result[1]);
}

double utils_t::size_sum (object_t *o1, object_t *o2)
{
	return (o1->get_size () + o2->get_size ());
}

double utils_t::distance (object_t *o1, object_t *o2)
{
	double x = o1->get_position ()->x () - o2->get_position ()->x ();
	double y = o1->get_position ()->y () - o2->get_position ()->y ();
	return sqrt (x*x + y*y);
}

Vec3f utils_t::collision_normal (object_t *o1, object_t *o2)
{
	Vec3f n (o1->get_position ()->x () - o2->get_position ()->x (),
		o1->get_position ()->y () - o2->get_position ()->y (),
		0.0);
	normalize (n);
	return n;
}

Vec3f utils_t::normal_velocity (object_t *o, Vec3f &collision_normal)
{
	Vec3f v (o->get_velocity ()->x (), o->get_velocity ()->y (), 0.0);
	return (dot (v, collision_normal) * collision_normal);
}

Vec3f utils_t::tangential_velocity (object_t *o, Vec3f &normal_velocity)
{
	Vec3f v (o->get_velocity ()->x (), o->get_velocity ()->y (), 0.0);
	return (v - normal_velocity);
}

