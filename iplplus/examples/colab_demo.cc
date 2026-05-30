/*****************************************************************//**
 *
 * @file
 * @brief  Headless demo for the run-length-encoded erosion / dilation library.
 *
 * This program is meant to be run from the Google Colab notebook (or any
 * headless environment / CI). In contrast to main.cc it does NOT use the
 * CImgBoard, which would try to open an X11 window in its constructor. Instead
 * it writes the result images directly through ipl::PictImage::save(), which is
 * compiled with `cimg_display 0` and therefore needs neither a display nor X11.
 *
 * Usage:
 *   colab_demo [out_dir] [image] [se_size] [se_shape]
 *
 *   out_dir   directory the PNGs are written to            (default ".")
 *   image     file name inside the bundled images/ folder  (default imgprc3.tif)
 *   se_size   size of the structuring element              (default 12)
 *   se_shape  square | circle | diamond | line             (default square)
 *
 * For every run the program reports the number of runs (Rbos) of the result
 * and the time spent for each morphological operation.
 *
 ********************************************************************/

#include "./config.h"

#include "ipl/pict.hh"
#include "ipl/region.hh"
#include "ipl/timer.hh"

#include <iostream>
#include <string>

using namespace ipl;

namespace {

//! Loads an image from the bundled images/ folder and binarizes it.
/*! Foreground (dark) pixels with a grayvalue in [0, 162] become part of the
 * region, exactly like the loadImage() helper in main.cc.
 */
Region loadImage(std::string const & fileName)
{
    PictImage img(std::string(IMAGE_PATH) + fileName);
    return img.binarize(0, 162);
}

//! Renders a binary region as a black-on-white PNG.
/*! The region is translated so that its bounding box sits at a small margin
 * from the top-left corner, and the canvas is sized to fit the whole region.
 * Empty regions (e.g. an over-eroded image) are written as a small blank tile.
 */
void saveRegion(Region reg, std::string const & fileName, int margin = 2)
{
    if (reg.empty()) {
        PictImage blank(64, 64);
        blank.fill(255);
        blank.save(fileName);
        std::cout << "  " << fileName << "  (empty result)\n";
        return;
    }

    WinP const bb = reg.boundingBox();
    Point<N16> const ul = bb.upperLeft();
    reg.translate(Point<N16>(static_cast<N16>(margin - ul.x_),
                             static_cast<N16>(margin - ul.y_)));

    N16 const w = static_cast<N16>(bb.width() + 2 * margin);
    N16 const h = static_cast<N16>(bb.height() + 2 * margin);

    PictImage img(w, h);
    img.fill(255);          // white background
    img.setRoi(reg);
    img.fill(0);            // black foreground
    img.detachRoi();        // save() zeroes the complement of the roi -> keep all
    img.save(fileName);

    std::cout << "  " << fileName << "  (" << w << "x" << h
              << ", " << reg.nrRbos() << " runs)\n";
}

Region::StructuringElement parseShape(std::string const & s)
{
    if (s == "circle")  return Region::StructuringElementCircle;
    if (s == "diamond") return Region::StructuringElementDiamond;
    if (s == "line")    return Region::StructuringElementLine;
    return Region::StructuringElementSquare;
}

std::string stem(std::string const & fileName)
{
    std::string::size_type const dot = fileName.find_last_of('.');
    return (dot == std::string::npos) ? fileName : fileName.substr(0, dot);
}

} // anonymous namespace


int main(int argc, char ** argv)
{
    std::string const outDir   = (argc > 1) ? argv[1] : ".";
    std::string const image    = (argc > 2) ? argv[2] : "imgprc3.tif";
    int         const seSize   = (argc > 3) ? std::stoi(argv[3]) : 12;
    std::string const seShape  = (argc > 4) ? argv[4] : "square";

    std::string const base = outDir + "/" + stem(image);

    std::cout << "RLE erosion / dilation demo\n"
              << "  image : " << image << "\n"
              << "  SE    : " << seShape << " (size " << seSize << ")\n"
              << "  output: " << outDir << "\n\n";

    Region const X = loadImage(image);
    Region const B = Region::generateStructuringElement(parseShape(seShape), seSize);

    std::cout << "input region: " << X.nrRbos() << " runs\n";
    saveRegion(X, base + "_original.png");
    saveRegion(B, base + "_se.png");

    Timer tm;

    tm.tic();
    Region const eroded = X.erode2(B);
    UN32 const tErode = tm.toc();

    tm.tic();
    Region const dilated = X.dilate(B);
    UN32 const tDilate = tm.toc();

    tm.tic();
    Region const opened = X.erode2(B).dilate(B);
    UN32 const tOpen = tm.toc();

    tm.tic();
    Region const closed = X.dilate(B).erode2(B);
    UN32 const tClose = tm.toc();

    std::cout << "\nresults:\n";
    saveRegion(eroded,  base + "_erode.png");
    saveRegion(dilated, base + "_dilate.png");
    saveRegion(opened,  base + "_open.png");
    saveRegion(closed,  base + "_close.png");

    std::cout << "\ntimings (micro seconds):\n"
              << "  erosion : " << tErode  << "\n"
              << "  dilation: " << tDilate << "\n"
              << "  opening : " << tOpen   << "\n"
              << "  closing : " << tClose  << "\n";

    return 0;
}
