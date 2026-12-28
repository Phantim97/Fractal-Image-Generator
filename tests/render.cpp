#include "FractalCreator.h"

// The same image as option 2 in main.cpp
int main(int argc, char** argv)
{
	if (argc < 2)
	{
		return 1;
	}
	frctl::FractalCreator fractal_creator(800, 600);

	fractal_creator.add_range(0.0, frctl::RGB(0, 0, 0));
	fractal_creator.add_range(0.05, frctl::RGB(5, 0, 0));
	fractal_creator.add_range(0.2, frctl::RGB(20, 0, 0));
	fractal_creator.add_range(0.3, frctl::RGB(137, 20, 0));
	fractal_creator.add_range(1.0, frctl::RGB(255, 0, 0));

	fractal_creator.add_zoom(frctl::Zoom(295, 202, 0.1));
	fractal_creator.add_zoom(frctl::Zoom(312, 304, 0.1));
	fractal_creator.add_zoom(frctl::Zoom(581, 357, 0.1));
	fractal_creator.add_zoom(frctl::Zoom(381, 285, 0.1));

	fractal_creator.run(argv[1]);
	return 0;
}
