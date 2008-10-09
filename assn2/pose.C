// Class    	: CMPS515
// Assignment	: 2
// Name & CLID	: Mark McKelvy (jmm0468)

#include <cmath>
#include <iostream>
#include <fstream>
#include <gmtl/Output.h>
#include "pose.H"

pose_t::pose_t ()
{
	verbose = false;
}


pose_t::pose_t (bool is_verbose)
{
	verbose = is_verbose;
}


const float *pose_t::get_m () const
{
	return m_M.getData ();
}


void pose_t::read_file (std::string filename)
{
	if (filename.length () == 0)
		return;
	std::ifstream fin;
	std::string input;

	fin.open (filename.c_str (), std::ios::in);

	if (!fin.good ())
		return;

	if (verbose)
		printf ("Reading from file '%s'\n",
			filename.c_str ());

	while (fin >> input)
	{
		if (input[0] == '#')
		{// Comment
			fin.ignore (256, '\n');
			if (verbose)
				printf ("Skipping commented line.\n");
		}
		else if (input.compare ("IDENT") == 0)
		{// Set M to identity
			gmtl::Matrix44f ident;
			if (verbose)
				printf ("Ident\n");
			m_M = ident;
		}
		else if (input.compare ("LOOKAT") == 0)
		{// Set M using custom lookat function
			float posx, posy, posz, fwx, fwy, fwz;
			fin >> posx >> posy >> posz
			    >> fwx >> fwy >> fwz;
			if (verbose)
				printf ("Lookat\t\tposx=%f\tposy=%f\tposz=%f\t\
fwdx=%f\tfwdy=%f\tfwdz=%f\n",
					posx, posy, posz,
					fwx, fwy, fwz);
			look_at (posx, posy, posz, fwx, fwy, fwz);
		}
		else if (input.compare ("TRANSLATE") == 0)
		{// Apply translation to M
			float x, y, z;
			fin >> x >> y >> z;
			if (verbose)
				printf ("Translate\tx=%f\ty=%f\tz=%f\n",
					x, y, z);
 			translation (x, y, z);
		}
		else if (input.compare ("ROT_3ANGLE") == 0)
		{// Apply 3 angle rotation to M
			float x, y, z;
			fin >> x >> y >> z;
			if (verbose)
				printf ("Rot_3angle\tx_ang=%f\ty_ang=%f\tz_ang=%f\n",
					x, y, z);
			fa_rotation (x, 0, 0);
			fa_rotation (0, y, 0);
 			fa_rotation (0, 0, z);
		}
		else if (input.compare ("ROT_AA") == 0)
		{// Apply angle-axis rotation to M
			float a, x, y, z;
			fin >> a >> x >> y >> z;
			if (verbose)
				printf ("Rot_aa\t\tang=%f\tx=%f\ty=%f\tz=%f\n",
					a, x, y, z);
			aa_rotation (a, x, y, z);
		}
		else if (input.compare ("ROT_QUAT") == 0)
		{// Apply quaternion rotation to M
			float s, a, b, c;
			fin >> s >> a >> b >> c;
			if (verbose)
				printf ("Rot_quat\ts=%f\ta=%f\tb=%f\tc=%f\n",
					s, a, b, c);
			quat_rotation (s, a, b, c);
		}
		else
			printf ("Error: input not recognized '%s'\n",
				input.c_str ());
		if (verbose)
			std::cout << "M=\n" << m_M << std::endl;
	}
	fin.close ();
	if (verbose)
		printf ("Done reading file '%s'\n",
			filename.c_str ());
}


void pose_t::look_at (float pos_x_, float pos_y_, float pos_z_,
		      float fwd_x_, float fwd_y_, float fwd_z_){
	gmtl::Matrix44f rotation;
	gmtl::Matrix44f translation;
	gmtl::Point3f pos (pos_x_, pos_y_, pos_z_);
	gmtl::Vec3f fwd (fwd_x_, fwd_y_, fwd_z_);
	gmtl::Vec3f neg_fwd = -fwd;
	gmtl::Vec3f up (0.0, 1.0, 0.0);
	gmtl::Vec3f fwd_x_up;
	gmtl::Vec3f neg_fwd_x_fwd_x_up;

	gmtl::normalize (fwd);
	gmtl::normalize (neg_fwd);
	gmtl::normalize (up);
 	gmtl::cross (fwd_x_up, fwd, up);
	gmtl::normalize (fwd_x_up);
	gmtl::cross (neg_fwd_x_fwd_x_up, neg_fwd, fwd_x_up);
	gmtl::normalize (neg_fwd_x_fwd_x_up);

	for (unsigned i = 0; i <= 2; i++)
	{
		rotation[i][0] = fwd_x_up[i];
		rotation[i][1] = neg_fwd_x_fwd_x_up[i];
		rotation[i][2] = -fwd[i];
		translation[i][3] = -pos[i];
	}
	gmtl::transpose (rotation);
	if (verbose)
	{
		printf ("look_at() rotation and translation matrix:\n");
		std::cout << rotation << std::endl;
		std::cout << translation << std::endl;
	}
	m_M = m_M * rotation * translation;
}


