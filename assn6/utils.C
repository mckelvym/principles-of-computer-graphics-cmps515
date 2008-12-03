// Class    	: CMPS515
// Assignment	: 6
// Name & CLID	: Mark McKelvy (jmm0468)

#include "utils.H"
#include <fstream>

/*
  This spline construction routine is derived, by C. Borst, from:
  1) C. de Boor's cubspl Fortran routine
  2) A C++ port in the TSpline class by Rene Brun and Fons Rademakers

  It is intended only for use by the CMPS 415/515 class and is not
  suitable for distribution.

  [Code removed for publication. This file defined both versions of
   utils_t::CubicSplineCoefficientEQ0(), so the program does not link.]
*/

vector<point_t> utils_t::read_file (std::string filename)
{
	vector<point_t> pts;
	point_t tmp_pt;

	if (filename.length () == 0)
		return pts;

	ifstream fin;
	double x, y, z;

	fin.open (filename.c_str (), ios::in);

	if (!fin.good ())
		return pts;

	printf ("Reading file %s\n", filename.c_str ());
	while (fin >> x >> y >> z)
	{
		tmp_pt.set (x, y, z);
		pts.push_back (tmp_pt);
		printf ("Added point (%.2f, %.2f, %.2f)\n",
			x, y, z);
	}
	fin.close ();
	printf ("Done reading file %s\n", filename.c_str ());
}
