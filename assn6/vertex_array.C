// Class    	: CMPS515
// Assignment	: 6
// Name & CLID	: Mark McKelvy (jmm0468)

#include <iostream>
#include <cstdlib>
#include <cassert>
#include "vertex_array.H"

#include <GL/glut.h>
#include <gmtl/Vec.h>
#include <gmtl/VecOps.h>

vertex_array_t::vertex_array_t (unsigned detail)
{
	assert (detail > 0);
	m_myn = 4;
	m_detail = 1.0 / (float) detail;
	m_display_toggle = 3;
}

void vertex_array_t::init (string filename)
{
	if (m_vertices_s.size () != 0 &&
	    m_vertices_t.size () != 0)
		return;

	// get points from file, must be 16 points
	vector<point_t> pts = utils_t::read_file (filename);
	assert (pts.size () == 16);

	// setup surface properties
	m_light_config = new light_config_t ();
	m_light_config->set_light_color (LIGHT_AMBIENT, 0.05, 0.05, 0.05, 1.0);
	m_light_config->set_light_color (LIGHT_DIFFUSE, 0.6, 0.6, 0.6, 1.0);
 	m_light_config->set_light_color (LIGHT_SPECULAR, 1.0, 1.0, 1.0, 1.0);

	// myc[x|y|z][curve][param]

	// initialize the splines based on the points
	for (unsigned i = 0; i < pts.size () / 4; i++)
	{
		spline_t tmp_spline;
		init_curve (tmp_spline, pts, 4*i);
		m_mesh.push_back (tmp_spline);
	}

	// setup the cubic spline coefficients
	for (unsigned i = 0; i < m_mesh.size (); i++)
		for (unsigned j = 0; j < 3; j++)
			utils_t::CubicSplineCoefficientEQ0 (
				m_mesh[i][j], m_myn, 1, 1);

	point_t pt;
	// build vertex array of lines along s
	for (double t = 0.0; t <= 1.0; t += m_detail)
	{
		vector<float> tmp_v;
		vector<point_t> tmp_tan;
		for (double s = 0.0; s <= 1.0; s += m_detail)
		{
			// tangent points along s
			pt = tan_point_s (s, t);
			tmp_tan.push_back (pt);

			// surface points along s
			pt = mesh_point (s, t);
			tmp_v.push_back (pt.x ());
			tmp_v.push_back (pt.y ());
			tmp_v.push_back (pt.z ());
		}
		m_vertices_s.push_back (tmp_v);
		m_tangents_s.push_back (tmp_tan);
	}
	// build vertex array of lines along t
	for (double s = 0.0; s <= 1.0; s += m_detail)
	{
		vector<float> tmp_v;
		vector<point_t> tmp_tan;
		for (double t = 0.0; t <= 1.0; t += m_detail)
		{
			// tangent points along t
			pt = tan_point_t (s, t);
			tmp_tan.push_back (pt);

			// surface points along t
			pt = mesh_point (s, t);
			tmp_v.push_back (pt.x ());
			tmp_v.push_back (pt.y ());
			tmp_v.push_back (pt.z ());
		}
		m_vertices_t.push_back (tmp_v);
		m_tangents_t.push_back (tmp_tan);
	}

	// compute normals to the surface using the
	// tangent array from s and the tangent array from t
	// normals will be computed along s
	for (unsigned i = 0; i < m_tangents_s.size (); i++)
	{
		vector<float> tmp_normals;
		for (unsigned j = 0; j < m_tangents_s[0].size (); j++)
		{
			gmtl::Vec3f a (m_tangents_s[i][j].x (),
				       m_tangents_s[i][j].y (),
				       m_tangents_s[i][j].z ());
// 			gmtl::Vec3f b (m_tangents_t[i][j].x (),
// 				       m_tangents_t[i][j].y (),
// 				       m_tangents_t[i][j].z ());
			gmtl::Vec3f b (m_tangents_t[j][i].x (),
				       m_tangents_t[j][i].y (),
				       m_tangents_t[j][i].z ());
			gmtl::Vec3f n;
			gmtl::normalize (a);
			gmtl::normalize (b);
			gmtl::cross (n, a, b);

			for (unsigned k = 0; k < 3; k++)
				tmp_normals.push_back (n[k]);
		}
		m_normals_s.push_back (tmp_normals);
	}

	// use computed vertices along s to build up triangle
	// mesh
	for (unsigned i = 0; i < m_vertices_s.size () - 1; i++)
	{
		for (unsigned j = 0; j < m_vertices_s[0].size () - 3; j+=3)
		{
			// "bottom" triangle vertices
			m_triangles.push_back (m_vertices_s[i][j]);
			m_triangles.push_back (m_vertices_s[i][j+1]);
			m_triangles.push_back (m_vertices_s[i][j+2]);
			m_triangles.push_back (m_vertices_s[i+1][j]);
			m_triangles.push_back (m_vertices_s[i+1][j+1]);
			m_triangles.push_back (m_vertices_s[i+1][j+2]);
			m_triangles.push_back (m_vertices_s[i][j+3]);
			m_triangles.push_back (m_vertices_s[i][j+4]);
			m_triangles.push_back (m_vertices_s[i][j+5]);

			// "top" triangle vertices
			m_triangles.push_back (m_vertices_s[i+1][j]);
			m_triangles.push_back (m_vertices_s[i+1][j+1]);
			m_triangles.push_back (m_vertices_s[i+1][j+2]);
			m_triangles.push_back (m_vertices_s[i+1][j+3]);
			m_triangles.push_back (m_vertices_s[i+1][j+4]);
			m_triangles.push_back (m_vertices_s[i+1][j+5]);
			m_triangles.push_back (m_vertices_s[i][j+3]);
			m_triangles.push_back (m_vertices_s[i][j+4]);
			m_triangles.push_back (m_vertices_s[i][j+5]);

			// "bottom" triangle normals
			m_normals.push_back (m_normals_s[i][j]);
			m_normals.push_back (m_normals_s[i][j+1]);
			m_normals.push_back (m_normals_s[i][j+2]);
			m_normals.push_back (m_normals_s[i+1][j]);
			m_normals.push_back (m_normals_s[i+1][j+1]);
			m_normals.push_back (m_normals_s[i+1][j+2]);
			m_normals.push_back (m_normals_s[i][j+3]);
			m_normals.push_back (m_normals_s[i][j+4]);
			m_normals.push_back (m_normals_s[i][j+5]);

			// "top" triangle normals
			m_normals.push_back (m_normals_s[i+1][j]);
			m_normals.push_back (m_normals_s[i+1][j+1]);
			m_normals.push_back (m_normals_s[i+1][j+2]);
			m_normals.push_back (m_normals_s[i+1][j+3]);
			m_normals.push_back (m_normals_s[i+1][j+4]);
			m_normals.push_back (m_normals_s[i+1][j+5]);
			m_normals.push_back (m_normals_s[i][j+3]);
			m_normals.push_back (m_normals_s[i][j+4]);
			m_normals.push_back (m_normals_s[i][j+5]);
		}
	}
}

