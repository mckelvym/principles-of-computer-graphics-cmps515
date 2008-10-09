// Class    	: CMPS515
// Assignment	: 2
// Name & CLID	: Mark McKelvy (jmm0468)

#ifndef POSE_H
#define POSE_H

#include <cstring>
#include <gmtl/Matrix.h>
#include <gmtl/MatrixOps.h>
#include <gmtl/Quat.h>
#include <gmtl/EulerAngle.h>
#include <gmtl/Generate.h>

class pose_t
{
public:
	pose_t ();
	pose_t (bool is_verbose);

	const float *get_m () const;
	void read_file (std::string filename);
	void look_at (float pos_x_, float pos_y_, float pos_z_,
		      float fwd_x_, float fwd_y_, float fwd_z_);
	void translation (float dx_, float dy_, float dz_);
	void fa_rotation (float x_, float y_, float z_);
	void aa_rotation (float angle_, float x_, float y_, float z_);
	void quat_rotation (float s_, float a_, float b_, float c_);

private:
	bool verbose;
	gmtl::Matrix44f m_M;
};

#endif
