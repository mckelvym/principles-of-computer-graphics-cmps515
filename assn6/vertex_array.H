// Class    	: CMPS515
// Assignment	: 6
// Name & CLID	: Mark McKelvy (jmm0468)

#ifndef VA_H
#define VA_H

#include <vector>
#include <string>
#include <cmath>
#include <GL/glut.h>
#include "utils.H"
#include "light_config.H"

using namespace std;

class vertex_array_t
{
public:
	vertex_array_t (unsigned detail);

	void init (string filename);
	void draw ();
	// get a point on the mesh given
	// 0 <= s <= 1 && 0 <= t <= 1
	point_t mesh_point (double s, double t);
	// get the tangent on the surface along s given
	// 0 <= s <= 1 && 0 <= t <= 1
	point_t tan_point_s (double s, double t);
	// get the tangent on the surface along t given
	// 0 <= s <= 1 && 0 <= t <= 1
	point_t tan_point_t (double s, double t);

	// cycle through display of grid, triangle mesh
	void display_toggle ();

private:
	enum elem_t {X, Y, Z, NUM_ELEMS};
	typedef vector< vector< vector<double> > > spline_t;

	void init_curve (spline_t &myc, vector<point_t> &pt_array, unsigned first_index);

	light_config_t *m_light_config;
	unsigned m_display_toggle;
	int m_myn;
	float m_detail;
	vector<spline_t> m_mesh;

	vector< vector<float> > m_vertices_s;
	vector< vector<float> > m_vertices_t;
	vector< vector<point_t> > m_tangents_s;
	vector< vector<point_t> > m_tangents_t;
	vector< vector<float> > m_normals_s;
	vector< vector<float> > m_normals_t;

	vector<float> m_triangles;
	vector<float> m_normals;
};

#endif