void vertex_array_t::draw ()
{
	// 0 - nothing
	// 1 - grid
	// 2 - triangles
	// 3 - both

	// this is the line grid
	if (m_display_toggle%2 == 1)
	{
		glColor3f (0, 0, 0);
		for (unsigned i = 0; i < min (m_vertices_s.size (), m_vertices_t.size ()); i++)
		{
			glEnableClientState (GL_VERTEX_ARRAY);
			glVertexPointer (3, GL_FLOAT, 0, &m_vertices_s[i][0]);
			glDrawArrays (GL_LINE_STRIP, 0, (unsigned) (m_vertices_s[i].size () / 3.0));
			glVertexPointer (3, GL_FLOAT, 0, &m_vertices_t[i][0]);
			glDrawArrays (GL_LINE_STRIP, 0, (unsigned) (m_vertices_t[i].size () / 3.0));
			glDisableClientState (GL_VERTEX_ARRAY);
		}
	}

	// this is the triangle mesh
	if (m_display_toggle >= 2)
	{
		glEnable (GL_LIGHTING);
		glMaterialf (GL_FRONT, GL_SHININESS, 10.0);
		glMaterialfv (GL_FRONT, GL_AMBIENT,
			      m_light_config->get_light_color (LIGHT_AMBIENT));
		glMaterialfv (GL_FRONT, GL_DIFFUSE,
			      m_light_config->get_light_color (LIGHT_DIFFUSE));
		glMaterialfv (GL_FRONT, GL_SPECULAR,
			      m_light_config->get_light_color (LIGHT_SPECULAR));
		glEnableClientState (GL_VERTEX_ARRAY);
		glEnableClientState (GL_NORMAL_ARRAY);
		glVertexPointer (3, GL_FLOAT, 0, &m_triangles[0]);
		glNormalPointer (GL_FLOAT, 0, &m_normals[0]);
		glDrawArrays (GL_TRIANGLES, 0, (unsigned) (m_triangles.size () / 3.0));
		glDisableClientState (GL_VERTEX_ARRAY);
		glDisable (GL_LIGHTING);
	}
}

