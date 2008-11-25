// Mark McKelvy

#include <iostream>
#include <cstdlib>
#include <cassert>
#include "vertex_array.H"

#include <GL/glut.h>
#include <gmtl/Vec.h>
#include <gmtl/VecOps.h>

using namespace cajun;

vertex_array_t::vertex_array_t (unsigned detail)
{
	assert (detail);
	m_myn = 4;
	m_detail = 1.0 / (float) detail;
	m_display_toggle = 2;
	m_init = false;
}

void vertex_array_t::init (string filename)
{
	if (m_init)
		return;
	m_init = true;

	// get points from file, must be 16 points
	vector<point_t> pts = utils_t::read_file (filename);
	assert (pts.size ()%4 == 0);

	// myc[x|y|z][curve][param]

	printf ("Number of points: %zu\n", pts.size ());
	// initialize the splines based on the points
	for (unsigned i = 0; i < pts.size () / 4; i++)
	{
		spline_t tmp_spline;
		init_curve (tmp_spline, pts, 4*i);
		m_splines.push_back (tmp_spline);
	}

	printf ("Number of splines: %zu\n", m_splines.size ());
	// setup the cubic spline coefficients
	for (unsigned i = 0; i < m_splines.size (); i++)
		for (unsigned j = 0; j < 3; j++)
			utils_t::CubicSplineCoefficientEQ0 (
				m_splines[i][j], m_myn, 1, 1);

	for (unsigned i = 0; i < m_splines.size (); i++)
	{
		spline_vertices_t spline;

		point_t pt;
		vector<float> tmp_v;
		for (double s = 0.0; s <= 1.0; s += m_detail)
		{
			// surface points along s
			pt = mesh_point (m_splines[i], s);
			tmp_v.push_back (pt.x ());
			tmp_v.push_back (pt.y ());
			tmp_v.push_back (pt.z ());
		}
		spline.push_back (tmp_v);

		m_spline_vertices.push_back (spline);
	}
	printf ("Number of groups of mesh vertices: %zu\n",
		m_spline_vertices.size ());
}

void vertex_array_t::draw ()
{
	// 0 - nothing
	// 1 - grid
	// 2 - grid + spheres

	// this is the line grid
	if (m_display_toggle > 0)
	{
		glColor3f (0, 0, 0);
		for (unsigned i = 0; i < m_spline_vertices.size (); i++)
		{
			glEnableClientState (GL_VERTEX_ARRAY);
			glVertexPointer (3, GL_FLOAT, 0, &m_spline_vertices[i][0][0]);
			glDrawArrays (GL_LINE_STRIP, 0, (unsigned) (m_spline_vertices[i][0].size () / 3.0));
			glDisableClientState (GL_VERTEX_ARRAY);
		}
	}

	if (m_display_toggle > 1)
	{
		for (unsigned i = 0; i < m_splines.size (); i++)
		{
			point_t pt;
			for (float j = 0; j <= 3.0; j+=1.0)
			{
				pt = mesh_point (m_splines[i], j/3);
				glPushMatrix ();
				glTranslatef (pt.x (), pt.y (), pt.z ());
				glutSolidSphere (0.05, 20, 20);
				glPopMatrix ();
			}
		}
	}
}

// get a point on the line given
// 0 <= s <= 1
point_t vertex_array_t::mesh_point (spline_t &spline, double s)
{
	assert (s >= 0.0 && s <= 1.0);

	point_t pt;
	float seg_size = 1.0 / (3); // num points in the spline - 1
	unsigned j = (unsigned) (s / seg_size); // segment index
	double myc[3][4][4];
	float x, y, z;

	s = s * (3) - ((float) j);

	myc[X][0][0] = spline[X][j][0] +
		s*(spline[X][j][1] +
		   s*(spline[X][j][2] +
		      s*spline[X][j][3]));
	myc[Y][0][0] = spline[Y][j][0] +
		s*(spline[Y][j][1] +
		   s*(spline[Y][j][2] +
		      s*spline[Y][j][3]));
	myc[Z][0][0] = spline[Z][j][0] +
		s*(spline[Z][j][1] +
		   s*(spline[Z][j][2] +
		      s*spline[Z][j][3]));
	myc[X][0][1] = 0.0;
	myc[Y][0][1] = 0.0;
	myc[Z][0][1] = 0.0;

	for (unsigned i = 0; i < 3; i++)
		utils_t::CubicSplineCoefficientEQ0 (myc[i], m_myn, 1, 1);

	pt.set (myc[X][0][0],myc[Y][0][0],myc[Z][0][0]);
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
	m_display_toggle = (m_display_toggle+1) % 3;
}