void pose_t::translation (float dx_, float dy_, float dz_)
{
	float delta[] = {dx_, dy_, dz_};
	gmtl::Matrix44f translation;
	for (unsigned i = 0; i <= 2; i++)
		translation[i][3] = delta[i];
	if (verbose)
	{
		printf ("translation() matrix:\n");
		std::cout << translation << std::endl;
	}
	m_M = m_M * translation; // trans wrt to local
}


void pose_t::fa_rotation (float x_, float y_, float z_)
{
	float rotations[3] = {x_, y_, z_};
	float radians, cos, sin;
	float tolerance = 0.00001;
	unsigned i;

	for (unsigned i = 0; i <= 2; i++)
	{
		if (fabs (rotations[i]) > tolerance)
		{
			gmtl::Matrix44f rotation;
			radians = rotations[i]; //(rotations[i]*M_PI)/180.0;
			cos = std::cos (radians);
			sin = std::sin (radians);
			switch (i)
			{
			case 0:
				rotation[1][1] = cos;
				rotation[1][2] = -sin;
				rotation[2][1] = sin;
				rotation[2][2] = cos;
				break;
			case 1:
				rotation[0][0] = cos;
				rotation[0][2] = sin;
				rotation[2][0] = -sin;
				rotation[2][2] = cos;
				break;
			case 2:
				rotation[0][0] = cos;
				rotation[0][1] = -sin;
				rotation[1][0] = sin;
				rotation[1][1] = cos;
				break;
			}
			if (verbose)
			{
				printf ("fa_rotation() matrix[%u]:\n", i);
				std::cout << rotation << std::endl;
			}
			m_M = m_M * rotation; // rotation wrt to local
		}
	}
}


void pose_t::aa_rotation (float angle_, float x_, float y_, float z_)
{
	float radians = angle_; //(angle_*M_PI)/180.0;
	gmtl::Vec3f u (x_, y_, z_);
	float x, y, z;
	float c = std::cos (radians);
	float s = std::sin (radians);
	float v = 1 - c;
	gmtl::Matrix44f r;

	gmtl::normalize (u);
	x = u[0];
	y = u[1];
	z = u[2];

	r[0][0] = x*x*v+c;   r[0][1] = x*y*v-z*s; r[0][2] = x*z*v+y*s; r[0][3] = 0;
	r[1][0] = x*y*v+z*s; r[1][1] = y*y*v+c;	  r[1][2] = y*z*v-x*s; r[1][3] = 0;
	r[2][0] = x*z*v-y*s; r[2][1] = y*z*v+x*s; r[2][2] = z*z*v+c;   r[2][3] = 0;
	r[3][0] = 0;	     r[3][1] = 0;	  r[3][2] = 0;	       r[3][3] = 1;
	if (verbose)
	{
		printf ("aa_rotation() matrix:\n");
		std::cout << r << std::endl;
	}
	m_M = m_M * r;
}


void pose_t::quat_rotation (float s_, float a_, float b_, float c_)
{
	// Get angle axis representation
	float theta, x, y, z, t;
	t = std::sqrt (1 - s_ * s_);
	x = a_ / t;
	y = b_ / t;
	z = c_ / t;
	theta = 2 * std::acos (s_);

	gmtl::Vec3f u (x, y, z);
	float c = std::cos (theta);
	float s = std::sin (theta);
	float v = 1 - c;
	gmtl::Matrix44f r;

	gmtl::normalize (u);
	x = u[0];
	y = u[1];
	z = u[2];

	r[0][0] = x*x*v+c;   r[0][1] = x*y*v-z*s; r[0][2] = x*z*v+y*s; r[0][3] = 0;
	r[1][0] = x*y*v+z*s; r[1][1] = y*y*v+c;	  r[1][2] = y*z*v-x*s; r[1][3] = 0;
	r[2][0] = x*z*v-y*s; r[2][1] = y*z*v+x*s; r[2][2] = z*z*v+c;   r[2][3] = 0;
	r[3][0] = 0;	     r[3][1] = 0;	  r[3][2] = 0;	       r[3][3] = 1;
	if (verbose)
	{
		printf ("quat_rotation() matrix:\n");
		std::cout << r << std::endl;
	}
	m_M = m_M * r;
}