// get a point on the mesh given
// 0 <= s <= 1 && 0 <= t <= 1
point_t vertex_array_t::mesh_point (double s, double t)
{
	assert (s >= 0.0 && s <= 1.0);
	assert (t >= 0.0 && t <= 1.0);
	assert (m_mesh.size () > 1);

	point_t pt;
	float seg_size = 1.0 / (m_mesh[0][0][0].size () - 1);
	unsigned j = (unsigned) (s / seg_size); // segment index
	double myc[3][4][4];
	float x, y, z;

	s = s * (m_mesh[0][0][0].size () - 1) - ((float) j);

	for (unsigned k = 0; k < m_mesh.size (); k++)
	{
		myc[X][k][0] = m_mesh[k][X][j][0] +
			s*(m_mesh[k][X][j][1] +
			   s*(m_mesh[k][X][j][2] +
			      s*m_mesh[k][X][j][3]));
		myc[Y][k][0] = m_mesh[k][Y][j][0] +
			s*(m_mesh[k][Y][j][1] +
			   s*(m_mesh[k][Y][j][2] +
			      s*m_mesh[k][Y][j][3]));
		myc[Z][k][0] = m_mesh[k][Z][j][0] +
			s*(m_mesh[k][Z][j][1] +
			   s*(m_mesh[k][Z][j][2] +
			      s*m_mesh[k][Z][j][3]));
		myc[X][k][1] = 0.0;
		myc[Y][k][1] = 0.0;
		myc[Z][k][1] = 0.0;
	}

	for (unsigned i = 0; i < 3; i++)
		utils_t::CubicSplineCoefficientEQ0 (myc[i], m_myn, 1, 1);

	j = (unsigned) (t / seg_size);
	t = t * (m_mesh.size () - 1) - ((float) j);

	x = myc[X][j][0] +
		t*(myc[X][j][1] +
		   t*(myc[X][j][2] +
		      t*myc[X][j][3]));
	y = myc[Y][j][0] +
		t*(myc[Y][j][1] +
		   t*(myc[Y][j][2] +
		      t*myc[Y][j][3]));
	z = myc[Z][j][0] +
		t*(myc[Z][j][1] +
		   t*(myc[Z][j][2] +
		      t*myc[Z][j][3]));

	pt.set (x,y,z);
	return pt;
}

// get the tangent on the surface along s given
// 0 <= s <= 1 && 0 <= t <= 1
point_t vertex_array_t::tan_point_s (double s, double t)
{
	assert (s >= 0.0 && s <= 1.0);
	assert (t >= 0.0 && t <= 1.0);
	assert (m_mesh.size () > 1);

	point_t pt;
	float seg_size = 1.0 / (m_mesh[0][0][0].size () - 1);
	unsigned j = (unsigned) (s / seg_size); // segment index
	double myc[3][4][4];
	float x, y, z;

	s = s * (m_mesh[0][0][0].size () - 1) - ((float) j);

	for (unsigned k = 0; k < m_mesh.size (); k++)
	{
		// derivative of s
		myc[X][k][0] = (m_mesh[k][X][j][1] +
				s*(2*m_mesh[k][X][j][2] +
				   s*3*m_mesh[k][X][j][3]));
		myc[Y][k][0] = (m_mesh[k][Y][j][1] +
				s*(2*m_mesh[k][Y][j][2] +
				   s*3*m_mesh[k][Y][j][3]));
		myc[Z][k][0] = (m_mesh[k][Z][j][1] +
				s*(2*m_mesh[k][Z][j][2] +
				   s*3*m_mesh[k][Z][j][3]));
		myc[X][k][1] = 0.0;
		myc[Y][k][1] = 0.0;
		myc[Z][k][1] = 0.0;
	}

	for (unsigned i = 0; i < 3; i++)
		utils_t::CubicSplineCoefficientEQ0 (myc[i], m_myn, 1, 1);

	j = (unsigned) (t / seg_size);
	t = t * (m_mesh.size () - 1) - ((float) j);

	x = myc[X][j][0] +
		t*(myc[X][j][1] +
		   t*(myc[X][j][2] +
		      t*myc[X][j][3]));
	y = myc[Y][j][0] +
		t*(myc[Y][j][1] +
		   t*(myc[Y][j][2] +
		      t*myc[Y][j][3]));
	z = myc[Z][j][0] +
		t*(myc[Z][j][1] +
		   t*(myc[Z][j][2] +
		      t*myc[Z][j][3]));

	pt.set (x,y,z);
	return pt;
}

