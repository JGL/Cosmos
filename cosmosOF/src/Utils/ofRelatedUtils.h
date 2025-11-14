

#ifndef __A_OF_RELATED_UTILS_H
#define __A_OF_RELATED_UTILS_H

#include "ofConstants.h"

class ofRelatedUtils
{

	public:

		static GLuint ofRelatedUtils::loadOfImageIntoTexture( ofImage*_im )
		{

			GLuint texID = 0;
/*
			width 		= FreeImage_GetWidth(bmp);
			height 		= FreeImage_GetHeight(bmp);
			bpp 		= FreeImage_GetBPP(bmp);


			// this is check to see if it's a gif
			bool bNoPallette 		= (FreeImage_GetColorType(bmp) != FIC_PALETTE);

			switch (bpp){
				case 8:
					if (bNoPallette) { //!bUsesPallette){
						type = OF_IMAGE_GRAYSCALE;
					} else {
						// 	convert to RGB -
						// 	this is a gif (or other) with 256 colors, not b&w.
						setImageType(OF_IMAGE_COLOR);
					}
					break;
				case 24:
					type = OF_IMAGE_COLOR;
					break;
				case 32:
					type = OF_IMAGE_COLOR_ALPHA;
					break;
				default:
					// if we've got here, something is wrong, the image
					// is not 8bit, 24bit or 32bit, so let's at least
					// make it color:
					setImageType(OF_IMAGE_COLOR);
					break;
			}

			//----------------------------------
			// now, since the "freeImage" memory is padded
			// (see freeImage392.pdf - "Pixel access functions")
			// lets get the data into contiguous memory - to make it easier
			// for folks to work with...

			if (imgPixels != NULL && bAllocatedPixels == true)
				delete imgPixels;				// delete anything that might have existed
			int byteCount = bpp / 8;		// bytes ber pixel (not bits per pixel)
			imgPixels = new unsigned char[width*height*byteCount];	//allocate that memory for the image (contiguously)
			bAllocatedPixels = true;
			FreeImage_ConvertToRawBits(imgPixels, bmp, width*byteCount, bpp, FI_RGBA_RED_MASK,FI_RGBA_GREEN_MASK, FI_RGBA_BLUE_MASK, TRUE);  // get bits

			#ifdef TARGET_LITTLE_ENDIAN
				if (type == OF_IMAGE_COLOR) 		swapChannels(false);
				if (type == OF_IMAGE_COLOR_ALPHA)   swapChannels(true);
			#endif
			//----------------------------------

			// if we are using a texture and the ofImage is upadate,
			// allocate (or reallocate) the texture and upload the data
			// I will upload from the contguous memory, and use pixelStorei to
			// make sure opengl knows I am contiguous.

			if (bUseTexture){
				switch (type){
					case OF_IMAGE_GRAYSCALE:
						tex.allocate(width,height,GL_LUMINANCE);
						tex.loadData(imgPixels, width,height, GL_LUMINANCE);
						break;
					case OF_IMAGE_COLOR:
						tex.allocate(width,height,GL_RGB);
						tex.loadData(imgPixels, width,height, GL_RGB);
						break;
					case OF_IMAGE_COLOR_ALPHA:
						tex.allocate(width,height,GL_RGBA);
						tex.loadData(imgPixels, width,height, GL_RGBA);
						break;
				}
			}
*/
			return texID;
		}

};


#endif //__A_OF_RELATED_UTILS_H