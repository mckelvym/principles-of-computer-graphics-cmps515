// Christopher Mire
// ULL 2008 (2008)

#include <iostream>
#include <cmath>
#include <fstream>

#include <magick/MagickCore.h>

using namespace std;

bool pixels_similar (const MagickPixelPacket&, const MagickPixelPacket&, float);
MagickPixelPacket get_ref_color (Image *&);

bool pixels_similar (const MagickPixelPacket &pixel_,
		     const MagickPixelPacket &pixel2_, float threshold_)
{
	threshold_ *= MaxColormapSize;

	bool red_close = (fabs (pixel_.red - pixel2_.red) < threshold_);
	bool green_close = (fabs (pixel_.green - pixel2_.green) < threshold_);
	bool blue_close = (fabs (pixel_.blue - pixel2_.blue) < threshold_);

	return red_close && green_close && blue_close;
}

MagickPixelPacket get_ref_color (Image *&image)
{
	ExceptionInfo *exception;
	exception = AcquireExceptionInfo ();
	RectangleInfo crop;
	Image *cropped;
	crop.x = 70;
	crop.y = 215;
	crop.width = 10;
	crop.height = 10;

	ImageInfo *image_info;
	image_info = CloneImageInfo ((ImageInfo *) NULL);

	cropped = CropImage (image, &crop, exception);
	cropped = ScaleImage (cropped, 1, 1, exception);
	strcpy (cropped->filename, "ref.jpg");
	WriteImage(image_info, cropped);

	return AcquireOneMagickPixel (cropped, 1, 1, exception);
}

void write_xml (bool traffix_exist_)
{
	ofstream outfile;
	outfile.open ("./include/data.xml", ios_base::out);
	if (! outfile.is_open ())
		exit (1);
	outfile << "<markers>" << endl;
	if (traffix_exist_)
		outfile << "<marker lat=\"30.181330\" lng=\"-92.0751285\"/>"
			<< endl;
	outfile << "</markers>" << endl;
	outfile.close ();
}

struct lane_t
{
	int start_middle_x;
	int start_middle_y;
	int start_width;
	int end_middle_x;
	int end_middle_y;
	int end_width;
	int delta_y;
	int delta_x;
	float slope;
	unsigned start_slice_size;
};

RectangleInfo get_geometry (lane_t lane_, unsigned iter_)
{
	RectangleInfo crop;

	int height = lane_.start_slice_size - iter_;
	crop.height = max (height, 1);
	crop.x = (lane_.start_middle_x - (lane_.start_width / 2));

//		- (crop.height * iter_);
	crop.y = lane_.start_middle_y - (lane_.start_slice_size / 2)
		- (int(crop.height / lane_.slope) * iter_);
	crop.width = int(((lane_.end_middle_y - crop.y)
			  / float(lane_.delta_y))
			 * float(lane_.start_width - lane_.end_width))
		+ lane_.end_width;


// 	crop.y -= crop.height;
// 	crop.x -= int(crop.height / slope);
// 	crop.width = int(((end_middle_y - crop.y) / float(delta_y)) *
// 			 float(start_width - end_width)) + end_width;
// 	if (crop.height > 1)
// 		crop.height -= 1;
	return crop;
}

int main (int argc, char *argv[])
{
	ExceptionInfo *exception;

	Image *image, *thumbnails, *rotated;

	ImageInfo *image_info;

	if (argc != 2)
	{
		fprintf (stdout,"Usage: %s image output\n", argv[0]);
		exit (0);
	}

	MagickCoreGenesis (*argv, MagickTrue);
	exception = AcquireExceptionInfo ();
	image_info = CloneImageInfo ((ImageInfo *) NULL);
	strcpy (image_info->filename, argv[1]);

	//specific image parametets, tuned for each camera and lane

	lane_t incoming_inner;
	incoming_inner.start_middle_x = 18;
	incoming_inner.start_middle_y = 207;
	incoming_inner.start_width = 28;//edge to edge is 36
	incoming_inner.end_middle_x = 116;
	incoming_inner.end_middle_y = 165;
	incoming_inner.end_width = 15;//edge to edge is 20
	incoming_inner.delta_y = incoming_inner.end_middle_y
		- incoming_inner.start_middle_y;
	incoming_inner.delta_x = max (incoming_inner.end_middle_x
				      - incoming_inner.start_middle_x, 1);
	incoming_inner.slope = incoming_inner.delta_y
		/ float(incoming_inner.delta_x);
	incoming_inner.start_slice_size = 8;

	RectangleInfo crop = get_geometry (incoming_inner, 0);

	thumbnails = NewImageList ();
	unsigned count = 0;

	//write back image
// 	image = ReadImage (image_info,exception);
// 	strcpy (image->filename, "testing");
// 	WriteImage(image_info, image);

	while (crop.y > incoming_inner.end_middle_y)
	{
		image = ReadImage (image_info,exception);
		if (exception->severity != UndefinedException)
			CatchException (exception);
		if (image == (Image *) NULL)
			exit (1);

		printf ("crop x %ld y%ld\twidth %lu\theight %lu\n",
			crop.x, crop.y, crop.width, crop.height);

		rotated = CropImage (image, &crop, exception);
		rotated = ScaleImage (rotated, 1, 1, exception);
		if (rotated == (Image *) NULL)
			MagickError(exception->severity, exception->reason,
				    exception->description);
		AppendImageToList(&thumbnails,rotated);
		DestroyImage(image);
		++count;

		crop = get_geometry (incoming_inner, count);
	}

	count = 0;
	bool is_traffic = false;
	MagickPixelPacket prev_pixel, pixel;
	while ((image = RemoveFirstImageFromList (&thumbnails)) != NULL)
	{
		pixel = AcquireOneMagickPixel (image, 1, 1, exception);
// 		printf ("red %f\tgreen%f\tblue%f\n",
// 			pixel.red / MaxColormapSize,
// 			pixel.green / MaxColormapSize,
// 			pixel.blue / MaxColormapSize);

// 		sprintf (image->filename, "%s%d.jpg", "test", count);
// 		WriteImage(image_info, image);

		if (count > 0)
		{
			is_traffic = ! pixels_similar (prev_pixel, pixel, 0.1);
			printf ("pixels different %d\n", is_traffic);
		}

		prev_pixel = pixel;
		++count;

		if (is_traffic)
			break;
	}

	write_xml (is_traffic);

	thumbnails=DestroyImageList(thumbnails);
	image_info = DestroyImageInfo (image_info);
	exception = DestroyExceptionInfo (exception);

	MagickCoreTerminus ();

	return 0;

}
