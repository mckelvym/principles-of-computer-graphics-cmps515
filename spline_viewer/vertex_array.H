// Mark McKelvy

#ifndef SPLINE_VIEWER_VERTEX_ARRAY_H
#define SPLINE_VIEWER_VERTEX_ARRAY_H

#include <vector>
#include <string>
#include <cmath>
#include <GL/glut.h>
#include "utils.H"

using namespace std;

namespace cajun
{
	typedef vector< vector< vector<double> > > spline_t;
	typedef vector< vector<float> > spline_vertices_t;

class vertex_array_t
{
public:
	vertex_array_t (unsigned detail);

	void init (string filename);
	void draw ();
	// get a point on the line given
	// 0 <= s <= 1
	point_t mesh_point (spline_t &spline, double s);

	// cycle through display of grid, triangle mesh
	void display_toggle ();

private:
	bool m_init;
	enum elem_t {X, Y, Z, NUM_ELEMS};

	void init_curve (spline_t &myc, vector<point_t> &pt_array, unsigned first_index);

	unsigned m_display_toggle;
	int m_myn;
	float m_detail;
	vector<spline_t> m_splines;
	vector<spline_vertices_t> m_spline_vertices;
};
};

#endif