// get the tangent on the surface along t given
// 0 <= s <= 1 && 0 <= t <= 1
point_t vertex_array_t::tan_point_t (double s, double t)
{
	assert (s >= 0.0 && s <= 1.0);
	assert (t >= 0.0 && t <= 1.0);
	assert (m_mesh.size () > 1);

	point_t pt;
	float seg_size = 1.0 / (m_mesh[0][0][0].size () - 1);
	unsigned j = (unsigned) (s / seg_size); // segment index
	double myc[3][4][4];
	float x, y, z;

	s = s * (m_mesh[0][0][0].size () - 1) - ((float) j);

	for (unsigned k = 0; k < m_mesh.size (); k++)
	{
		myc[X][k][0] = m_mesh[k][X][j][0] +
			s*(m_mesh[k][X][j][1] +
			   s*(m_mesh[k][X][j][2] +
			      s*m_mesh[k][X][j][3]));
		myc[Y][k][0] = m_mesh[k][Y][j][0] +
			s*(m_mesh[k][Y][j][1] +
			   s*(m_mesh[k][Y][j][2] +
			      s*m_mesh[k][Y][j][3]));
		myc[Z][k][0] = m_mesh[k][Z][j][0] +
			s*(m_mesh[k][Z][j][1] +
			   s*(m_mesh[k][Z][j][2] +
			      s*m_mesh[k][Z][j][3]));
		myc[X][k][1] = 0.0;
		myc[Y][k][1] = 0.0;
		myc[Z][k][1] = 0.0;
	}

	for (unsigned i = 0; i < 3; i++)
		utils_t::CubicSplineCoefficientEQ0 (myc[i], m_myn, 1, 1);

	j = (unsigned) (t / seg_size);
	t = t * (m_mesh.size () - 1) - ((float) j);

	// derivative of t
	x = (myc[X][j][1] +
	     t*(2*myc[X][j][2] +
		t*3*myc[X][j][3]));
	y = (myc[Y][j][1] +
	     t*(2*myc[Y][j][2] +
		t*3*myc[Y][j][3]));
	z = (myc[Z][j][1] +
	     t*(2*myc[Z][j][2] +
		t*3*myc[Z][j][3]));

	pt.set (x,y,z);
	return pt;
}

// initialize a curve segment (spline) from 4 points
void vertex_array_t::init_curve (spline_t &myc, vector<point_t> &pt_array, unsigned first_index)
{
	for (int i = 0; i < NUM_ELEMS; i++)
	{
		vector< vector<double> > curve;
		for (int j = 0; j < m_myn; j++)
		{
			vector<double> point_elem;
			for (int k = 0; k < 4; k++)
			{
				point_elem.push_back (0.0);
			}
			curve.push_back (point_elem);
		}
		myc.push_back (curve);
	}

	myc[X][0][0] = pt_array[first_index].x ();
	myc[X][1][0] = pt_array[first_index+1].x ();
	myc[X][2][0] = pt_array[first_index+2].x ();
	myc[X][3][0] = pt_array[first_index+3].x ();

	myc[Y][0][0] = pt_array[first_index].y ();
	myc[Y][1][0] = pt_array[first_index+1].y ();
	myc[Y][2][0] = pt_array[first_index+2].y ();
	myc[Y][3][0] = pt_array[first_index+3].y ();

	myc[Z][0][0] = pt_array[first_index].z ();
	myc[Z][1][0] = pt_array[first_index+1].z ();
	myc[Z][2][0] = pt_array[first_index+2].z ();
	myc[Z][3][0] = pt_array[first_index+3].z ();
}

void vertex_array_t::display_toggle ()
{
	m_display_toggle = (m_display_toggle+1) % 4;
}
