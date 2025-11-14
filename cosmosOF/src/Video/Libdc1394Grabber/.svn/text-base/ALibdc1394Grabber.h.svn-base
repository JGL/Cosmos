/*
 *  ALibdc1394Grabber.h
 *  SDL OpenGL Template
 *
 *  Created by Andreas Muller on 10/05/2007.
 *  Copyright 2007 Nanika. All rights reserved.
 *
 */
 
 #ifdef A_VIDEO_CAPTURE_LIB_DC1394
 

#ifndef __A_LIB_DC1394_GRABBER_H
#define __A_LIB_DC1394_GRABBER_H

/*
#ifdef _WIN32
	#include <windows.h>    // included in all Windows apps
	#include <winuser.h>    // Windows constants
	#include <GL/gl.h>
	#include <GL/glu.h>
#else	
	#include <OpenGL/gl.h>
	#include <OpenGL/glu.h>
#endif
*/


#include "ofxCvMain.h"

#include "ofConstants.h"
#include "ofAppRunner.h"
#include "ofxThread.h"


#include <dc1394/dc1394.h>
#include <inttypes.h>

/*
#include "SDL.h"
#include "SDL_thread.h"
*/
 
#include <string>
#include <iostream>
using namespace std;

#include "ALibdc1394GrabberHelpers.h"
#include "ALibdc1394GrabberFramerateHelper.h"
#include "ALibdc1394GrabberVideoFormatHelper.h"
#include "Alibdc1394GrabberFeatureHelper.h"
#include "../AVideoGrabberTypesAndEnums.h"




class ALibdc1394Grabber : public ofxThread
{
	public:


		ALibdc1394Grabber();
		~ALibdc1394Grabber();

		//static int updateHelper(void *);
		
		int init( int _width = 320, int _height = 240, int _format = VID_FORMAT_GREYSCALE, int _targetFormat = VID_FORMAT_BGR , int _frameRate = 30 );

		int initCam( dc1394video_mode_t _videoMode, dc1394framerate_t _frameRateMode );

		void threadedFunction();
		void update();

		bool haveNewFrame();
		void doneWithCurrentFrame();

		void processCameraImageData( unsigned char* _cameraImageData );

		// these don't do anything for camera grabbing
		void setLoopType( int _loopType );
		void play();
		void pause();
		void stop();

		// features
		void initFeatures();
		void setFeaturesOnePushMode();
		
		void updateAllFeatureVals();
		void updateFeatureVals( AGrabberCameraFeatureVals* _feature );
		
		void setFeatureMode( int _val, int _feature );
		void setFeatureStateOnOff( bool _val, int _feature, int _featureMode );
		void setFeatureAbsoluteVal( float _val, int _feature );
		void setFeatureVal( float _val, int _feature );				
		
		int stringToFeature( string _featureName );
		
		int finalImageDataBufferLength;
		unsigned char* finalImageDataPointer;

		unsigned int tmpCount;
		//SDL_Thread *updateThread;

		unsigned int width, height;

		int outputImageWidth;
		int outputImageHeight;

		dc1394color_coding_t sourceFormatLibDC;
		//uint32_t targetFormatLibDC;
		
		int sourceFormat;
		int targetFormat;

		bool hasNewImage;
		bool grabbedFirstImage;		
		
		bool conversionNeeded;

		dc1394color_filter_t bayerPattern;
		dc1394bayer_method_t bayerMethod;
		
		int availableFeatureAmount;
		AGrabberCameraFeatureVals* featureVals;
		
	private:
	
		void setBayerPatternIfNeeded();
	
		dc1394_t * d;
	
		dc1394camera_t *camera;
		dc1394video_frame_t *frame;

		dc1394framerate_t framerate;
		dc1394video_mode_t video_mode;
	
		dc1394featureset_t features;
		dc1394framerates_t framerates;
		dc1394video_modes_t video_modes;

		//dc1394color_filter_t 
		dc1394color_coding_t coding;
		
		dc1394speed_t ISO_SPEED;
		
		int YUV_BYTE_ORDER;
	
		void initInternalBuffers();
		void cleanupCamera(dc1394camera_t *camera);
	
};


#endif

#endif