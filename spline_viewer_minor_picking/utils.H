// Mark McKelvy

#ifndef SPLINE_VIEWER_UTILS_H
#define SPLINE_VIEWER_UTILS_H

#include <vector>
#include <string>
#include "point.H"

using namespace std;

namespace cajun
{
class utils_t
{
public:
	/* Spline construction routine derived by Dr. Borst from C. de Boor & R. Brun
	 * & F. Rademakers */
	static void CubicSplineCoefficientEQ0 (vector< vector<double> > &myc, int myn,
					       int mybeg, int myend);
	/* Spline construction routine derived by Dr. Borst from C. de Boor & R. Brun
	 * & F. Rademakers */
	static void CubicSplineCoefficientEQ0 (double myc[][4], int myn,
					       int mybeg, int myend);
	/* Read in points file
	 * Assumes that points are listed one per line as x y z
	 */
	static vector<point_t> read_file (string filename);
};
};

#endif
