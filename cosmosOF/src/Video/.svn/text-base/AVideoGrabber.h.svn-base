//AVideoGrabber.h

#ifndef __A_VIDEO_GRABBER_H
#define __A_VIDEO_GRABBER_H

/* Add a mode for A_VIDEO_CAPTURE_DUMMY, works without a camera and just renders something into the image buffer, maybe a saved sequence of some sort. */


// one of these need to be set in the project properties
//#define A_VIDEO_CAPTURE_POINTGREY
//#define A_VIDEO_CAPTURE_DIRECTSHOW
//#define A_VIDEO_CAPTURE_QUICKTIME_MOVIE
//#define A_VIDEO_CAPTURE_QUICKTIME_CAMERA
//#define A_VIDEO_CAPTURE_OPENCV_IMAGE_SEQUENCE

#ifdef A_VIDEO_CAPTURE_POINTGREY

	#pragma comment (lib, "pgrflycapture.lib")   

	#include "PointGreyCameraGrabber/APointGreyGrabber.h"

#elif A_VIDEO_CAPTURE_DIRECTSHOW

	#pragma comment (lib, "strmiids.lib")

	#include "DirectShowGrabber/getVideoImage2.h"

#elif A_VIDEO_CAPTURE_QUICKTIME_MOVIE

	#pragma comment (lib, "qtmlclient.lib")

	#include "QuicktimeGrabber/QuicktimeMovieGrabber/AQuicktimeMovieGrabber.h"

#elif A_VIDEO_CAPTURE_QUICKTIME_CAMERA

	#pragma comment (lib, "qtmlclient.lib")

	#include "QuicktimeGrabber/QuicktimeCameraGrabber/AQuicktimeCameraGrabber.h"

#elif A_VIDEO_CAPTURE_LIB_DC1394

	#include "Libdc1394Grabber/ALibdc1394Grabber.h"

#elif A_VIDEO_CAPTURE_OPENCV_IMAGE_SEQUENCE

	#include "OpenCvImageSequenceGrabber/OpenCvImageSequenceGrabber.h"

#endif


#include <string>
#include <iostream>
using namespace std;

#include "AVideoGrabberTypesAndEnums.h"


class AVideoGrabber
{
	public:


		AVideoGrabber();
		~AVideoGrabber();

		int init( int _width = 320,
				  int _height = 240,
				  int _format = VID_FORMAT_GREYSCALE,
				  int _targetFormat = VID_FORMAT_BGR,
				  int _frameRate = 30 );


		int init( string _src, int _targetWidth = 320, int _targetHeight = 240 );



		void update();

		bool haveNewFrame();
		void doneWithCurrentFrame();

		// camera feature functions
		bool UICapable();
		void setFeaturesOnePushMode(); 
		void updateAllFeatureVals();
		
		void setFeatureMode( int _val, int _feature );
		void setFeatureStateOnOff( bool _val, int _feature, int _featureMode );
		void setFeatureAbsoluteVal( float _val, int _feature );
		void setFeatureVal( float _val, int _feature );		
		

		

		// movie functions
		void setLoopType( int _loopType );

		void play();
		void pause();
		void stop();


		float getPosition();
		float getSpeed();
		float getDuration();	

		void setPosition(float pct);
		void setVolume(int volume);
		void setSpeed(float speed);


		#ifdef A_VIDEO_CAPTURE_POINTGREY
			APointGreyGrabber videoGrabber;
		#elif A_VIDEO_CAPTURE_DIRECTSHOW
			getVideoImage2 videoGrabber;
		#elif A_VIDEO_CAPTURE_QUICKTIME_MOVIE
			AQuicktimeMovieGrabber videoGrabber;
		#elif A_VIDEO_CAPTURE_QUICKTIME_CAMERA
			AQuicktimeCameraGrabber videoGrabber;
		#elif A_VIDEO_CAPTURE_LIB_DC1394
			ALibdc1394Grabber videoGrabber;
		#elif A_VIDEO_CAPTURE_OPENCV_IMAGE_SEQUENCE
			OpenCvImageSequenceGrabber videoGrabber;
		#else
		
		#endif


	private:


};


#endif