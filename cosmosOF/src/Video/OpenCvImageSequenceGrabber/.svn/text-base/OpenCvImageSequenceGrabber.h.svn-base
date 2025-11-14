//

#ifndef __A_OPENCV_IMAGE_SEQUENCE_GRABBER_H
#define __A_OPENCV_IMAGE_SEQUENCE_GRABBER_H

/*
#ifdef _WIN32
	#include "cv.h"
	#include "cvaux.h"
	#include "highgui.h"
#else
	#include <OpenCV/OpenCV.h>
#endif
*/

#include "ofxCvMain.h"


#include "../AVideoGrabberTypesAndEnums.h"

#include "../../Utils/ADirectoryListing.h"

class OpenCvImageSequenceGrabber
{
	public:


		OpenCvImageSequenceGrabber();
		~OpenCvImageSequenceGrabber();

		void init( string _srcPath, int _targetWidth, int _targetHeight );

		void update();

		bool haveNewFrame();
		void doneWithCurrentFrame();

		float getPosition();
		float getSpeed();
		float getDuration();	

		void setPosition(float pct);

		void play();
		void pause();
		void stop();

		void fillBufferWithFrame( int _num );

		IplImage* destinationImage; 

		unsigned char* finalImageDataPointer;
		int bitmapDataLength;

		bool grabbedFirstImage;

		int imageDataLength;
		int outputImageWidth;
		int outputImageHeight;

		bool isPlaying;
		bool isDonePlaying;

		int targetFormat;

		int flipParam;

		int currFrame;
		int frameAmount;

		int loopMode;

		vector<string> sourceImageFileNames;
		vector<string> sourceImageFilePaths;

	private:

};


#endif

